"""Recover the original names of event action/query handlers.

Each event system has a resolver: std::function<...> resolve(const StringView& name). It is run in an emulator with every
name found in the game's .bfevfl files; the std::function vtable it returns leads to the handler.
  ./run event_names           print what is found
  ./run event_names --write   also store the names in config/functions.csv and config/event_handlers.csv
"""
import csv, json, os, re, struct, sys
from pathlib import Path
from unicorn import Uc, UcError, UC_ARCH_ARM64, UC_MODE_ARM
from unicorn.arm64_const import *
import db, nso

N = db.Names(); n = N.n
W = memoryview(n.image)[:n.text[1]].cast('I')
OUT, NAME, TEXT, STACK, STOP = 0x10001000, 0x10002000, 0x10003000, 0x10020000, 0x10030000


def words(a): return W[a >> 2:(a + N.funcs[a][0]) >> 2].tolist()


def resolvers():
    out = []
    for a in N.starts:
        if 0x40 <= N.funcs[a][0] < 0x3000 and 0x800000 <= a < 0x830000:
            w = words(a)
            # The empty result: str xzr, [x0, #0x20] (or x8 where the resolver is part of the registered function object); ret.
            if any(x in (0xF900101F, 0xF900111F) and w[i + 1:i + 2] == [0xD65F03C0] for i, x in enumerate(w)): out.append(a)
    return out


def candidates():
    main = Path(os.path.expanduser(json.loads((nso.ROOT / 'config/project.json').read_text())['main']))
    s = {'EndGame', 'ShakeTL', 'QuakeTL'}   # tested letter by letter and not used by any flow
    for p in (main.parent.parent / 'romfs/region_common/event').rglob('*.bfevfl'):
        s |= {m.decode() for m in re.findall(rb'[A-Za-z][A-Za-z0-9_]{2,63}(?=\0)', p.read_bytes())}
    s |= {m.decode() for m in re.findall(rb'[A-Z][A-Za-z0-9_]{2,63}(?=\0)', n.image[n.rodata[0]:sum(n.rodata)])}
    return sorted(s)


def follow(a):
    """Skip thunks: operator() that only shifts arguments and jumps on."""
    for _ in range(3):
        w = words(a)
        if len(w) <= 5 and w[-1] >> 26 == 5 and all(x >> 26 != 5 for x in w[:-1]):
            t = a + len(w) * 4 - 4 + db.sext(w[-1] & 0x3FFFFFF, 26) * 4
            if t in N.funcs: a = t; continue
        break
    return a


def main():
    uc = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    uc.mem_map(0, (len(n.image) + 0xFFFF) & ~0xFFFF); uc.mem_write(0, n.image)
    uc.mem_map(0x10000000, 0x40000)
    rows, names, rs = [], candidates(), resolvers()
    for r in rs:
        inlined = 0xF900111F in words(r)
        for name in names:
            b = name.encode()
            uc.mem_write(OUT, bytes(64)); uc.mem_write(TEXT, b + b'\0'); uc.mem_write(NAME, struct.pack('<QQQQQ', TEXT, len(b), 0, 0, NAME))
            uc.reg_write(UC_ARM64_REG_X0, OUT); uc.reg_write(UC_ARM64_REG_X8, OUT); uc.reg_write(UC_ARM64_REG_X1, NAME + 32 if inlined else NAME)
            uc.reg_write(UC_ARM64_REG_SP, STACK); uc.reg_write(UC_ARM64_REG_LR, STOP)
            try: uc.emu_start(r, STOP, count=4000)
            except UcError: continue
            if struct.unpack('<Q', uc.mem_read(OUT + 32, 8))[0] != OUT: continue
            vt = struct.unpack('<Q', uc.mem_read(OUT, 8))[0]
            op = N.x['ptrs'].get(vt + 0x30)
            if op in N.funcs: rows.append((r, name, vt, op, follow(op)))
    for r in rs:
        print(f'{r:#x}: ' + ', '.join(f'{x[1]}={x[4]:#x}' for x in rows if x[0] == r))
    print(f'{len(names)} candidate names, {len(rs)} resolvers, {len(rows)} handlers')
    if '--write' in sys.argv:
        with open(nso.ROOT / 'config/event_handlers.csv', 'w', newline='') as f:
            w = csv.writer(f, lineterminator='\n'); w.writerow(['resolver', 'name', 'functor_vtable', 'invoke', 'handler'])
            w.writerows([f'0x{r:07x}', nm, f'0x{vt:07x}', f'0x{op:07x}', f'0x{h:07x}'] for r, nm, vt, op, h in rows)
        funcs = N.funcs
        for r, nm, vt, op, h in rows:
            if funcs[h][1].startswith('sub_'): funcs[h] = (funcs[h][0], f'event::{nm}')
            if op != h and funcs[op][1].startswith('sub_'): funcs[op] = (funcs[op][0], f'event::{nm}::invoke')
        db.write(funcs)


if __name__ == '__main__':
    main()
