"""Declare locals where they get their first value, when the object stays identical.

    python3 -I tools/helpers/decl_at_use.py --count
    python3 -I tools/helpers/decl_at_use.py src/game/a.cpp,src/game/b.cpp

`T v; ... v = expr;` in one block becomes `T v = expr;`, and an `int i;` that is
only used by for loops moves into them. Each declaration is tried alone, outside
the tree, and kept when every function of the object has the same code apart
from relocated words; build and compare main.dol afterwards. Declarations with a
goto below them are left alone (clang rejects a jump past an initialised local).
Files are edited in place. Stops after about 80 s: run it again for the files
marked LATE. Locals that stay at the top are there for the register order.
"""
import glob, os, re, shutil, struct, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
TMP=tempfile.mkdtemp(prefix='decl_')
cmds={}
for l in subprocess.run(['ninja','-t','commands'],capture_output=True,text=True).stdout.splitlines():
    m=re.search(r'-c (src/game/\S+\.cpp)',l)
    if m: cmds[m.group(1)]=l.split(' && ')[0]
def comp(u,text,tag):
    d=TMP+'/'+tag; shutil.rmtree(d,ignore_errors=True); os.makedirs(d)
    p=d+'/'+os.path.basename(u); open(p,'w',encoding='latin-1',newline='').write(text)
    c=cmds[u].replace('-c '+u,'-c '+p); c=re.sub(r'-o build/GNLJ82/src/\S+','-o '+d,c).replace(' -MMD','')
    c=c.replace(' -i include ',' -i '+os.path.dirname(u)+' -i include ',1)
    subprocess.run(c,shell=True,capture_output=True)
    o=p[:-4]+'.o'
    r=open(o,'rb').read() if os.path.exists(o) else None
    shutil.rmtree(d,ignore_errors=True); return r
def secs(p):
    d=open(p,'rb').read(); sh=struct.unpack('>I',d[32:36])[0]; n=struct.unpack('>H',d[48:50])[0]
    S=[struct.unpack('>10I',d[sh+40*i:sh+40*i+40]) for i in range(n)]; rel={}
    for s in S:
        if s[1]==4:
            for k in range(s[4],s[4]+s[5],12): rel.setdefault(s[7],set()).add(struct.unpack('>I',d[k:k+4])[0]&~3)
    st0=S[struct.unpack('>H',d[50:52])[0]]; o={}; nm=lambda s:d[st0[4]+s[0]:d.index(b'\0',st0[4]+s[0])].decode()
    for s in S:
        if s[1]==2:
            st=S[s[6]]
            for k in range(s[4],s[4]+s[5],16):
                a,v,z,i,_,x=struct.unpack('>IIIBBH',d[k:k+16])
                if i&15==2 and 0<x<n:
                    b=S[x][4]+v; r=rel.get(x,()); o[d[st[4]+a:d.index(b'\0',st[4]+a)].decode('latin1')]=[d[b+q:b+q+4] if (v+q) not in r else b'R' for q in range(0,z,4)]
    return o,b''.join(d[s[4]:s[4]+s[5]] for s in S if nm(s)=='.sdata2')
def D(r,tag):
    p=TMP+'/%s.o'%tag; open(p,'wb').write(r); O=secs(p)[0]; os.remove(p)
    return {k:v for k,v in O.items() if '@' not in k}
def blank(s): return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',lambda m:''.join(c if c=='\n' else ' ' for c in m.group(0)),s,flags=re.S)
P=re.compile(r"^([ \t]+)((?:const |struct |unsigned |signed )*[A-Za-z_][\w:]*(?:<[\w:, ]+>)?) ?(\*{0,2}) ?(\w+)((?:, \*?\w+)*);[ \t]*(/\*[^\n]*\*/)?[ \t]*\n",re.M)
KW={'return','goto','delete','else','break','continue','typedef','using','case','extern','static','throw','new'}
def find(s):
    b=blank(s); out=[]
    for m in P.finditer(b):
        if m.group(2).split()[0] in KW or m.group(2) in KW: continue
        ol=s[m.start():m.end()]
        if '/*' in ol and not re.search(r'/\* *(sp|r\d|f\d|0x)[^*]*\*/',ol): continue
        names=[x.strip() for x in (m.group(4)+m.group(5)).split(',')]
        d=0;e=m.end()
        # must be in a function: enclosing block opened after ')' or a control keyword
        q=m.start();dd=0
        while q>0:
            q-=1
            if b[q]=='}': dd+=1
            elif b[q]=='{':
                if dd==0: break
                dd-=1
        h=b[max(0,q-200):q].rstrip()
        if not (h.endswith(')') or h.endswith('else') or h.endswith('do') or h.endswith('const') or h.endswith('{') or h.endswith(';') or h.endswith('}') or h.endswith(':')): continue
        while e<len(b):
            if b[e]=='{': d+=1
            elif b[e]=='}':
                d-=1
                if d<0: break
            e+=1
        if re.search(r'\bgoto\b',b[m.end():e]): continue
        for raw in names:
            star=m.group(3) if raw==names[0] else ('*' if raw.startswith('*') else ''); nm=raw.lstrip('*')
            if m.group(3) and raw!=names[0] and not raw.startswith('*'): star=''
            body=b[m.end():e]; u=[x.start()+m.end() for x in re.finditer(r'(?<![\w.>])%s\b'%nm,body)]
            if not u: continue
            f=u[0]; dep=0; ok=True
            for c in b[m.end():f]:
                if c=='{': dep+=1
                elif c=='}': dep-=1
            ls=b.rfind('\n',0,f)+1
            if b[ls:f].strip()=='' and dep==0 and re.match(r'%s = [^=]'%nm,b[f:]):
                # previous statement must be ended (no brace-less if)
                pv=b[:ls].rstrip()
                if pv[-1] not in ';{}': continue
                # no goto/case labels between
                if re.search(r'\bcase\b|\bdefault\b|\n\w+:',b[m.end():f]): continue
                stm=b[f:b.index(';',f)]
                if re.search(r'= \w+ = |\b%s\b.*\b%s\b'%(nm,nm),stm): continue
                ins=(f,'%s %s'%(m.group(2),star))
                out.append((m,names,raw,[ins],nm))
            else:
                fl=[x for x in u if re.search(r'for \($',b[max(0,x-5):x]) and re.match(r'%s = '%nm,b[x:])]
                if not fl or fl[0]!=u[0]: continue
                # every use inside the for loops
                rng=[]
                for x in fl:
                    p=b.index('(',x-5); dd=0;y=p
                    while True:
                        if b[y]=='(': dd+=1
                        elif b[y]==')':
                            dd-=1
                            if dd==0: break
                        y+=1
                    z=y+1
                    while b[z] in ' \n\t': z+=1
                    if b[z]=='{':
                        dd=0
                        while True:
                            if b[z]=='{': dd+=1
                            elif b[z]=='}':
                                dd-=1
                                if dd==0: break
                            z+=1
                    else:
                        if re.match(r'(for|if|while|do|switch)\b',b[z:]): z=-1
                        else: z=b.index(';',z)
                    rng.append((x,z))
                if any(z<0 for x,z in rng): continue
                if all(any(x<=w<=z for x,z in rng) for w in u):
                    # nested loops of the same variable not split
                    top=[]
                    for x,z in rng:
                        if not top or x>top[-1][1]: top.append((x,z))
                    out.append((m,names,raw,[(x,'%s %s'%(m.group(2),star)) for x,z in top],nm))
    return out
def make(s,c):
    m,names,raw,ins,nm=c
    for x,t in sorted(ins,reverse=True):
        if s[max(0,x-5):x]!='for (':
            e=s.index(';',x); ls=s.rfind('\n',0,x)+1; ind=x-ls; q=s[x:e].split('\n')
            q=[q[0]]+[(' '*len(t)+l if len(l)-len(l.lstrip(' '))>ind+4 else l) for l in q[1:]]
            s=s[:x]+t+'\n'.join(q)+s[e:]
        else: s=s[:x]+t+s[x:]
    rest=[n for n in names if n!=raw]
    a,z=m.start(),m.end()
    if not rest:
        if s[z:z+1]=='\n' and re.search(r'\{[ \t]*\n$',s[:a]): z+=1
        return s[:a]+s[z:]
    first=rest[0]
    if raw==names[0]: 
        st=''
        if m.group(3) and not first.startswith('*'): st=''
        rest[0]=first
    else: st=m.group(3)
    return s[:a]+'%s%s %s%s;'%(m.group(1),m.group(2),st,', '.join(rest))+s[s.index(';',a)+1:]
if sys.argv[1]=='--count':
    n=0;C={}
    for u in sorted(cmds):
        k=len(find(open(u,encoding='latin-1',newline='').read())); n+=k; C[u]=k
    print(n,len([1 for v in C.values() if v])); print(sorted(((v,k[9:-4]) for k,v in C.items() if v),reverse=True)[:60]); sys.exit()
T0=time.time()
def do(u):
    s=open(u,encoding='latin-1',newline='').read(); o=s; t=u.replace('/','_'); b=D(comp(u,s,'d'+t),'d'+t); n=0; tried=set(); late=0
    while 1:
        L=[c for c in find(s)]
        c=None
        for x in L:
            key=(x[4],s[max(0,s.rfind('\n}\n',0,x[0].start())):][:120],x[0].group(2))
            if key not in tried: c=x; tried.add(key); break
        if c is None: break
        if time.time()-T0>80: late=1; break
        t2=make(s,c); r=comp(u,t2,'d'+t)
        if r and D(r,'d'+t)==b: s=t2; n+=1
    if s!=o: open(u,'w',encoding='latin-1',newline='').write(s)
    return u,n,len(tried),'LATE' if late else ''
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(do,sys.argv[1].split(',')): print(*r)
