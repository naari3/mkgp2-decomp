#!/usr/bin/env python3
"""Count, for given virtual registers, the neighbours that never leave the
interference graph during simplify: machine registers and coalesced nodes.
When that count reaches the number of free registers (28 or 29) the node is
stuck and the saved registers are handed out by spill cost instead of by
number (docs/thread_tips.md, "Saved registers handed out by cost").

    python3 -I tools/helpers/coalesced_degree.py UNIT FN SRC|- VREG...

SRC is a candidate source for tools/mwtrace.py --src, or - for the tree's.
VREG numbers come from `tools/mwtrace.py UNIT FN --only VREG`.
"""
import re,sys,subprocess
unit,fn,src=sys.argv[1:4]; vs=[int(x) for x in sys.argv[4:]]
cmd=['python3','-I','tools/mwtrace.py',unit,fn,'--only','IGNODE']
if src!='-': cmd+=['--src',src]
out=subprocess.run(cmd,capture_output=True,text=True).stdout
n={}
for l in out.splitlines():
    m=re.match(r'IGNODE r (\d+) -> (\d+) flags=(\d+) cost=(\d+) name=(\S+) nb=(.*)',l.strip())
    if m: n[int(m.group(1))]=(int(m.group(3)),[int(x) for x in m.group(6).split(',') if x],m.group(5),int(m.group(4)))
co=sum(1 for v in n.values() if v[0]&4)
res=[]
for v in vs:
    if v in n:
        f,nb,nm,c=n[v]
        mach=len([x for x in nb if x<32]); cc=len([x for x in nb if x>=32 and x in n and n[x][0]&4])
        res.append('%d(%s) m%d+c%d=%d cost%d'%(v,nm,mach,cc,mach+cc,c))
print('nodes',len(n),'coalesced',co,' | '.join(res))
