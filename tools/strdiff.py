"""String literals in the PhysX source that the game does not contain (points at version differences)."""
import re, sys, nso, physx
n = nso.load(); img = bytes(n.image); flt = sys.argv[1] if len(sys.argv) > 1 else ''
for p in physx.sources():
    if flt not in str(p): continue
    t = re.sub(r'//.*|/\*.*?\*/', '', p.read_text(errors='replace'), flags=re.S if False else 0)
    for i, l in enumerate(t.splitlines(), 1):
        if l.strip().startswith('#') or 'ASSERT' in l: continue
        for s in re.findall(r'"((?:[^"\\]|\\.)*)"', l):
            b = s.encode().decode('unicode_escape').encode('latin1', 'replace')
            if len(b) >= 8 and b not in img: print(f'{p.name}:{i}: {s[:140]}')
