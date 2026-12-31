"""Name unmatched PhysX functions by likeness.  ./run gaps [min bytes]
Each unmatched game function is compared with the unmatched compiled functions of the object files around it, using
counts of neighbouring instruction pairs. 1.00 is the same instruction mix; under about 0.8 the name is a guess."""
import collections, csv, math, sys
import capstone, db, nso, physx
from elf import Obj
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
def bag(code):
    m = [x[2] for x in md.disasm_lite(code, 0)]; return collections.Counter(zip(m, m[1:]))
def like(a, b):
    d = math.sqrt(sum(v * v for v in a.values()) * sum(v * v for v in b.values())); return sum(v * b[k] for k, v in a.items() if k in b) / d if d else 0
def gaps(lo=0):
    n = nso.load(); P = {int(r['address'], 16): r for r in csv.DictReader(open(nso.ROOT / 'config/physx.csv')) if r['status'] != 'rejected'}
    game = sorted((a, s) for a, (s, _) in db.Names().funcs.items() if 0x1140000 <= a < 0x1431000)
    found = {r['symbol'] for r in P.values()}; objs, bags = {}, {}
    for o in physx.OUT.rglob('*.o'): objs[str(o.relative_to(physx.OUT))] = {s: c for s, (c, _, _) in Obj(o).functions.items() if s not in found}
    out = []
    for i, (a, s) in enumerate(game):
        if a in P or s < lo: continue
        near = [P[x]['object'] for x, _ in game[max(0, i - 25):i + 26] if x in P]; b, best = bag(n.image[a:a + s]), (0, None, 0, '')
        for o in set(near):
            for sym, c in objs.get(o, {}).items():
                if not .5 < len(c) / s < 2: continue
                if sym not in bags: bags[sym] = bag(c)
                q = like(b, bags[sym]) - .1 * abs(len(c) - s) / max(len(c), s)
                if q > best[0]: best = (q, sym, len(c), o)
        out.append((a, s, *best))
    return out
if __name__ == '__main__':
    G = gaps(int((sys.argv + ['0'])[1]))
    for a, s, q, x, t, o in sorted(G, key=lambda r: -r[1]): print(f'{a:#x} game {s:6} ours {t:6} {q:.2f} {(x or "?")} {o.split("/")[-1]}')
    print(len(G), 'functions', sum(g[1] for g in G), 'bytes')
