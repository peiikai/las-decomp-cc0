"""Compile sources in src/sdk (statically linked NintendoWare libraries) and compare their annotated functions. Quick loop for one file.

  ./run sdk <file part> [...]              compile the matching files, one line for each function that differs
  ./run sdk <file part> -v <address>       aligned diff of one function
  ./run sdk <file part> -v <address> --vary 8   compile with -DV=1 ... -DV=8 and print the number of differing instructions of each
  ./run sdk <file part> --flags "-O3"      with more compiler flags (or --cc <toolchain>)
Writes nothing; ./run check is the count that matters.
"""
import argparse, difflib, re, struct, sys
from concurrent.futures import ThreadPoolExecutor
import capstone
import check, db, nso
from elf import Obj
MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
def text(b, a, rel, n, names, orig):
    out = []
    for i in range(0, len(b), 4):
        d = next(MD.disasm(b[i:i + 4], a + i), None); s = f'{d.mnemonic} {d.op_str}' if d else '?'
        t = re.sub(r'#0x[0-9a-f]+$', lambda m: f'->{(int(m[0][1:], 16) - a) // 4 * 4:+x}', s) if d and d.mnemonic[0] in 'bct' and d.mnemonic not in ('bl', 'blr', 'br') and '#' in s and re.match(r'(b|b\.\w+|cbn?z|tbn?z)$', d.mnemonic) else s
        out.append((t, s))
    return out
def main():
    ap = argparse.ArgumentParser(); ap.add_argument('what', nargs='+'); ap.add_argument('-v', type=lambda x: int(x, 16), action='append'); ap.add_argument('--flags', type=lambda x: x if x[:1] in ('-', '') else '-' + x, default=''); ap.add_argument('--cc', default=check.CC); ap.add_argument('--vary', type=int); ap.add_argument('--all', action='store_true'); ap.add_argument('-q', action='store_true'); o = ap.parse_args()
    n, names = nso.load(), db.Names()
    srcs = [p for p in sorted((nso.ROOT / 'src/sdk').rglob('*.cpp')) if any(w in str(p) for w in o.what)]
    if o.vary:
        import subprocess, cache, load; out = nso.ROOT / 'build/obj/vary'; out.mkdir(parents=True, exist_ok=True)
        def one(v):
            p = out / f'{srcs[0].stem}_{v}.o'; r = subprocess.run([*check.command(o.cc, [*check.level(srcs[0]), *o.flags.split()]), f'-DV={v}', '-c', str(srcs[0]), '-o', str(p)], capture_output=True, text=True)
            return v, p, r
        ann = {a: s for a, s in check.annotations(srcs[0])}
        with ThreadPoolExecutor(12) as ex:
            for v, p, r in ex.map(one, range(1, o.vary + 1)):
                if r.returncode: print(v, r.stderr[:600]); continue
                fns = Obj(p).functions; line = []
                for a in o.v:
                    code, rels, _ = fns[ann[a]]; size = names.funcs[a][0]; bad = check.compare(code, rels, n, a, size)[0]
                    x, y = ([re.sub(r'[wxsdq]\d+|#.*', '', t) for t, _ in text(q, a, [], n, names, 0)] for q in (n.image[a:a + size], code))
                    k = sum(m.size for m in difflib.SequenceMatcher(None, x, y, False).get_matching_blocks())
                    line.append(f'{a:#x}: {len(bad)} words, {max(len(x), len(y)) - k} instructions, size {len(code) - size:+}')
                print(f'V{v}  ' + '; '.join(line))
        return
    with ThreadPoolExecutor(6) as ex: built = list(ex.map(lambda s: check.compile_one(s, o.cc, o.flags.split()), srcs))
    good = tot = gb = tb = 0; where = {}
    for src, obj, r in built:
        if r.returncode: print(r.stderr[:5000])
        if r.returncode: continue
        fns = Obj(obj).functions; ann = check.annotations(src); seen = {s for _, s in ann}
        for s in fns:
            if s not in seen and not o.v and not o.q: print(f'  not annotated: {s} ({len(fns[s][0])} bytes)')
        for a, s in ann:
            if s not in fns: print(f'  {a:#x} {s}: not in the object'); continue
            if a not in names.funcs: print(f'  {a:#x} not a function'); continue
            code, rels, _ = fns[s]; size = names.funcs[a][0]; bad, uses = check.compare(code, rels, n, a, size); tot += 1; tb += size
            if not bad:
                good += 1; gb += size
                for u, add, t in uses:
                    if isinstance(u, str): where.setdefault(u, {}).setdefault(t, a)
                    elif u.data is not None and (u.strings or u.unit) and not check.local_ok(n, u, add, t + add): print(f'  {a:#x} {s}: literal differs at {t + add:#x}')
            elif o.v is None: print(f'  {a:#x} {s}: {len(bad)}/{size // 4} differ' + (f', size {len(code)}' if len(code) != size else ''))
            if o.v and a in o.v:
                A, B = text(n.image[a:a + size], a, [], n, names, 1), text(code, a, rels, n, names, 0); rl = {x >> 2: y for x, _, y, _ in rels}
                def canon(L, reloc):
                    out, page = [], set()
                    for i, (t, _) in enumerate(L):
                        m = re.match(r'(\S+) (.*)', t); op, args = m.groups() if m else (t, '')
                        if op == 'bl': t = 'bl'
                        elif op == 'adrp': page.add(args.split(',')[0]); t = 'adrp ' + args.split(',')[0]
                        elif '->' in t: t = t.split('->')[0]
                        elif re.match(r'(add|ldr|str|ldp)', op) and (i in reloc if reloc is not None else (g := re.search(r'(x\d+), #0x[0-9a-f]+\]?$', args)) and g[1] in page):
                            t = op + ' ' + re.sub(r', #0x[0-9a-f]+(\]?)$', r'\1', re.sub(r', #0$', '', args))
                        elif (g := re.match(r'[wx](\d+)', args)) and not op.startswith(('str', 'stp', 'cmp', 'cb', 'tb', 'b')): page.discard('x' + g[1])
                        out.append(t)
                    return out
                NA, NB = canon(A, None), canon(B, rl)
                sm = difflib.SequenceMatcher(None, NA, NB, False)
                for op, i, j, k, l in sm.get_opcodes():
                    m = max(j - i, l - k)
                    for q in range(m):
                        if op == 'equal' and not o.all and 2 <= q < m - 1:
                            if q == 2: print('      ...')
                            continue
                        x = A[i + q][1] if i + q < j else ''; y = B[k + q][1] if k + q < l else ''
                        print(f"{' ' if op == 'equal' else '!'} {a + (i + q) * 4:7x}  {x:40} | {k * 4 + q * 4 + a:7x} {y:40} {str(rl.get(k + q, ''))[:60] if k + q < l else ''}")
        for a, s in ann: where.setdefault(s, {}).setdefault(a, a)
    for s, d in where.items():
        if len(d) > 1: print(f'  {s} at ' + ', '.join(f'{t:#x} (in {f:#x})' for t, f in d.items()))
    print(f'{good}/{tot} functions match, {gb}/{tb} bytes')
if __name__ == '__main__': main()
