#!/usr/bin/env python3
"""Move #includes from the middle of a game unit to its first include run and
drop extern "C" blocks that no longer hold a declaration.

    python3 -I tools/helpers/gather_includes.py

Tries every unit of src/game except SKIP: (a) both changes, (b) the includes
only, (c) the extern "C" blocks only, and keeps the first whose functions,
relocations and data are the ones built before; the others are put back.
Needs an up-to-date build. Check main.dol and tools/host_check.py after it.
"""
import re,glob,subprocess,sys
SKIP='card2 clFlow clFlowCup clFlowRound flow_course FlowCardCheck PreloadItemResources clFlowClass miyazakishare RsContinue00 RsContinueTaskBT clMnCardT01 clCSSceneNextRace TextRenderer_Draw clEzNamCam2 dnBress KartMovement clDNStartDino'.split()
def conv(s,mode):
    L=s.split('\n'); d=0; st=[]; blk=[]; tags=['']*len(L); cm=False; ppd=0
    first=None; pp=[]
    for i,l in enumerate(L):
        if re.match(r'#\s*if',l): ppd+=1
        code=re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|//.*','',l)
        # comments
        t='';j=0
        while j<len(code):
            if cm:
                k=code.find('*/',j)
                if k<0: break
                cm=False;j=k+2
            else:
                k=code.find('/*',j)
                if k<0: t+=code[j:];break
                t+=code[j:k];cm=True;j=k+2
        if l.startswith('#include') and not cm and ppd==0: tags[i]='I'
        elif re.match(r'extern "C" ?\{\s*$',l): st.append((d,i)); d+=1; continue
        nd=d+t.count('{')-t.count('}')
        if l.strip()=='}' and st and nd==st[-1][0]: blk.append((st.pop()[1],i))
        d=nd
        if re.match(r'#\s*endif',l): ppd-=1
    if d or st: return None
    inc=[i for i,t in enumerate(tags) if t=='I']
    if not inc: return None
    # first run of includes = includes before first line of code
    head=inc[0]
    for a,b in zip(inc,inc[1:]):
        mid=[x for x in L[a+1:b] if x.strip()]
        if mid and not all(x.startswith(('#include','/*',' *','//')) for x in mid): break
        head=b
    else: head=inc[-1]
    late=[i for i in inc if i>head]
    drop=set()
    if mode in 'ab':
        drop|=set(late); have={L[i] for i in inc if i<=head}
        add=[]
        for i in late:
            if L[i] not in have: have.add(L[i]); add.append(L[i])
    else: add=[]
    if mode in 'ac':
        for a,b in blk:
            body=[x for i,x in enumerate(L[a+1:b],a+1) if i not in drop and x.strip()]
            defs=[x for x in body if re.match(r'(\w.*\*?\s*\w+(\[.*\])*\s*(=.*)?;|extern|\w.*\)\s*;|\w[^;{]*\([^)]*$)',x) and not re.match(r'(static|return|typedef|struct|class|const static)',x)]
            if not defs: drop|={a,b}
    else:
        for a,b in blk:
            if not [x for i,x in enumerate(L[a+1:b],a+1) if i not in drop and x.strip()]: drop|={a,b}
    out=[]
    for i,l in enumerate(L):
        if i not in drop: out.append(l)
        if i==head: out+=add
    return re.sub(r'\n{3,}','\n\n','\n'.join(out))
orig={}
for p in glob.glob('src/game/**/*.cpp',recursive=True):
    n=p.split('/')[-1][:-4]
    if n in SKIP: continue
    s=open(p,errors='surrogateescape').read()
    if conv(s,'a') not in (None,s): orig[p]=s
print(len(orig),'files')
def obj(p): return 'build/GNLJ82/'+p[:-4]+'.o'
def funcs(p):
    r=subprocess.run(['build/binutils/powerpc-eabi-objdump','-h',obj(p)],capture_output=True,text=True).stdout
    dis=subprocess.run(['build/binutils/powerpc-eabi-objdump','-d','-r','--no-show-raw-insn',obj(p)],capture_output=True,text=True).stdout
    f={};c=None
    for l in dis.splitlines():
        m=re.match(r'[0-9a-f]+ <(.*)>:',l)
        if m: c=m[1]; f[c]=[]; continue
        if c and ':' in l: f[c].append(re.sub(r'[0-9a-f]+ <([^>+]*).*',r'',l.split(':',1)[1]).strip())
    f[' data']=[subprocess.run('for s in .rodata .data .sdata .sdata2 .ctors extab .bss .sbss; do build/binutils/powerpc-eabi-objdump -s -r -j $s %s 2>/dev/null; done | grep -v "file format"; build/binutils/powerpc-eabi-nm -n %s | grep -i " [bdsrg] " | grep -v "@"'%(obj(p),obj(p)),shell=True,capture_output=True,text=True).stdout.replace('\n\n','\n')]
    return list(f), f
base={p:funcs(p) for p in orig}
sym=set(re.findall(r'^(\S+) = \.',open('config/GNLJ82/symbols.txt').read(),re.M))
todo=dict.fromkeys(orig,0); done={}
for mode in 'abc':
    cur=[p for p in orig if p not in done]
    for p in cur:
        c=conv(orig[p],mode); open(p,'w',errors='surrogateescape').write(c if c else orig[p])
    r=subprocess.run(['ninja','-k','0']+[obj(p) for p in cur],capture_output=True,text=True)
    fail=set(re.findall(r'FAILED: (\S+\.o)',r.stdout))
    for p in cur:
        if obj(p) in fail: continue
        if conv(orig[p],mode) in (None,orig[p]): continue
        n,f=funcs(p); bn,bf=base[p]
        a=[x for x in bn if x in sym]; b=[x for x in n if x in sym]
        if a==b and f[' data']==bf[' data'] and all(f[x]==bf[x] for x in a): done[p]=mode
for p in orig:
    if p not in done: open(p,'w',errors='surrogateescape').write(orig[p])
print({m:len([p for p in done if done[p]==m]) for m in 'abc'}); print('kept',[p[9:] for p in orig if p not in done])
