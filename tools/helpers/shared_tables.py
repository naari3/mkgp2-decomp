#!/usr/bin/env python3
"""Tables of 24 bytes or more that several units carry with the same bytes.

    python3 -I tools/helpers/shared_tables.py

Run from the repository root. Reads the target main.dol, symbols.txt and
splits.txt, and prints size, count and (name, unit) for each group of .rodata
or .data objects that have the same contents but not all the same name:
candidates for one static const in a shared header (speed_curves.h,
shared_param_table.h, popup_tables.h, unused_zero.h, kart_bounds.h,
kart_class_tables.h, item_pools.h). Groups that already share a header under
one name are not listed.
"""
import re,struct,collections
d=open('orig/GNLJ82/sys/main.dol','rb').read()
off=struct.unpack('>18I',d[:72]);ad=struct.unpack('>18I',d[72:144]);sz=struct.unpack('>18I',d[144:216])
def rd(a,n):
    for i in range(18):
        if ad[i]<=a<ad[i]+sz[i]: return d[off[i]+a-ad[i]:][:n]
sp=[];cur=None
for l in open('config/GNLJ82/splits.txt'):
    if re.match(r'\S.*:$',l.rstrip()):cur=l.strip()[:-1]
    m=re.match(r'\s+\.(rodata|data)\s+start:0x(\w+) end:0x(\w+)',l)
    if m:sp.append((int(m[2],16),int(m[3],16),cur))
G=collections.defaultdict(list)
for l in open('config/GNLJ82/symbols.txt'):
    m=re.match(r'(\S+) = \.(rodata|data):0x(\w+);.*size:0x(\w+)',l)
    if not m: continue
    a,n=int(m[3],16),int(m[4],16)
    if n<0x18: continue
    b=rd(a,n)
    if not any(b): continue
    G[b].append((m[1],hex(a),next((u for s,e,u in sp if s<=a<e),'?').replace('game/','')))
for b,L in sorted(G.items(),key=lambda x:-len(x[0])*(len(x[1])-1)):
    ns={x[0] for x in L}; us={x[2] for x in L}
    if len(us)>1 and len(ns)>1: print(len(b),len(L),[ (x[0][:34],x[2]) for x in L][:7])
