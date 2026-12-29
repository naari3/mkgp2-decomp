#!/usr/bin/env python3
"""File-scope constants with one user, tried as local initializer lists.

For every `static const T name = { ... };` that one function uses once, builds
the unit with the list moved to a local in front of that use, and once more with
all such constants of the unit moved together. Prints

    file | name | number of differing lines | the statement that uses it

and never writes. 0 means the local form gives the same object apart from the
constant's name. Read the "ALL n" line as well: a pair passed side by side
matches only when both move (docs/thread_tips.md, "Named constants that are a
local's initializer list"). Takes about 1.5 minutes on 8 cores.

    python3 -I tools/helpers/local_initializers.py [part of a path ...]
"""
import os,re,sys,glob,tempfile,difflib
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import simplify as S

def norm(b):
    b=re.sub(r'\n+\S+\.o:\s+file format.*','',b)
    return re.sub(r'<.*?>','',re.sub(r'^\s*[0-9a-f]+:','',b,flags=re.M)).split('\n')
from concurrent.futures import ProcessPoolExecutor
def cand(p):
    s=open(p,errors='replace').read(); out=[]
    for m in re.finditer(r'^static const ((?:struct )?\w+) (\w+)((?:\[[^\]]*\])*) = (\{.*?\n?\});\n',s,re.M|re.S):
        nm=m[2]; us=[u for u in re.finditer(r'\b%s\b'%nm,s) if not m.start()<=u.start()<m.end()]
        if len(us)!=1: continue
        u=us[0].start(); 
        if u<m.end(): continue
        l=s.rfind('\n',0,u)+1; line=s[l:s.index('\n',u)]
        if line.lstrip().startswith(('*','/*','//')) or not line.startswith('    '): continue
        out.append((nm,m,u,l,line.strip()))
    return s,out
def nn(x,names):
    for n in names: x=[re.sub(r'\b%s\b'%re.escape(n),'@',l) for l in x]
    return x
def work(p):
    s,c=cand(p)
    if not c: return []
    cmd=S.command(p); res=[]
    with tempfile.TemporaryDirectory() as t:
        a=S.build(cmd,p,s,t)
        if a is None: return [(p,'BASE NC')]
        a=norm(a)
        def ap(s,c1):
            nm=c1[0]; m=re.search(r'^static const (?:struct )?\w+ %s\b.*?\};\n'%nm,s,re.M|re.S); d=m[0]; n=s[:m.start()]+s[m.end():]
            u=n.index(nm) if not re.search(r'\*.*\b%s\b'%nm,n) else re.search(r'\b%s\b'%nm,n).start()
            # start of statement
            l=n.rfind('\n',0,u)+1
            while not re.search(r'[;{}:]\s*(/\*.*\*/)?\s*$',n[:l].rstrip('\n').split('\n')[-1]) and n[:l].rstrip('\n').split('\n')[-1].strip(): l=n.rfind('\n',0,l-1)+1
            ind=re.match(' *',n[l:])[0]
            return n[:l]+ind+d[len('static const '):]+n[l:]
        def cnt(n,names):
            b=S.build(cmd,p,n,t)
            if b is None: return 'NC'
            return sum(1 for l in difflib.unified_diff(nn(a,names),nn(norm(b),names),n=0,lineterm='') if l[0] in '+-')
        for x in c: res.append((p[9:],x[0],cnt(ap(s,x),[x[0]]),x[4][:90]))
        if len(c)>1:
            n=s
            for x in c: n=ap(n,x)
            res.append((p[9:],'ALL %d'%len(c),cnt(n,[x[0] for x in c]),''))
    return res
if __name__=='__main__':
    P=[p for p in sorted(glob.glob('src/game/**/*.cpp',recursive=True)) if len(sys.argv)<2 or any(k in p for k in sys.argv[1:])]
    with ProcessPoolExecutor(os.cpu_count()) as e:
        for r in e.map(work,P):
            for x in r: print(*x,sep=' | ',flush=True)
