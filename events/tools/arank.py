"""Rank the functions named in build/gaps.txt by how many instructions really differ.  ./run arank [max] [min likeness]"""
import sys
import adiff, physx
arg = sys.argv[1:] + ['60', '.9'][len(sys.argv) - 1:]; top, lo = int(arg[0]), float(arg[1]); objs = {o.name: o for o in physx.OUT.rglob('*.o')}; out = []
for l in open('build/gaps.txt'):
    w = l.split()
    if len(w) < 8 or not w[0].startswith('0x') or float(w[5]) < lo: continue
    g, m, r, o, s = adiff.pair(w[6], int(w[0], 16), [objs[w[7]]] if w[7] in objs else None)
    d = sum(i2 - i1 + j2 - j1 for t, i1, i2, j1, j2 in s.get_opcodes() if t != 'equal'); b = sum(t != 'equal' for t, *_ in s.get_opcodes())
    out.append((d, b, len(g), len(m), w[0], w[6], w[7]))
for d, b, g, m, a, x, o in sorted(out)[:top]: print(f'{d:5} in {b:3} places  game {g:5} ours {m:5}  {a} {x[:90]} {o}')
