"""Compare ONE function of a source file with the game, in seconds. ./run differ FILE ADDR [-v]

Prints how many words (instructions) differ and what the check says about references; -v lists the differing lines, game left, ours right.
ADDR must stand in the file in a line `// 0xADDR _ZSymbol` or `// family 0xADDR _ZSymbol`. Writes nothing: only `./run fam` and `./run check` make a function count."""
import sys, re
from pathlib import Path
if len(sys.argv) < 3: sys.exit(__doc__)
F, A, V = sys.argv[1], int(sys.argv[2], 16), '-v' in sys.argv; sys.argv = ['x']; sys.path[:0] = ['tools/search', 'tools']
from multi import *
import capstone
if not Path(F).resolve().is_relative_to(check.ROOT / 'src'): sys.exit('put the file under src/ first (families: src/families/...)')
m = re.search(r'0x0*%x (\w+)' % A, open(F).read()) or sys.exit('no line "// 0x%x _ZSymbol" in %s' % (A, F))
W = m[1]; z = N.funcs[A][0]; s, obj, r = check.compile_one(Path(F).resolve())
if not obj: sys.exit(str(r)[-3000:])
c = Obj(obj).functions
if W not in c: sys.exit('not in the object: ' + W)
c = c[W]; r = check.compare(c[0], c[1], n, A, z); d = [x for x in r[0]]
print(f'{W}\nsize game {z} ours {len(c[0])}, differing words {len(d)}'); print('check:', str(r[1:])[:600])
if V:
    import difflib; md = capstone.Cs(capstone.CS_ARCH_ARM64, 0); w = bytes(n.image[A:A + z]); D = lambda b: [' '.join(f'{q.mnemonic} {q.op_str}' for q in md.disasm(b[i:i + 4], A + i)) or b[i:i + 4].hex() for i in range(0, len(b), 4)]
    g, o = D(w), D(bytes(c[0]))
    o = ['bl (call)' if x == f'bl #{hex(A + 4 * i)}' else x for i, x in enumerate(o)]; g = ['bl (call)' if x.startswith('bl #') else x for x in g]  # calls are not linked here: which function they mean is in the line `check:`
    for t, i, j, k, l in difflib.SequenceMatcher(None, g, o, False).get_opcodes():
        if t != 'equal':
            for q in range(max(j - i, l - k)): print(f'  {A + 4 * (i + q):x}  {g[i + q] if i + q < j else "":44} | {o[k + q] if k + q < l else ""}'[:130])
