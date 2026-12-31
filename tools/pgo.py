"""Reconstructed profile counts. The game was built with clang's profile-guided optimisation, so some functions only match
when the compiler is given execution counts. config/profile.csv holds the counts we infer: function symbol, counts (one per
region, in clang's order: entry, then each branch body), note. Hashes are looked up from the source at build time.

  ./run pgo <file.cpp>    list the profiled regions of every function in a source file
"""
import atexit, csv, json, os, re, subprocess, sys, threading
import cache, nso
ROOT = nso.ROOT


def counts():
    p = ROOT / 'config/profile.csv'
    return {r['symbol']: [int(x) for x in r['counts'].split()] for r in csv.DictReader(open(p))} if p.exists() else {}


wrong = {}          # {symbol: (regions, numbers)}: rows that clang did not take
@atexit.register
def report():
    if wrong: print(f'ERROR: {len(wrong)} rows of counts did not fit and were dropped')


def regions(cmd, src):
    """{symbol: (profile name, hash, number of counters)}; remembered in build/regions
    The names of functions that only their file can see begin with it ("a.cpp__ZN..."); with a $ in them (a lambda) they stand in quotes."""
    c = ROOT / 'build/regions' / cache.key([x for x in cmd if not str(x).startswith('-fprofile')] + ['quoted names'], [src])
    if c.exists() and not cache.OFF: return {k: tuple(v) for k, v in json.loads(c.read_text()).items()}
    r = subprocess.run([*cmd, '-fprofile-instr-generate', '-Xclang', '-disable-llvm-passes', '-S', '-emit-llvm', str(src), '-o', '-'],
                       capture_output=True, text=True)
    nm = dict(re.findall(r'@"?__profn_([^\s"]+)"? = .*?c"([^"]*)"', r.stdout))
    out = {m[1]: (nm[m[1]], int(m[2]) % 2**64, int(m[3])) for m in re.finditer(
        r'instrprof\.increment\(i8\* getelementptr inbounds \(\[\d+ x i8\], \[\d+ x i8\]\* @"?__profn_([^\s"]+?)"?, i32 0, i32 0\), i64 (-?\d+), i32 (\d+),', r.stdout)}
    if r.returncode == 0: c.parent.mkdir(parents=True, exist_ok=True); t = c.with_suffix(f'.{os.getpid()}_{threading.get_ident()}'); t.write_text(json.dumps(out)); t.replace(c)
    return out


def flags(cmd, src, out, want=None):
    """Compiler flags that apply the recorded counts to this file, or to a list of files that are linked together (empty when none apply)."""
    want = counts() if want is None else want
    if not want: return []
    t = ''
    found = {}
    for p in src if isinstance(src, list) else [src]: found.update(regions(cmd, p))
    for sym, (name, h, k) in found.items():
        if sym not in want: continue
        if len(want[sym]) != k:
            if sym not in wrong: print(f'  ERROR profile: {sym} has {k} regions, not {len(want[sym])}: compiled without its counts')
            wrong[sym] = k, len(want[sym]); continue
        t += f'{name}\n{h}\n{k}\n' + '\n'.join(map(str, want[sym])) + '\n\n'
    if not t: return []
    text = out.with_suffix('.proftext'); text.write_text(t)
    data = out.with_suffix('.profdata')
    subprocess.run([str(cmd[0]).replace('clang++', 'llvm-profdata'), 'merge', '-instr', str(text), '-o', str(data)], check=True)
    return [f'-fprofile-instr-use={data}', '-Wno-profile-instr-unprofiled', '-Wno-profile-instr-out-of-date']


if __name__ == '__main__':
    import check
    for k, v in regions(check.command(), sys.argv[1]).items(): print(v[2], k)
