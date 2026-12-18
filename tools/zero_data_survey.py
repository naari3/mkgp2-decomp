#!/usr/bin/env python3
"""List the .bss / .sbss still linked from dtk's auto objects, with the units
that use each symbol (undefined references in build/GNLJ82/src objects).

    python3 -I tools/zero_data_survey.py > /tmp/zero_data.txt

Needs a finished build. The owner of a range is usually the one unit that
uses its symbols; tools/own_zero_data.py turns that unit's externs into
definitions (docs/thread_tips.md, "Zero data to its owner").
"""
import re,subprocess,glob,json,collections,sys
cfg=json.load(open('build/GNLJ82/config.json'))
autos=[]
for u in cfg['units']:
    m=re.match(r'auto_\d+_([0-9A-F]+)_(s?bss)$',u['name'])
    if m: autos.append((int(m.group(1),16),m.group(2),u['object']))
syms=[]
for l in open('config/GNLJ82/symbols.txt'):
    m=re.match(r'(\S+) = \.(s?bss):0x([0-9A-F]+); // (.*)',l)
    if m:
        sz=re.search(r'size:0x([0-9A-F]+)',m.group(4))
        syms.append((int(m.group(3),16),m.group(1),int(sz.group(1),16) if sz else 0))
syms.sort()
# users
users=collections.defaultdict(set)
objs=glob.glob('build/GNLJ82/src/**/*.o',recursive=True)
for o in objs:
    out=subprocess.run(['build/binutils/powerpc-eabi-nm','-u',o],capture_output=True,text=True).stdout
    for l in out.split('\n'):
        l=l.strip()
        if l.startswith('U '): users[l[2:]].add(o.replace('build/GNLJ82/src/',''))
for a,sec,obj in sorted(autos):
    out=subprocess.run(['build/binutils/powerpc-eabi-objdump','-h',obj],capture_output=True,text=True).stdout
    m=re.search(r'\.%s\s+([0-9a-f]+)'%sec,out); size=int(m.group(1),16)
    print('== %s 0x%08X..0x%08X'%(sec,a,a+size))
    for ad,n,sz in syms:
        if a<=ad<a+size:
            us=sorted(users.get(n,[]))
            print('  %08X %-4X %-40s %s'%(ad,sz,n,' '.join(x.replace('game/','') for x in us[:4])+(' +%d'%(len(us)-4) if len(us)>4 else '')))
