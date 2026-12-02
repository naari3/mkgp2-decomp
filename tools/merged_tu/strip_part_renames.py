"""strip_part_renames.py FILE N [N...]  (run from the repo root)
For each part N of a merged TU, drop the _pN suffix of every identifier in the
sections that use it (value from tools/extab_user_renames.json when the rename
maps to another name). Identical struct copies are then defined once; a name
that still clashes gets its suffix back, at its original sites only. The part
is kept only if main.dol still matches (after renumbering @N literal renames
if needed); otherwise the file is restored. See docs/notes/merged_tu_renames.md.
"""
import re,sys,subprocess
import os, tempfile
S = tempfile.gettempdir() + '/merged_tu_'
HERE = os.path.dirname(os.path.abspath(__file__))
f=sys.argv[1]; obj='build/GNLJ82/'+f.rsplit('.',1)[0]+'.o'
parts=[int(x) for x in sys.argv[2:]]
J='tools/extab_user_renames.json'
L=open(J,newline='').read().split('\n')
s=L.index('  "%s": {'%f); e=s+1
while not L[e].startswith('  }'): e+=1
jm={}
for l in L[s+1:e]:
    m=re.match(r'\s*"([^"]+)": "([^"]+)"',l)
    if m: jm[m.group(1)]=m.group(2)
ident=re.compile(r'[A-Za-z_]\w*$')
def sections(t):
    idx=[0]+[m.start() for m in re.finditer(r'^/\* ==== ',t,re.M)]+[len(t)]
    out=[]
    for a,b in zip(idx[:-1],idx[1:]):
        if a==b: continue
        out.append((t[a:t.index('\n',a)] if a else '@START',a,b))
    return out
def ranges(t,keys):
    return [(a,b) for k,a,b in sections(t) if k in keys]
def compile_err():
    r=subprocess.run(['ninja',obj],capture_output=True,text=True)
    o=r.stdout+r.stderr
    if r.returncode==0: return None
    m=re.search(r'#\s+(\d+): .*\n#\s+Error:.*\n#\s+(.*)',o)
    if not m: return ('?',0)
    return (m.group(2),int(m.group(1)))
def body(t,i):
    j=t.index('{',i); d=0
    for k in range(j,len(t)):
        if t[k]=='{': d+=1
        elif t[k]=='}':
            d-=1
            if d==0: return j,k+1
def norm(x): return re.sub(r'\s+',' ',x).strip()
def find_defs(t,name):
    return [m.start() for m in re.finditer(r'\b(struct|class|union|enum)\s+%s\b[^;{()]*\{'%re.escape(name),t)]
def subin(t,rs,fn):
    out=[];p=0
    for a,b in rs:
        out.append(t[p:a]); out.append(fn(t[a:b])); p=b
    out.append(t[p:]); return ''.join(out)
for n in parts:
    t0=open(f,newline='').read()
    pat=re.compile(r'\b(\w+?)_p%d\b'%n)
    keys={k for k,a,b in sections(t0) if pat.search(t0[a:b])}
    if not keys: print(n,'nopart'); continue
    stripped=[]
    for a,b in ranges(t0,keys):
        for m in pat.finditer(t0[a:b]):
            if m.group(1) not in stripped: stripped.append(m.group(1))
    resuf=set(); dedup=[]; status='?'
    def rep(m):
        if m.group(1) in resuf: return m.group(0)
        v=jm.get(m.group(0))
        if v and ident.match(v): return v
        return m.group(1)
    def dodedup(t,name):
        ds=find_defs(t,name)
        if len(ds)>=2:
            j1,k1=body(t,ds[0]); j2,k2=body(t,ds[1])
            if norm(t[j1:k1])==norm(t[j2:k2]):
                d2=ds[1]; ls=t.rfind('\n',0,d2)+1; end=t.index(';',k2)+1
                if t[end:end+1]=='\n': end+=1
                return t[:ls]+t[end:],True
        return t,False
    def gen():
        t=subin(t0,ranges(t0,keys),lambda x: pat.sub(rep,x))
        for d in dedup: t,_=dodedup(t,d)
        return t
    t=gen()
    for it in range(80):
        open(f,'w',newline='').write(t)
        err=compile_err()
        if err is None: status='compiled'; break
        msg,line=err
        q=re.search(r"'([A-Za-z_]\w*)",msg)
        name=q.group(1) if q else None
        lines=t.split('\n')
        if name is None or name not in stripped or name in resuf:
            ctx=' '.join(lines[max(0,line-3):line]) if line else ''
            cands=[x for x in re.findall(r'[A-Za-z_]\w*',ctx) if x in stripped and x not in resuf]
            l0=[x for x in re.findall(r'[A-Za-z_]\w*',lines[line-1] if line else '') if x in cands]
            if l0: cands=l0+cands
            if not cands: status='err:'+msg[:60]+' @'+str(line); break
            name=cands[0]
        if 'redefined' in msg and name not in dedup:
            t2,okd=dodedup(t,name)
            if okd: dedup.append(name); t=t2; continue
        if name in resuf: status='loop:'+name; break
        resuf.add(name)
        t=gen()
    else: status='iter'
    ok=False
    if status=='compiled':
        r=subprocess.run(['sh','-c','rm -f build/GNLJ82/main.dol; ninja 2>&1 | grep -o "main.dol: [A-Z]*" | tail -1'],capture_output=True,text=True).stdout
        ok='main.dol: OK' in r
        if not ok:
            open(S+'u_old.c','w',newline='').write(t0); open(S+'u_new.c','w',newline='').write(t)
            jb=open('tools/extab_user_renames.json',newline='').read()
            subprocess.run(['python3','-I',os.path.join(HERE,'renumber_literal_renames.py'),f,S+'u_old.c',S+'u_new.c'],capture_output=True)
            r=subprocess.run(['sh','-c','rm -f build/GNLJ82/main.dol; ninja 2>&1 | grep -o "main.dol: [A-Z]*" | tail -1'],capture_output=True,text=True).stdout
            ok='main.dol: OK' in r
            if not ok: open('tools/extab_user_renames.json','w',newline='').write(jb); status='mismatch'
    print(n,'OK' if ok else status,'kept:',sorted(resuf),flush=True)
    if not ok: open(f,'w',newline='').write(t0)
