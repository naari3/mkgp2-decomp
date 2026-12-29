#!/usr/bin/env python3
"""List statement runs that src/game repeats, with objects and numbers
abstracted ($ a name, # a number), the most repeated first.

    python3 -I tools/helpers/repeated_statements.py <run length 1..8> <rows>

prints: count, number of files, the run, two places. Unlike
repeated_code.py (exact blocks) this finds the same step written for
different objects. sweep_inline.py puts a call in every such place.
"""
import re,glob,collections,sys
N=int(sys.argv[1]); H=collections.defaultdict(list)
for f in sorted(glob.glob('src/game/**/*.cpp',recursive=True)):
    if re.search('clFlow|card2|flow_course|clHidaka|DbgMenu|clTestMode',f): continue
    s=re.sub(r'/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m.group()),open(f,errors='replace').read(),flags=re.S)
    L=[(s.count('\n',0,m.start())+1,m.group().strip()) for m in re.finditer(r'[^;{}]+[;{}]|[{}]',s)]
    L=[(a+len(re.match(r'\s*',b).group()),re.sub(r'\s+',' ',b)) for a,b in L]
    for i in range(len(L)-N+1):
        w=' '.join(b for _,b in L[i:i+N])
        if L[i][1] in '{}' or 'case ' in w or 'break' in w or 'default' in w: continue
        if w.count('{')!=w.count('}') or len(w)<45: continue
        # abstract objects: first ident of a->b chains and numbers
        d={}
        def r(m):
            return d.setdefault(m.group(1),'$%d'%len(d))+m.group(2)
        k=re.sub(r'\b([a-z]\w*)\b(->|\.|\b(?!\())',r,w)
        k=re.sub(r'\b\d[\w.]*','#',k)
        k=re.sub(r'\$\d+(?=\b)',lambda m:m.group(),k)
        # members kept: need original; use separate key keeping members
        k2=re.sub(r'(?<![\w>.])([a-z]\w*)(?=->|\.|\b(?!\())',lambda m:d.get(m.group(1),'$'),w); k2=re.sub(r'(?<![\w])\d[\w.]*','#',k2)
        H[k2].append((f.replace('src/game/',''),L[i][0]))
o=[(len(v),k,v) for k,v in H.items() if len(v)>=4 and re.search(r'->|\.',k)]
o.sort(key=lambda x:-x[0]*min(len(x[1]),160))
for n,k,v in o[:int(sys.argv[2])]: print(n,len(set(a for a,_ in v)),k[:200],v[0],v[1] if len(v)>1 else '')
