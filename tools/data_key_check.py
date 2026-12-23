#!/usr/bin/env python3
"""data_key_check.py [--write] [UNIT...]: check the non-extab keys of tools/extab_user_renames.json against main.elf.

Run after a full build. For each json key `@N -> name` whose name is not at XXXXXXXX
in main.elf (the address comes from the name's _XXXXXXXX suffix or its
symbols.txt entry): if main.elf has an unnamed @M at XXXXXXXX that the unit's object also defines, move the key.
With --write the json is edited as text. Rebuild, run again until nothing is fixable, then
run tools/extab_renumber.py on the changed units (a moved key can free an extab @N)."""
import sys,re,json,subprocess
write='--write' in sys.argv; only=[a for a in sys.argv[1:] if a!='--write']
nm=subprocess.run(['build/binutils/powerpc-eabi-nm','build/GNLJ82/main.elf'],capture_output=True,text=True).stdout
byname={}; byaddr={}
for l in nm.splitlines():
    p=l.split()
    if len(p)==3: a=int(p[0],16); byname.setdefault(p[2],set()).add(a); byaddr.setdefault(a,[]).append(p[2])
SYM={}
for l in open('config/GNLJ82/symbols.txt'):
    mq=re.match(r'(\S+) = [.\w]+:0x([0-9A-Fa-f]+);',l)
    if mq: SYM[mq.group(1)]=int(mq.group(2),16)
p='tools/extab_user_renames.json'; s=open(p).read(); J=json.loads(s)
tot=fix=0; unres=[]
for u,d in J.items():
    if only and u not in only: continue
    if not isinstance(d,dict) or not u.startswith('src/'): continue
    o='build/GNLJ82/'+re.sub(r'\.(c|cpp|cp)$','.o',u)
    try: onm=subprocess.run(['build/binutils/powerpc-eabi-nm',o],capture_output=True,text=True).stdout
    except Exception: continue
    oanon=set(l.split()[-1] for l in onm.splitlines() if re.search(r' @\d+$',l))
    ch=[]
    for k,v in d.items():
        if not re.fullmatch(r'@\d+',k) or v.startswith('@et'): continue
        m=v.split(':')[-1]; mm=re.search(r'_([0-9A-F]{8})$',m)
        if mm: a=int(mm.group(1),16)
        elif m in SYM: a=SYM[m]
        else: continue
        if a in byname.get(m,()): continue
        tot+=1
        c=[x for x in byaddr.get(a,[]) if re.fullmatch(r'@\d+',x) and x in oanon]
        if len(c)==1 and (c[0] not in d): ch.append((k,c[0],v))
        else: unres.append((u,k,v,byaddr.get(a,[])[:4]))
    if ch and write:
        a0=s.index('  "%s": {'%u); b0=s.index('\n  }',a0); sec=s[a0:b0]
        for k,n,v in ch: sec=sec.replace('"%s": "%s"'%(k,v),'"%s": "%s"'%(n,v),1)
        s=s[:a0]+sec+s[b0:]
    fix+=len(ch)
    for c in ch: print('FIX',u,*c)
for x in unres: print('UNRES',*x)
print('misplaced',tot,'fixable',fix)
if write: json.loads(s); open(p,'w').write(s)
