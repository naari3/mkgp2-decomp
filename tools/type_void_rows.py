#!/usr/bin/env python3
"""type_void_rows.py FILE NAME TYPE KINDS: rewrite the `void *NAME[N] = {...};`
table in FILE as N/len(KINDS) rows of TYPE. KINDS has one letter per field:
p = pointer or string (the (void *) and & go), i = integer, f = float (the hex
word becomes the shortest float literal that gives the same bits).

Pick TYPE from the code that reads the table, not from the values; build and
check the sha after each table, change the extern declarations by hand, and
run at_label_remap / data_key_check (the @N numbering of the unit moves).
Used on 12-23 for clGame.c's item box and coin tables (ItemBoxSpawnEntry /
CoinSpawn, "fffi" rows), card2.cpp's BitpackEntry layouts and
BootCheckManager.cpp's CardTextLine rows (then CardTaskManager_RenderOverlay)."""
import re,sys
import struct
def f32lit(u):
    if u==0: return '0.0f'
    if u==0x80000000: return '-0.0f'
    f=struct.unpack('>f',struct.pack('>I',u))[0]
    e=(u>>23)&0xff
    if e==0xff or e==0: return None   # nan/inf/denormal: not a float
    for p in range(1,10):
        s='%.*g'%(p,f)
        if struct.unpack('>I',struct.pack('>f',float(s)))[0]==u:
            if 'e' in s:
                from decimal import Decimal
                s=format(Decimal(s),'f')
            if '.' not in s: s+='.0'
            return s+'f'
    return None

p,name,typ,kinds=sys.argv[1:5]
s=open(p).read()
m=re.search(r'^((?:static )?)void \*(const )?%s\[(\d+)\] = \{\n(.*?)\n\};'%re.escape(name),s,re.M|re.S)
pre,const,cnt,body=m.group(1),m.group(2) or '',int(m.group(3)),m.group(4)
items=[]; cur=''; dq=False
for ch in body:
    if ch=='"': dq=not dq
    if ch==',' and not dq: items.append(cur.strip()); cur=''
    else: cur+=ch
if cur.strip(): items.append(cur.strip())
assert len(items)==cnt,(len(items),cnt)
k=len(kinds); assert cnt%k==0
def fmt(it,kd):
    v=re.sub(r'^\(void \*\)\s*','',it)
    if kd=='p':
        if v.startswith('&'): v=v[1:]
        return v
    if kd=='i':
        if v=='0': return '0'
        assert re.match(r'0x[0-9A-Fa-f]+$',v),it; return str(int(v,16)) if int(v,16)<0x10000 else v
    if kd=='f':
        if v=='0': return '0.0f'
        r=f32lit(int(v,16)); assert r,it; return r
rows=['    { %s },'%', '.join(fmt(items[i+j],kinds[j]) for j in range(k)) for i in range(0,cnt,k)]
new='%s%s%s %s[%d] = {\n%s\n};'%(pre,'const ' if const else '',typ,name,cnt//k,'\n'.join(rows))
s=s[:m.start()]+new+s[m.end():]
open(p,'w').write(s); print(name,cnt//k,'rows')
