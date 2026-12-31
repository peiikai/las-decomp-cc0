"""Compile one PhysX file (path ending) and compare one function; with several variants written as `#if VARY == n` in the source.
./run vary <file.cpp> <symbol> <address> [number of variants] [diff lines]"""
import load
import subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import adiff, check, db, nso, physx
from elf import Obj
def compile1(p, v, extra=()):
    c = physx.cc_for(p.relative_to(physx.SRC)); tc = physx.ROOT / 'toolchains' / c; o = Path(tempfile.mkdtemp()) / (p.stem + f'_{v}.o')
    inc = [f'-I{physx.ROOT}/include/physx_compat', *(f'-I{d}' for d in physx.includes()), '-isystem', f'{tc}/include/c++/v1', '-isystem', f'{physx.ROOT}/include/libc', '-isystem', f'{tc}/lib/clang/{c}/include']
    r = subprocess.run([f'{tc}/bin/clang++', *physx.FLAGS, f'-DVARY={v}', *extra, *inc, '-c', str(p), '-o', str(o)], capture_output=True, text=True)
    return o if not r.returncode else [l for l in r.stderr.splitlines() if 'error:' in l][:3]
if __name__ == '__main__':
    f, sym, a = sys.argv[1], sys.argv[2], int(sys.argv[3], 16); k = int((sys.argv + ['1'])[4]) if len(sys.argv) > 4 else 1; lim = int(sys.argv[5]) if len(sys.argv) > 5 else 0   # a negative limit prints all of our code
    p = next(x for x in physx.sources() if str(x).endswith(f)); size = db.Names().funcs[a][0]
    with ThreadPoolExecutor(load.jobs(6)) as ex: objs = list(ex.map(lambda v: compile1(p, v), range(k)))
    for v, o in enumerate(objs):
        if isinstance(o, list): print(v, 'does not compile', *o, sep='\n  '); continue
        fs = Obj(o).functions; s = sym if sym in fs else next((x for x in fs if sym in x), None)
        if not s: print(v, 'no such function'); continue
        code, rels, _ = fs[s]; print(f'VARY={v} game {size // 4} ours {len(code) // 4} differing words {len(check.compare(code, rels, adiff.n, a, size)[0])}')
        if lim < 0: [print(f'  {i.address:x} {i.mnemonic} {i.op_str}') for i in adiff.pair(s, a, [o])[1]]
        elif lim:
            g, m, r, _, q = adiff.pair(s, a, [o]); c = 0
            for t, i1, i2, j1, j2 in q.get_opcodes():
                if t == 'equal' or c > lim: continue
                print('---', t); [print(f'  G {i.address:x} {i.mnemonic} {i.op_str}') for i in g[i1:i2]]; [print(f'  O {i.address:x} {i.mnemonic} {i.op_str}  {r.get(i.address, "")[:60]}') for i in m[j1:j2]]; c += i2 - i1 + j2 - j1
