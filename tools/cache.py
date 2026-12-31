"""Skips compiles whose result is already there. Used by check.py and pgo.py; nothing to call.

An object is current when nothing it is made from changed: the command, the source, every project header it includes (directly or not),
the other files of its link and the profile counts that apply to it. The key is stored next to the object (<name>.key).
Delete build/obj and build/regions to start from nothing; LASD_NO_CACHE=1 ignores the stored results."""
import functools, hashlib, os, re
from pathlib import Path
import nso
ROOT = nso.ROOT; INCLUDE = re.compile(rb'^[ \t]*#[ \t]*(?:include|import)[ \t]*[<"]([^>"]+)[>"]', re.M)
OFF = bool(os.environ.get('LASD_NO_CACHE'))


@functools.lru_cache(None)
def _read(p, stamp): return Path(p).read_bytes()


def read(p): s = os.stat(p); return _read(str(p), (s.st_mtime_ns, s.st_size))


def files(src):
    """The source and every project file it includes."""
    todo, seen = [Path(src), ROOT / 'include/prefix.h'], {}
    while todo:
        p = todo.pop()
        if p in seen: continue
        seen[p] = read(p)
        for m in INCLUDE.findall(seen[p]):
            for d in (p.parent, ROOT / 'include', ROOT / 'include/libc'):
                q = Path(os.path.normpath(d / m.decode()))
                if q.is_file(): todo.append(q); break
    return seen


def key(cmd, srcs, more=b''):
    h = hashlib.sha256(repr([str(c) for c in cmd]).encode()); h.update(more)
    for s in srcs:
        for p, b in sorted(files(s).items()): h.update(str(p).encode()); h.update(hashlib.sha256(b).digest())
    return h.hexdigest()
