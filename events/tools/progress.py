"""Progress summary from config/matched.csv and config/physx.csv.  ./run progress"""
import csv
import nso
R = nso.ROOT / 'config'
rd = lambda f: list(csv.DictReader(open(R / f)))
fn = rd('functions.csv'); total = sum(int(r['size'], 0) for r in fn)
m, p = rd('matched.csv'), rd('physx.csv')
own = {int(r['address'], 16): int(r['size']) for r in m}
con = {int(r['address'], 16): int(r['size']) for r in p if r['status'] == 'confirmed'}
amb = {int(r['address'], 16): int(r['size']) for r in p if r['status'] == 'ambiguous'}
def line(t, d): print(f'{t:44}{len(d):7,} functions {sum(d.values()):12,} bytes {100 * sum(d.values()) / total:8.3f}%')
print(f'{"Whole program":44}{len(fn):7,} functions {total:12,} bytes')
line('Game code written by hand, matching', own)
line('PhysX, matching and confirmed', con)
line('Total', {**own, **con})
line('PhysX, bytes match but name uncertain', amb)
