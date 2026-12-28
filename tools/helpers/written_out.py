"""Find small void functions whose body is also written out in other places.

    python3 -I tools/helpers/written_out.py [NAME,NAME...]           list the places
    python3 -I tools/helpers/written_out.py [NAME,NAME...] --apply   call the function there

A `static`/`inline` void function in a header is looked for in all of src/game, one in a
.cpp only in that file. The parameters may stand for any expression, so read the hits: a
helper named for one type (SetPos on a Sprite) also matches unrelated structs. --apply
replaces one place at a time, builds, and keeps it only where main.dol stays the same; it
needs a tree whose main.dol is already right. A place that does not match is usually the
size limit on inlining (docs/thread_tips.md). Functions with loops, returns or locals are
skipped.
"""
import sys,glob,re,os,subprocess,hashlib
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))+'/'
TOK=re.compile(r'"(?:\\.|[^"\\])*"|[A-Za-z_]\w*|\d[\w.]*|->|\+\+|--|[-+*/&|<>=!]=|&&|\|\||\S')
def nocom(s): return re.sub(r'/\*.*?\*/|//[^\n]*',lambda m:re.sub(r'[^\n]',' ',m[0]),s,flags=re.S)
helpers=[]
def scan(p):
    s=nocom(open(p,errors='replace').read())
    for m in re.finditer(r'(?m)^(?:static inline|static|inline) void (\w+)\(([^()]*)\)\s*\{\n(.*?)^\}\n',s,re.S):
        name,ps,body=m[1],m[2],m[3]
        if re.search(r'\breturn\b|\bfor\b|\bwhile\b',body): continue
        if re.search(r'(?m)^\s+(?:struct |const |unsigned )*(?!return|else)\w+ \**\w+(?: = [^;]*)?;',body): continue
        par=[re.search(r'(\w+)\s*(?:\[.*\])?$',x.strip())[1] for x in ps.split(',')] if ps.strip() not in('','void') else []
        if body.count(';')<2 or not par: continue
        t=TOK.findall(body); seen={}; out=[]
        for k,x in enumerate(t):
            if x in par:
                if x in seen: out.append(r'(?P=%s)'%x)
                else: seen[x]=1; out.append(r'(?P<%s>&?[A-Za-z_][\w.\->\[\]]*?|-?[\d.]+f?|[A-Z_]+\d*)'%x)
            else: out.append(re.escape(x))
        if set(par)!=set(seen): continue
        helpers.append((name,par,re.compile(r'(?m)^(?P<ind_> +)'+r'\s*'.join(out)+r'\n'),p,(m.start(),m.end())))
DOL=R+'build/GNLJ82/main.dol'
def sha(): return hashlib.sha1(open(DOL,'rb').read()).hexdigest()
def same(want):
    r=subprocess.run(['ninja','build/GNLJ82/main.dol'],cwd=R,capture_output=True)
    return r.returncode==0 and sha()==want
def inside(c,m,n):
    """the hit is the function's own body"""
    return re.search(r'\b%s\([^)]*\)\s*\{\n\s*$'%n,c[:m.start()])
def call(s,m,n,par,hp):
    t=s[:m.start()]+m['ind_']+'%s(%s);\n'%(n,', '.join(m[x] for x in par))+s[m.end():]
    if hp.endswith('.h'):
        i='#include "%s"'%hp.split('/include/')[1]
        if i not in t: q=re.search(r'(?m)^#include "game/[^\n]*\n',t); t=t[:q.start()]+i+'\n'+t[q.start():]
    return t
if __name__=='__main__':
    args=[a for a in sys.argv[1:] if a!='--apply']; apply='--apply' in sys.argv
    src=sorted(glob.glob(R+'src/game/**/*.cpp',recursive=True))
    for p in glob.glob(R+'include/game/**/*.h',recursive=True)+src: scan(p)
    names=args[0].split(',') if args else None
    H=sorted((h for h in helpers if not names or h[0] in names),key=lambda h:-len(h[2].pattern))
    if apply:
        want=open(R+'config/GNLJ82/build.sha1').read().split()[0]
        if not same(want): sys.exit('main.dol does not match to begin with')
    for p in src:
        if os.path.getsize(p)>900000: continue
        for n,par,rg,hp,sp in H:
            if hp.endswith('.cpp') and hp!=p: continue
            k=0
            while 1:
                s=open(p).read(); c=nocom(s); L=[m for m in rg.finditer(c) if not inside(c,m,n)]
                if k>=len(L): break
                m=L[k]; res=''; k+=1
                if apply:
                    if s[m.start():m.end()]!=c[m.start():m.end()]: res='comment inside, left'
                    else:
                        open(p,'w').write(call(s,m,n,par,hp))
                        if same(want): res='replaced'; k-=1
                        else: open(p,'w').write(s); res='does not match'
                print(p[len(R)+4:],c[:m.start()].count('\n')+1,n,[m[x] for x in par],res,flush=True)
    if apply: print('main.dol',same(want))
