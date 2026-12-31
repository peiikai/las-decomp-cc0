"""Aligned diff for functions of different length, registers and addresses ignored.  ./run adiff <symbol> <address> [max lines]"""
import difflib, re, sys
import capstone, db, nso, physx
from elf import Obj
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM); n = nso.load(); names = db.Names()
def norms(l, rel):                          # stack offsets and addresses of constants are left out
    page, out = set(), []
    for i in l:
        t = norm(i); m = re.search(r'\[(x\d+)(, #\w+)?\]', i.op_str)
        if i.mnemonic == 'adrp': page.add(i.op_str.split(',')[0])
        elif m and m[1] in page or i.address in rel: t = re.sub(r', #\w+', '', re.sub(r'\[r(, #\w+)?\]', '[const]', t))
        elif i.mnemonic == 'add' and i.op_str.split(', ')[1] in page: t = 'add const'
        out.append(re.sub(r'\b(sp|x29), #-?\w+', r'\1', t))
    return out
def pair(sym, a, objs=None):
    size = names.funcs[a][0]
    for o in objs or sorted(physx.OUT.rglob('*.o')):
        f = Obj(o).functions.get(sym)
        if f: break
    code, rels, _ = f; r = {x[0]: str(x[2]) for x in rels}
    g = list(md.disasm(n.image[a:a + size], a)); m = list(md.disasm(code, 0))
    return g, m, r, o, difflib.SequenceMatcher(None, norms(g, ()), norms(m, r), autojunk=False)
def norm(i):
    if i.mnemonic in ('bl', 'b', 'adrp', 'adr') or i.mnemonic.startswith(('b.', 'cb', 'tb')): return i.mnemonic
    s = re.sub(r'\b[xw](\d+)\b', 'r', i.op_str); s = re.sub(r'\b[vqdsh](\d+)\b', 'v', s)
    return i.mnemonic + ' ' + s
def main(sym, a, lim=60):
    g, m, r, o, s = pair(sym, a); k = 0
    print(f'== {sym[:100]} {a:#x} {o.name} game {len(g)} ours {len(m)} same {s.ratio():.3f}')
    for t, i1, i2, j1, j2 in s.get_opcodes():
        if t == 'equal': continue
        print(f'--- {t} game {g[min(i1, len(g) - 1)].address:x} ours {j1 * 4:x}')
        for i in g[i1:i2]: print(f'  G {i.address:x} {i.mnemonic} {i.op_str}')
        for i in m[j1:j2]: print(f'  O {i.address:x} {i.mnemonic} {i.op_str}  {r.get(i.address, "")[:70]}')
        k += i2 - i1 + j2 - j1
        if k > lim: print('  ...'); return
if __name__ == '__main__': main(sys.argv[1], int(sys.argv[2], 16), int((sys.argv + ['60'])[3]))
