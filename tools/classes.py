"""The game's class tree, read from the type checks. Every class with run-time type information has a virtual function that
compares a type object with its own and then with those of its parent classes, up to the root. The order of the compares
gives the parents. Writes config/classes.csv: type object, parent type object, type check function, vtables that hold it.
Classes have no names in the game; use the type object's address until one is known.

  ./run classes             rebuild the table and print the large branches
  ./run classes <address>   one class: its parents, children and vtables (a type object, vtable or type check address)
"""
import collections, csv, functools, re, sys
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
import db, nso
ROOT_TYPE = 0x1cab338
OUT = nso.ROOT / 'config/classes.csv'


def build():
    names = db.Names(); n = names.n; md = Cs(CS_ARCH_ARM64, CS_MODE_ARM); lo, hi = n.data[0], len(n.image) + 0x100000

    @functools.lru_cache(None)
    def chain(a):
        """Type objects a type check compares with, in order; empty when the function is something else."""
        if a not in names.funcs or not 40 <= names.funcs[a][0] <= 1100: return ()
        s = names.funcs[a][0]; page, reg, out, tail = {}, {}, [], ()
        for i in md.disasm(n.image[a:a + s], a):
            m, o = i.mnemonic, i.op_str.split(', ')
            if m == 'adrp': page[o[0]] = int(o[1][1:], 16)
            elif m == 'add' and o[1] in page and o[2][0] == '#': reg[o[0]] = page[o[1]] + int(o[2][1:], 0)
            elif m == 'cmp' and o[1] in reg and o[0] not in reg: out.append(reg[o[1]])
            elif m == 'cmp' and o[0][0] == 'x' and o[1][0] == 'x': return ()
            elif m in ('blr', 'br') or m.startswith('str') and '[x' in i.op_str and 'x9, [x8' not in i.op_str: return ()
            elif m == 'bl':
                t = int(i.op_str[1:], 16)
                if t in names.funcs and names.funcs[t][0] > 120 and not names.label(t).startswith('__cxa'): return ()
            elif m == 'b':
                t = int(i.op_str[1:], 16)
                if not a <= t < a + s:
                    tail = chain(t)
                    if not tail: return ()
        return tuple(out) + tail if all(lo < x < hi for x in out) else ()

    checks = {a: c for a in names.funcs if (c := chain(a)) and c[-1] == ROOT_TYPE}
    slots = collections.defaultdict(list); value = {o: v for o, t, s, v in n.relocs if t == 1027}       # where each pointer in the data points
    for o, v in value.items():
        if v in checks: slots[v].append(o)
    votes = collections.defaultdict(collections.Counter)
    for c in checks.values():
        for x, y in zip(c, c[1:]): votes[x][y] += 1
    parent = {x: v.most_common(1)[0][0] for x, v in votes.items()}; odd = sum(len(v) > 1 for v in votes.values())
    rows = []
    for a, c in sorted(checks.items(), key=lambda q: (q[1][0], q[0])):
        tables = []
        for o in slots[a]:                                            # back to the start of the table: the first slot that is not code
            while value.get(o - 8) in names.funcs: o -= 8
            tables.append(o)
        rows.append((f'{c[0]:#09x}', f'{parent[c[0]]:#09x}' if c[0] in parent else '', f'{a:#09x}', ' '.join(f'{t:#x}' for t in sorted(set(tables)))))
    rows += [(f'{x:#09x}', f'{p:#09x}', '', '') for x, p in sorted(parent.items()) if x not in {c[0] for c in checks.values()}]
    with open(OUT, 'w', newline='') as f: w = csv.writer(f, lineterminator='\n'); w.writerow(('type', 'parent', 'check', 'vtables')); w.writerows(rows)
    print(f'{len(checks)} type checks, {len(parent) + 1} classes, {odd} with more than one possible parent, {sum(bool(r[3]) for r in rows)} checks found in a vtable')


def main():
    if len(sys.argv) < 2: build()
    rows = list(csv.DictReader(open(OUT))); parent = {int(r['type'], 16): int(r['parent'], 16) for r in rows if r['parent']}; kids = collections.defaultdict(set)
    for k, p in parent.items(): kids[p].add(k)
    size = functools.lru_cache(None)(lambda x: 1 + sum(size(k) for k in kids[x]))
    if len(sys.argv) > 1:
        a = int(sys.argv[1], 16); t = next((int(r['type'], 16) for r in rows if a in [int(x, 16) for x in (r['type'], r['check'] or '0', *r['vtables'].split())]), None)
        if t is None: print('not a known type, vtable or type check'); return
        up = [t]
        while up[-1] in parent: up.append(parent[up[-1]])
        print('parents ', ' > '.join(f'{x:#x}' for x in up)); print('children', ' '.join(f'{x:#x}({size(x) - 1})' for x in sorted(kids[t], key=lambda k: -size(k))) or 'none')
        for r in rows:
            if int(r['type'], 16) == t: print('check   ', r['check'], 'vtables', r['vtables'] or 'none')
        return
    def show(x, d):
        if size(x) < 12: return
        print('  ' * d + f'{x:#x}: {size(x) - 1} below, {len(kids[x])} direct')
        for k in sorted(kids[x], key=lambda k: -size(k)): show(k, d + 1)
    show(ROOT_TYPE, 0)


if __name__ == '__main__': main()
