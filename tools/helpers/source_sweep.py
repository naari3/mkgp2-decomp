"""Mechanical clean-ups of src/game/*.cpp that are kept only when the object stays identical.

    python3 -I tools/helpers/source_sweep.py MODE --count [pattern]
    python3 -I tools/helpers/source_sweep.py MODE pattern[,pattern...]

A pattern is a regular expression for the path; `.` takes every file. MODE:

  decl      `T v; ... v = expr;` in one block becomes `T v = expr;`, and an
            `int i;` only used by for loops moves into them. Not with a goto
            below (clang rejects a jump past an initialised local).
  compound  `a = b + a;` becomes `a += b;` (also - * / & | ^)
  struct    `struct T *p` becomes `T *p`
  get       `p.get()->f()` of an auto_ptr becomes `p->f()`
  once      a temporary with a throwaway name (`s`, `v`, `in`, ...) used once,
            in the next statement, is written there. Read the result: a line
            can lose its symmetry with its neighbours.
  alias     `T *p = global;` / `= &object;` that only renames a variable goes.
            Read the result: a short name can be the better text.

Each place is tried alone, outside the tree, and kept when the sections of the
object stay the same byte for byte. Relocations are not compared: build and
compare main.dol afterwards, and run tools/host_check.py. Files are edited in
place. Stops after about 80 s: run it again for the files marked LATE. What a
sweep leaves is there for the register order.
"""
import glob, os, re, shutil, struct, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
TMP=tempfile.mkdtemp(prefix='sweep_')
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
def D(d,tag):
    """type, size and bytes of the sections that end up in memory"""
    sh=struct.unpack('>I',d[32:36])[0]; n=struct.unpack('>H',d[48:50])[0]
    S=[struct.unpack('>10I',d[sh+40*i:sh+40*i+40]) for i in range(n)]
    return [(s[1],s[5],d[s[4]:s[4]+s[5]] if s[1]==1 else b'') for s in S if s[2]&2]
def blank(s): return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',lambda m:''.join(c if c=='\n' else ' ' for c in m.group(0)),s,flags=re.S)
DECL=re.compile(r"^([ \t]+)((?:const |struct |unsigned |signed )*[A-Za-z_][\w:]*(?:<[\w:, ]+>)?) ?(\*{0,2}) ?(\w+)((?:, \*?\w+)*);[ \t]*(/\*[^\n]*\*/)?[ \t]*\n",re.M)
KW={'return','goto','delete','else','break','continue','typedef','using','case','extern','static','throw','new'}
def decl_find(s):
    b=blank(s); out=[]
    for m in DECL.finditer(b):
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
            top=m.end()
            if dep>0:
                # all uses inside one inner block: the declaration can move there
                p=f; k=0
                while True:
                    p-=1
                    if b[p]=='}': k+=1
                    elif b[p]=='{':
                        if k==0: break
                        k-=1
                z=p; k=0
                while True:
                    if b[z]=='{': k+=1
                    elif b[z]=='}':
                        k-=1
                        if k==0: break
                    z+=1
                if u[-1]<z and b[p-2:p]!='= ': dep=0; top=p
            if b[ls:f].strip()=='' and dep==0 and re.match(r'%s = [^=]'%nm,b[f:]):
                # previous statement must be ended (no brace-less if)
                pv=b[:ls].rstrip()
                if pv[-1] not in ';{}': continue
                # no goto/case labels between
                if re.search(r'\bcase\b|\bdefault\b|\n\w+:',b[top:f]): continue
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
def decl_apply(s,c):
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
LV=r'[A-Za-z_][\w]*(?:(?:->|\.)\w+|\[[^\[\]\n;=]*\])*'
SUM=re.compile(r'(?<=[;{}\s(])(%s) = ([^;=]+?);'%LV)
OP={'+':'+=','-':'-=','*':'*=','/':'/=','&':'&=','|':'|=','^':'^='}
def top(e):
    d=0; r=[]
    for i,c in enumerate(e):
        if c in '([': d+=1
        elif c in ')]': d-=1
        elif d==0 and c in '+-*/&|^%<>?:' : 
            if e[i-1:i+1]=='->' or e[i:i+2]=='->': continue
            if c in '+-*&' and (i==0 or re.search(r'[=(+\-*/&|^,<>?:]\s*$',e[:i])): continue
            r.append((i,c))
    return r
def forms(l,e):
    t=top(e)
    if not t or any(c in '<>?:%' for _,c in t) or e.count('||') or e.count('&&'): return []
    q=lambda x:re.sub(r'\s+',' ',x.strip())
    ops=[c for _,c in t]; o=[]
    lead=e[:t[0][0]]; last=e[t[-1][0]+1:]
    if q(lead)==l:
        c=ops[0]; rest=e[t[0][0]+1:].strip()
        if c in '+-' :
            if all(x not in '&|^' for x in ops):
                if len([x for x in ops if x in '+-'])==1: o.append('%s %s %s;'%(l,OP[c],rest))
        elif c in '*/' and len(ops)==1: o.append('%s %s %s;'%(l,OP[c],rest))
        elif c in '&|^' and len(ops)==1: o.append('%s %s %s;'%(l,OP[c],rest))
    if q(last)==l:
        c=ops[-1]; rest=e[:t[-1][0]].strip()
        if c=='+' and all(x not in '&|^' for x in ops): o.append('%s += %s;'%(l,rest))
        elif c in '*&|^' and len(ops)==1: o.append('%s %s %s;'%(l,OP[c],rest))
    return o
def compound_find(s):
    b=blank(s)
    return [(m.start(),m.end(),f) for m in SUM.finditer(b) if b[m.start():m.end()]==s[m.start():m.end()] for f in forms(m.group(1),m.group(2))]
ONCE=re.compile(r"^([ \t]+)((?:const |struct |unsigned )*[A-Za-z_][\w:]*(?:<\w+>)? ?\*?) ?(?:const )?(\w+) = ([^;\n{]+);[ \t]*\n",re.M)
NM=re.compile(r'^(\w{1,2}|tmp\w*|temp\w*|val\d*|ptr\d*|self\d*|mgr|obj)$')
def once_find(s):
    b=blank(s); o=[]
    for m in ONCE.finditer(b):
        if m.group(2).split()[0] in('return','else','goto','static','extern','typedef','case') or not NM.match(m.group(3)): continue
        if s[m.start():m.end()]!=b[m.start():m.end()] : continue
        d=0;e=m.end()
        while e<len(b):
            if b[e]=='{': d+=1
            elif b[e]=='}':
                d-=1
                if d<0: break
            e+=1
        u=[x for x in re.finditer(r'(?<![\w.>])%s\b'%m.group(3),b[m.end():e])]
        if len(u)!=1: continue
        x=u[0]; y=m.end()+x.end(); x=m.end()+x.start()
        if b[y:y+2]=='++' or b[x-2:x]=='++' or b[x-1]=='&' or re.match(r' [-+*/|&^]?= ',b[y:]): continue
        # the use is in the next statement
        nxt=b[m.end():x]
        if ';' in nxt or '}' in nxt or nxt.count('{'): continue
        if re.search(r'\b(for|while) \(',nxt): continue
        ex=m.group(4)
        ex=re.sub(r'\s+',' ',ex.strip())
        if re.match(r'^(x|y|z|w|xx|yy|zz|xy|[abd][xyz]|[xyz]\d|[abn]|s\d|k\d|i\d|id|nx|ny|nz|x\w|y\w|z\w|\wx|\wy|\wz)$',m.group(3)): continue
        if ex.startswith('(') : continue
        if ex[0]=='&':
            if b[y:y+2]=='->' and re.match(r'^&[\w>.\-\[\]]+$',ex): o.append((m.start(),m.end(),x,y+2,ex[1:]+'.'))
            continue
        d=0; binop=False
        for i,c in enumerate(ex):
            if c in '([': d+=1
            elif c in ')]': d-=1
            elif d==0 and c==' ' and i+2<len(ex) and ex[i+1] in '+-*/%&|<>=?^': binop=True
        bare=b[:x].rstrip()[-1] in '(,=' and b[y:].lstrip()[0] in '),;'
        if binop and not bare: continue
        o.append((m.start(),m.end(),x,y,ex))
    return o
ALIAS=re.compile(r"^([ \t]+)((?:const |struct |unsigned )*[A-Za-z_]\w*) ?([*&])(?: ?const )?(\w+) = (&?)([A-Za-z_]\w*);[^\n]*\n",re.M)
def alias_find(s):
    J=[]
    for m in ALIAS.finditer(s):
        if m.group(6) in('NULL','this','nullptr'): continue
        # scope: to closing brace of the block
        d=0;e=m.end()
        while e<len(s):
            if s[e]=='{': d+=1
            elif s[e]=='}':
                d-=1
                if d<0: break
            e+=1
        b=s[m.end():e]; p=m.group(4); y=m.group(6); amp=m.group(5)=='&'
        if re.search(r'\b%s\b *(=[^=]|\+\+|--|[-+]=)|(\+\+|--)%s\b|[\w\]] *\*+ ?%s\b *[;=]|\b%s\b *;.*//'%(p,p,p,p),re.sub(r'\*%s\b'%p,'@',b)) : continue
        ref=m.group(3)=='&'
        def sub(b):
            if ref: return re.sub(r'(?<![\w.>])%s\b'%p,y,b)
            if amp:
                b=re.sub(r'(?<![\w.>])%s->'%p,y+'.',b); b=re.sub(r'\(\*%s\)'%p,y,b); b=re.sub(r'(?<=[=(,+\-*/<>!&|] )\*%s\b|(?<=[(!])\*%s\b'%(p,p),y,b)
                return re.sub(r'(?<![\w.>])%s\b(?!\[)'%p,'&'+y,b)
            return re.sub(r'(?<![\w.>])%s\b'%p,y,b)
        J.append((m,s[:m.start()]+sub(b)+s[e:]))
    return J
def edits(mode,s):
    """(key, new text) for every place, last one first"""
    if mode=='decl':
        return [((c[4],c[0].group(2),s[max(0,s.rfind('\n}\n',0,c[0].start())):][:120]),decl_apply(s,c)) for c in decl_find(s)]
    if mode=='alias':
        return [((m.group(0),s[max(0,s.rfind('\n}\n',0,m.start())):][:120]),t) for m,t in reversed(alias_find(s))]
    if mode=='compound': L=[(a,z,f) for a,z,f in compound_find(s)]
    elif mode=='struct': L=[(m.start(),m.end(),'') for m in re.finditer(r'\bstruct (?=[A-Za-z_]\w* ?[*&])',blank(s))]
    elif mode=='get': L=[(m.start(),m.end(),'') for m in re.finditer(r'\.get\(\)(?=->)',blank(s))]
    elif mode=='once':
        L=[]
        for a,z,x,y,e in once_find(s):
            t=s[z:x]+e; ls=(s[:a]+t).rfind('\n')+1
            if len((s[:a]+t)[ls:]+s[y:s.index('\n',y)])<=118: L.append((a,y,t))
    else: sys.exit(__doc__)
    return [((s[a:z],f,s.count('\n',a)),s[:a]+f+s[z:]) for a,z,f in reversed(L)]
def main():
    if len(sys.argv)<3: sys.exit(__doc__)
    mode=sys.argv[1]; count=sys.argv[2]=='--count'; pat=(sys.argv[3:] or ['.'])[0] if count else sys.argv[2]
    U=[u for u in sorted(cmds) if any(re.search(p,u) for p in pat.split(','))]
    rd=lambda u:open(u,encoding='latin-1',newline='').read()
    if count:
        C=sorted(((len(edits(mode,rd(u))),u) for u in U),reverse=True)
        print(sum(n for n,_ in C)); print('\n'.join('%4d %s'%c for c in C if c[0])); return
    T0=time.time()
    def do(u):
        s=o=rd(u); t=u.replace('/','_'); n=0; tried=set(); base=None; late=''
        while 1:
            c=next(((k,x) for k,x in edits(mode,s) if k not in tried),None)
            if c is None: break
            if time.time()-T0>80: late='LATE'; break
            tried.add(c[0])
            if base is None: base=D(comp(u,s,t),t)
            r=comp(u,c[1],t)
            if r and D(r,t)==base: s=c[1]; n+=1
        if s!=o: open(u,'w',encoding='latin-1',newline='').write(s)
        return u,n,len(tried),late
    with ThreadPoolExecutor(3) as ex:
        a=b=0
        for r in ex.map(do,U):
            a+=r[1]; b+=r[2]
            if r[1] or r[3]: print(*r)
        print('kept',a,'of',b)
try: main()
finally: shutil.rmtree(TMP,ignore_errors=True)
