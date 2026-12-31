"""Tables of functions in the data segment.  ./run tables <from> <to>: tables that hold a function of this range, with who uses each table."""
import sys, collections
import db, nso
n, names = nso.load(), db.Names(); lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
rel = {}
for r in n.relocs:
    if r[1] == 1027: rel[r[0]] = r[3]
    elif r[1] in (257, 1025): rel[r[0]] = r[2]
got = collections.defaultdict(list)
fn = {a for a, v in rel.items() if isinstance(v, int) and v in names.funcs or isinstance(v, str)}
for a in sorted(fn):
    if a - 8 in fn: continue
    e = []; b = a
    while b in fn: e.append(rel[b]); b += 8
    if not any(isinstance(x, int) and lo <= x < hi for x in e): continue
    g = [k for k, v in rel.items() if v == a - 16]
    print(f'{a - 16:x} got {",".join(f"{x:x}" for x in g)}: ' + ' '.join(f'{i * 8:x}:{x:x}' if isinstance(x, int) else f'{i * 8:x}:{x}' for i, x in enumerate(e)))
