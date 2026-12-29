#!/usr/bin/env python3
"""Compile many forms of one source file at once and count what differs.

Only the compiler runs (no ninja, no post-processing), four at a time and in a
directory of their own, so 50 forms of a small file take 2 s and the tree and
its objects are not touched. From a script:

    sys.path.insert(0, 'tools/helpers'); import form_variants
    text = open('src/game/X.cpp').read()
    forms = {'plain': (text.replace(a, b), None), ...}
    for name, diff in form_variants.run('src/game/X.cpp', forms).items():
        print(name, diff)      # {} is a match, a string a compile error

The second value of a form replaces dolphin/gx/GXVert.h for that form. `run`
compares .text by function against the file as it stands; build once afterwards
for data and exception tables.
"""
import concurrent.futures as cf
import difflib
import os
import re
import subprocess
import tempfile

R = tempfile.gettempdir() + '/form_variants/'

def cmdof(path):
    c=subprocess.run(['ninja','-t','commands','build/GNLJ82/'+path[:-4]+'.o'],capture_output=True,text=True).stdout.strip().split('\n')
    return [l for l in c if 'mwcceppc' in l][-1].split(' && ')[0].split(' -MMD -c ')[0]
def text(o):
    d=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','-j','.text',o],capture_output=True,text=True).stdout
    F={};cur=None
    for l in d.split('\n'):
        m=re.match(r'[0-9a-f]+ <(.*)>:',l)
        if m: cur=re.sub(r'\$\d+','',m[1]);F.setdefault(cur,[]);continue
        l=re.sub(r'^\s*[0-9a-f]+:\s*','',l); l=re.sub(r'\b[0-9a-f]+ <.*','',l); l=re.sub(r'\$\d+','$',l)
        if cur and l.strip(): F[cur].append(re.sub(r'@[\w$]*\d+(\+0x\w+)?','@',l))
    return F
def comp(cmd,path,src,hdr,n):
    d=R+str(n); os.makedirs(d+'/h/dolphin/gx',exist_ok=True)
    f=d+'/'+os.path.basename(path); open(f,'w',encoding='utf-8').write(src)
    if hdr: open(d+'/h/dolphin/gx/GXVert.h','w').write(hdr)
    elif os.path.exists(d+'/h/dolphin/gx/GXVert.h'): os.remove(d+'/h/dolphin/gx/GXVert.h')
    o=f[:-4]+'.o'
    if os.path.exists(o): os.remove(o)
    c=cmd.replace(' -i include ',' -i %s/h -i include '%d,1)+' -c %s -o %s'%(f,o)
    r=subprocess.run(c,shell=True,capture_output=True,text=True)
    return (text(o),'') if os.path.exists(o) else (None,(r.stdout+r.stderr)[-600:])
def run(path,variants,show=0,skip=lambda q:False):
    cmd=cmdof(path); base,e=comp(cmd,path,open(path,encoding='utf-8').read(),None,'b'); assert base,e
    out={}
    with cf.ThreadPoolExecutor(4) as ex:
        fu={k:ex.submit(comp,cmd,path,v[0],v[1],i) for i,(k,v) in enumerate(variants.items())}
        for k,f in fu.items():
            r,e=f.result()
            if r is None: out[k]='NC '+re.sub(r'\s+',' ',e)[-200:]; continue
            t={}
            for q in base:
                if skip(q): continue
                x,y=base[q],r.get(q)
                if x!=y: t[q[:34]]=sum(1 for l in difflib.unified_diff(x,y or [],n=0) if l[0] in '+-' )-2
            out[k]=t
    return out
