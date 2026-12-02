#!/usr/bin/env python3
"""Check whether a unit's target order fits the -sym on section model.

Usage (repo root): python3 tools/extab_runs.py src/game/Foo.cpp

Reads the unit's tools/extab_order.json entry (the target extab order, which
is the generation order) and the target .text addresses, and splits the
.text into runs that rise in generation rank. Under -sym on each source file
gets its own .text section, functions in generation order, the main file's
section first and the others in the order they are first generated into.
So the runs after the first must start with rising ranks: if they do, each
run is a candidate file (main file, then headers or included .inc files);
if not, the unit needs something else (docs/open_work.md, extab_order notes).
Runs can be merged when the ranks still rise.
"""
import json,re,sys
src=sys.argv[1]
eo=json.load(open('tools/extab_order.json'))[src]
addr={}
for l in open('config/GNLJ82/symbols.txt'):
    m=re.match(r'(\S+) = \.text:0x([0-9A-F]+);',l)
    if m: addr[m.group(1)]=int(m.group(2),16)
sp=open('config/GNLJ82/splits.txt').read()
m=re.search(re.escape(src[4:])+r':\n(?:\t.*\n)*?\t\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)',sp)
lo,hi=int(m.group(1),16),int(m.group(2),16)
inunit=[n for n in eo if n in addr and lo<=addr[n]<hi]
rank={n:i for i,n in enumerate(inunit)}
order=sorted(inunit,key=lambda n:addr[n])
runs=[];cur=[]
for n in order:
    if cur and rank[n]<rank[cur[-1]]: runs.append(cur);cur=[]
    cur.append(n)
runs.append(cur)
for r in runs: print([ (n,rank[n]) for n in r])
firsts=[rank[r[0]] for r in runs[1:]]
print('later-run first ranks:',firsts,'rising' if firsts==sorted(firsts) else 'NOT rising')
