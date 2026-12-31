"""Group the game's own functions that share one body (branch targets, page addresses and constants masked).

  ./run families [min members, default 3]      writes build/families.csv (members, size, total bytes, addresses), largest total first
"""
import collections, csv, struct, sys
import db, nso


def mask(words):
    """The code with every address-dependent field cleared: bl/b out of the function, adrp, and the low 12 bits used with that page."""
    out, page = [], set(); n = len(words)
    for i, w in enumerate(words):
        op = w >> 26
        if op == 0x25: out.append(0x94000000); page.clear(); continue                    # bl
        if op == 5:                                                                       # b
            d = (w & 0x3ffffff) - ((w & 0x2000000) << 1); out.append(w if 0 <= i + d < n else 0x14000000); continue
        rd, rn = w & 31, w >> 5 & 31
        if w & 0x9f000000 == 0x90000000: out.append(0x90000000 | rd); page.add(rd); continue            # adrp
        if rn in page and (w & 0x7f800000 == 0x11000000 or w & 0x3b000000 == 0x39000000):               # add / ldr / str with an offset
            out.append(w & ~(0xfff << 10))
            if w & 0x7f800000 == 0x11000000 or w & 0x00400000: page.discard(rd)
            continue
        out.append(w)
    return tuple(out)


def main():
    low = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    n, names = nso.load(), db.Names(); fam = collections.defaultdict(list)
    skip = {int(r['address'], 16) for r in csv.DictReader(open(nso.ROOT / 'config/physx.csv')) if r['status'] == 'confirmed'}
    for f in ('family', 'matched'):
        if (nso.ROOT / f'config/{f}.csv').exists(): skip |= {int(r['address'], 16) for r in csv.DictReader(open(nso.ROOT / f'config/{f}.csv'))}
    for a, (s, _) in names.funcs.items():
        if a not in skip and s >= 24: fam[mask(struct.unpack(f'<{s // 4}I', n.image[a:a + s // 4 * 4]))].append(a)
    rows = sorted(((len(v), 4 * len(k), 4 * len(k) * len(v), v) for k, v in fam.items() if len(v) >= low), key=lambda r: -r[2])
    out = nso.ROOT / 'build/families.csv'
    with open(out, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(['members', 'size', 'total', 'addresses'])
        for c, s, t, v in rows: w.writerow([c, s, t, ' '.join(hex(a) for a in sorted(v))])
    print(f'{len(rows)} families, {sum(r[0] for r in rows)} functions, {sum(r[2] for r in rows)} bytes -> {out.relative_to(nso.ROOT)}')
    for k in (10, 50, 200, 1000): print(f'  top {k}: {sum(r[2] for r in rows[:k])} bytes')
    for c, s, t, v in rows[:40]: print(f'{c:5} x {s:6} = {t:8}  {min(v):#x} .. {max(v):#x}')


if __name__ == '__main__':
    main()
