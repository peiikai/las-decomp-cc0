"""Allocation line numbers: PhysX passes __FILE__/__LINE__ to its allocator, so near-misses reveal how many lines the older
source had. Lists, per source file and line, the line number the game uses.
./run lines          show them
./run lines apply    write #line markers. Each marker affects one statement only, so it can be repeated after a rebuild and `near`."""
import collections, re
import capstone, check, nso, physx
from elf import Local, Obj
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM); n = nso.load(); F = {}
for o in physx.OUT.rglob('*.o'):
    for s, v in Obj(o).functions.items(): F.setdefault(s[:110], v)
out = collections.defaultdict(collections.Counter)
for l in open(nso.ROOT / 'build/near.txt'):
    d, k, a, sym = l.split(); a = int(a, 16); code, rels, _ = F[sym]
    files = {x.data[y:x.data.index(b'\0', y)].decode() for _, _, x, y in rels if isinstance(x, Local) and x.strings and x.data and re.search(rb'\.(h|cpp|inl)$', x.data[y:x.data.index(b'\0', y)])}
    for i in check.compare(code, rels, n, a, len(code))[0]:
        if i * 4 + 4 > len(code): continue
        g = next(md.disasm(n.image[a + i * 4:a + i * 4 + 4], 0), None); m = next(md.disasm(code[i * 4:i * 4 + 4], 0), None)
        if g and m and g.mnemonic == m.mnemonic == 'mov' and (p := re.match(r'(w[1-4]), #(\w+)', m.op_str)) and (q := re.match(r'(w[1-4]), #(\w+)', g.op_str)) and p[1] == q[1]:
            for f in files or {'?'}: out[f.split('PhysX-3.4/')[-1]][int(p[2], 0), int(q[2], 0)] += 1
for f, c in sorted(out.items()): print(f, {f'{x}->{y} ({y - x:+})': k for (x, y), k in sorted(c.items())})
import sys
if 'apply' in sys.argv:                                  # insert "#line N" before each such statement
    for f, c in out.items():
        p = physx.SRC / f
        if not p.exists(): continue
        # keep only changes that agree: one new number per old line, and believable (this file's lines grow in order)
        m = {}
        for (x, y), k in c.items(): m.setdefault(x, set()).add(y)
        src = open(p, errors='surrogateescape', newline='').read(); nl = '\r\n' if '\r\n' in src else '\n'; ls = src.split(nl)
        num, cur = [], 0                                   # current logical number of each physical line
        for t in ls:
            cur += 1; num.append(cur)
            if q := re.match(r'#line (\d+)', t): cur = int(q[1]) - 1
        done = 0
        for i in range(len(ls) - 1, -1, -1):
            ys = m.get(num[i])
            if not (ys and len(ys) == 1 and num.count(num[i]) == 1 and re.search(r'ALLOC|NEW|allocate|TEMP|new|LINE|reserve', ls[i])): continue
            y = ys.pop(); done += 1
            if ls[i].count('(') == ls[i].count(')') and not ls[i].endswith('\\') and not (i + 1 < len(ls) and ls[i + 1].startswith('#line')):
                ls.insert(i + 1, f'#line {num[i] + 1}')     # later lines keep the numbers they had
            if i and ls[i - 1].startswith('#line'): ls[i - 1] = f'#line {y}'
            else: ls.insert(i, f'#line {y}')
        if done: open(p, 'w', errors='surrogateescape', newline='').write(nl.join(ls)); print('  patched', f, done)
