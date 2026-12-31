"""Minimal reader for AArch64 ELF relocatable objects."""
import struct

RELA = {257: 'ABS64', 261: 'PREL32', 262: 'ADR_LO21', 275: 'PAGE21', 277: 'LO12', 278: 'LO12', 279: 'TSTBR14', 280: 'CONDBR19',
        282: 'CALL26', 283: 'CALL26', 284: 'LO12', 285: 'LO12', 286: 'LO12', 299: 'LO12', 311: 'GOT_PAGE21', 312: 'GOT_LO12',
        562: 'TLS_HI', 563: 'TLS_LO', 564: 'TLS_ADD', 569: 'TLS_CALL'}
# Thread-local variables: the game's linker replaced the general access sequence (adrp, ldr, add, blr) by the plain offset.
RELAX = {'TLS_HI': 0xD2A00000, 'TLS_LO': 0xF2800000, 'TLS_ADD': 0xD503201F, 'TLS_CALL': 0xD503201F}   # movz x0, movk x0, nop, nop


class Local(str):
    data, strings, unit = None, False, 0    # contents from the symbol on, string section?, constant size (0: unknown)
    table = ()                              # a switch table: [(offset in it, section, offset in that section it leads to)]


class Obj:
    """functions: {name: (code bytes, [(offset, kind, symbol, addend)], weak)}
    A symbol that only exists in this object is a Local: its section contents can be compared with the game's."""
    def __init__(self, path):
        d = open(path, 'rb').read()
        assert d[:5] == b'\x7fELF\x02'
        shoff, = struct.unpack_from('<Q', d, 40)
        shentsize, shnum, shstr = struct.unpack_from('<HHH', d, 58)
        sh = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + i * shentsize) for i in range(shnum)]
        cstr = lambda base, o: d[base + o:d.index(b'\0', base + o)].decode()
        syms, rel = [], {}
        for s in sh:
            if s[1] == 2:
                strs = sh[s[6]][4]
                for i in range(s[5] // 24):
                    n, info, _, ndx, val, size = struct.unpack_from('<IBBHQQ', d, s[4] + i * 24)
                    syms.append((cstr(strs, n), info & 15, info >> 4, ndx, val, size))
        for s in sh:
            if s[1] == 4:
                for i in range(s[5] // 24):
                    off, info, add = struct.unpack_from('<QQq', d, s[4] + i * 24)
                    rel.setdefault(s[7], []).append((off, RELA.get(info & 0xFFFFFFFF, info & 0xFFFFFFFF), syms[info >> 32], add))
        def symbol(x):
            name, typ, bind, ndx, val, _ = x
            if bind or not 0 < ndx < shnum: return name
            q = sh[ndx]
            r = Local(name or f'{cstr(sh[shstr][4], q[0])}#{ndx}')
            if q[1] == 1: r.data = d[q[4] + val:q[4] + q[5]]
            if name == '' and rel.get(ndx) and all(k == 'PREL32' for _, k, _, _ in rel[ndx]): r.table = tuple((o, y[3], y[4] + a - o) for o, _, y, a in rel[ndx])
            r.strings, r.unit = bool(q[2] & 0x20), q[9] if q[2] & 0x10 else 0
            return r

        self.functions = {}; self.place = {}     # place: the section and the offset of each function
        for name, typ, bind, ndx, val, size in syms:
            if typ == 2 and 0 < ndx < shnum:
                base = sh[ndx][4] + val
                rs = [(o - val, k, symbol(s), a) for o, k, s, a in rel.get(ndx, []) if val <= o < val + size]
                code = bytearray(d[base:base + size])
                for o, k, _, _ in rs:
                    if k in RELAX: struct.pack_into('<I', code, o, RELAX[k])
                rs = [x for x in rs if x[1] not in ('TLS_ADD', 'TLS_CALL')]
                self.place[name] = (ndx, val); self.functions[name] = (bytes(code), sorted(rs), bind == 2)
