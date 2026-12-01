import re,sys
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from split import chunks,is_func
src=open(sys.argv[1]).read()
cs=chunks(src)
first=min(k for k,c in enumerate(cs) if is_func(c))
st={'use_lmw_stmw':[False],'auto_inline':[True]}
saved=[]
top=[];funcs=[]
for k,c in enumerate(cs):
    s=c.strip()
    if s.startswith('#pragma') and k>=first:
        m=re.match(r'#pragma\s+(\w+)\s*(\w+)?',s)
        name,arg=m.group(1),m.group(2)
        if name=='push': saved.append({a:list(b) for a,b in st.items()}); continue
        if name=='pop': st=saved.pop(); continue
        if name in st:
            if arg=='reset':
                if len(st[name])>1: st[name].pop()
            else: st[name].append(arg=='on')
            continue
        if name in ('defer_codegen',): continue
        if name=='section': top.append(c); continue
        top.append(c); continue
    if s.startswith('#pragma use_lmw_stmw') and k<first:
        st['use_lmw_stmw'].append(s.endswith('on')) if not s.endswith('reset') else st['use_lmw_stmw'].pop()
        continue
    if k>=first and is_func(c):
        funcs.append((c,st['use_lmw_stmw'][-1],st['auto_inline'][-1]))
    else:
        top.append(c)
out=list(top)
protos=[]
for c,lmw,ai in funcs:
    body=re.sub(r'/\*.*?\*/','',c,flags=re.S)
    body='\n'.join(l for l in body.split('\n') if not l.strip().startswith('//')).strip()
    if body.startswith('extern "C"'):
        sig=body[:body.index('{')].strip()
        protos.append(sig+';')
out.append('\n'.join(protos))
for c,lmw,ai in reversed(funcs):
    out.append('#pragma use_lmw_stmw %s\n#pragma auto_inline %s\n%s'%('on' if lmw else 'off','on' if ai else 'off',c))
open(sys.argv[2],'w').write('\n'.join(out)+'\n')
print(len(funcs))
