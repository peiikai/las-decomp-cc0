"""List the strings each function in an address range uses: ./run strings_by_func <lo> <hi>"""
import sys
import db
N = db.Names(); lo, hi = (int(x, 16) for x in sys.argv[1:3])
out = {}
for t, ps in N.x['refs'].items():
    if N.n.rodata[0] <= t < sum(N.n.rodata):
        l = N.label(t)
        if l[0] in '\'"':
            for p in ps:
                if lo <= p < hi: out.setdefault(N.containing(p), []).append(l)
for f in sorted(out): print(f'{f:#x} ({N.funcs[f][0]:#x}): ' + ' '.join(sorted(set(out[f])))[:260])
