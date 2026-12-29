#!/usr/bin/env python3
"""Replace a repeated piece of code by a call, file by file, keeping what
leaves main.dol identical.

A module for one-off scripts, run from the repository root with a built tree:

    import sys; sys.path.insert(0, 'tools/helpers')
    from sweep_inline import *
    # add the inline to its header first, then
    sweep(r"(\\w+)->a \\+= ([^;]+);\\n\\s+if \\(...", r"Float_StepUp(&\\1->a, \\2);",
          '#include "game/FloatStep.h"\\n')

sweep() tries all places of a file at once, then one by one, adds the
include where a call stays, and prints what was kept and refused. A refusal
can be a compile error (a missing include): look before believing it.
"""
import glob, re, subprocess, time

SHA1 = 'ea30f3b1'  # the start of main.dol's (config/GNLJ82/build.sha1)


def rd(path):
    return open(path, encoding='utf-8', newline='').read()


def wr(path, text):
    open(path, 'w', encoding='utf-8', newline='').write(text)


def sh(command):
    r = subprocess.run(command, shell=True, capture_output=True)
    return (r.stdout + r.stderr).decode('utf-8', 'replace')


def ok():
    """Build; true when nothing failed to compile and main.dol is identical."""
    out = sh('ninja -k0 2>&1')
    return 'Error:' not in out and sh('sha1sum build/GNLJ82/main.dol').startswith(SHA1)


def addinc(f,line):
    e=rd(f)
    if line in e: return
    b=re.search(r'^[ ]*\}',e,re.M); b=b.start() if b else len(e); j=[m.end() for m in re.finditer(r'^#include "[^\n]*\n',e,re.M) if m.end()<=b] or [e.index('#include')]; j=j[-1]; wr(f,e[:j]+line+e[j:])
def sweep(pat,rep,line,files=None,budget=105):
    """try all sites of a file at once, then one by one"""
    t0=time.time(); P=re.compile(pat); T=F=0
    for f in files or sorted(glob.glob('src/game/**/*.cpp',recursive=True)):
        if re.search('clFlow|card2|flow_course',f): continue
        o0=rd(f)
        if not P.search(o0): continue
        if time.time()-t0>budget: print('LEFT',f); continue
        addinc(f,line); o=rd(f); n=len(P.findall(o))
        wr(f,P.sub(rep,o))
        if ok(): print('all',n,f,flush=True); T+=n; continue
        wr(f,o); hit=0
        if n>1:
            for m in list(P.finditer(o))[::-1]:
                k=rd(f); wr(f,k[:m.start()]+(rep(m) if callable(rep) else m.expand(rep))+k[m.end():]); q=ok(); hit+=q
                if not q: wr(f,k)
        print(hit,'/',n,f,flush=True); T+=hit; F+=n-hit
        if not hit: wr(f,o0)
    print('total',T,'kept',F,'refused',ok())
