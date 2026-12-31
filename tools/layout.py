"""Print a class layout from a PhysX source file.  ./run layout <file.cpp part> <class> [from] [to]"""
import re, subprocess, sys
import physx, nso
V = physx.cc_for(next(p for p in physx.sources() if sys.argv[1] in str(p)))
tc = nso.ROOT / 'toolchains' / V
src = next(p for p in physx.sources() if sys.argv[1] in str(p))
inc = [f'-I{nso.ROOT}/include/physx_compat'] + [f'-I{d}' for d in physx.includes()] + ['-isystem', f'{tc}/include/c++/v1', '-isystem', f'{nso.ROOT}/include/libc', '-isystem', f'{tc}/lib/clang/{V}/include']
t = subprocess.run([f'{tc}/bin/clang++', *physx.FLAGS, *inc, '-Xclang', '-fdump-record-layouts', '-c', str(src), '-o', '/dev/null'], capture_output=True, text=True).stdout
lo, hi = (int(x, 16) for x in (sys.argv[3:5] + ['0', 'fffffff'])[:2]) if len(sys.argv) > 4 else (0, 1 << 30)
for b in t.split('*** Dumping AST Record Layout')[1:]:
    ls = b.strip('\n').splitlines()
    if not re.search(r'\| (class|struct) ' + re.escape(sys.argv[2]) + r'$', ls[0]): continue
    for l in ls:
        if not l.strip(): break
        m = re.match(r'\s*(\d+)(:\S+)? \|(\s+)(.*)', l)
        if not m: print(l)
        elif len(m[3]) <= 3 and lo <= int(m[1]) <= hi: print(f'{int(m[1]):#7x}{m[2] or ""} {m[4]}')
    break
