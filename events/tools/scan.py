"""Find copies of the functions compiled from signatures/*.cpp in the game (relocated fields masked).

  ./run scan [min instructions, default 6]      writes config/library.csv (address, size, symbol, source)
"""
import collections, csv, struct, subprocess, sys
import check, db, nso
from elf import Obj


def main():
    floor = int(sys.argv[1]) if len(sys.argv) > 1 else 6
    n, names = nso.load(), db.Names()
    by_size = collections.defaultdict(list)
    for a, (s, _) in names.funcs.items(): by_size[s].append(a)
    found, shapes = {}, collections.Counter()
    for src in sorted((nso.ROOT / 'signatures').rglob('*.cpp')):
        r = check.compile_sig(src)
        if r[1].returncode: sys.exit(r[1].stderr[:3000])
        for sym, (code, rels, _) in Obj(r[0]).functions.items():
            if len(code) < floor * 4: continue
            for a in by_size.get(len(code), []):
                if a not in found and not check.compare(code, rels, n, a, len(code))[0]:
                    found[a] = (len(code), sym, src.name); shapes[sym] += 1
    with open(nso.ROOT / 'config/library.csv', 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(['address', 'size', 'like', 'source'])
        for a in sorted(found): w.writerow([f'0x{a:07x}', *found[a]])
    top = shapes.most_common(25)
    dem = subprocess.run(['c++filt'], input='\n'.join(s for s, _ in top), capture_output=True, text=True).stdout.splitlines()
    for (s, c), d in zip(top, dem): print(f'{c:6}  {d[:150]}')
    print(f'{len(found)} functions identified as library shapes, {sum(v[0] for v in found.values())} bytes')


if __name__ == '__main__':
    main()
