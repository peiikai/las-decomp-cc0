"""Search for profile counts that make functions match, by trying many values for config/profile.csv entries.

  ./run pgofit <address> <symbol>[=c0,c1,...] [more symbols] [rounds]   vary the counts of these symbols for one function
  ./run pgofit <file.cpp> [rounds]    every unmatched function of a file at once, each with its own counts
'.' stands for the function itself. The best counts are printed, not saved.
"""
import random, struct, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import check, db, nso, pgo
from elf import Obj

LEVELS = [0, 1, 50, 100, 200, 10000, 1000000]


class Target:
    """One function to match and the counts that are varied for it: {symbol: [counts]}."""
    def __init__(self, n, names, addr, sym, vary):
        self.n, self.addr, self.sym, self.vary = n, addr, sym, vary
        self.size = names.funcs[addr][0]
        self.keys = [(s, i) for s, c in vary.items() for i in range(len(c))]
        self.best, self.seen, self.queue = None, {}, []
        self.cur = tuple(x for c in vary.values() for x in c)

    def counts(self, v):
        out = {s: [] for s in self.vary}
        for (s, _), x in zip(self.keys, v): out[s].append(x)
        return out

    def score(self, functions):
        if self.sym not in functions: return 9999
        code, rels, _ = functions[self.sym]
        return len(check.compare(code, rels, self.n, self.addr, self.size)[0])

    def candidate(self):
        """The next vector to try: single changes first, then random jumps from the best one."""
        if self.cur not in self.seen: return self.cur
        base = min(self.seen, key=self.seen.get)
        if base != self.best:
            self.best = base
            self.queue = [base[:i] + (l,) + base[i + 1:] for i in range(len(base)) for l in LEVELS]
            random.shuffle(self.queue)
        while self.queue:
            v = self.queue.pop()
            if v not in self.seen: return v
        k = random.choice([2, 2, 3, 4, len(base)])
        v = list(base)
        for i in random.sample(range(len(v)), min(k, len(v))): v[i] = random.choice(LEVELS)
        return tuple(v)


def main():
    args = sys.argv[1:]
    rounds = int(args.pop()) if args[-1].isdigit() else 25
    n, names = nso.load(), db.Names()
    base = pgo.counts()
    if args[0].endswith('.cpp'):
        src = Path(args[0]).resolve()
        regs = pgo.regions(check.command(), src)
        targets = [Target(n, names, a, s, {s: base.get(s) or [100] * regs[s][2]}) for a, s in check.annotations(src) if s in regs and a in names.funcs]
    else:
        addr = int(args[0], 16)
        src, sym = next((s, y) for s in sorted((nso.ROOT / 'src').rglob('*.cpp')) for a, y in check.annotations(s) if a == addr)
        regs, vary = pgo.regions(check.command(), src), {}
        for a in args[1:]:
            s, _, c = a.partition('=')
            if s == '.': s = sym
            if s not in regs: sys.exit(f'{s} has no regions in {src.name}')
            vary[s] = [int(x) for x in c.split(',')] if c else base.get(s) or [100] * regs[s][2]
        targets = [Target(n, names, addr, sym, vary)]
    tmp = Path(tempfile.mkdtemp())

    def run(k, vecs):
        want = dict(base)
        for t, v in zip(targets, vecs): want.update(t.counts(v))
        out = tmp / f'{k}.o'
        obj, _ = check.build([src], names, out=out, profile=want, regions=[regs])
        f = Obj(out).functions if obj else {}
        r = [t.score(f) for t in targets]
        for x in tmp.glob(f'{k}.*'): x.unlink()
        return r

    width = 8
    with ThreadPoolExecutor(width) as ex:
        for r in range(rounds + 1):
            jobs = []
            for _ in range(width if r else 1):
                vecs = []
                for t in targets:
                    v = t.cur if not r else t.best if t.seen and min(t.seen.values()) == 0 and t.best else t.candidate()
                    vecs.append(v)
                jobs.append(vecs)
            for vecs, res in zip(jobs, ex.map(run, range(width), jobs)):
                for t, v, x in zip(targets, vecs, res): t.seen[v] = min(x, t.seen.get(v, 9999))
            if not r:
                start = [t.seen[t.cur] for t in targets]
            if all(min(t.seen.values()) == 0 for t in targets): break
    for t, s in zip(targets, start):
        v = min(t.seen, key=t.seen.get)
        if len(targets) > 1 and s == 0: continue
        print(f'{t.addr:#x} {t.sym}: {s} -> {t.seen[v]} words differ')
        for y, c in t.counts(v).items(): print(f'{y},{" ".join(map(str, c))},')


if __name__ == '__main__':
    main()
