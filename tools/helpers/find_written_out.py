#!/usr/bin/env python3
"""Find code that repeats the body of a function defined elsewhere.

With automatic inlining on, a small function that is called leaves no call in
the target, so a decompiled caller tends to hold the callee's body written
out. This looks through src/game for token runs equal to the body of a
function (12 to 120 tokens), with its parameters bound to any expression and
its members reached through any one object, and prints

    file line = Class::function defining-file tokens object

A hit is only a place to look at: put the call there, rebuild, and keep it
when main.dol is identical and the function's meaning fits the caller. Pairs
that are real functions in the target (the per-item TetherToKart and
OrbitBack copies) are hits too.

    python3 -I tools/helpers/find_written_out.py [regex for the function name]
"""
import re, glob, sys

fs=[f for f in glob.glob('src/game/**/*.cpp',recursive=True)+glob.glob('src/game/**/*.inc',recursive=True)+glob.glob('include/game/**/*.h*',recursive=True)]
def strip(s):
    s=re.sub(r'/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m.group()),s,flags=re.S)
    return re.sub(r'//[^\n]*',lambda m:' '*len(m.group()),s)
src={f:strip(open(f,errors='replace').read()) for f in fs}
TOK=re.compile(r'[A-Za-z_]\w*|\d[\w.]*|->|::|[-+*/&|^<>=!]=|<<=?|>>=?|\+\+|--|&&|\|\||"[^"]*"|\S')
KW=set('if else return for while switch case break int float unsigned char short long void const static_cast do goto sizeof bool default this double signed'.split())
D=re.compile(r'(?:\b(\w+)::)?(~?\w+)\(([^(){};]*)\)\s*(?:const\s*)?\{')
defs=[]
for f,s in src.items():
    for m in D.finditer(s):
        if m.group(2) in KW: continue
        i=m.end();d=1
        while d and i<len(s) and i-m.end()<700:
            d+= (s[i]=='{')-(s[i]=='}'); i+=1
        if d: continue
        body=s[m.end():i-1]
        t=TOK.findall(body)
        if not(12<=len(t)<=120): continue
        ps=[re.findall(r'\w+',p)[-1] for p in m.group(3).split(',') if re.findall(r'\w+',p)]
        defs.append((f,m.start(),i,m.group(1),m.group(2),ps,t))
toks={f:[(x.group(),x.start()) for x in TOK.finditer(s)] for f,s in src.items() if f.endswith(('.cpp','.inc'))}
import collections
idx={f:collections.defaultdict(list) for f in toks}
for f,L in toks.items():
    for k,(t,_) in enumerate(L): idx[f][t].append(k)
def match(pat,params,L,k):
    b={};pre=None;i=k;n=len(L)
    j=0
    while j<len(pat):
        p=pat[j]
        if i>=n: return None
        if p in params:
            # bind: greedy ident chain or literal
            if p in b:
                e=b[p]
                if [x for x,_ in L[i:i+len(e)]]!=e: return None
                i+=len(e)
            else:
                e=[];d=0
                nx=pat[j+1] if j+1<len(pat) else None
                while i<n and len(e)<14:
                    t=L[i][0]
                    if d==0 and t==nx and e: break
                    if d==0 and t in ';{},': break
                    if t in '([': d+=1
                    if t in ')]':
                        d-=1
                        if d<0: break
                    e.append(t); i+=1
                if not e or len(e)>=14: return None
                b[p]=e
        elif re.match(r'[a-z_]\w*$',p) and p not in KW and (j==0 or pat[j-1] not in ('->','.','::')):
            # member or local/function: allow prefix
            e=[]
            q=i
            while q<n and L[q][0]!=p and len(e)<8 and re.match(r'\w+$|->$|\.$|\($|\)$',L[q][0]): e.append(L[q][0]); q+=1
            if q>=n or L[q][0]!=p: return None
            if e and e[-1] not in('->','.'): return None
            if pre is None or not pre: 
                if e: pre=e
            if e and pre!=e: return None
            i=q+1
        else:
            if L[i][0]!=p: return None
            i+=1
        j+=1
    return i,pre,b
seen=set()
WANT = re.compile(sys.argv[1] if len(sys.argv) > 1 else '')
for f,a,z,c,n,ps,t in defs:
    if not WANT.search(n): continue
    # anchor: rarest identifier member
    best=None
    for q,x in enumerate(t):
        if re.match(r'[A-Za-z_]\w*$',x) and x not in KW and x not in ps and len(x)>2:
            cnt=sum(len(idx[g].get(x,())) for g in idx)
            if best is None or cnt<best[0]: best=(cnt,q,x)
    if not best or best[0]<2 or best[0]>400: continue
    for g in idx:
        for k in idx[g].get(best[2],()):
            for st in range(max(0,k-best[1]*4-4),k+1):
                r=match(t,set(ps),toks[g],st)
                if r:
                    L=toks[g]; p0=L[st][1]
                    if g==f and a<=p0<z: break
                    if st and L[st-1][0] in('->','.'): continue
                    ln=src[g].count('\n',0,p0)+1
                    if (g,ln,n) not in seen:
                        seen.add((g,ln,n)); print(g,ln,'=',(c or '')+'::'+n,f,len(t),''.join(r[1] or []))
                    break
