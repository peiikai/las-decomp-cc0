"""Function database (config/functions.csv) and derived cross-references (build/xref.pickle).

  ./run db init     create config/functions.csv from the unwind table (keeps existing names)
  ./run db xref     rebuild the cross-reference cache
"""
import bisect, csv, functools, pickle, re, sys
import nso

CSV = nso.ROOT / 'config/functions.csv'
XREF = nso.ROOT / 'build/xref.pickle'


def read():
    """{addr: (size, name)}"""
    with open(CSV) as f:
        return {int(r['address'], 16): (int(r['size']), r['name']) for r in csv.DictReader(f)}


def write(funcs):
    with open(CSV, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['address', 'size', 'name'])
        for a in sorted(funcs):
            w.writerow([f'0x{a:07x}', funcs[a][0], funcs[a][1]])


def init():
    n = nso.load()
    old = read() if CSV.exists() else {}
    exported = {s[3]: s[0] for s in n.syms if s[2] and s[1] == 2}
    funcs = {}
    for a, size, _ in n.fdes():
        name = old.get(a, (0, ''))[1] or exported.get(a) or f'sub_{a:07x}'
        funcs[a] = (size, name)
    write(funcs)
    print(len(funcs), 'functions,', sum(not v[1].startswith('sub_') for v in funcs.values()), 'named')


def sext(v, bits): return v - (1 << bits) if v >> (bits - 1) & 1 else v


def build_xref():
    n = nso.load()
    img = memoryview(n.image)
    words = img[:n.text[1]].cast('I')
    got = {off: n.syms[s][0] for off, t, s, _ in n.relocs if t in (nso.R_GLOB_DAT, nso.R_JUMP_SLOT)}
    ptrs = {off: add for off, t, _, add in n.relocs if t == nso.R_RELATIVE}
    refs, plt = {}, {}
    pages = {}
    for f, size, _ in n.fdes():
        pages.clear()
        for pc in range(f, f + size, 4):
            w = words[pc >> 2]
            if w & 0x9F000000 == 0x90000000:
                imm = sext((w >> 5 & 0x7FFFF) << 2 | w >> 29 & 3, 21) << 12
                pages[w & 31] = (pc & ~0xFFF) + imm
            elif w & 0xFFC00000 == 0x91000000 and w >> 5 & 31 in pages:
                refs.setdefault(pages[w >> 5 & 31] + (w >> 10 & 0xFFF), []).append(pc)
            elif w & 0x3B000000 == 0x39000000 and w >> 5 & 31 in pages:
                scale = w >> 30
                if w & 0x04800000 == 0x04800000: scale = 4
                refs.setdefault(pages[w >> 5 & 31] + ((w >> 10 & 0xFFF) << scale), []).append(pc)
            elif w & 0x7C000000 == 0x14000000:
                t = pc + sext(w & 0x3FFFFFF, 26) * 4
                if w >> 31 or not f <= t < f + size:
                    refs.setdefault(t, []).append(pc)
    # PLT stubs: adrp x16 / ldr x17,[x16,#o] / add x16,x16,#o / br x17
    end = n.text[1]
    last = max(a + s for a, s, _ in n.fdes())
    for pc in range((last + 15) & ~15, end - 12, 4):
        a, b, _, d = words[pc >> 2:(pc >> 2) + 4]
        if d == 0xD61F0220 and a & 0x9F00001F == 0x90000010:
            page = (pc & ~0xFFF) + (sext((a >> 5 & 0x7FFFF) << 2 | a >> 29 & 3, 21) << 12)
            plt[pc] = got.get(page + ((b >> 10 & 0xFFF) << 3), '?')
    XREF.parent.mkdir(exist_ok=True)
    pickle.dump({'refs': refs, 'ptrs': ptrs, 'got': got, 'plt': plt}, open(XREF, 'wb'))
    print(len(refs), 'targets,', len(ptrs), 'data pointers,', len(plt), 'PLT stubs')


@functools.lru_cache
def xref():
    if not XREF.exists(): build_xref()
    return pickle.load(open(XREF, 'rb'))


class Names:
    def __init__(self):
        self.funcs = read()
        self.starts = sorted(self.funcs)
        self.by_name = {v[1]: a for a, v in self.funcs.items()}
        self.x = xref()
        self.n = nso.load()

    def containing(self, a):
        i = bisect.bisect_right(self.starts, a) - 1
        s = self.starts[i]
        return s if i >= 0 and a < s + self.funcs[s][0] else None

    def label(self, a):
        if a in self.funcs: return self.funcs[a][1]
        if a in self.x['plt']: return self.x['plt'][a]
        if a in self.x['got']: return '&' + self.x['got'][a]
        n = self.n
        if n.rodata[0] <= a < n.rodata[0] + n.rodata[1]:
            m = re.match(rb'[\t\n\x20-\x7e]{3,}\0', n.image[a:a + 200])
            if m: return repr(m.group()[:-1].decode())
            return f'ro_{a:07x}'
        if a >= n.bss_start: return f'bss_{a:07x}'
        if a >= n.data[0]:
            p = self.x['ptrs'].get(a)
            return f'data_{a:07x}' + (f' -> {self.label(p)}' if p is not None and p < n.data[0] else '')
        return f'{a:#x}'


if __name__ == '__main__':
    {'init': init, 'xref': build_xref}[sys.argv[1]]()
