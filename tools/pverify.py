"""Independent check of config/physx.csv: recompute every reference of the confirmed functions and look for conflicts.
  ./run pverify [shuffle]    shuffle: swap addresses between same-size confirmed functions; the check must then fail"""
import collections, csv, random, sys
import check, nso, physx
from elf import Local, Obj
n = nso.load(); R = nso.ROOT
rows = [r for r in csv.DictReader(open(R / 'config/physx.csv')) if r['status'] == 'confirmed']
canon = lambda s: s.replace('C1E', 'C2E').replace('D1E', 'D2E')
objs, seen, lit_ok, lit_bad, multi = {}, collections.defaultdict(lambda: collections.defaultdict(set)), 0, [], 0
if 'shuffle' in sys.argv:
    g = collections.defaultdict(list)
    for r in rows: g[r['size']].append(r)
    for l in g.values():
        a = [r['address'] for r in l]; random.Random(1).shuffle(a)
        for r, x in zip(l, a): r['address'] = x
shape = 0
for r in rows:
    o = objs.setdefault(r['object'], None) or Obj(physx.OUT / r['object']); objs[r['object']] = o
    f = next((v for k, v in o.functions.items() if canon(k) == canon(r['symbol'])), None)
    a = int(r['address'], 16)
    if not f: print('missing', r); continue
    bad, use = check.compare(f[0], f[1], n, a, len(f[0])); shape += bool(bad)
    seen[canon(r['symbol'])][a].add('self')
    for s, add, t in use:
        if isinstance(s, Local):
            if s.data is None or not (s.strings or s.unit): continue
            if physx.literal_ok(n, s, add, t + add): lit_ok += 1
            else: lit_bad.append((r['address'], r['symbol'], str(s), hex(t), add))
        elif t > 0xfff: seen[canon(str(s))][t].add(a)
conf = {s: d for s, d in seen.items() if len(d) > 1}
multi = sum(1 for d in seen.values() if sum(map(len, d.values())) > 1)
print(f'{len(rows)} functions; shape mismatches {shape}; {len(seen)} symbols, {multi} seen more than once, {len(conf)} with conflicting addresses; literals ok {lit_ok}, wrong {len(lit_bad)}')
for s, d in list(conf.items())[:8]: print('  ', s[:90], {hex(k): (len(v), [x if x == 'self' else hex(x) for x in list(v)[:2]]) for k, v in list(d.items())[:5]})
for x in lit_bad[:6]: print('  literal', x)
