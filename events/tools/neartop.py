"""Smallest remaining differences, one block per game function, from build/near*.txt.  ./run neartop [from] [to]"""
import subprocess, sys
import nso
a, b = (int(x) for x in (sys.argv[1:] + ['0', '40'])[:2]) if len(sys.argv) > 2 else (0, 40); rows = {}
for f in ('near_big.txt', 'near.txt'):
    for l in open(nso.ROOT / 'build' / f):
        w = l.split()
        if len(w) > 3: rows.setdefault(w[2], (int(w[0]), w[3], l.strip()))
for addr, (_, name, l) in sorted(rows.items(), key=lambda x: x[1][0])[a:b]:
    o = subprocess.run([nso.ROOT / 'run', 'pdiff', name, addr], capture_output=True, text=True, cwd=nso.ROOT).stdout
    print('==', l[:120]); print('\n'.join(x[:112] for x in [x for x in o.splitlines() if x.startswith('!')][:6]))
