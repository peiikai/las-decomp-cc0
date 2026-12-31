"""Build src/ the way the game was built: every file to bitcode, linked, optimised again as one program, then code generation.

The link step sees only the part of the program we have written, so two facts are supplied from the game itself:
- A function is made local to the program (as the original linker did) unless the game stores its address somewhere.
- If the game calls it from code we have not written, an extra caller with unknown arguments stands in for that code.
The original link step did not inline.
"""
import contextlib, fcntl, os, re, subprocess, time
from concurrent.futures import ThreadPoolExecutor
import nso, pgo

ROOT = nso.ROOT
NAME = r'(?:"[^"]*"|[\w$.\-]+)'


def balanced(t, i):
    """Index just after the parenthesis that closes the one at t[i] (quoted names may contain parentheses)."""
    depth = 0
    while True:
        c = t[i]
        if c == '"': i = t.index('"', i + 1)
        elif c == '(': depth += 1
        elif c == ')':
            depth -= 1
            if not depth: return i + 1
        i += 1


def split_args(s):
    out, depth, last, quote = [], 0, 0, False
    for i, c in enumerate(s):
        if c == '"': quote = not quote
        elif quote: continue
        elif c in '([{<': depth += 1
        elif c in ')]}>': depth -= 1
        elif c == ',' and not depth: out.append(s[last:i].strip()); last = i + 1
    return out + [s[last:].strip()] if s.strip() else []


# Sources built with debug info, as in the parent, or (libraries) without exceptions and with a newer standard.
EXTRA = re.compile(r'^// flags:((?: (?:-g|-fno-exceptions|-std=gnu\+\+1z))+)$', re.M)
LEVEL = re.compile(r'^// level: (O\d)', re.M)     # -O3 instead of -O2 for this source, as in the parent
LINKAGE = re.compile(r'^(linkonce_odr|weak_odr|internal|private|weak|linkonce|available_externally) ')
PARAM = r'(zeroext|signext|noalias|nonnull|dereferenceable\(\d+\)|dereferenceable_or_null\(\d+\)|align \d+) '


def localize(t, keep, closed, wanted):
    """keep: functions whose address the game stores; closed: functions the game calls only from code in this module;
    wanted: functions that must stay in the output."""
    out, stubs, strip = [], [], set()
    for line in t.split('\n'):
        if line.startswith('define '):
            m = re.search(rf'@({NAME})\(', line)
            sym, end = m[1].strip('"'), balanced(line, m.end() - 1)
            args, tail = line[m.end():end - 1], re.sub(r' comdat(\([^)]*\))?', '', line[end:])
            link = LINKAGE.match(line[7:m.start()])
            head = re.sub(r'^((dso_local|hidden|protected|default) )*', '', LINKAGE.sub('', line[7:m.start()]))
            if link and link[1] == 'internal' or '...' in args: pass
            elif sym in keep: line = f'define hidden {head}@{m[1]}({args}){tail}'
            else:
                line = f'define internal {head}@{m[1]}({args}){tail}'
                if sym in wanted if link else True:
                    if sym not in closed: stubs.append((m[1], head, split_args(args)))
        elif line.startswith('declare hidden ') and ' sret' in line:
            strip.add(re.search(rf'@({NAME})\(', line)[1])
        elif line.startswith('@'):
            line = re.sub(r'= (linkonce_odr|weak_odr) (?!hidden)', r'= \1 hidden ', line)
        out.append(line)
    t = '\n'.join(out)
    # Functions defined elsewhere in the game went through the same change: the result address is an ordinary argument.
    # (A call through a cast is one where two files have their own name for the same type.)
    if strip:
        names = '@(?:' + '|'.join(map(re.escape, strip)) + ')'
        t = re.sub(rf'({names}\([^,\n]*?) sret\b', r'\1', t)
        t = re.sub(rf'(bitcast \([^\n]*?{names} to [^\n]*?\)\*\)\([^,\n]*?) sret\b', r'\1', t)
    for name, ret, args in stubs:
        decl = ', '.join(re.sub(r' %[\w.$\-]+$', '', a) + f' %a{i}' for i, a in enumerate(args))
        typ, call = re.sub(f'^({PARAM})*', '', ret).strip(), f'call {ret}@{name}({decl})'
        body = f'  {call}\n  ret void' if typ == 'void' else f'  %r = {call}\n  ret {typ} %r'
        t += f'\ndefine {typ} @"caller of {name.strip(chr(34))}"({decl}) {{\n{body}\n}}\n'
    return t


@contextlib.contextmanager
def slot():
    """One of the compile slots of this Mac: the same lock files as clang++ and ld.lld (tools/slot.pl of the main project)."""
    main = (ROOT / 'toolchains').resolve().parent
    try: n = int((main / 'config/slots').read_text())
    except (OSError, ValueError): n = 2
    (main / 'build/slots').mkdir(parents=True, exist_ok=True)
    while True:
        for i in range(1, n + 1):
            f = open(main / f'build/slots/{i}', 'w')
            try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except BlockingIOError: f.close(); continue
            try: yield (main / 'config/low_priority').exists()
            finally: f.close()
            return
        time.sleep(0.1)


def background(): os.setpriority(os.PRIO_PROCESS, 0, 15); os.setpriority(4, 0, 0x1000)   # as in slot.pl: low priority, efficiency cores


def run(cmd):
    cmd = [str(c) for c in cmd]
    if os.path.basename(cmd[0]) not in ('opt', 'llc', 'llvm-link'): return subprocess.run(cmd, capture_output=True, text=True)
    with slot() as low: return subprocess.run(cmd, capture_output=True, text=True, preexec_fn=background if low else None)


def level(src):
    text = src.read_text(); m, x = LEVEL.search(text), EXTRA.search(text)
    return ([f'-{m[1]}'] if m else []) + (x[1].split() if x else [])


def build(command, srcs, out, tools, keep=(), closed=(), wanted=(), profile=None, regions=None):
    """Compile the files in srcs into the single object `out`. Returns (ok, messages)."""
    out.parent.mkdir(parents=True, exist_ok=True)
    extra = pgo.flags(command, srcs, out, profile, regions)
    irs = [out.parent / (out.stem + '.' + str(i) + '.ll') for i in range(len(srcs))]
    def one(p):
        r = run([*command, *level(p[0]), *extra, '-flto', '-S', p[0], '-o', p[1]])
        # One more round per file, before anything is known about other files (see "Link-time optimisation" in docs/MATCHING.md).
        s = run([tools / 'opt', '-gvn', '-simplifycfg', '-S', p[1], '-o', p[1]]) if not r.returncode else r
        return s if s.returncode else r
    with ThreadPoolExecutor(6) as ex: rs = list(ex.map(one, zip(srcs, irs)))
    msg = [r.stderr for r in rs if r.stderr]
    if any(r.returncode for r in rs): return False, '\n'.join(msg)
    linked, opt = out.with_suffix('.linked.ll'), out.with_suffix('.opt.bc')
    r = run([tools / 'llvm-link', '-S', *irs, '-o', linked])
    if r.returncode: return False, r.stderr
    linked.write_text(localize(linked.read_text(), set(keep), set(closed), set(wanted)))
    for c in ([tools / 'opt', '-std-link-opts', '-disable-inlining', '-S', linked, '-o', opt],
              [tools / 'llc', '-O2', '-relocation-model=pic', '-function-sections', '-data-sections', '-filetype=obj', opt, '-o', out]):
        r = run(c)
        if r.returncode: return False, '\n'.join(msg + [r.stderr])
    return True, '\n'.join(msg)
