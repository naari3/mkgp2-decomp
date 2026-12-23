#!/usr/bin/env python3
"""Compare the function names of config/GNLJ82/symbols.txt with main.elf.

    python3 -I tools/symcheck.py [NAME ...]

main.dol matching says nothing about symbols.txt names: the link uses the
objects' names (after tools/extab_user_renames.json). After renaming symbols,
every renamed name should be at its address in build/GNLJ82/main.elf.
Prints the names that are not (about 70 old ones on 12-23)."""
import subprocess,re,sys
out=subprocess.run(['build/binutils/powerpc-eabi-nm','build/GNLJ82/main.elf'],capture_output=True,text=True).stdout
at={}
for l in out.split('\n'):
    p=l.split()
    if len(p)==3: at.setdefault(int(p[0],16),set()).add(p[2])
bad=[];tot=0
want=set(sys.argv[1:])
for l in open('config/GNLJ82/symbols.txt'):
    m=re.match(r'(\S+) = \.text:0x([0-9A-F]+);',l)
    if not m: continue
    n,a=m.group(1),int(m.group(2),16)
    if want and n not in want: continue
    tot+=1
    if n not in at.get(a,()): bad.append((n,hex(a),sorted(at.get(a,()))[:3]))
print(tot,'checked',len(bad),'differ')
for b in bad: print(*b)
