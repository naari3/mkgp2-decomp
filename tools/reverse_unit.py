#!/usr/bin/env python3
"""Reverse the order of a unit's emitted functions.

    python3 -I tools/reverse_unit.py SRC OUT

`-inline deferred` generates a file's functions last definition first, so a
unit whose .text order is "users first, leaf operations last" may be a
deferred file written leaf operations first. To test that: add
`-inline deferred` to the unit in configure.py, run this tool, and compare.
If the dol still matches, try calling the real functions where the unit has
hand copies of them (`X_Inline`, `XLocal`): with the leaves defined first
the compiler inlines the calls by itself (MathLib.c, docs/thread_tips.md).

Output: every top-level item that is not an emitted function (includes,
typedefs, declarations, `static` and `inline` functions) in the original
order, then the emitted function definitions in reverse order. Comments in
front of an item stay with it. The tool does not understand `extern "C" {`
blocks or `#if` around functions; use it on flat C-style files.
"""
import sys,re
s=open(sys.argv[1]).read()
items=[];i=0;n=len(s);start=0;depth=0
# tokenise top level: split at ';' or matching '}' at depth 0, respecting comments/strings/preprocessor lines
def skip_ws_comments(i):
    return i
out=[];cur=start
i=0
while i<n:
    c=s[i]
    if s.startswith('/*',i):
        j=s.index('*/',i)+2; i=j; continue
    if s.startswith('//',i):
        j=s.find('\n',i); i=n if j<0 else j+1; continue
    if c=='"' or c=="'":
        j=i+1
        while s[j]!=c:
            if s[j]=='\\': j+=1
            j+=1
        i=j+1; continue
    if c=='#' and depth==0 and (i==0 or s[i-1]=='\n'):
        j=i
        while True:
            k=s.find('\n',j)
            if k<0: k=n-1
            if s[k-1]=='\\': j=k+1; continue
            break
        # flush pending text before as part of this item group
        items.append(('pp',s[cur:k+1])); cur=k+1; i=k+1; continue
    if c=='{': depth+=1
    elif c=='}':
        depth-=1
        if depth==0:
            # function body or struct/enum def (followed by ; maybe)
            j=i+1
            m=re.match(r'[ \t]*[A-Za-z_0-9 \*,\[\]]*;',s[j:])
            txt_end=j+(m.end() if m and '\n' not in m.group(0) else 0)
            if txt_end<n and s[txt_end]=='\n': txt_end+=1
            items.append(('blk',s[cur:txt_end])); cur=txt_end; i=txt_end; continue
    elif c==';' and depth==0:
        j=i+1
        if j<n and s[j]=='\n': j+=1
        items.append(('decl',s[cur:j])); cur=j; i=j; continue
    i+=1
if s[cur:].strip(): items.append(('tail',s[cur:]))
head=[];fns=[]
for kind,t in items:
    code=re.sub(r'/\*.*?\*/','',t,flags=re.S).strip()
    isfn = kind=='blk' and re.match(r'^(?!static\b|typedef\b|struct\b|enum\b|union\b|extern "C"|inline\b)[A-Za-z_][\w \*\n]*\([^;{]*\)\s*\{',code) is not None
    (fns if isfn else head).append(t)
open(sys.argv[2],'w').write(''.join(head)+'\n'+''.join(reversed(fns)))
print(len(head),'head items',len(fns),'functions')
