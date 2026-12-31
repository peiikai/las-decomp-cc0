"""One PhysX round: rebuild, rescan, verify, and list functions gained and lost.  ./run pround"""
import csv, os, shutil, subprocess
import nso
cur, old = nso.ROOT / 'config/physx.csv', nso.ROOT / 'build/physx_prev.csv'
def rows(p): return {r['address']: r for r in csv.DictReader(open(p)) if r['status'] == 'confirmed'}
def run(*a): return subprocess.run([nso.ROOT / 'run', *a], capture_output=True, text=True, cwd=nso.ROOT).stdout.splitlines()
shutil.copy(cur, old)
skip = ('Do not incl', 'NEON', 'sUnix', 'PsFastXml', 'IndicatorDevice')
print('\n'.join(l for l in run('physx', 'build') if not any(k in l for k in skip)))
print('\n'.join(run('physx', 'scan')[1:3])); print(run('pverify')[0])
a, b = rows(old), rows(cur); key = [k for k in next(iter(b.values())) if k not in ('address', 'size', 'status')][0]
for t, x, y in (('lost', a, b), ('gained', b, a)):
    d = [r for k, r in x.items() if k not in y]; print(t, len(d))
    for r in d[:25]: print('  ', r['address'], r['size'], r[key][:110])

# every address ever confirmed is kept in build/best.txt, so a loss cannot hide between rounds
BEST = 'build/best.txt'
best = set(open(BEST).read().split()) if os.path.exists(BEST) else set()
now = {l.split(',')[0] for l in open('config/physx.csv') if ',confirmed,' in l}
gone = sorted(best - now, key=lambda a: int(a, 16))
if gone: print(f'{len(gone)} addresses confirmed in an earlier round are not confirmed now:', ' '.join(gone[:40]))
open(BEST, 'w').write('\n'.join(sorted(best | now)))
