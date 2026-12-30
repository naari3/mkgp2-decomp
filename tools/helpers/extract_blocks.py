#!/usr/bin/env python3
"""Try every block of a long function as a function of its own.

    extract_blocks.py find FILE FUNCTION [MIN LINES]
    extract_blocks.py apply FILE LINE NAME ["comment"]

`find` takes each brace body, each if / for / while with its body and each
case body of FUNCTION (`Item_Kumo_Active`, `clFlowCup::Update`) that does not
return or jump out, puts it into an inline helper in front of the function
(a member, declared in the class, when FUNCTION is one), and prints the
blocks whose object code stays the same: line range, first line, parameters.
It writes nothing.

`apply` writes one of them: LINE is the first line `find` printed. Parameters
that `find` passes by reference go by value, and a loop counter becomes a
local, where that matches too; a member is also declared in the header after
FUNCTION. Apply blocks of one file from the bottom up, or run `find` again.

What it cannot judge: whether the block is one step with a meaning. Leave a
block written out when it would need a loop counter or a scratch variable by
reference. Every block matches on its own; several together can use up the
inlining budget, so apply them one by one, then build.
"""
import re, sys, os, glob, difflib, tempfile, subprocess
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import simplify

def norm(b):
    b = re.sub(r'\n+\S+\.o:\s+file format.*', '', b)
    b = re.sub(r'^\s*[0-9a-f]+:', '', b, flags=re.M)
    return re.sub(r'\b[0-9a-f]+ <.*?>|<.*?>', '', b).split('\n')

def compare(path, variants):
    """number of differing lines of each text against the file (None: does not compile)"""
    cmd = simplify.command(path)
    def build(text):
        with tempfile.TemporaryDirectory() as t:
            b = simplify.build(cmd, path, text, t)
        return None if b is None else norm(b)
    base = build(open(path, encoding='latin-1').read())
    def one(text):
        b = build(text)
        if b is None: return None
        return sum(1 for l in difflib.unified_diff(base, b, n=0, lineterm='') if l[0] in '+-')
    with ThreadPoolExecutor(8) as x:
        return list(x.map(one, variants))

def blocks(L):
    """(first,last) line ranges of brace bodies and case bodies"""
    ind=lambda l:len(l)-len(l.lstrip())
    for i,l in enumerate(L):
        t=l.rstrip()
        if t.endswith('{') and t.strip() and not re.match(r'\s*(switch)\b',t):
            for j in range(i+1,len(L)):
                if L[j].strip() and ind(L[j])<=ind(l) and L[j].lstrip().startswith('}'):
                    if re.match(r'\s*case\b',t):
                        k=j-1
                        if L[k].strip()=='break;': k-=1
                        yield i+1,k,i
                    else: yield i+1,j-1,i
                    break
            if re.match(r'\s*(if|for|while)\b',t) and ind(l)>=4:
                j2=j
                while L[j2].lstrip().startswith('} else'):
                    j2=next((k for k in range(j2+1,len(L)) if L[k].strip() and ind(L[k])==ind(l) and L[k].lstrip().startswith("}")),0)
                    if not j2: break
                if not j2: continue
                yield i,j2,i
        elif re.match(r'\s*(case\b.*|default):$',t):
            j=i+1
            while ind(L[j])>ind(l) or not L[j].strip(): j+=1
            k=j-1
            if k<=i: continue
            if L[k].strip()=='break;': k-=1
            yield i+1,k,i
def leaks(B):
    st=[]
    for l in B:
        t=l.strip()
        if re.search(r'\breturn\b|\bgoto\b',t): return True
        if re.match(r'(case\b|default:)',t) and 'S' not in [x for x in st if x in 'SL'][-1:]: return True
        if re.search(r'\bbreak;',t) and not any(x in 'SL' for x in st): return True
        if re.search(r'\bcontinue;',t) and 'L' not in st: return True
        for c in t:
            if c=='}' and st: st.pop()
            if c=='{': st.append('S' if t.startswith('switch') else 'L' if re.match(r'(for|while|do)\b',t) else 'B')
    return False
D=re.compile(r'^(\s+)((?:const |static |unsigned |signed |struct )*\w+(?:<[^>]*>)?)\s+([\*&]*)(\w+)((?:\[[^\]]*\])*)\s*(=.*|\(.*\))?;\s*(/\*.*)?$')
def run(p,fn,mn=5):
    s=open(p,encoding='latin-1').read()
    m=re.search(r'^(?:[A-Za-z][^\n;=]*)?\b%s\(([^;{]*?)\)[^;{]*\{\n'%re.escape(fn),s,re.M)
    A=m.end(); Z=s.index('\n}\n',A)+1; T=s.rfind('\n\n',0,m.start())+2
    L=s[A:Z].split('\n')[:-1]; pars=[x.strip() for x in m[1].split(',') if x.strip()]
    seen=set(); C=[]
    for a,b,h in blocks(L):
        if b-a+1<mn or (a,b) in seen or b-a+1>len(L)*0.8: continue
        seen.add((a,b)); B=L[a:b+1]
        if leaks(B): continue
        txt='\n'.join(B); P=[];R=[];mv=[]
        for x in pars:
            n=re.search(r'(\w+)(\[[^\]]*\])*$',x)[1]
            if re.search(r'\b%s\b'%n,txt): P.append(x); R.append(n)
        rest='\n'.join(L[:a]+L[b+1:]); got=set()
        for i in range(a-1,-1,-1):
            d=D.match(L[i])
            if not d or d[2] in('return','else','case','goto') or d[4] in got: continue
            if not re.search(r'(?<![\w.>])%s\b'%d[4],txt): continue
            if any(D.match(x) and D.match(x)[4]==d[4] and len(D.match(x)[1])<=len(B[0])-len(B[0].lstrip()) for x in B): continue
            got.add(d[4])
            if not d[6] and len(re.findall(r'(?<![\w.>])%s\b'%d[4],rest))==1: mv.append((i,L[i])); continue
            ty=d[2].replace('static ',''); 
            P.append('%s %s(&%s)%s'%(ty,d[3],d[4],d[5]) if d[5] else '%s %s&%s'%(ty,d[3].replace('&',''),d[4])); R.append(d[4])
        hd='static inline void Block(%s) {\n'%', '.join(P)
        dr={i for i,_ in mv}
        new=[l for i,l in enumerate(L[:a]) if i not in dr]+[re.match(' *',B[0])[0]+'Block(%s);'%', '.join(R)]+L[b+1:]
        # loop variables of the block that the function declares are passed by reference
        out=s[:T]+hd+'\n'.join(x for _,x in mv)+('\n' if mv else '')+txt+'\n}\n\n'+s[T:A]+'\n'.join(new)+'\n'+s[Z:]
        C.append(('%d-%d (%d) %s | %s'%(s[:A].count('\n')+a+1,s[:A].count('\n')+b+1,b-a+1,L[h].strip()[:50],', '.join(P)[:110]),out))
    return C
def variants(p,fn,line,name,cm):
    s=open(p,encoding='latin-1').read(); C=run(p,fn,3)
    base=s
    K=[(l,o) for l,o in C if l.startswith('%d-'%line)]
    if not K: print('NOBLOCK',p,line,fn); return 0
    lab,o=K[-1]
    h=re.search(r'^static inline void Block\((.*?)\) \{\n(.*?\n)\}\n\n',o,re.M|re.S); ps=[x for x in re.split(r', (?![^(]*\))',h[1]) if x]; body=h[2]
    call=re.search(r'^( *)Block\((.*)\);$',o,re.M); args=re.split(r', ',call[2]) if call[2] else []
    refs=[i for i,x in enumerate(ps) if '&' in x and '(&' not in x]
    loc=[i for i in refs if ps[i].startswith('int ') and re.search(r'for \(%s = '%args[i],body) and not re.search(r'\b%s\b'%args[i],body[:body.index('for (%s = '%args[i])])]
    def mk(val,lo):
        P=[];A=[];pre=''
        for i,(x,a) in enumerate(zip(ps,args)):
            if i in lo: pre+='    int %s;\n'%a; continue
            P.append(x.replace('&','') if i in val else x); A.append(a)
        lines=(body).split('\n')[:-1]
        md=[l for l in lines if D.match(l) and len(l)-len(l.lstrip())==4 and not (len(body.split('\n')[-2])-len(body.split('\n')[-2].lstrip())==4)]
        rest=[l for l in lines if l not in md] if md else lines
        n=min(len(l)-len(l.lstrip()) for l in rest if l.strip())-4
        b=pre+''.join(l+'\n' for l in md)+''.join((l[n:] if l.strip() else l)+'\n' for l in rest)
        H='%sstatic inline void %s(%s) {\n%s}\n\n'%('/* %s */\n'%cm if cm else '',name,', '.join(P),b)
        x=o[:h.start()]+H+o[h.end():]
        return re.sub(r'^( *)Block\(.*\);$',lambda m:m[1]+'%s(%s);'%(name,', '.join(A)),x,count=1,flags=re.M)
    V=[]; rs=set(refs)
    for lo in ([set(loc)] if loc else [])+[set()]:
        r=rs-lo; V+= [(r,lo)]+[(r-{i},lo) for i in r]+[(set(),lo)]
    seen=[]; L=[]
    for v in V:
        if v not in seen: seen.append(v); L.append((str(v),mk(*v)))
    return L
KIND={}
for f in glob.glob('include/game/**/*.h*',recursive=True):
    for m in re.finditer(r'^(?:typedef )?(struct|class) (\w+)\b[^;{]*\{',open(f,encoding='latin-1').read(),re.M): KIND[m[2]]=m[1]
def hdr(cls,fn,p):
    for f in [p]+glob.glob('include/game/**/*.h*',recursive=True):
        t=open(f,encoding='latin-1').read()
        m=re.search(r'^(?:typedef )?(?:class|struct) %s\b[^;{]*\{'%cls,t,re.M)
        if m:
            e=t.index('\n}',m.end()); d=[x for x in re.finditer(r'^( +)[^\n/]*(?<!\w)%s\([^\n]*;[^\n]*\n'%re.escape(fn),t,re.M) if m.end()<x.start()<e]
            if d: return f,d[0].end(),d[0].group(1)

def owner(s, line):
    """the function that holds a line: (class or None, name)"""
    L = s.split('\n')
    for k in range(line - 1, -1, -1):
        m = re.match(r'^(?:[A-Za-z][^;=]*?\b)??(?:(\w+)::)?(~?\w+)\([^;]*$', L[k])
        if m: return m[1], m[2]

def as_member(path, cls, fn, name, out):
    """(text to compile, text of the .cpp, header, new header text) of a static helper turned into a member"""
    f, pos, _ = hdr(cls, fn, path)
    t = open(f, encoding='latin-1').read()
    par = re.search(r'static inline void %s\((.*?)\) \{\n' % name, out)[1]
    out = out.replace('static inline void %s(' % name, 'inline void %s::%s(' % (cls, name))
    d = '    void %s(%s);\n' % (name, par)
    if f == path:
        out = out[:pos] + d + out[pos:]
        return out, out, None, None
    fwd = ''.join('%s %s;\n' % (KIND[z], z) for z in sorted(set(re.findall(r'\b[A-Za-z]\w+\b', d))) if z in KIND)
    new = t[:pos] + d + t[pos:]
    return fwd + new + out, out, f, new

def main():
    what, path = sys.argv[1:3]
    s = open(path, encoding='latin-1').read()
    if what == 'find':
        fn = sys.argv[3]; cls = fn.split('::')[0] if '::' in fn else None
        C = run(path, fn, int(sys.argv[4]) if len(sys.argv) > 4 else 5)
        T = [as_member(path, cls, fn.split('::')[1], 'Block', o)[0] if cls else o for _, o in C]
        for (label, _), n in zip(C, compare(path, T)):
            if n == 0: print(label)
        return
    line, name = int(sys.argv[3]), sys.argv[4]
    cls, fn = owner(s, line)
    V = variants(path, cls + '::' + fn if cls else fn, line, name, sys.argv[5] if len(sys.argv) > 5 else '')
    if not V: return
    V = [as_member(path, cls, fn, name, o) if cls else (o, o, None, None) for _, o in V]
    R = compare(path, [v[0] for v in V])
    if 0 not in R: print('no form matches:', R); return
    _, out, h, new = V[R.index(0)]
    open(path, 'w', encoding='latin-1').write(out)
    if h: open(h, 'w', encoding='latin-1').write(new)
    print('written', name)

if __name__ == '__main__':
    main()
