"""Reconstructed profile counts. The game was built with clang's profile-guided optimisation, so some functions only match
when the compiler is given execution counts. config/profile.csv holds the counts we infer: function symbol, counts (one per
region, in clang's order: entry, then each branch body), note. A symbol with * stands for every function that matches and has
no row of its own and as many regions. A function whose entry count is at least HOT is inlined more readily,
one at or below COLD hardly at all; the rest of the game's profile (REST) fixes these limits, whatever we list. Hashes are looked up from the source at build time.

  ./run pgo <file.cpp>    list the profiled regions of every function in a source file
"""
import csv, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import nso
ROOT = nso.ROOT
HOT, COLD = 10**8, 10**4
# Stand-in for the many functions we have no counts for: clang takes HOT where the largest counts make up 99% of the total,
# and COLD where they make up 99.9999%.
REST = f'rest of the game\n1\n110000\n' + f'{HOT}\n' * 100000 + f'{COLD}\n' * 10000 + '\n'


def counts():
    p = ROOT / 'config/profile.csv'
    return {r['symbol']: [int(x) for x in r['counts'].split()] for r in csv.DictReader(open(p))} if p.exists() else {}


def regions(cmd, src):
    """{symbol: (profile name, hash, number of counters)}"""
    own = re.search(r'^// flags:(.*)$', open(src).read(), re.M)      # the source's own flags, as in lto.level
    r = subprocess.run([*cmd, *(x for x in (own[1].split() if own else ()) if x != '-g'), '-fprofile-instr-generate', '-Xclang', '-disable-llvm-passes', '-S', '-emit-llvm', str(src), '-o', '-'],
                       capture_output=True, text=True)
    text = re.sub(r'@"([^"]*)"', r'@\1', r.stdout)
    nm = dict(re.findall(r'@__profn_(\S+) = .*?c"([^"]*)"', text))
    # Local functions are recorded as <file>:<symbol>.
    return {nm[m[1]].rpartition(':')[2]: (nm[m[1]], int(m[2]) % 2**64, int(m[3])) for m in re.finditer(
        r'instrprof\.increment\(i8\* getelementptr inbounds \(\[\d+ x i8\], \[\d+ x i8\]\* @__profn_(\S+), i32 0, i32 0\), i64 (-?\d+), i32 (\d+),', text)}


def flags(cmd, srcs, out, want=None, regs=None):
    """Compiler flags that apply the recorded counts to these files (empty when none apply)."""
    want = counts() if want is None else want
    if not want: return []
    if regs is None:
        with ThreadPoolExecutor(6) as ex: regs = list(ex.map(lambda s: regions(cmd, s), srcs))
    t, seen = '', set()
    groups = [(re.compile(re.escape(p).replace(r'\*', '.*') + '$'), c) for p, c in want.items() if '*' in p]
    want = {p: c for p, c in want.items() if '*' not in p}
    for sym, (name, h, k) in (x for r in regs for x in r.items()):
        if name in seen: continue
        if sym not in want:
            c = next((c for p, c in groups if p.match(sym) and len(c) == k), None)
            if c is None: continue
            want[sym] = c
        seen.add(name)
        if len(want[sym]) != k: print(f'  profile: {sym} has {k} regions, not {len(want[sym])}'); continue
        t += f'{name}\n{h}\n{k}\n' + '\n'.join(map(str, want[sym])) + '\n\n'
    if not t: return []
    text = out.with_suffix('.proftext'); text.write_text(REST + t)
    data = out.with_suffix('.profdata')
    subprocess.run([str(cmd[0]).replace('clang++', 'llvm-profdata'), 'merge', '-instr', str(text), '-o', str(data)], check=True)
    return [f'-fprofile-instr-use={data}', '-Wno-profile-instr-unprofiled', '-Wno-profile-instr-out-of-date']


if __name__ == '__main__':
    import check
    for k, v in regions(check.command(), sys.argv[1]).items(): print(v[2], k)
