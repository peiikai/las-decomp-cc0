"""Compile src/**/*.cpp and compare every annotated function with the original.

  ./run check                 check everything, update config/matched.csv, print progress
  ./run check -v <name|addr>  show a side-by-side diff for one function
Options: --cc <toolchain dir name>, --flags "<extra flags>"

A function is tied to an address by a comment above its definition:   // 0x07cfcf0 _ZN5Class6methodEv
Relocated fields are masked in the byte comparison, then checked separately: each symbol must resolve to one single
address everywhere it is used, and to its own address when that is annotated too. A mismatch there is a failure.
"""
import cache, load
import argparse, csv, pathlib, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import capstone
import db, nso, pgo
from elf import Local, Obj

ROOT = nso.ROOT
CC = '7.0.0'
FLAGS = ('--target=aarch64-none-elf -mcpu=cortex-a57+fp+simd+crypto+crc -O2 -std=gnu++14 -fPIC -fvisibility=hidden '
         '-fno-omit-frame-pointer -funwind-tables -mno-implicit-float -fno-strict-aliasing -fno-rtti -fno-common -ffunction-sections '
         '-fdata-sections -nostdinc -nostdinc++ -D__ELF__ -D_LIBCPP_HAS_THREAD_API_PTHREAD -D_LIBCPP_HAS_MUSL_LIBC -D_GNU_SOURCE -Wall -Wno-invalid-offsetof -Wno-unused-private-field').split()
LEVEL = re.compile(r'^// level: (O\d)(?: (no-exceptions))?', re.M)     # -O3 instead of -O2 for this source; which level the game used where is an open question
EXTRA = re.compile(r'^// flags:((?: (?:-g|-mimplicit-float))+)$', re.M)     # sources that were built with debug info, or that may use vector registers for plain data
LTO = re.compile(r'^// build: lto( \S+\.cpp)*$', re.M)    # a source with this line is built through link_lto, together with the files named
MASK = {'CALL26': 0xFC000000, 'PAGE21': 0x9F00001F, 'GOT_PAGE21': 0x9F00001F, 'LO12': 0xFFC003FF, 'GOT_LO12': 0xFFC003FF, 'TLS_HI': 0xFFE0001F, 'TLS_LO': 0xFFE0001F}
sx = db.sext


def command(cc=CC, extra=()):
    return [str(ROOT / 'toolchains' / cc / 'bin/clang++'), *FLAGS, *extra, '-include', f'{ROOT}/include/prefix.h', f'-I{ROOT}/include',
            '-isystem', f'{ROOT}/toolchains/{cc}/include/c++/v1', '-isystem', f'{ROOT}/include/libc']


def level(src):
    text = pathlib.Path(src).read_text(); m, x = LEVEL.search(text), EXTRA.search(text)
    return ([f'-{m[1]}', *(['-fno-exceptions'] if m[2] else [])] if m else []) + (x[1].split() if x else [])


def compile_one(src, cc=CC, extra=(), base='src'):
    """Compile (and link, for `build: lto`) one source, or take the object that is there when nothing changed (cache.py)."""
    obj, cmd, more = prepare(src, cc, extra, base); text = obj.with_suffix('.proftext')
    k = cache.key(cmd, [src, *more], text.read_bytes() if any(x.startswith('-fprofile-instr-use') for x in cmd) else b''); note = obj.with_suffix('.key')
    if not cache.OFF and obj.exists() and note.exists() and (t := note.read_text()).startswith(k): return src, obj, subprocess.CompletedProcess(cmd, 0, '', t[len(k) + 1:])
    note.unlink(missing_ok=True)
    r = link_lto(cmd, src, obj, cc, [(p, cmd) for p in more]) if LTO.search(src.read_text()) else subprocess.run([*cmd, '-c', str(src), '-o', str(obj)], capture_output=True, text=True)
    if r.returncode == 0: note.write_text(k + '\n' + r.stderr)
    return src, obj, r


def prepare(src, cc, extra, base):
    obj = ROOT / 'build/obj' / base / src.relative_to(ROOT / base).with_suffix('.o')
    obj.parent.mkdir(parents=True, exist_ok=True)
    extra = (*level(src), *extra)
    cmd = command(cc, extra)
    if base == 'src' and cc == CC: cmd += pgo.flags(cmd, src, obj)
    more = []
    if m := LTO.search(src.read_text()):
        more = [src.parent / x for x in m[0].split()[3:]]       # one profile for all of them, as in the game: the linker refuses different ones
        if more: cmd = command(cc, extra); cmd += pgo.flags(cmd, [src, *more], obj) if base == 'src' and cc == CC else []
    return obj, cmd, more


def link_lto(cmd, src, obj, cc, more=()):
    """Build one file the way the game was linked: with full LTO, as an executable, so that everything not marked
    __attribute__((used)) becomes internal (then the compiler may pass fields instead of references, drop results, ...)."""
    bc, elf = obj.with_suffix('.bc'), obj.with_suffix('.elf'); made = pathlib.Path(f'{elf}.lto.o'); made.unlink(missing_ok=True)
    parts = [(src, cmd, bc)] + [(p, c, obj.with_name(f'{obj.stem}_{p.stem}.bc')) for p, c in more]
    for p, c, out in parts:
        r = subprocess.run([*c, '-flto', '-c', str(p), '-o', str(out)], capture_output=True, text=True)
        if r.returncode: return r
    subprocess.run([str(ROOT / 'toolchains' / cc / 'bin/ld.lld'), '-m', 'aarch64elf', '-pie', '--unresolved-symbols=ignore-all', '--error-limit=1', '--lto-O2',
                    '-mllvm', '-function-sections', '-mllvm', '-data-sections', '-save-temps', '-o', str(elf), *(str(out) for _, _, out in parts)], capture_output=True, text=True)
    if not made.exists(): r.returncode, r.stderr = 1, f'{src.name}: the LTO link made no object'
    else: made.replace(obj)                      # undefined game symbols make the link itself fail; the object is complete before that
    return r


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
        t = target(orig, off, addr, kind)
        got = kind.startswith('GOT')
        if kind == 'TLS_HI': continue
        if kind == 'TLS_LO':                      # offset from the thread pointer; one symbol must have one offset everywhere
            w = orig[(off >> 2) - 1] >> 5 & 0xFFFF, orig[off >> 2] >> 5 & 0xFFFF
            uses.append((f'thread-local {sym}', add, (w[0] << 16 | w[1]) - add)); continue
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


def table_ok(n, place, table, a, t):
    """Does every entry of the function's own switch table lead to the same block in the game (function at a, table at t)?"""
    return all(q == place[0] and t + struct.unpack_from('<i', n.image, t + o)[0] == a + to - place[1] for o, q, to in table)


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
    t = src.read_text()
    for m in re.finditer(r'^// (0x[0-9a-fA-F]+) (_Z\S+)$', t, re.M):
        if len(m[1]) != 9: print(f'  NOT READ {m[1]} in {src.name}: an address needs seven digits')
    return [(int(m[1], 16), m[2]) for m in re.finditer(r'^// (0x[0-9a-fA-F]{7}) (\S+)$', t, re.M)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', nargs='*'); ap.add_argument('-v', action='store_true')
    ap.add_argument('--cc', default=CC); ap.add_argument('--flags', default='')
    ap.add_argument('--no-write', action='store_true')
    o = ap.parse_args()
    n, names = nso.load(), db.Names()
    srcs = sorted(p for p in (ROOT / 'src').rglob('*.cpp') if 'families' not in p.parts and not p.name.startswith('zz_'))
    with ThreadPoolExecutor(load.jobs(6)) as ex:
        built = list(ex.map(lambda s: compile_one(s, o.cc, o.flags.split()), srcs))
    results, uses, wrong, fail = {}, {}, set(), False
    for src, obj, r in built:
        if r.stderr: print(r.stderr[:3000])
        if r.returncode: fail = True; continue
        made = Obj(obj); fns = made.functions
        for addr, sym in annotations(src):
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
                    if isinstance(s, Local) and s.table:
                        if not table_ok(n, made.place[sym], s.table, addr, t): print(f'{addr:#x} {sym}: the switch table at {t:#x} leads elsewhere'); wrong.add(addr)
                        continue
                    if isinstance(s, Local) and s.data is not None and (s.strings or s.unit):
                        if not local_ok(n, s, add, t + add):
                            print(f'{addr:#x} {sym}: literal differs from the game at {t + add:#x}'); wrong.add(addr)
                        continue
                    if isinstance(s, Local): s = f'{src.name}:{s}'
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
