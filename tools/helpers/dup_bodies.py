"""Finds helper functions of src/game and include/game whose bodies are the same
but for the names of their locals and parameters.

    python3 -I tools/helpers/dup_bodies.py same|other [count] [min tokens] [ratio]

same: pairs in one file, other: pairs in two files. At least one of the pair is
static or inline (the target has no second copy of its own). See
docs/thread_tips.md, "A second copy of a helper usually is not needed".
"""
import re,glob,difflib,sys
COUNT = int(sys.argv[2]) if len(sys.argv) > 2 else 60
MIN = int(sys.argv[3]) if len(sys.argv) > 3 else 30
RATIO = float(sys.argv[4]) if len(sys.argv) > 4 else .88
KW=set('if else for while do switch case break return continue int float unsigned char short long void bool const static struct'.split())
F=[]
for f in glob.glob('src/game/**/*.cpp',recursive=True)+glob.glob('src/game/**/*.c',recursive=True)+glob.glob('include/game/**/*.h',recursive=True):
    s=open(f,encoding='utf-8',errors='replace').read()
    s2=re.sub(r'/\*.*?\*/|//[^\n]*',lambda m:re.sub(r'[^\n]',' ',m.group(0)),s,flags=re.S)
    for m in re.finditer(r'^(static |inline |extern "C" )*[\w:\*&<> ]+?([\w:~]+)\(([^;{}]*)\)( const)?\s*\{\n(.*?)^\}',s2,re.S|re.M):
        t=re.findall(r'[\w.]+f?\b|->|[^\w\s]',re.sub(r'\bthis->|\bself->','',m.group(5))); t=[x for x in t if x not in '{}']
        mp={};o=[]
        for i,x in enumerate(t):
            if re.match(r'[A-Za-z_]',x) and '.' not in x and x not in KW and not(i+1<len(t) and t[i+1]=='(') and not(i and t[i-1] in('->','.')): x=mp.setdefault(x,'v%d'%len(mp))
            elif '.' in x and re.match(r'[A-Za-z_]',x):
                h,r=x.split('.',1); x=mp.setdefault(h,'v%d'%len(mp))+'.'+r
            o.append(x)
        if len(o)>=MIN: F.append((m.group(2),o,s2.count('\n',0,m.start())+1,m.group(0).startswith(('static','inline')),f))
out=[]
F.sort(key=lambda x:len(x[1]))
from collections import Counter
C=[Counter(x[1]) for x in F]
for i,a in enumerate(F):
    for j in range(i-1,-1,-1):
        b=F[j]
        if len(b[1])<.85*len(a[1]): break
        if a[4]!=b[4] and sys.argv[1]=='same': continue
        if a[4]==b[4] and sys.argv[1]!='same': continue
        if not(a[3] or b[3]): continue
        if sum((C[i]&C[j]).values())*2<RATIO*(len(a[1])+len(b[1])): continue
        r=difflib.SequenceMatcher(None,a[1],b[1],autojunk=False).ratio()
        if r>=RATIO: out.append((r*r*min(len(a[1]),300),round(r,2),a[4][4:],a[0],a[2],b[4][4:] if a[4]!=b[4] else '',b[0],b[2],len(a[1])))
for o in sorted(out,reverse=True)[:COUNT]: print(*o[1:])
