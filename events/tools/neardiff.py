"""Summarise the kinds of difference in build/near.txt (written by ./run near)."""
import collections, re
import capstone, check, nso, physx
from elf import Obj
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM); n = nso.load(); c = collections.Counter(); ex = {}
F = {}
for o in physx.OUT.rglob('*.o'):
    for s, v in Obj(o).functions.items(): F.setdefault(s[:110], v)
for l in open(nso.ROOT / 'build/near.txt'):
    d, k, a, sym = l.split(); a = int(a, 16); code, rels, _ = F[sym]
    for i in check.compare(code, rels, n, a, len(code))[0]:
        if i * 4 + 4 > len(code): continue
        g = next(md.disasm(n.image[a + i * 4:a + i * 4 + 4], 0), None); m = next(md.disasm(code[i * 4:i * 4 + 4], 0), None)
        if not g or not m: continue
        x, y = (re.findall(r'#(-?0x[0-9a-f]+|-?\d+)', q.op_str) for q in (g, m))
        key = (m.mnemonic, y[0], '->', x[0]) if g.mnemonic == m.mnemonic and len(x) == len(y) == 1 and x != y else ('other',)
        c[key] += 1; ex.setdefault(key, (hex(a), sym[:80]))
for k, v in c.most_common(40): print(v, *k, *ex[k])
