import re,sys
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from split import chunks,is_func
src=open(sys.argv[1]).read()
cs=chunks(src)
fi=[k for k,c in enumerate(cs) if is_func(c)]
first=fi[0]
stop=[k for k in fi if re.search(sys.argv[3],cs[k])][0]
# group functions with preceding pragma chunks
groups=[];hoist=[];pend=[]
for k in range(first,stop):
    c=cs[k]; s=c.strip()
    if s.startswith('#pragma use_lmw_stmw') or s.startswith('#pragma auto_inline'):
        pend.append(c); continue
    if is_func(c):
        groups.append(pend+[c]); pend=[]
    else:
        hoist.extend(pend); pend=[]; hoist.append(c)
# pend before stop belongs to stop function
out=cs[:first]+hoist+['#pragma defer_codegen on']
for g in reversed(groups): out.extend(g)
out.append('#pragma defer_codegen off')
out.extend(pend)
out.extend(cs[stop:])
open(sys.argv[2],'w').write('\n'.join(out)+'\n')
print(len(groups),'reversed;',len(hoist),'hoisted')
