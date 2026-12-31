"""Annotated disassembly and lookups.

  ./run asm <addr|name> ...      disassemble functions
  ./run asm --refs <addr|name>   who references this address (code and data)
  ./run asm --str <regex>        find strings and the functions that use them
"""
import re, subprocess, sys
import capstone
import db

N = db.Names()
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)


def addr(s):
    return N.by_name[s] if s in N.by_name else int(s, 16)


def demangle(t):
    return subprocess.run(['c++filt', '-n'], input=t, capture_output=True, text=True).stdout


def dis(a):
    size, name = N.funcs[a]
    out, pages = [f'{name}:  // {a:#x} size {size:#x}'], {}
    for i in md.disasm(N.n.image[a:a + size], a):
        note, ops = '', i.op_str
        m = re.match(r'(x\d+), #(0x[0-9a-f]+)$', ops) if i.mnemonic == 'adrp' else None
        if m: pages[m[1]] = int(m[2], 16)
        elif i.mnemonic in ('bl', 'b'):
            t = int(ops[1:], 16)
            if not a <= t < a + size: note = N.label(t)
        else:
            m = re.search(r'(?:, |\[)(x\d+)(?:, #(0x[0-9a-f]+|\d+))?\]?$', ops)
            if m and m[1] in pages and (i.mnemonic == 'add' or '[' in ops):
                note = N.label(pages[m[1]] + int(m[2] or '0', 0))
        d = re.match(r'[xw](\d+), ', ops)
        if d and i.mnemonic != 'adrp' and i.mnemonic[:2] not in ('st', 'cb', 'tb', 'cm'):
            pages.pop('x' + d[1], None)   # overwritten: no longer a page address
        out.append(f'  {i.address:7x}: {i.mnemonic:7} {ops}' + (f'   ; {note}' if note else ''))
    return '\n'.join(out)


def refs(a):
    code = [(p, N.containing(p)) for p in N.x['refs'].get(a, [])]
    data = [o for o, t in N.x['ptrs'].items() if t == a]
    return code, data


if __name__ == '__main__':
    if sys.argv[1] == '--refs':
        for s in sys.argv[2:]:
            c, d = refs(addr(s))
            print(s, 'code:', [f'{p:#x} in {N.funcs[f][1]}' for p, f in c][:40], 'data:', [hex(o) for o in d][:40])
    elif sys.argv[1] == '--str':
        for m in re.finditer(rb'[\t\n\x20-\x7e]{3,}', N.n.image[N.n.rodata[0]:sum(N.n.rodata)]):
            if re.search(sys.argv[2], m.group().decode()):
                a = N.n.rodata[0] + m.start()
                c, d = refs(a)
                print(f'{a:#x} {m.group().decode()!r}', sorted({N.funcs[f][1] for _, f in c})[:6], [hex(o) for o in d][:4])
    else:
        print(demangle('\n\n'.join(dis(addr(s)) for s in sys.argv[1:])))
