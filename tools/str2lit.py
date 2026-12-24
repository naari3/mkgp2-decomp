#!/usr/bin/env python3
"""Replace string objects (char arrays or labels) by string literals with the bytes from the DOL.

    python3 -I tools/str2lit.py src/game/X.cpp LABEL...

Shift-JIS text is written as UTF-8 when it decodes cleanly and has no 0x5C byte
(sjiswrap converts it back), else as octal escapes. Drops the label definitions
and extern declarations in that file. Check .rodata/.sdata2 order afterwards; see
docs/thread_tips.md "Lane 1 ... string literals"."""
import re,struct,sys
d=open('orig/GNLJ82/sys/main.dol','rb').read()
offs=struct.unpack('>18I',d[0:72]);addrs=struct.unpack('>18I',d[72:144]);sz=struct.unpack('>18I',d[144:216])
def rd(a,n):
    for o,ad,s in zip(offs,addrs,sz):
        if ad<=a<ad+s: return d[o+a-ad:o+a-ad+n]
f=sys.argv[1]
# A static name can be defined by more than one unit: take the copy inside
# this unit's sections (config/GNLJ82/splits.txt).
unit=f[4:] if f.startswith('src/') else f; ranges=[]; cur=None
for l in open('config/GNLJ82/splits.txt'):
    if not l.startswith(('\t',' ')): cur=l.strip().rstrip(':')
    elif cur==unit:
        m=re.search(r'start:0x(\w+) end:0x(\w+)',l)
        if m: ranges.append((int(m.group(1),16),int(m.group(2),16)))
syms={}
for l in open('config/GNLJ82/symbols.txt'):
    m=re.match(r'(\S+) = \.\w+:0x(\w+); // type:object size:0x(\w+)',l)
    if m: syms.setdefault(m.group(1),[]).append((int(m.group(2),16),int(m.group(3),16)))
def lit(n):
    c=syms[n]
    if len(c)>1:
        c=[x for x in c if any(s<=x[0]<e for s,e in ranges)]
        if len(c)!=1: sys.exit('%s: %d copies, none or several in %s'%(n,len(syms[n]),unit))
    a,s=c[0]; b=rd(a,s); z=b.index(0); raw=b[:z]
    try:
        u=raw.decode('cp932')
        if 0x5C not in raw and all(ord(c)>=0x20 for c in u) and '"' not in u: return '"%s"'%u
    except UnicodeDecodeError: pass
    return '"'+''.join(('\\%03o'%c) if c>=0x80 or c<0x20 else ('\\\\' if c==92 else '\\"' if c==34 else chr(c)) for c in raw)+'"'
t=open(f).read()
for n in sys.argv[2:]:
    L=lit(n)
    t=re.sub(r'^(?:extern (?:"C" )?)?(?:static )?const (?:unsigned )?char %s\[[^\]]*\](?: __attribute__\(\(aligned\(\d+\)\)\))? = (?:\{[^}]*\}|"(?:[^"\\]|\\.)*");\n'%n,'',t,flags=re.M)
    t=re.sub(r'^extern (?:"C" )?(?:const )?(?:unsigned )?char (?:const )?\*?\s*%s(?:\[[^\]]*\])?;\n'%n,'',t,flags=re.M)
    t=re.sub(r'\(char \*\)&%s\b'%n,'(char *)'+L.replace('\\','\\\\'),t)
    t=re.sub(r'&%s\b'%n,L.replace('\\','\\\\'),t)
    t=re.sub(r'\b%s\b'%n,L.replace('\\','\\\\'),t)
    print(n,L)
open(f,'w').write(t)
