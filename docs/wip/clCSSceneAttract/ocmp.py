# compare functions of two objects: usage ocmp.py base.o new.o [renames for new as json-file] 
import sys,re,subprocess,json
def funcs(obj, ren):
    out=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','--no-show-raw-insn',obj],capture_output=True,text=True).stdout
    fs={};cur=None
    for l in out.split('\n'):
        m=re.match(r'^[0-9a-f]+ <(.*)>:$',l)
        if m: cur=ren.get(m.group(1),m.group(1)); fs[cur]=[]; continue
        if cur is None: continue
        m=re.match(r'^\s+[0-9a-f]+:\s+(R_PPC\S+)\s+(\S+)$',l)
        if m:
            t=m.group(2)
            t=re.sub(r'^@\d+','@N',t); t=re.sub(r'\+0x[0-9a-f]+$','',t) if t.startswith('@') else t
            t=ren.get(t,t)
            if m.group(1)!='R_PPC_REL24' and (t.startswith('@') or re.match(r'(lbl_|.*_(data|rodata|sdata|sdata2|bss|sbss)_)[0-9A-F]{8}$',t) or t.startswith('...') or t.startswith('__vt__') or t.startswith('__RTTI__') or re.match(r'.*_vtable_[0-9A-F]{8}$',t)): t='D'
            fs[cur].append('  '+m.group(1)+' '+t); continue
        m=re.match(r'^\s+[0-9a-f]+:\s+(.*)$',l)
        if m:
            ins=m.group(1)
            ins=re.sub(r'<[^>]*>','',ins)
            ins=re.sub(r'\b[0-9a-f]{3,}\b','A',ins) if ins.startswith('b') else ins
            fs[cur].append(ins.strip()); continue
        m=re.match(r'^\s+[0-9a-f]+:\s+(R_PPC\S+)\s+(\S+)$',l)
        if m:
            t=m.group(2)
            t=re.sub(r'^@\d+','@N',t); t=re.sub(r'\+0x[0-9a-f]+$','',t) if t.startswith('@') else t
            t=ren.get(t,t)
            fs[cur].append('  '+m.group(1)+' '+t)
    return fs
base=json.load(open(sys.argv[3])) if len(sys.argv)>3 else {}
newren=json.load(open(sys.argv[4])) if len(sys.argv)>4 else {}
A=funcs(sys.argv[1],base); B=funcs(sys.argv[2],newren)
bad=0
import os
SHOW=os.environ.get("SHOW","").split(",")
for n,ins in A.items():
    if n not in B: print('MISSING',n); bad+=1; continue
    if ins!=B[n]:
        import difflib
        d=[x for x in difflib.unified_diff(ins,B[n],lineterm='',n=0) if x[:1] in '+-' and x[:3] not in ('+++','---')]
        print("DIFF",n,len(d)); bad+=1
        if n in SHOW: print("\n".join(d[:80]))
for n in B:
    if n not in A: print('EXTRA',n)
print('total',len(A),'bad',bad)
DROP=set(os.environ.get('DROP','dtor_80082960,dtor_8007D0D4').split(','))
def adr(n):
    m=re.search(r'([0-9A-F]{8})$',n)
    return int(m.group(1),16) if m else {'DrawColoredQuad':0x801526C4}.get(n,0)
oa=sorted([n for n in A if n not in DROP],key=adr); ob=[n for n in B if n in A and n not in DROP]
if oa!=ob:
    for k,(x,y) in enumerate(zip(oa,ob)):
        if x!=y: print('ORDER differs at',k,x,'vs',y); break
else: print('order OK')
