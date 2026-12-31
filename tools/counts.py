"""Search profile counts for one function: compile a source with many count sets and compare one function with the game.

  ./run counts <file.cpp> <address> <function symbol> <profiled symbol> ["1000 0" "0 0" ...]
  ./run counts <file.cpp> <address> <function symbol> --climb [text] [text] ...

  ./run counts <file.cpp> <address> <function symbol> --wander <rounds> [text] ...

The third form starts from the counts in config/profile.csv and changes several at random, for the last few lines.
The first form tries the given sets (without any: every mix of 0, 1, 100, 1000 and 1000000). Several profiled symbols can be
given, separated by commas; each set is then split between them in order.
The second form improves the counts of all functions in the file whose symbol contains one of the texts, one function at a
time, until nothing gets better, and leaves the winners in build/best_counts.csv. Inlined helpers matter as much as the function itself.
Scores: lines that differ after lining both versions up (0 = the same instructions), then words that differ in place. With --blind
the lines are compared without register numbers, to settle the order of the blocks first. Nothing is written to config/profile.csv; put the winner there yourself, and check the other users of a shared helper.
"""
import load
import difflib, itertools, random, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import capstone
import check, db, nso, pgo
from elf import Obj

VALUES = (0, 1, 100, 1000, 1000000)


class Search:
    def __init__(self, src, addr, func):
        self.src, self.addr, self.func = Path(src).resolve(), addr, func
        self.n, self.size = nso.load(), db.Names().funcs[addr][0]; self.base = pgo.counts()
        lto = check.LTO.search(self.src.read_text()); self.more = [self.src.parent / x for x in lto[0].split()[3:]] if lto else []; self.lto = bool(lto)
        self.regs = {}
        for p in [self.src, *self.more]: self.regs.update(pgo.regions(check.command(), p))
        self.blind = '--blind' in sys.argv; sys.argv = [x for x in sys.argv if x != '--blind']
        self.game = self.lines(self.n.image[addr:addr + self.size]); self.id = 0

    def lines(self, code):
        md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM); out = []
        for i in md.disasm(bytes(code), 0):
            o = i.op_str; m = i.mnemonic
            if m[0] == 'b' and m not in ('bic', 'bfi', 'bfxil', 'br', 'blr') or m[:2] in ('cb', 'tb') or m == 'adrp': o = o.rpartition('#')[0]
            elif m == 'add' or m.startswith('ldr'): o = re.sub(r'#0x[0-9a-f]{3,}', '#', o)           # may be the low part of an address
            if getattr(self, 'blind', False): o = re.sub(r'\b([xwsd])\d+\b', r'\1', o)
            out.append(f'{m} {o}')
        return out

    def score(self, job):
        k, want = job; obj = nso.ROOT / f'build/obj/counts/{self.src.stem}_{k:06d}.o'; obj.parent.mkdir(parents=True, exist_ok=True); cmd = check.command(extra=check.level(self.src))
        t = ''.join(f'{nm}\n{h}\n{c}\n' + '\n'.join(map(str, want[y])) + '\n\n' for y, (nm, h, c) in self.regs.items() if y in want and len(want[y]) == c)
        text, data = obj.with_suffix('.proftext'), obj.with_suffix('.profdata'); text.write_text(t)
        subprocess.run([cmd[0].replace('clang++', 'llvm-profdata'), 'merge', '-instr', str(text), '-o', str(data)], check=True)
        cmd += [f'-fprofile-instr-use={data}', '-Wno-profile-instr-unprofiled', '-Wno-profile-instr-out-of-date']
        r = check.link_lto(cmd, self.src, obj, check.CC, [(p, cmd) for p in self.more]) if self.lto else \
            subprocess.run([*cmd, '-c', str(self.src), '-o', str(obj)], capture_output=True, text=True)
        if r.returncode: return 10 ** 6, 10 ** 6
        f = Obj(obj).functions.get(self.func)
        for q in obj.parent.glob(f'{obj.stem}*'): q.unlink()
        if not f: return 10 ** 6, 10 ** 6
        mine = self.lines(f[0]); same = sum(b.size for b in difflib.SequenceMatcher(None, self.game, mine, autojunk=False).get_matching_blocks())
        words = len(check.compare(f[0], f[1], self.n, self.addr, self.size)[0])
        return (max(len(self.game), len(mine)) - same if words else 0), words        # no word differs: a match, whatever the lines say

    def scores(self, wants):
        jobs = []
        for w in wants: jobs.append((self.id, w)); self.id += 1
        with ThreadPoolExecutor(load.jobs(8)) as ex: return list(ex.map(self.score, jobs))


def cascades(k):
    """Counts of a function with k - 1 early exits: each takes none, some or all of the runs that are left."""
    for shares in itertools.product((0, .5, 1) if k <= 6 else (0, .5), repeat=k - 1):
        left, out = 1000., [1000]
        for f in shares: out.append(int(left * f)); left -= left * f
        yield out


WORDS = '--words' in sys.argv; sys.argv = [x for x in sys.argv if x != '--words']
key = (lambda r: (r[1], r[0])) if WORDS else (lambda r: r)


def save(s, changed):
    """The best counts so far as rows for config/profile.csv, in build/best/<file>_<address>.csv and build/best_counts.csv."""
    text = ''.join(f"{y},{'none' if c is None else ' '.join(map(str, c))},\n" for y, c in changed.items())
    own = nso.ROOT / f'build/best/{s.src.stem}_{s.addr:#x}.csv'; own.parent.mkdir(exist_ok=True)
    for p in (own, nso.ROOT / 'build/best_counts.csv'): p.write_text(text)


def climb(s, texts):
    syms = [y for y, (_, _, c) in s.regs.items() if c > 1 and any(t in y for t in texts)] if texts else [y for y, (_, _, c) in s.regs.items() if c > 1]
    best = dict(s.base); top = s.scores([best])[0]; print('start', top, len(syms), 'functions with branches', flush=True); changed = {}
    for _ in range(5):
        before = top
        for y in syms:
            k = s.regs[y][2]
            body = itertools.product((0, 1, 500, 1000), repeat=k - 1) if k <= 4 else ([v if i == j else o for i in range(k - 1)] for j in range(k - 1) for v in (0, 1, 500, 1000) for o in (0, 1000))
            sets = [None, [0] * k] + [[1000, *b] for b in body] + (list(cascades(k)) if k <= 8 else []) + [[max(0, int(v * f + (f > 1))) if i == j else v for i, v in enumerate(best[y])] for j in range(k) for f in (0, .02, .3, .7, 1.5, 4, 50) if y in best]; sets = [x for i, x in enumerate(sets) if x not in sets[:i]]; tries = []
            for c in sets: w = dict(best); w.pop(y, None); w.update({y: c} if c else {}); tries.append(w)
            r = s.scores(tries); i = min(range(len(r)), key=lambda q: key(r[q]))
            if key(r[i]) < key(top): top, best = r[i], tries[i]; changed[y] = sets[i]; save(s, changed); print(top, y, 'no counts' if sets[i] is None else ' '.join(map(str, sets[i])), flush=True)
            if top == (0, 0): print('match:', changed); return
        if top == before: break
    print('best', top, changed)


def wander(s, texts, rounds):
    """Random small changes of several counts at once, 48 at a time; keeps every change that is not worse."""
    syms = [y for y, (_, _, c) in s.regs.items() if c > 1 and any(t in y for t in texts) and y in s.base]; best = dict(s.base); top = s.scores([best])[0]; first = dict(best); print('start', top, flush=True)
    for n in range(rounds):
        tries = []
        for _ in range(48):
            w = {y: list(c) for y, c in best.items()}
            for _ in range(random.choice((1, 1, 2, 3, 5))):
                y = random.choice(syms); i = random.randrange(len(w[y])); v = w[y][i]
                w[y][i] = random.choice((0, 1, v // 50, v // 4, v // 2, v * 3 // 4, v * 5 // 4 + 1, v * 2 + 1, v * 5 + 1, v * 50 + 1, random.choice(w[y]), w[y][0]))
            tries.append(w)
        r = s.scores(tries); i = min(range(48), key=lambda q: key(r[q]))
        if key(r[i]) <= key(top):
            if key(r[i]) < key(top): print(n, r[i], flush=True)
            top, best = r[i], tries[i]; save(s, {y: c for y, c in best.items() if c != first.get(y)})
        if top == (0, 0): break
    print('best', top)


def main():
    s = Search(sys.argv[1], int(sys.argv[2], 16), sys.argv[3])
    if sys.argv[4] == '--climb': climb(s, sys.argv[5:]); return
    if sys.argv[4] == '--wander': wander(s, sys.argv[6:], int(sys.argv[5])); return
    syms = sys.argv[4].split(','); need = [s.regs[y][2] for y in syms]; sets = [tuple(map(int, x.split())) for x in sys.argv[5:]]
    if not sets: sets = [(e, *t) for e in (1000, 0) for t in itertools.product(VALUES if e else (0,), repeat=sum(need) - 1)]
    print(len(sets), 'count sets for', ', '.join(f'{y} ({k})' for y, k in zip(syms, need))); wants = []
    for c in sets:
        w, at = dict(s.base), 0
        for y, k in zip(syms, need): w[y] = list(c[at:at + k]); at += k
        wants.append(w)
    for r, c in sorted(zip(s.scores(wants), sets))[:12]: print(f'{r[0]:4} lines, {r[1]:4} words differ  {" ".join(map(str, c))}')


if __name__ == '__main__': main()
