#!/usr/bin/env python3
"""List prototypes in the owner headers (include/game/*.h written by
tools/owner_header.py from the callers' own declarations) whose parameter
types differ from the one definition in src/game.

  python3 -I tools/proto_mismatch.py

Prints `header function [(header type, definition type), ...] | file`.
`void *` on either side is not reported. A hit is a lead, not a bug: the
header may keep a caller's type on purpose (an int where the definition takes
unsigned char changes the caller's code; `Vec` by value is the MWCC
struct-argument form, see docs/notes/port_abi.md). Fix only what stays
byte-identical, and run host_check on every includer.
"""
import re,os,glob,sys
src={}
for p in glob.glob('src/game/**/*.c*',recursive=True):
    try: s=open(p,errors='replace').read()
    except: continue
    for m in re.finditer(r'^(?:extern "C" )?([A-Za-z_][\w \*]*?)\b(\w+)\s*\(([^;{)]*)\)\s*\{',s,re.M):
        src.setdefault(m.group(2),[]).append((p,m.group(1).strip(),m.group(3)))
def norm(params):
    out=[]
    for a in params.split(','):
        a=a.strip()
        if a in ('','void'): continue
        a=re.sub(r'\b(const|volatile|struct|signed)\b','',a)
        a=re.sub(r'\s+',' ',a).strip()
        a=re.sub(r'\s*\[\s*\w*\s*\]','*',a)
        toks=re.findall(r'[A-Za-z_]\w*|\*',a)
        if len(toks)>=2 and toks[-1]!='*' and toks[-1] not in ('int','char','float','short','long','double','unsigned'): toks=toks[:-1]
        out.append(' '.join(toks))
    return out
for h in glob.glob('include/game/*.h'):
    s=open(h,errors='replace').read()
    if 'owner_header.py' not in s: continue
    for m in re.finditer(r'^([A-Za-z_][\w \*]*?)\b(\w+)\s*\(([^;{)]*)\);',s,re.M):
        n=m.group(2)
        if n not in src or len(src[n])!=1: continue
        p,ret,par=src[n][0]
        a,b=norm(m.group(3)),norm(par)
        if a!=b and len(a)==len(b):
            diff=[(x,y) for x,y in zip(a,b) if x!=y and x!='void *' and y!='void *']
            if diff: print(h,n,diff,'|',p)
