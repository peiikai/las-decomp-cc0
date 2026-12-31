"""Search counts with many instances per compile. A source has template class NAME<N>; instance 1 is the model; each instance gets its own counts.
use: from multi import Multi"""
import sys,re,subprocess,itertools,random,difflib,os,threading
sys.path.insert(0,'tools')
import check,db,nso,pgo,load,capstone
from elf import Obj
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor,wait,FIRST_COMPLETED
N=db.Names(); n=N.n
def lines(code,blind=False):
    md=capstone.Cs(capstone.CS_ARCH_ARM64,0); out=[]
    for ad,sz,m,o in md.disasm_lite(bytes(code),0):
        if m[0]=='b' and m not in('bic','bfi','bfxil','br','blr') or m[:2] in('cb','tb') or m=='adrp': o=o.rpartition('#')[0]
        elif m=='add': o=re.sub(r'#(0x[0-9a-f]{3,}|0)$','#',o)
        elif m[:3] in('ldr','str') : o=re.sub(r', #0x[0-9a-f]{3,}\]',']',o)
        if m=='movk' and o.endswith(('#0','#0x10','#0x18')): o=o.rpartition('#')[0]
        if blind: o=re.sub(r'\b([xwsd])\d+\b',r'\1',o)
        out.append(m+' '+o)
    return out
class Multi:
    """text(ids) -> source for these instance numbers; model: the instance token, e.g. 'KidILi%dE'; func: symbol of the compared function with %d replaced."""
    def __init__(s,name,text,token,func,addr,K=24,glob=None):
        s.dir=Path('src/families/mid').resolve(); s.name=name; s.text=text; s.token=token; s.func=func; s.K=K; s.base=pgo.counts(); s.base.update(glob or {})
        s.addrs=addr if isinstance(addr,list) else [addr]; s.game={}
        for a in s.addrs: z=N.funcs[a][0]; s.game[a]=(lines(n.image[a:a+z]),lines(n.image[a:a+z],True),z)
        p=s.dir/f'zz_{name}_m.cpp'; p.write_text(text(range(1,K+1))); s.src=p; s.regs=pgo.regions(check.command(extra=check.level(p)),p)
        x=check.LTO.search(p.read_text()); s.more=[(p.parent/q).resolve() for q in x[0].split()[3:]] if x and getattr(s,'EX',0) else []
        for q in s.more: s.regs.update(pgo.regions(check.command(extra=check.level(p)),q))
        s.lto=bool(check.LTO.search(p.read_text())); s.id=0; s.lock=threading.Lock()
        s.syms={k.replace(token%1,'@@'):v[2] for k,v in s.regs.items() if token%1 in k}
    def compile(s,rows,glob=None):
        """rows: list of {generic symbol: counts} one per instance; returns {instance: (score, words)} per address"""
        with s.lock: s.id+=1; k=s.id
        obj=nso.ROOT/f'build/obj/multi/{s.name}_{os.getpid()}_{k:06d}.o'; obj.parent.mkdir(parents=True,exist_ok=True)
        want=dict(s.base); want.update(glob or {})
        for i,r in enumerate(rows,1):
            for g,c in r.items():
                y=g.replace('@@',s.token%i)
                if c is None: want.pop(y,None)
                else: want[y]=c
        cmd=check.command(extra=check.level(s.src))
        t=''.join(f'{nm}\n{h}\n{c}\n'+'\n'.join(map(str,want[y]))+'\n\n' for y,(nm,h,c) in s.regs.items() if y in want and len(want[y])==c)
        a,b=obj.with_suffix('.proftext'),obj.with_suffix('.profdata'); a.write_text(t)
        subprocess.run([cmd[0].replace('clang++','llvm-profdata'),'merge','-instr',str(a),'-o',str(b)],check=True)
        cmd+=[f'-fprofile-instr-use={b}','-Wno-profile-instr-unprofiled','-Wno-profile-instr-out-of-date']
        r=check.link_lto(cmd,s.src,obj,check.CC,[(q,cmd) for q in s.more]) if s.lto else subprocess.run([*cmd,'-c',str(s.src),'-o',str(obj)],capture_output=True,text=True)
        if r.returncode: raise SystemExit(r.stderr[:3000])
        f=Obj(obj).functions
        for q in obj.parent.glob(obj.stem+'*'): q.unlink()
        return f
    def score(s,c,a,blind=False):
        g=s.game[a]; w=len(check.compare(c[0],c[1],n,a,g[2])[0])
        if not w: return 0,0
        m=lines(c[0],blind); t=g[1] if blind else g[0]
        return max(len(t),len(m))-sum(b.size for b in difflib.SequenceMatcher(None,t,m,autojunk=False).get_matching_blocks()),w
    def run(s,rows,glob=None,blind=False):
        """rows of any number -> {addr: [score per row]}"""
        ch=[rows[i:i+s.K] for i in range(0,len(rows),s.K)]
        with ThreadPoolExecutor(load.jobs(8)) as ex: fs=list(ex.map(lambda c:s.compile(c,glob),ch))
        out={a:[] for a in s.addrs}
        for c,f in zip(ch,fs):
            for i in range(1,len(c)+1):
                x=f.get(s.func.replace('@@',s.token%i))
                for a in s.addrs: out[a].append(s.score(x,a,blind) if x else (9999,9999))
        return out
