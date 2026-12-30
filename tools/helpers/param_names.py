#!/usr/bin/env python3
"""Prototypes whose parameter names differ from the definition's.

    python3 -I tools/helpers/param_names.py [--fix] [src/game/X.cpp ...]

Reads the one-line prototypes in src/game and include/game and the
definitions in the files given (all of src/game without files). Lists
"prototype: name [(prototype name, definition name)]"; --fix writes the
definition's names into the prototypes of functions defined once (member
functions and overloads are skipped). Names only: the build cannot change,
but a header change still needs the clean build.
"""
import re,glob,collections
defs={}
proto=collections.defaultdict(list)
sig=re.compile(r'^(?:extern "C" )?(?:static |inline )?[\w\s\*&:]*?\b(\w+)\s*\(([^()]*)\)\s*(;|\{|$)')
def pn(args):
    out=[]
    for a in args.split(','):
        a=a.split('=')[0].strip()
        if not a or a=='void' or a=='...': continue
        m=re.search(r'(\w+)\s*(\[[^\]]*\])*$',a)
        toks=re.findall(r'\w+',a)
        if len(toks)<2 or a.endswith('*'): out.append(None); continue
        out.append(m.group(1) if m else None)
    return out
import sys
list_args=[a for a in sys.argv[1:] if not a.startswith('--')]
mine=set(list_args) if list_args else None
for f in sorted(glob.glob('src/game/**/*.cpp',recursive=True)):
    for i,l in enumerate(open(f,errors='replace').read().split('\n')):
        if l.startswith((' ','\t','#','/','}')): continue
        m=sig.match(l)
        if not m: continue
        if m.group(3)==';': proto[m.group(1)].append((f,i+1,pn(m.group(2))))
        else:
            if mine is None or f in mine: defs[m.group(1)]=(f,i+1,pn(m.group(2)))
for f in sorted(glob.glob('include/game/**/*.h',recursive=True)):
    for i,l in enumerate(open(f,errors='replace').read().split('\n')):
        if l.startswith((" ","\t")): continue
        m=sig.match(l)
        if m and m.group(3)==';': proto[m.group(1)].append((f,i+1,pn(m.group(2))))
if '--fix' not in sys.argv:
  for n,(f,i,ps) in defs.items():
    for pf,pi,pp in proto.get(n,[]):
        if len(pp)!=len(ps): continue
        diff=[(a,b) for a,b in zip(pp,ps) if a and b and a!=b]
        if diff: print(f"{pf}:{pi}: {n} {diff}  (def {f}:{i})")

# --- fix mode
import sys
if '--fix' in sys.argv:
    alldefs=collections.Counter()
    for f in sorted(glob.glob('src/**/*.c*',recursive=True)):
        for l in open(f,errors='replace').read().split('\n'):
            if l.startswith((' ','\t','#','/','}')): continue
            m=sig.match(l)
            if m and m.group(3)!=';': alldefs[m.group(1)]+=1
            m2=re.match(r'^[\w\s\*&]*?\b\w+::(\w+)\s*\(',l)
            if m2: alldefs[m2.group(1)]+=2
    edits=collections.defaultdict(dict)
    for n,(f,i,ps) in defs.items():
        if alldefs[n]!=1: continue
        for pf,pi,pp in proto.get(n,[]):
            if len(pp)!=len(ps): continue
            if any(a and b and a!=b for a,b in zip(pp,ps)):
                edits[pf][pi]=(n,pp,ps)
    for pf,ed in edits.items():
        L=open(pf).read().split('\n')
        for pi,(n,pp,ps) in ed.items():
            l=L[pi-1]; a=l.index(n+'(')+len(n)+1 if n+'(' in l else l.index('(',l.index(n))+1
            b=l.index(')',a)
            args=l[a:b].split(',')
            k=0; out=[]
            for arg in args:
                if not arg.strip() or arg.strip()=='void': out.append(arg); continue
                old=pp[k]; new=ps[k]; k+=1
                if old and new and old!=new:
                    arg=re.sub(r'\b%s\b(?=\s*(\[[^\]]*\])*\s*(=.*)?$)'%re.escape(old),new,arg)
                out.append(arg)
            L[pi-1]=l[:a]+','.join(out)+l[b:]
        open(pf,'w').write('\n'.join(L)); print(len(ed),pf)
