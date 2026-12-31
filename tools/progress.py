"""Progress summary from config/matched.csv and config/physx.csv.  ./run progress"""
import csv
import nso
R = nso.ROOT / 'config'
rd = lambda f: list(csv.DictReader(open(R / f)))
fn = rd('functions.csv'); total = sum(int(r['size'], 0) for r in fn)
m, p = rd('matched.csv'), rd('physx.csv')
own = {int(r['address'], 16): int(r['size']) for r in m}
fam = {int(r['address'], 16): int(r['size']) for r in rd('family.csv')} if (R / 'family.csv').exists() else {}
ev = {int(r['address'], 16): int(r['size']) for r in csv.DictReader(open(nso.ROOT / 'events/config/matched.csv'))} if (nso.ROOT / 'events/config/matched.csv').exists() else {}
ev = {a: v for a, v in ev.items() if a not in own and a not in fam}
con = {int(r['address'], 16): int(r['size']) for r in p if r['status'] == 'confirmed'}
amb = {int(r['address'], 16): int(r['size']) for r in p if r['status'] == 'ambiguous'}
def line(t, d): print(f'{t:44}{len(d):7,} functions {sum(d.values()):12,} bytes {100 * sum(d.values()) / total:8.3f}%')
print(f'{"Whole program":44}{len(fn):7,} functions {total:12,} bytes')
line('Game code written by hand, matching', own)
line('Game code written once, matching each copy', fam)
line('PhysX, matching and confirmed', con)
line('Only in events/ (checked there)', ev)
line('Total', {**own, **fam, **ev, **con})
line('PhysX, bytes match but name uncertain', amb)
if (R / 'draft.csv').exists():
    d = {int(r['address'], 16): int(r['size']) for r in rd('draft.csv') if r['result'] != 'skip' and r['differs'] == '0'}
    line('Not decompiled, but a machine draft matches', {a: v for a, v in d.items() if a not in own and a not in fam and a not in ev and a not in con})
