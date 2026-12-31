"""Closest game functions for compiled PhysX functions: same size, few differing words.  ./run near [max words] [min instrs]"""
import collections, csv, sys
import check, db, nso, physx
from elf import Obj
lim, floor = int((sys.argv + ['3'])[1]), int((sys.argv + ['3', '12'])[2])
done = {int(r['address'], 16) for r in csv.DictReader(open(nso.ROOT / 'config/physx.csv')) if r['status'] == 'confirmed'}
n, names = nso.load(), db.Names(); by = collections.defaultdict(list)
for a, (s, _) in names.funcs.items():
    if a >= 0x1100000 and a not in done: by[s].append(a)
seen, out = set(), []
for o in sorted(physx.OUT.rglob('*.o')):
    for sym, (code, rels, _) in Obj(o).functions.items():
        if sym in seen or len(code) < floor * 4: continue
        seen.add(sym)
        c = [(len(d), a) for a in by.get(len(code), []) for d in [check.compare(code, rels, n, a, len(code))[0]]]
        if c and 0 < min(c)[0] <= lim: out.append((*min(c), len(code) // 4, sym, o))
for d, a, k, sym, o in sorted(out, key=lambda x: (x[0] / x[2])): print(d, k, hex(a), sym[:110])
