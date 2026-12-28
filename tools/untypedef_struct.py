#!/usr/bin/env python3
"""untypedef_struct.py FILE...: typedef struct [X] { ... } X;  ->  struct X { ... };
(C++ needs no typedef; the mangled names stay the same)."""
import sys,re
for f in sys.argv[1:]:
    s=open(f,errors='ignore').read(); out=[]; i=0; n=0
    pat=re.compile(r'^typedef (struct|union) ?(\w*)\s*\{',re.M)
    pos=0
    while True:
        m=pat.search(s,pos)
        if not m: out.append(s[pos:]); break
        # find matching brace
        j=m.end()-1; depth=0; k=j
        while k<len(s):
            c=s[k]
            if c=='{': depth+=1
            elif c=='}':
                depth-=1
                if depth==0: break
            k+=1
        tail=re.match(r'\}\s*(\w+)\s*;',s[k:])
        if not tail or (m.group(2) and m.group(2)!=tail.group(1)):
            out.append(s[pos:m.end()]); pos=m.end(); continue
        name=tail.group(1)
        out.append(s[pos:m.start()])
        out.append('%s %s {'%(m.group(1),name)+s[m.end():k]+'};')
        pos=k+tail.end(); n+=1
    if n:
        open(f,'w').write(''.join(out)); print(f,n)
