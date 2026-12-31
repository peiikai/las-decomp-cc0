"""List the functions that nobody has matched yet, the easiest first.  ./run open_list

Writes config/open.csv: address, size, level (easy, medium, hard, blocked), area, alike (how much of its code also stands in the most similar matched function, in percent),
relative (address of that function) and source (the file it is in). The level is an estimate from size and alike only: the bytes without a counterpart, up to 80 easy, up to 400 medium.
blocked: holds the trap instruction 0xe7ffdefe, which clang 7.0.0 writes as another one (see docs/MATCHING.md); no source can match it so far.
Run it after `./run check` and `./run fam` when functions were added."""
import bisect, collections, csv, re, time
import capstone
import nso
R = nso.ROOT; EASY, MEDIUM, TRAP = 80, 400, 0xe7ffdefe
LEVELS = ('easy', 'medium', 'hard', 'blocked')
AREAS = [(0x0, 'game logic'), (0xd80000, 'player'), (0xdec000, 'game logic'), (0xdf9000, 'save data'), (0xe09000, 'game logic'), (0xe40000, 'effects and sounds'), (0xe5a000, 'menus and screens'), (0xfa0000, 'engine'), (0x1108000, 'libraries')]


def rows(f): return list(csv.DictReader(open(R / f))) if (R / f).exists() else []


def shape(md, code):
    """the instructions without numbers of registers and without constants, in groups of three"""
    L = [md_id(m, re.sub(r'\b([wxsdqvbh])\d+', r'\1', re.sub(r'#-?(0x[0-9a-f]+|\d+)', '#', o))) for _, _, m, o in md.disasm_lite(bytes(code), 0)]
    return collections.Counter(zip(L, L[1:], L[2:])) if len(L) > 2 else collections.Counter([tuple(L)])


IDS = {}
def md_id(m, o): return IDS.setdefault((m, o), len(IDS))


def main():
    t = time.time(); n = nso.load(); md = capstone.Cs(capstone.CS_ARCH_ARM64, 0); md.skipdata = True; size = {int(r['address'], 16): int(r['size'], 0) for r in rows('config/functions.csv')}; done = {}
    for f, top in (('events/config/matched.csv', 'events/'), ('config/family.csv', ''), ('config/matched.csv', '')):
        for r in rows(f): done[int(r['address'], 16)] = top + r['source']
    physx = {int(r['address'], 16): r['status'] for r in rows('config/physx.csv')}; have = set(done) | {a for a, s in physx.items() if s == 'confirmed'}
    todo = [a for a in size if a not in have]; code = lambda a: n.image[a:a + size[a]]; known = {}; first = {}
    for a in done:                                             # one of each group of equal shapes is enough
        if a not in size or not 16 <= size[a] <= 12000: continue
        s = shape(md, code(a)); k = hash(frozenset(s.items()))
        if k not in first: first[k] = a; known[a] = (s, sum(s.values()))
    where = collections.defaultdict(list)
    for a, (s, _) in known.items():
        for g in s: where[g].append(a)
    out = []
    for a in todo:
        s = shape(md, code(a)); total = sum(s.values()); seen = collections.Counter()
        for g in sorted((g for g in s if g in where), key=lambda g: len(where[g]))[:60]:   # its rarest groups name the candidates
            for b in where[g][:400]: seen[b] += 1
        best = max(((sum(min(c, known[b][0][g]) for g, c in s.items() if g in known[b][0]), -abs(known[b][1] - total), b) for b, _ in seen.most_common(40)), default=(0, 0, None))
        alike = best[0] / total; new = size[a] * (1 - alike); area = 'PhysX' if a in physx else AREAS[bisect.bisect([x for x, _ in AREAS], a) - 1][1]; rel = best[2] if alike >= 0.3 else None
        out.append((3 if TRAP in {n.u32(a + i) for i in range(0, size[a] - 3, 4)} else 0 if new <= EASY else 1 if new <= MEDIUM else 2, size[a], a, area, round(100 * alike), rel))
    out.sort()
    with open(R / 'config/open.csv', 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(('address', 'size', 'level', 'area', 'alike', 'relative', 'source'))
        for l, z, a, area, p, rel in out: w.writerow((f'0x{a:07x}', z, LEVELS[l], area, p, f'0x{rel:07x}' if rel is not None else '', done[rel] if rel is not None else ''))
    for l, name in enumerate(LEVELS): S = [x for x in out if x[0] == l]; print(f'{name:8}{len(S):6,} functions {sum(x[1] for x in S):10,} bytes')
    print(f'{"open":8}{len(out):6,} functions {sum(x[1] for x in out):10,} bytes   {time.time() - t:.0f} s')


if __name__ == '__main__': main()
