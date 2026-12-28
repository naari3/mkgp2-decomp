#!/usr/bin/env python3
"""List functions at the edge of a unit whose class is at home in the unit next to it.

Run from the repository root: python3 -I tools/helpers/boundary_owners.py
Each line is a guess to look at, not a finding: a wrong file boundary shows up
as a member of the neighbour's class at the start or end of a unit
(docs/thread_tips.md, "A wrong file boundary can look like a dropped function").
"""
import re,collections
S={}
for l in open('config/GNLJ82/symbols.txt',encoding='latin-1'):
    m=re.match(r'(\S+) = \.text:0x(\w+); // type:function size:0x(\w+)',l)
    if m: S[int(m[2],16)]=(m[1],int(m[3],16))
U=[];cur=None
for l in open('config/GNLJ82/splits.txt',encoding='latin-1'):
    m=re.match(r'(\S+):$',l)
    if m: cur=m[1]
    m=re.match(r'\s+\.text\s+start:0x(\w+) end:0x(\w+)',l)
    if m: U.append((int(m[1],16),int(m[2],16),cur))
U.sort(); A=sorted(S)
import bisect
fn=lambda a,b:[ (x,)+S[x] for x in A[bisect.bisect_left(A,a):bisect.bisect_left(A,b)]]
def cls(n):
    r=set()
    for m in re.finditer(r'(?<=[_QFPRCUi<,\d])(\d+)(?=[A-Za-z_])',n):
        k=int(m[1]); t=n[m.end():m.end()+k]
        if len(t)==k and k>3: r.add(t)
    return r
COMMON={'Vec','Vec3','KartDriver','ItemObject','HSD_JObj'}
P=[(a,b,u,fn(a,b)) for a,b,u in U if u.startswith('game/')]
for (a,b,u,f),(c,d,v,g) in zip(P,P[1:]):
    if b!=c or not f or not g: continue
    cf,cg=collections.Counter(),collections.Counter()
    for x in f: cf.update(cls(x[1]))
    for x in g: cg.update(cls(x[1]))
    for side,seq,own,oth in (('last',list(reversed(f))[:3],cf,cg),('first',g[:3],cg,cf)):
        for i,x in enumerate(seq):
            k=cls(x[1])-COMMON
            h=[t for t in k if oth[t]>=own[t]]
            if h: print('%08x %s of %s | other %s | %s %s'%(x[0],side,u[5:] if side=='last' else v[5:],v[5:] if side=='last' else u[5:],x[1][:70],h))
