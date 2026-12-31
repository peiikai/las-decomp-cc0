"""Group the functions not decompiled yet by shape: same instructions, but constants, offsets and (at level 2) registers may differ.

  ./run similar            sizes of the groups at three levels, and the largest ones
Writes build/similar.csv: address, size, group at level 1 (constants differ), group at level 2 (registers differ too).
"""
import collections, csv, hashlib, re, struct
import capstone
import db, nso

n, names = nso.load(), db.Names(); R = nso.ROOT
done = {int(r['address'], 16) for f in ('physx', 'family', 'matched') for r in csv.DictReader(open(R / f'config/{f}.csv'))}
md = capstone.Cs(capstone.CS_ARCH_ARM64, 0); keys = {0: collections.defaultdict(list), 1: collections.defaultdict(list), 2: collections.defaultdict(list)}
for a, (s, _) in names.funcs.items():
    if a in done or s < 32: continue
    l0, l1, l2 = [], [], []
    for ad, sz, m, o in md.disasm_lite(n.image[a:a + s], a):
        t = o.rsplit('#0x', 1)
        if m in ('b', 'cbz', 'cbnz', 'tbz', 'tbnz') or m.startswith('b.'):
            v = int(t[-1], 16); o = t[0] + (f'+{v - ad}' if a <= v < a + s else 'out'); l0.append(m + o); l1.append(m + o); l2.append(m + re.sub(r'[wx]\d+', 'r', o)); continue
        if m in ('bl', 'adrp'): o = o.split('#')[0]
        l0.append(m + o); p = re.sub(r'#-?(0x)?[0-9a-f.]+', '#', o); l1.append(m + p); l2.append(m + re.sub(r'\b[wxsdqv]\d+', 'r', p))
    for k, l in ((0, l0), (1, l1), (2, l2)): keys[k][hashlib.md5('\n'.join(l).encode()).digest()].append(a)
size = lambda a: names.funcs[a][0]
tot = sum(size(a) for v in keys[0].values() for a in v); print(f'{sum(map(len, keys[0].values()))} functions, {tot} bytes left')
for k, t in ((0, 'same code'), (1, 'constants differ'), (2, 'registers differ too')):
    g = [v for v in keys[k].values() if len(v) > 1]; b = sum(size(a) for v in g for a in v)
    print(f'{t:22} {len(keys[k]):6} distinct; {len(g):5} groups cover {sum(map(len, g)):6} functions, {b:9} bytes; distinct code {sum(size(v[0]) for v in keys[k].values()):9} bytes')
top = sorted(keys[1].values(), key=lambda v: -(len(v) - 1) * size(v[0])); print('largest groups, constants differ:')
for v in top[:40]: print(f'{len(v):5} x {size(v[0]):5} = {len(v) * size(v[0]):7}  {v[0]:#x} {v[len(v) // 2]:#x} {v[-1]:#x}  {len({hashlib.md5(k).digest() for k, w in keys[0].items() if set(w) & set(v)}) if len(v) < 60 else ""}')
num = {a: (i, j) for j, w in enumerate(keys[2].values()) for a in w for i in [None]}; one = {a: i for i, w in enumerate(keys[1].values()) for a in w}
with open(R / 'build/similar.csv', 'w', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['address', 'size', 'group1', 'group2'])
    for a in sorted(one): w.writerow([f'0x{a:07x}', size(a), one[a], num[a][1]])
