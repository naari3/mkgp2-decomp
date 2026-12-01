import subprocess, itertools, os, sys, difflib, hashlib
ROOT='/home/user/mkgp2-decomp'
base=open('/tmp/w/c1.c').read()
A=base.index('    slot->header.bytes.first.active = 1;'); B=base.index('    slot->display.buffer')
PRE,POST=base[:A],base[B:]
def parse(txt):
    out=[]
    for l in txt.split('\n'):
        if 'R_PPC' in l:
            if out: out[-1]+=' '+l.split()[-1]
            continue
        parts=l.split('\t')
        if len(parts)>=3: out.append(' '.join(parts[2:]).strip())
    return out
tgt=parse(subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','build/GNLJ82/obj/game/PCBCommBroadcast.o'],cwd=ROOT,capture_output=True,text=True).stdout)[:105]
from collections import Counter
TC=Counter(tgt)
import os as _os
VER=_os.environ.get('MWVER','GC/1.3.2')
def compile_src(src, tag, ver=None, extra=()):
    ver=ver or VER
    d=f'/tmp/w/sw/{tag}'; os.makedirs(d,exist_ok=True)
    p=f'{d}/x.c'; open(p,'w').write(src)
    o=f'{d}/x.o'
    if os.path.exists(o): os.remove(o)
    cmd=['build/tools/wibo','build/tools/sjiswrap.exe',f'build/compilers/{ver}/mwcceppc.exe']+'-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma'.split()+['cats off','-pragma','warn_notinlined off']+'-maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -i include -i build/GNLJ82/include -DBUILD_VERSION=0 -DVERSION_GNLJ82 -DNDEBUG=1 -lang=c++ -Cpp_exceptions on -use_lmw_stmw on'.split()+list(extra)+['-c',p,'-o',d+'/']
    r=subprocess.run(cmd,cwd=ROOT,capture_output=True,text=True)
    if not os.path.exists(o): return None,r.stdout+r.stderr
    r=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr',o],cwd=ROOT,capture_output=True,text=True)
    return parse(r.stdout),''
def score(out):
    t=[l for l in tgt]
    sm=difflib.SequenceMatcher(None,t,out,autojunk=False)
    m=sum(b.size for b in sm.get_matching_blocks())
    return len(t)+len(out)-2*m

def score2(out):
    c=Counter(out[:len(tgt)+3])
    return len(tgt)-sum((c&TC).values())
