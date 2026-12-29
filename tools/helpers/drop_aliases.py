#!/usr/bin/env python3
"""Removes locals that only copy another variable.

    python3 -I tools/helpers/drop_aliases.py [-w] [part of a path ...]

For `T *a = b;`, `T a = b;` and `T *a = &b;` with `a` never changed, every use
becomes `b` and the declaration goes, when the unit's object stays exactly the
same. A copy the code needs (a value kept over a store, a register of its own)
fails that test and stays. Declarations with a comment and copies of named
constants are left alone. Without -w it only lists the sites. Look at the diff:
`*&b` and lines that became too long need a hand.
"""
import os,re,sys,glob,tempfile
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import simplify as S
from concurrent.futures import ProcessPoolExecutor
ARGS=[a for a in sys.argv[1:] if a!='-w']
WRITE='-w' in sys.argv
TOK=re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',re.S)
def code(f,b):
    o=[];i=0
    for m in TOK.finditer(b): o.append(f(b[i:m.start()])); o.append(m[0]); i=m.end()
    return ''.join(o)+f(b[i:])
def blockend(s,i):
    d=0
    for m in re.finditer(r'[{}]',s[i:]):
        d+=1 if m[0]=='{' else -1
        if d<0: return i+m.start()
    return len(s)
def work(p):
    s=open(p,errors='surrogateescape').read(); cmd=S.command(p); out=[]
    with tempfile.TemporaryDirectory() as t:
        base=None; start=0
        while 1:
            m=re.compile(r'^( +)(?:const )?(?:unsigned |struct )?\w+ ?(?:\*+|&)? ?(?:const )?(\w+) = (&?\w+);[^\n]*\n',re.M).search(s,start)
            if not m: break
            start=m.end(); x,y=m[2],m[3]
            if re.match(r'(return|goto|else|delete|case)\b',m[0].strip()) or re.match(r'^-?\d',y) or y in('true','false','NULL','this') or '/*' in m[0] or '//' in m[0] or re.match(r'&?[A-Z][A-Z0-9_]+$',y): continue
            if s[:m.start()].rstrip().endswith('*/') and s[:m.start()].count('\n',s[:m.start()].rfind('*/'))==1: continue
            e=blockend(s,m.end()); b=s[m.end():e]
            n=len(re.findall(r'(?<![\w.>])%s\b'%x,b))
            if not n or re.search(r'(?<![\w.>])%s (?:[-+*/|&^]|<<|>>)?= |(?:\+\+|--)%s\b|(?<![\w.>])%s(?:\+\+|--)'%(x,x,x),b): continue
            if y[0]=='&': nb=code(lambda c:re.sub(r'(?<![\w.>])%s->'%x,y[1:]+'.',c),b)
            else: nb=b
            nb=code(lambda c:re.sub(r'(?<!\w)(?<!\.)(?<!->)%s\b'%x,lambda k:y,c),nb)
            if base is None:
                base=S.build(cmd,p,s,t)
                if base is None: return out
            ns=s[:m.start()]+nb+s[e:]
            o=S.build(cmd,p,ns,t)
            if o==base:
                out.append('%s:%d %s [%d]'%(p[9:],s[:m.start()].count('\n')+1,m[0].strip()[:80],n)); s=ns; start=m.start()
    if out and WRITE: open(p,'w',errors='surrogateescape').write(s)
    return out
if __name__=='__main__':
    P=[p for p in sorted(glob.glob('src/game/**/*.cpp',recursive=True)) if not ARGS or any(a in p for a in ARGS)]
    with ProcessPoolExecutor(os.cpu_count()) as ex:
        for r in ex.map(work,P):
            for l in r: print(l,flush=True)
