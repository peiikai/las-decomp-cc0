"""Load the 1.1.0 main executable and parse its symbols, relocations and unwind tables."""
import hashlib, json, os, struct, functools
from pathlib import Path
import lz4.block

ROOT = Path(__file__).resolve().parent.parent
R_ABS64, R_GLOB_DAT, R_JUMP_SLOT, R_RELATIVE = 257, 1025, 1026, 1027


class Nso:
    def __init__(self, path):
        raw = Path(path).read_bytes()
        assert raw[:4] == b'NSO0', path
        flags, = struct.unpack_from('<I', raw, 12)
        self.build_id = raw[0x40:0x60].rstrip(b'\0').hex()
        segs = []
        for i in range(3):
            fo, mo, ds = struct.unpack_from('<III', raw, 0x10 + i * 16)
            cs, = struct.unpack_from('<I', raw, 0x60 + i * 4)
            d = raw[fo:fo + cs]
            if flags >> i & 1:
                d = lz4.block.decompress(d, uncompressed_size=ds)
            segs.append((mo, d))
        self.bss_size, = struct.unpack_from('<I', raw, 0x3C)
        self.text, self.rodata, self.data = [(o, len(d)) for o, d in segs]
        img = bytearray(segs[2][0] + len(segs[2][1]) + self.bss_size)
        for o, d in segs:
            img[o:o + len(d)] = d
        self.image = bytes(img)
        m = self.u32(4)
        assert self.image[m:m + 4] == b'MOD0'
        rel = [m + struct.unpack_from('<i', self.image, m + 4 + i * 4)[0] for i in range(6)]
        self.dynamic, self.bss_start, self.bss_end, self.eh_start, self.eh_end, _ = rel
        dyn, o = {}, self.dynamic
        while self.u64(o):
            dyn.setdefault(self.u64(o), self.u64(o + 8)); o += 16
        self.syms = []
        for i in range(self.u32(dyn[4] + 4)):
            name, info, other, shndx, value, size = struct.unpack_from('<IBBHQQ', self.image, dyn[6] + i * 24)
            self.syms.append((self.cstr(dyn[5] + name), info & 15, shndx, value, size))
        self.relocs = []
        for b, s in ((7, 8), (23, 2)):
            if b in dyn:
                for i in range(dyn[s] // 24):
                    off, info, add = struct.unpack_from('<QQq', self.image, dyn[b] + i * 24)
                    self.relocs.append((off, info & 0xFFFFFFFF, info >> 32, add))

    def u32(self, o): return struct.unpack_from('<I', self.image, o)[0]
    def i32(self, o): return struct.unpack_from('<i', self.image, o)[0]
    def u64(self, o): return struct.unpack_from('<Q', self.image, o)[0]
    def cstr(self, o): return self.image[o:self.image.index(b'\0', o)].decode('utf-8', 'replace')

    def in_text(self, a): return self.text[0] <= a < self.text[0] + self.text[1]

    def fdes(self):
        """[(start, size, has_lsda)] from .eh_frame_hdr's table (datarel sdata4) and each FDE."""
        h = self.eh_start
        assert self.image[h] == 1 and self.image[h + 2] == 3 and self.image[h + 3] == 0x3B, self.image[h:h+4].hex()
        out, aug = [], {}
        for i in range(self.u32(h + 8)):
            start, fde = h + self.i32(h + 12 + i * 8), h + self.i32(h + 16 + i * 8)
            cie = fde + 4 - self.u32(fde + 4)
            if cie not in aug:
                aug[cie] = self.cstr(cie + 9)
            out.append((start, self.u32(fde + 12), 'L' in aug[cie]))
        return sorted(out)

    @functools.cached_property
    def lsda(self):
        """{function: address of its exception table}"""
        h, out, cies = self.eh_start, {}, {}
        for i in range(self.u32(h + 8)):
            start, fde = h + self.i32(h + 12 + i * 8), h + self.i32(h + 16 + i * 8); cie = fde + 4 - self.u32(fde + 4)
            if cie not in cies:
                q = cie + 9; aug = self.cstr(q); q += len(aug) + 1
                for _ in range(3): _, q = self.uleb(q)              # code and data alignment, return register
                _, q = self.uleb(q); enc = {}
                for c in aug[1:]:
                    c = c if isinstance(c, str) else chr(c)
                    if c == 'P': q += 1 + {0xB: 4}.get(self.image[q] & 0xF, 8)
                    else: enc[c] = self.image[q]; q += 1
                cies[cie] = enc
            if 'L' in cies[cie]:
                assert cies[cie]['L'] == 0x1C; _, q = self.uleb(fde + 16); v = int.from_bytes(self.image[q:q + 8], 'little', signed=True)
                if v: out[start] = q + v
        return out

    def uleb(self, q):
        v = s = 0
        while True:
            b = self.image[q]; q += 1; v |= (b & 0x7F) << s; s += 7
            if b < 0x80: return v, q

    def callsites(self, f):
        """[(first address, end, landing pad or 0, action)] of function f."""
        q = self.lsda.get(f)
        if not q: return []
        assert self.image[q] == 0xFF; q += 1; tt = self.image[q]; q += 1
        if tt != 0xFF: _, q = self.uleb(q)
        enc = self.image[q]; q += 1; n, q = self.uleb(q); end, out = q + n, []
        def rd(q): return self.uleb(q) if enc & 0xF == 1 else (self.u32(q), q + 4)
        while q < end:
            a, q = rd(q); l, q = rd(q); lp, q = rd(q); act, q = self.uleb(q); out.append((f + a, f + a + l, f + lp if lp else 0, act))
        return out


@functools.lru_cache
def load():
    cfg = json.loads((ROOT / 'config/project.json').read_text())
    own = ROOT / 'config/local.json'                      # your own path to the game file, not in git: {"main": "..."}
    if own.exists(): cfg.update(json.loads(own.read_text()))
    path = os.path.expanduser(cfg['main'])
    n = Nso(path)
    assert n.build_id == cfg['build_id'], 'wrong game version'
    return n
