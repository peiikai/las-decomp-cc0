"""Compile the public PhysX 3.4 source (clang 5.0.1, three libraries with 4.0.0) and find its functions in the game.

  ./run physx build ["extra flags"]   compile into build/obj/physx (prints failures)
  ./run physx scan [min instrs]       match by masked code; writes config/physx.csv and names unique matches
"""
import load
import collections, csv, os, shlex, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import check, db, nso
from elf import Local, Obj

ROOT = nso.ROOT
SRC = ROOT / 'external/PhysX-3.4'
OUT = ROOT / 'build/obj/physx'
CC = os.environ.get('PHYSX_CC')                     # force one compiler for everything, for tests
OLD = ('PhysXCooking', 'PhysXCharacterKinematic', 'PhysXExtensions')


def cc_for(path):                                   # three of the libraries were built with an older clang than the rest
    return CC or ('4.0.0' if any(k in str(path) for k in OLD) else '5.0.1')


ONLY = os.environ.get('PHYSX_ONLY', '')   # path filter, for quick flag tests
if ONLY: OUT = ROOT / 'build/obj/physx_test'
SKIP = ('windows', 'xboxone', 'ps4', 'PhysXGpu', 'PhysXVehicle', 'cudamanager', '/avx/', '/sse2/', 'fastxml', 'android', 'linux')
FLAGS = ('--target=aarch64-none-elf -mcpu=cortex-a57+fp+simd+crypto+crc -O3 -std=c++11 -fPIC -g -fno-omit-frame-pointer '
         '-fstrict-aliasing -mno-implicit-float -fno-builtin -funwind-tables -fno-rtti -fexceptions -ffunction-sections -fdata-sections '
         '-nostdinc -nostdinc++ -D__ELF__ -D__NX__ -DNX64 -DNDEBUG -D_GNU_SOURCE -D_LIBCPP_HAS_THREAD_API_PTHREAD '
         '-D_LIBCPP_HAS_MUSL_LIBC -DPX_PHYSX_STATIC_LIB -DPX_FOUNDATION_DLL=0 -DDISABLE_CUDA_PHYSX -w').split()


def sources():
    for base in ('PhysX_3.4/Source', 'PxShared/src'):
        for p in sorted((SRC / base).rglob('*.cpp')):
            if not any(k in str(p.relative_to(SRC)) for k in SKIP) and ONLY in str(p): yield p


def includes():
    d = {SRC / 'PxShared/include', SRC / 'PhysX_3.4/Include'}
    for base in ('PhysX_3.4', 'PxShared'):
        for r, _, fs in os.walk(SRC / base):
            if any(f.endswith(('.h', '.inl')) for f in fs) and not any(k in r + '/' for k in SKIP): d.add(__import__('pathlib').Path(r))
    for q in ('', 'foundation', 'filebuf', 'pvd', 'task'): d.add(SRC / 'PxShared/include' / q)
    d |= {x for x in (SRC / 'PhysX_3.4/Include').iterdir() if x.is_dir()}
    return sorted(map(str, d), key=lambda s: (len(s), s))


def build(extra):
    def one(p):
        v = cc_for(p.relative_to(SRC)); tc = ROOT / 'toolchains' / v
        inc = [f'-I{ROOT}/include/physx_compat'] + [f'-I{d}' for d in includes()] + ['-isystem', f'{tc}/include/c++/v1', '-isystem', f'{ROOT}/include/libc', '-isystem', f'{tc}/lib/clang/{v}/include']
        o = OUT / p.relative_to(SRC).with_suffix('.o'); o.parent.mkdir(parents=True, exist_ok=True); o.unlink(missing_ok=True)
        r = subprocess.run([f'{tc}/bin/clang++', *FLAGS, *(['-DPX_COOKING'] if 'PhysXCooking' in str(p) else []), *extra, *inc, '-c', str(p), '-o', str(o)], capture_output=True, text=True)
        return p, r
    bad, errs = 0, collections.Counter()
    with ThreadPoolExecutor(load.jobs(8)) as ex: res = list(ex.map(one, sources()))
    for p, r in res:
        if r.returncode:
            bad += 1
            errs[next((l.split('error: ')[1] + '  @ ' + ':'.join(l.split(':')[:2]).rsplit('/', 1)[-1] for l in r.stderr.splitlines() if 'error: ' in l), r.stderr[-200:])] += 1
    print(f'{len(res) - bad}/{len(res)} files compiled')
    for e, c in errs.most_common(30): print(f'{c:4} {e[:170]}')


def literal_ok(n, sym, add, t):
    """check.local_ok, except that __FILE__ paths only need the same file name (the original was built from Windows paths)."""
    if check.local_ok(n, sym, add, t): return True
    if not sym.strings: return False
    end = lambda b, i: bytes(b[i:i + 300]).split(b'\0')[0].replace(b'\\', b'/').split(b'/')[-1]
    a, b = end(sym.data, add), end(n.image, t)
    return a == b and a.endswith((b'.h', b'.cpp', b'.inl'))


def vtables(path):
    """{_ZTV symbol: [(offset, function symbol)]} of one object (slots hold an ABS64 relocation to the function)."""
    import struct
    d = open(path, 'rb').read(); shoff, = struct.unpack_from('<Q', d, 40); _, shnum, _ = struct.unpack_from('<HHH', d, 58)
    sh = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + i * 64) for i in range(shnum)]; syms, out = [], {}
    for s in sh:
        if s[1] == 2:
            for i in range(s[5] // 24):
                nm, info, _, ndx, val, size = struct.unpack_from('<IBBHQQ', d, s[4] + i * 24); b = sh[s[6]][4] + nm
                syms.append((d[b:d.index(b'\0', b)].decode(), info & 15, ndx, val, size))
    rel = {}
    for s in sh:
        if s[1] == 4: rel.setdefault(s[7], []).append(s)
    for name, typ, ndx, val, size in syms:
        if not name.startswith('_ZTV') or not 0 < ndx < shnum: continue
        l = []
        for s in rel.get(ndx, []):
            for i in range(s[5] // 24):
                off, info, add = struct.unpack_from('<QQq', d, s[4] + i * 24)
                if info & 0xffffffff == 257 and val <= off < val + size and not add: l.append((off - val, syms[info >> 32][0]))
        out[name] = [x for x in l if x[1].startswith('_Z')]
    return out


# The three libraries built with the older compiler keep their own copies of shared template functions, so such a symbol may have
# one address there and one in the rest of the game.
def own(x, z): return (x, 0x12a3460 <= z < 0x12b4000 or 0x1399db0 <= z < 0x13cc000)


def scan(floor):
    """Match by masked code, then keep only matches whose references agree: every symbol must have one single address."""
    n, names = nso.load(), db.Names()
    by, cand, uses, size = collections.defaultdict(list), collections.defaultdict(dict), {}, {}
    for a, (s, _) in names.funcs.items():
        if a >= 0x1100000: by[s].append(a)
    ptr = {o: a for o, t, _, a in n.relocs if t == 1027}                   # pointers in the game's data and GOT
    where, total, wrong = {}, 0, set()          # wrong: same code but a different constant or string
    seen = set()
    for o in sorted(OUT.rglob('*.o')):
        old = any(k in str(o) for k in OLD)     # the two compilers can give different code for one template function
        for sym, (code, rels, _) in Obj(o).functions.items():
            if len(code) < floor * 4 or (sym, old) in seen: continue
            seen.add((sym, old)); total += 1
            for a in by.get(len(code), []):
                bad, use = check.compare(code, rels, n, a, len(code))
                if not bad and sym not in cand[a]:
                    where[a, sym] = o.relative_to(OUT)
                    cand[a][sym] = [(str(x)[1:], 0, ptr[z]) if x.startswith('&_Z') and z in ptr else (str(x), y, z) for x, y, z in use]
                    lit = [literal_ok(n, x, y, z + y) for x, y, z in use if isinstance(x, Local) and x.data is not None and (x.strings or x.unit)]
                    imp = [names.x['plt'][z] == str(x) for x, y, z in use if z in names.x['plt'] and not x.startswith('_Z') and not isinstance(x, Local)]
                    if not all(lit + imp): wrong.add((a, sym))
    tabs = {}                                   # vtable symbol -> [(offset, function symbol)]
    for o in sorted(OUT.rglob('*.o')):
        for t, slots in vtables(o).items(): tabs.setdefault(t, slots)
    canon = lambda s: s.replace('C1E', 'C2E').replace('D1E', 'D2E')       # complete/base constructors are often one function
    addr = {}                                                              # symbol -> address, grown from certain matches
    sizes = collections.Counter(canon(s) for a in cand for s in {canon(x) for x in cand[a]})
    ok, bad = {}, set(); used, refused = set(), set()
    for _ in range(40):
        before = len(ok), len(addr)
        for a in sorted(cand):
            if a in ok or a in bad: continue
            left = {canon(s): u for s, u in cand[a].items()
                    if (a, s) not in wrong and addr.get(own(canon(s), a), a) == a and all(addr.get(own(canon(x), z), z) == z for x, y, z in u if x.startswith('_Z') and z > 0xfff)}
            if not left: bad.add(a); continue
            named = [s for s in left if addr.get(own(s, a)) == a]
            pick = named[0] if named else next(iter(left)) if len(left) == 1 and sizes[next(iter(left))] == 1 else None
            if pick is None: continue
            ok[a] = pick; addr[own(pick, a)] = a
            for x, y, z in left[pick]:
                if x.startswith('_Z') and z > 0xfff: addr.setdefault(own(canon(x), z), z)
        for t, slots in tabs.items():           # a vtable referenced by a confirmed function names every function in its slots
            for side in (False, True):
                base = addr.get((canon(t), side))
                if base is None: continue
                hit = [(canon(f), ptr.get(base + o)) for o, f in slots]
                dtor = lambda f: f.endswith('D2Ev')     # the complete destructor in the slot and the base one can be two copies
                if any(z is None or (z in cand and f not in {canon(x) for x in cand[z]}) or (addr.get(own(f, z), z) != z and not dtor(f)) for f, z in hit): refused.add(t); continue
                for f, z in hit: addr.setdefault(own(f, z), z)
                used.add(t)
        if (len(ok), len(addr)) == before: break
    b = lambda l: sum(names.funcs[a][0] for a in l)
    amb = [a for a in cand if a not in ok and a not in bad]
    print(f'{total} compiled functions; {len(cand)} game functions match by shape ({b(cand)} bytes)')
    print(f'  confirmed (name unique or called by a confirmed function, all references agree): {len(ok)} functions, {b(ok)} bytes')
    print(f'  ambiguous (several identical candidates): {len(amb)}, {b(amb)} bytes;  rejected (references disagree): {len(bad)}, {b(bad)} bytes')
    print(f'  vtables used {len(used)}, refused {len(refused - used)}', *sorted(refused - used)[:60], sep='\n   ')
    if ONLY: return
    with open(ROOT / 'config/physx.csv', 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(['address', 'size', 'status', 'symbol', 'object'])
        for a in sorted(cand):
            s = ok.get(a) or sorted(cand[a])[0]
            w.writerow([f'0x{a:07x}', names.funcs[a][0], 'confirmed' if a in ok else 'rejected' if a in bad else 'ambiguous', s,
                        next((where[a, x] for x in cand[a] if canon(x) == canon(s)), '')])


if __name__ == '__main__':
    build(shlex.split(' '.join(sys.argv[2:]))) if sys.argv[1] == 'build' else scan(int((sys.argv + ['6'])[2]))
