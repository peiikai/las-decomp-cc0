"""Compile src/families/**/*.cpp and match each function against every copy of it in the game.

  ./run fam                 check everything, write config/family.csv, print progress
  ./run fam -v <address>    side-by-side diff of the family function annotated for (or matching) that address

A function is tied to its family by a comment holding one member's address:   // family 0x0123456 _Zsymbol
Every game function of the same size is compared; the ones with the same code become members. References are then checked:
  - literals must equal the game's bytes, imports must be the same import;
  - a symbol annotated as a family itself must point to a member of that family in every copy;
  - a symbol inside `namespace per` is different for each copy (its own vtable, its own class's functions);
  - a start-up function (_GLOBAL__sub_I) fills the private variables of its own source file, each at an address of its own;
  - every entry of a function's own switch table must lead to the same block;
  - any other symbol must be at one single address in every copy and every source file.
A function of ours in `namespace per` that is called but not annotated is compared with the game where it is called.
Its callers count either way; if it does not fit it is listed in build/unconfirmed.csv.
A copy that breaks a rule is dropped and listed. More than 1 in 50 dropped means the source is wrong somewhere: look at it.
"""
import load
import argparse, collections, csv, re, struct, sys
from concurrent.futures import ThreadPoolExecutor
import check, db, nso
from elf import Local, Obj

ROOT = nso.ROOT


def named(s):
    """The symbol behind an internal reference ('' for literals). -fdata-sections gives each variable a section named after it."""
    m = re.fullmatch(r'(?:\.(?:text(?:\.unlikely|\.hot|\.startup)?|data\.rel\.ro|data|bss|rodata)\.)?(_Z[\w$]+?|__clang_call_terminate)(?:#\d+)?', s); return m[1] if m else ''


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('-v', type=lambda x: int(x, 16)); ap.add_argument('--no-write', action='store_true'); o = ap.parse_args()
    n, names = nso.load(), db.Names(); by_size = collections.defaultdict(list)
    taken = {int(r['address'], 16) for f in ('physx', 'matched') for r in csv.DictReader(open(ROOT / f'config/{f}.csv')) if r.get('status', 'confirmed') == 'confirmed'}
    for a, (s, _) in names.funcs.items():
        if a not in taken: by_size[s].append(a)
    srcs = sorted(p for p in (ROOT / 'src/families').rglob('*.cpp') if not p.name.startswith('zz_'))     # zz_: temporary tests
    with ThreadPoolExecutor(load.jobs(6)) as ex: built = list(ex.map(check.compile_one, srcs))
    ours = {}                                               # every function in our objects -> its source, annotated or not
    place = {}; fam, fail = {}, False                       # symbol -> (source, size, seed address, {address: uses})
    for src, obj, r in built:
        if r.stderr:
            notes = [x for x in r.stderr.split('\n') if x.startswith('  profile:')]; print('\n'.join(notes)[:3000]); print('\n'.join(x for x in r.stderr.split('\n') if x not in set(notes))[:6000])
        if r.returncode: print(f'NOT BUILT {src} (exit {r.returncode})')
        if r.returncode: fail = True; continue
        object_ = Obj(obj); fns = object_.functions
        for x in fns: ours.setdefault(x, (src, *fns[x][:2]))
        for seed, sym in [(int(m[1], 16), m[2]) for m in re.finditer(r'^\s*// family (0x[0-9a-fA-F]+) (\S+)$', src.read_text(), re.M)]:
            if sym not in fns or seed not in names.funcs: print(f'{src.name}: {seed:#x} {sym}: not in the object or not a function start'); fail = True; continue
            if sym in fam: print(f'{sym} annotated twice'); fail = True
            code, rels, _ = fns[sym]; mem = {}
            for a in by_size[len(code)]:
                bad, u = check.compare(code, rels, n, a, len(code))
                if not bad: mem[a] = u
            size = names.funcs[seed][0]; bad = check.compare(code, rels, n, seed, size)[0]
            if o.v is not None and (o.v == seed or o.v in mem): check.show(code, rels, n, o.v, names.funcs[o.v][0], names)
            if bad: print(f'  no match {seed:#x} {sym} {src.name}: {len(bad)}/{size // 4} words differ'); fail = True
            place[sym] = object_.place[sym]; fam[sym] = (src.relative_to(ROOT), len(code), seed, mem)
    if o.v is not None: return
    owner = {}
    for sym, (_, _, _, mem) in fam.items():
        for a in mem: owner.setdefault(a, set()).add(sym)
    imports = set(names.x['plt'].values()) | set(names.x['got'].values())
    loose = collections.defaultdict(dict)            # functions of ours in `per` that no annotation confirms -> the counted functions that call them
    unclear = collections.Counter()                 # references that nothing checks: must stay empty
    dropped, votes = collections.defaultdict(dict), collections.defaultdict(collections.Counter)
    for sym, (src, _, _, mem) in fam.items():
        for a, uses in mem.items():
            mine = {}
            for s, add, t in uses:
                if isinstance(s, Local) and s.table:
                    if not check.table_ok(n, place[sym], s.table, a, t): dropped[sym][a] = f'switch table at {t:#x}'
                    continue
                if isinstance(s, Local) and named(s): s = named(s)          # internal functions and variables follow the same rules
                elif isinstance(s, Local):
                    if s.data is None or not (s.strings or s.unit): unclear[str(s)] += 1
                    elif not check.local_ok(n, s, add, t + add): dropped[sym][a] = f'literal at {t + add:#x}'
                    continue
                plain = s.lstrip('&')
                if plain in fam and not s.startswith('&'):
                    if t not in fam[plain][3]: dropped[sym][a] = f'{plain} -> {t:#x}, not a copy of it'
                elif names.x['plt'].get(t) == s or s[0] == '&' and names.x['got'].get(t) == plain: pass
                elif plain in imports: dropped[sym][a] = f'{plain} -> {names.label(t)}, not that import'
                elif 'N3per' in s:
                    if plain in ours and sym != plain: loose[plain][a] = t
                elif sym.startswith('_GLOBAL__sub_I') and s.startswith('_ZL'):      # each source file has its own copy of these variables
                    if any(q != s and x == t for q, x in mine.items()): dropped[sym][a] = f'{s} and another variable at {t:#x}'
                    mine[s] = t
                else: votes[s][t] += 1
    own = collections.defaultdict(collections.Counter)                            # what the function at the family's own address refers to decides
    for sym, (_, _, seed, mem) in fam.items():
        for s, add, t in mem.get(seed, ()):
            if not getattr(s, 'table', ()): own[isinstance(s, Local) and named(s) or s][t] += 1
    best = {s: max(own[s] or c, key=lambda t: (c[t], -t)) for s, c in votes.items()}      # a name means one address; between families the one with more copies
    for sym, (_, _, _, mem) in fam.items():
        for a, uses in mem.items():
            for s, add, t in uses:
                if getattr(s, 'table', ()): continue
                s = isinstance(s, Local) and named(s) or s
                if s in best and best[s] != t and a not in dropped[sym]: dropped[sym][a] = f'{s} -> {t:#x}, elsewhere {best[s]:#x}'
    done, rows = {}, []
    for sym, (src, size, seed, mem) in sorted(fam.items(), key=lambda x: -x[1][1] * len(x[1][3])):
        good = sorted(a for a in mem if a not in dropped[sym]); rows.append((sym, src, size, good))
        shared = [a for a in good if len(owner[a]) > 1]
        for a in good: done.setdefault(a, (size, sym, src))
        d = dropped[sym]; note = f'  dropped {len(d)}: ' + '; '.join(f'{a:#x} {w}' for a, w in list(d.items())[:3]) if d else ''
        print(f'{len(good):5} x {size:5} {sym[:90]}' + (f'  ({len(shared)} also fit another family)' if shared else '') + note)
    if not o.no_write and not fail:
        with open(ROOT / 'config/family.csv', 'w', newline='') as f:
            w = csv.writer(f, lineterminator='\n'); w.writerow(['address', 'size', 'family', 'source'])
            for a in sorted(done): w.writerow([f'0x{a:07x}', *done[a]])
    for s, c in unclear.most_common(20): print(f'  UNCHECKED {c} x {s}')
    if loose:
        out = []
        for k, v in loose.items():
            src, code, rels = ours[k]; T = collections.Counter(v.values()); fits = [t for t in T if t in names.funcs and names.funcs[t][0] == len(code) and not check.compare(code, rels, n, t, len(code))[0]]
            near = max(T, key=T.get); size = names.funcs[near][0] if near in names.funcs else 0
            out.append([len(v), k, src.relative_to(ROOT), len(code), len(T), len(fits), sum(t in done or t in taken for t in T), f'{(fits or [near])[0]:#x}', size, len(check.compare(code, rels, n, near, len(code))[0]) if size == len(code) else ''])
        fine = sum(x[4] == x[5] for x in out); out = sorted((x for x in out if x[4] != x[5]), key=lambda x: -x[0])
        print(f'  UNCONFIRMED: {len(out)} functions of ours that counted ones call do not fit (everywhere) there, build/unconfirmed.csv; {fine} more have no annotation but fit wherever they are called')
        with open(ROOT / 'build/unconfirmed.csv', 'w', newline='') as f:
            w = csv.writer(f, lineterminator='\n'); w.writerow(['callers', 'function', 'source', 'size', 'targets', 'fit', 'done', 'target', 'size there', 'words differ']); w.writerows(out)
    tot = sum(s for s, _ in names.funcs.values()); b = sum(v[0] for v in done.values())
    print(f'{len(fam)} functions written, {len(done)} copies in the game, {b} bytes ({100 * b / tot:.3f}%)' + (', FAILED: nothing written' if fail else ''))
    sys.exit(1 if fail else 0)


if __name__ == '__main__':
    main()
