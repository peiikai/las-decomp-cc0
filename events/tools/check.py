"""Compile src/**/*.cpp and compare every annotated function with the original.

  ./run check                 check everything, update config/matched.csv, print progress
  ./run check -v <name|addr>  show a side-by-side diff for one function
Options: --cc <toolchain dir name>, --flags "<extra flags>"

A function is tied to an address by a comment above its definition:   // 0x07cfcf0 _ZN5Class6methodEv
A lambda that becomes a std::function is tied to the vtable of its functor:   ... return [](...) { ... };  // functor 0x1bc16d0
Relocated fields are masked in the byte comparison, then checked separately: each symbol must resolve to one single
address everywhere it is used, and to its own address when that is annotated too. A mismatch there is a failure.
"""
import argparse, csv, re, struct, subprocess, sys
import capstone
import db, lto, nso
from elf import Local, Obj

ROOT = nso.ROOT
CC = '7.0.0'
FLAGS = ('--target=aarch64-none-elf -mcpu=cortex-a57+fp+simd+crypto+crc -O2 -std=gnu++14 -fPIC -fvisibility=hidden '
         '-fno-omit-frame-pointer -mno-implicit-float -fno-strict-aliasing -fno-rtti -fno-common -ffunction-sections '
         '-fdata-sections -funwind-tables -nostdinc -nostdinc++ -D__ELF__ -D_LIBCPP_HAS_THREAD_API_PTHREAD -D_LIBCPP_HAS_MUSL_LIBC -D_GNU_SOURCE -Wall -Wno-invalid-offsetof -Wno-unused-private-field -Wno-exceptions').split()
MASK = {'CALL26': 0xFC000000, 'PAGE21': 0x9F00001F, 'GOT_PAGE21': 0x9F00001F, 'LO12': 0xFFC003FF, 'GOT_LO12': 0xFFC003FF, 'TLS_HI': 0xFFE0001F, 'TLS_LO': 0xFFE0001F}
sx = db.sext


def command(cc=CC, extra=()):
    return [str(ROOT / 'toolchains' / cc / 'bin/clang++'), *FLAGS, *extra, '-include', f'{ROOT}/include/prefix.h', f'-I{ROOT}/include',
            '-isystem', f'{ROOT}/toolchains/{cc}/include/c++/v1', '-isystem', f'{ROOT}/include/libc']


def compile_one(src, cc=CC, extra=(), base='src'):
    obj = ROOT / 'build/obj' / base / src.relative_to(ROOT / base).with_suffix('.o')
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = command(cc, extra)
    cmd += ['-c', str(src), '-o', str(obj)]
    return src, obj, subprocess.run(cmd, capture_output=True, text=True)


def compile_sig(src): return compile_one(src, base='signatures')[1:]


def target(words, off, pc, kind):
    """Address the original code refers to at this relocation (LO12 returns only the low 12 bits)."""
    w = words[off >> 2]
    if kind == 'CALL26':
        return pc + off + sx(w & 0x3FFFFFF, 26) * 4
    if kind in ('PAGE21', 'GOT_PAGE21'):
        return ((pc + off) & ~0xFFF) + (sx((w >> 5 & 0x7FFFF) << 2 | w >> 29 & 3, 21) << 12)
    imm = w >> 10 & 0xFFF
    if w & 0x1F000000 == 0x11000000: return imm
    scale = 4 if w & 0x04800000 == 0x04800000 else w >> 30
    return imm << scale


def compare(code, rels, n, addr, size):
    """(list of differing word indices, [(symbol, addend, address)])"""
    orig = struct.unpack_from(f'<{size // 4}I', n.image, addr)
    mine = struct.unpack(f'<{len(code) // 4}I', code)
    masks, uses, page, unknown = {}, [], {}, []
    for off, kind, sym, add in rels:
        if off >> 2 >= len(orig): continue        # past the end: reported as a differing word below
        if kind not in MASK: unknown.append(off >> 2); continue
        masks[off >> 2] = MASK[kind]
        if kind == 'TLS_HI': continue
        if kind == 'TLS_LO':                      # offset from the thread pointer; one symbol must have one offset everywhere
            w = orig[(off >> 2) - 1] >> 5 & 0xFFFF, orig[off >> 2] >> 5 & 0xFFFF
            uses.append((f'thread-local {sym}', add, (w[0] << 16 | w[1]) - add)); continue
        t = target(orig, off, addr, kind)
        got = kind.startswith('GOT')
        if kind == 'CALL26': uses.append((sym, 0, t - add))
        elif kind.endswith('PAGE21'): page.setdefault((sym, got), []).append((t, add))
        else: page.setdefault((sym, got, 'lo'), []).append((t, add))
    for (sym, got, *lo), v in page.items():
        if lo: continue
        pages = {t for t, _ in v}
        for t, add in page.get((sym, got, 'lo'), []):
            full = [p + t - (0 if got else add) for p in pages]
            if len(full) == 1: uses.append(('&' + sym if got else sym, add, full[0]))
    bad = unknown + [i for i in range(max(len(orig), len(mine)))
           if i >= len(orig) or i >= len(mine) or (orig[i] ^ mine[i]) & masks.get(i, 0xFFFFFFFF)]
    return bad, uses


def local_ok(n, sym, add, t):
    """Does the literal the source uses equal the bytes the game refers to?"""
    want = sym.data[add:]
    want = want[:want.index(b'\0') + 1] if sym.strings else want[:sym.unit]
    return n.image[t:t + len(want)] == want


def show(code, rels, n, addr, size, names):
    md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    a = [(i.mnemonic, i.op_str) for i in md.disasm(n.image[addr:addr + size], addr)]
    b = [(i.mnemonic, i.op_str) for i in md.disasm(code, addr)]
    r = {o >> 2: s for o, _, s, _ in rels}
    bad = set(compare(code, rels, n, addr, size)[0])
    for i in range(max(len(a), len(b))):
        l = ' '.join(a[i]) if i < len(a) else ''
        m = ' '.join(b[i]) if i < len(b) else ''
        print(f"{'!' if i in bad else ' '} {addr + i * 4:7x}  {l:42} | {m:42} {r.get(i, '')}")


def annotations(src):
    """[(address, mangled symbol)] from the source's `// 0x1234567 _Zsymbol` lines."""
    return [(int(m[1], 16), m[2]) for m in re.finditer(r'^// (0x[0-9a-fA-F]{7}) (\S+)$', src.read_text(), re.M)]


def functors(src):
    """[(vtable address, enclosing function, index of the lambda in it)] from `// functor 0x1bc16d0` at the end of a line with
    a lambda that becomes a std::function."""
    out, fn, i = [], '', 0
    for l in src.read_text().split('\n'):
        m = re.match(r'^(?:static |inline )*[\w:<>*& ]+?[ *&](?:\w+::)*(\w+)\(.*\{$', l)
        if m: fn, i = m[1], 0
        if '[](' in l:
            m = re.search(r'// functor (0x[0-9a-f]{7})$', l)
            if m: out.append((int(m[1], 16), fn, i))
            i += 1
    return out


def functor_members(src, obj, names, taken):
    """[(address, symbol)] of the functions std::function generates for such a lambda (destroy, clone, call ...). Both sides come
    from the vtable: the game's own at the given address, and ours from the object. The bytes are compared like any other
    function's. Members the linker merged with an identical one (the empty destructor) are listed once."""
    seen, out, tables = set(taken), [], {}
    for t in obj.tables:
        m = re.search(r'6__funcIZN(.*?)\$_(\d+)', t)
        if m: tables.setdefault(m[1].rstrip('0123456789'), []).append((int(m[2]), t))
    for vt, fn, i in functors(src):
        own = [v for k, v in tables.items() if re.match(rf'(\d+[a-z_]\w*?)??L?{len(fn)}{fn}E', k)]
        if len(own) != 1 or i >= len(own[0]): print(f'{src.name}: no functor for {vt:#x} ({fn}, {i})'); continue
        slots = obj.tables[sorted(own[0])[i][1]]
        for off, sym in sorted(slots.items()):
            a = names.x['ptrs'].get(vt + off - 16)
            if off >= 16 and a not in seen: seen.add(a); out.append((a, sym))
    return out


def link_facts(names, notes):
    """What the link-time optimiser knew about our functions: (address stored somewhere, all callers are in our source).

    `// closed 0x...` in a source file says that the callers not written yet pass the same constants as ours (seen in the game's code)."""
    keep, closed, stored = set(), set(), set(names.x['ptrs'].values())
    said = {int(x, 16) for s in (ROOT / 'src').rglob('*.cpp') for x in re.findall(r'^// closed (0x[0-9a-f]+)', s.read_text(), re.M)}
    bl = lambda pc: names.n.image[pc + 3] & 0x7C == 0x14
    for a, sym in notes:
        refs = names.x['refs'].get(a, [])
        if a in stored or not all(map(bl, refs)): keep.add(sym)
        elif a in said or refs and all(names.containing(pc) in {x for x, _ in notes} for pc in refs): closed.add(sym)
    return keep, closed


def build(srcs, names, cc=CC, extra=(), out=None, profile=None, regions=None):
    """Compile and link the given files like the game. Returns (object path or None, messages)."""
    notes = [x for s in sorted((ROOT / 'src').rglob('*.cpp')) for x in annotations(s)]
    out = out or ROOT / 'build/obj/src/game.o'
    ok, msg = lto.build(command(cc, extra), srcs, out, ROOT / 'toolchains' / cc / 'bin', *link_facts(names, notes),
                        [s for _, s in notes], profile if cc == CC else {}, regions)
    return (out if ok else None), msg


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', nargs='*'); ap.add_argument('-v', action='store_true')
    ap.add_argument('--cc', default=CC); ap.add_argument('--flags', default='')
    ap.add_argument('--no-write', action='store_true')
    o = ap.parse_args()
    n, names = nso.load(), db.Names()
    srcs = sorted((ROOT / 'src').rglob('*.cpp'))
    obj, msg = build(srcs, names, o.cc, o.flags.split())
    if msg: print(msg[:6000])
    if not obj: sys.exit('build failed')
    ob = Obj(obj)
    results, uses, wrong, fail, fns = {}, {}, set(), False, ob.functions
    taken = {a for s in srcs for a, _ in annotations(s)}
    for src in srcs:
        for addr, sym in annotations(src) + functor_members(src, ob, names, taken):
            if addr not in names.funcs: print(f'{src.name}: {addr:#x} is not a function start'); fail = True; continue
            if sym not in fns:
                print(f'{src.name}: {addr:#x}: {sym} is not in the object'); fail = True; continue
            code, rels, _ = fns[sym]
            size = names.funcs[addr][0]
            bad, u = compare(code, rels, n, addr, size)
            if addr in results: print(f'{addr:#x} annotated twice'); fail = True
            results[addr] = (sym, src.relative_to(ROOT), bad, size, code, rels)
            if not bad:
                for s, add, t in u:
                    if isinstance(s, Local) and s.data is not None and (s.strings or s.unit):
                        if not local_ok(n, s, add, t + add):
                            print(f'{addr:#x} {sym}: literal differs from the game at {t + add:#x}'); wrong.add(addr)
                        continue
                    uses.setdefault(s, {}).setdefault(t, set()).add(addr)
    own = {v[0]: a for a, v in results.items()}
    conflicts = wrong
    for s, ts in uses.items():
        want = own.get(s)
        # Imports go through the PLT: compare by import name instead of address.
        plain = [t for t in ts if names.x['plt'].get(t) != s and not (s[0] == '&' and names.x['got'].get(t) == s[1:])]
        if (want is not None and any(t != want for t in plain)) or (want is None and len(plain) > 1):
            print(f'reference conflict: {s} -> ' + ', '.join(f'{t:#x} (from {len(f)})' for t, f in list(ts.items())[:5])
                  + (f', expected {want:#x}' if want else ''))
            for f in ts.values(): conflicts |= f
        elif want is None and plain:
            is_import = not s.startswith('&') and s in names.x['plt'].values()
            if is_import: print(f'reference conflict: import {s} -> {plain[0]:#x}'); conflicts |= ts[plain[0]]
    for a in o.what:
        a = names.by_name.get(a) or own.get(a) or int(a, 16)
        if a in results:
            sym, f, bad, size, code, rels = results[a]
            print(f'{a:#x} {sym} ({f}): {"MATCH" if not bad and a not in conflicts else f"{len(bad)} words differ"}')
            show(code, rels, n, a, size, names)
    ok = {a for a, v in results.items() if not v[2] and a not in conflicts}
    if not o.what:
        for a in sorted(set(results) - ok):
            v = results[a]
            print(f'  no match {a:#x} {v[0]} {v[1]}: ' + (f'{len(v[2])}/{v[3] // 4} words differ' if v[2] else 'bad reference'))
    if not o.no_write and not o.what:
        with open(ROOT / 'config/matched.csv', 'w', newline='') as f:
            w = csv.writer(f, lineterminator='\n'); w.writerow(['address', 'size', 'symbol', 'source'])
            for a in sorted(ok): w.writerow([f'0x{a:07x}', results[a][3], results[a][0], results[a][1]])
    tot = sum(s for s, _ in names.funcs.values()); b = sum(results[a][3] for a in ok)
    print(f'matched {len(ok)}/{len(results)} written; project {len(ok)}/{len(names.funcs)} functions '
          f'({100 * len(ok) / len(names.funcs):.3f}%), {b}/{tot} code bytes ({100 * b / tot:.3f}%)')
    sys.exit(1 if fail or len(ok) < len(results) else 0)


if __name__ == '__main__':
    main()
