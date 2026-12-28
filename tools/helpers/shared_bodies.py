#!/usr/bin/env python3
"""Pairs of functions in one file of src/game that share a run of statements.

Names are replaced by one letter, so copies with other variables are found.
Prints: length of the run, file, function, line, its statement lines, and the
same for the second function; longest run first. A run that covers one of the
two functions is a candidate for a call of it, any other for an inline.
"""
import re,glob
KW=set('if else for while do switch case return break continue default int float unsigned char short long const void'.split())
def norm(l):
    l=re.sub(r'/\*.*?\*/','',l).strip()
    l=re.sub(r'(\w+)(->|\.)',r'V\2',l)
    l=re.sub(r'\b[a-z]\w*\b(?!\s*\()',lambda m:m[0] if m[0] in KW else 'v',l)
    return l
out=[]
for f in sorted(glob.glob('src/game/**/*.cpp',recursive=True)+glob.glob('src/game/**/*.inc',recursive=True)):
    s=open(f,errors='replace').read(); fs=[]
    for m in re.finditer(r'^[^\s#/}][^\n;=]*?([\w:~]+)\([^;{}]*\)[^;{}\n]*\{\n(.*?)^\}\n',s,re.S|re.M):
        b=re.sub(r'/\*.*?\*/',lambda q:'\n'*q[0].count('\n'),m[2],flags=re.S)
        L=[norm(x) for x in b.split('\n')]; L=[x for x in L if len(x)>1]
        fs.append((m[1],s[:m.start()].count('\n')+1,L))
    idx={}
    for k,(n,ln,L) in enumerate(fs):
        for i in range(len(L)-5): idx.setdefault(tuple(L[i:i+6]),[]).append((k,i))
    seen=set()
    for key,v in idx.items():
        if len(v)<2 or sum(1 for x in key if x not in('v = 0;','V.v = v;','V->v = 0;','v = 0.0f;'))<4 or len(set(key))<4: continue
        for a in range(len(v)):
            for b in range(a+1,len(v)):
                (k1,i1),(k2,i2)=v[a],v[b]
                if k1==k2: continue
                if i1 and i2 and fs[k1][2][i1-1]==fs[k2][2][i2-1]: continue
                n=6
                while i1+n<len(fs[k1][2]) and i2+n<len(fs[k2][2]) and fs[k1][2][i1+n]==fs[k2][2][i2+n]: n+=1
                if n>=8: out.append((n,f[9:],fs[k1][0],fs[k1][1],len(fs[k1][2]),fs[k2][0],fs[k2][1],len(fs[k2][2])))
out.sort(reverse=True)
for o in out: print(*o)
