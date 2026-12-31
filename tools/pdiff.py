"""Side-by-side diff of a compiled PhysX function and a game function.  ./run pdiff <symbol> <address> [context]"""
import re, struct, sys
import capstone, check, nso, physx
from elf import Obj
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM); n = nso.load()
def show(sym, a):
    for o in sorted(physx.OUT.rglob('*.o')):
        f = Obj(o).functions.get(sym)
        if not f: continue
        code, rels, _ = f; bad = set(check.compare(code, rels, n, a, len(code))[0]); r = {x[0]: x[2] for x in rels}
        print(f'== {sym} {a:#x} ({o.name})')
        g = [(f'{i.mnemonic} {i.op_str}') for i in md.disasm(n.image[a:a + len(code)], a)]
        m = [(f'{i.mnemonic} {i.op_str}') for i in md.disasm(code, a)]
        for k in range(len(m)):
            if any(j in bad for j in range(k - 2, k + 3)): print('! ' if k in bad else '  ', f'{a + k * 4:x} {g[k]:44}| {m[k]:44}{str(r.get(k * 4, ""))[:60]}')
        return
if __name__ == '__main__':
    for s, a in zip(sys.argv[1::2], sys.argv[2::2]): show(s, int(a, 16))
