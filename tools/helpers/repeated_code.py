"""Leads for code that is written out where an inline function would do.

    python3 -I tools/helpers/repeated_code.py copies [FILE-PATTERN]
    python3 -I tools/helpers/repeated_code.py blocks [FILE-PATTERN] [LINES [USES [CHARS]]]

copies  functions whose whole body stands written out somewhere else in the
        same file: name, its line, the lines of the copies, the body.
blocks  runs of LINES statements (3) that come back at least USES times (3)
        with CHARS characters or more (60), numbers and strings ignored; the
        most text first.

Only leads: docs/thread_tips.md, "A block written out in several places",
says how to choose the parameters, and main.dol decides.
"""
import bisect, collections, glob, os, re, sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
mode = sys.argv[1] if len(sys.argv) > 1 else ''
rx = re.compile(sys.argv[2] if len(sys.argv) > 2 else '.')
files = [f for f in sorted(glob.glob('src/game/**/*.cpp', recursive=True)) if rx.search(f)]
W, MINC, MINL = ([int(x) for x in sys.argv[3:6]] + [3, 3, 60][len(sys.argv[3:6]):])

fr=re.compile(r'^(?:static |inline |extern "C" |virtual )*([\w:<>\*& ]+?[ \*&])((?:\w+::)*~?\w+)\(([^;{}()]*)\)(?: const)?\s*(?::[^{;]*)?\{\n(.*?)^\}',re.M|re.S)
def nc(t): return re.sub(r'/\*.*?\*/|//[^\n]*',lambda m:'\n'*m.group(0).count('\n') if '\n' in m.group(0) else '',t,flags=re.S)
def norm(l): return re.sub(r'\s+',' ',l.strip()).replace('this->','')

def copies():
    for u in files:
        s=nc(open(u,encoding='latin-1').read()); L=[norm(x) for x in s.split('\n')]; J=[(i,l) for i,l in enumerate(L) if l]
        txt='\n'.join(l for i,l in J); pos=[];p=0
        for i,l in J: pos.append(p); p+=len(l)+1
        for m in fr.finditer(s):
            b=[norm(x) for x in m[4].split('\n') if x.strip()]
            if not 1<=len(b)<=14 or sum(map(len,b))<30 or (len(b)==1 and len(b[0])<45): continue
            if any(re.match(r'(?:const |unsigned )?\w+ \*?\w+;$',x) for x in b[:1]): continue
            ps=[re.search(r'(\w+)(?:\[[^\]]*\])*\s*$',q) for q in m[3].split(',') if q.strip() and q.strip()!='void']; ps=[q[1] for q in ps if q]
            ret=re.fullmatch(r'return (.*);',b[-1])
            core='\n'.join(b[:-1]+([ret[1]] if ret else [b[-1]]))
            if len(core)<30: continue
            seen=set(); out=''
            for tk in re.findall(r'\w+|\s+|[^\w\s]',core):
                if tk in ps:
                    if tk in seen: out+='(?P=%s)'%('p_'+tk)
                    else: seen.add(tk); out+='(?P<p_%s>[^;\\n]{1,60}?)'%tk
                elif tk.isspace(): out+=r'\s+'
                else: out+=re.escape(tk)
            out=re.sub(r'(\(\?P[<=]p_\w+(?:>[^)]*\)|\)))->',r'\1(?:->|\\.)',out)
            try: rx=re.compile(r'(?<![\w.>])'+out)
            except re.error: continue
            l0=s[:m.start()].count('\n'); l1=s[:m.end()].count('\n')
            hits=[]
            for h in rx.finditer(txt):
                i=J[bisect.bisect_right(pos,h.start())-1][0]
                if not l0<=i<=l1: hits.append(i+1)
            if hits: print('%s %s @%d: %s  «%s»'%(u[9:],m[2],l0+1,hits[:6],core.replace('\n',' // ')[:110]))


def blocks():
    out=[]
    for u in files:
        s=open(u,encoding='latin-1').read(); s=re.sub(r'/\*.*?\*/',lambda m:'\n'*m.group(0).count('\n'),s,flags=re.S)
        ls=[]
        for n,l in enumerate(s.split('\n'),1):
            ind=len(l)-len(l.lstrip()); l=re.sub(r'\s+',' ',l.strip()).replace('this->','')
            if not l or l.startswith(('#','extern')): continue
            l=re.sub(r'(?<![\w.])-?(0x[0-9A-Fa-f]+|\d+(\.\d+)?f?)\b','N',l); l=re.sub(r'"[^"]*"','S',l)
            ls.append((n,l,ind))
        F=collections.defaultdict(list)
        for i in range(len(ls)-W+1):
            b=[x[1] for x in ls[i:i+W]]
            if ls[i][2]==0 or any(re.match(r'^[{N\-"S\']|^\}|^(case|return|break|continue|default|else)\b',x) or (not x.endswith((';','{'))) or x.endswith('{') for x in b): continue
            if sum(map(len,b))<MINL or len(set(b))<min(W,2): continue
            if any(re.match(r'^(unsigned |const |static )?\w+ \**\w+(\[\w*\])?;$',x) for x in b): continue
            F['\n'.join(b)].append((i,ls[i][0]))
        seen=set()
        for k,v in sorted(F.items(),key=lambda t:-len(t[1])):
            w=[]
            for x in v:
                if not w or x[0]-w[-1][0]>=W: w.append(x)
            if len(w)>=MINC and not any(x[0]+j in seen for x in w for j in range(W)):
                for x in w: seen.update(range(x[0],x[0]+W))
                out.append((len(k)*(len(w)-1),len(w),u[9:],[x[1] for x in w][:4],k.replace('\n',' // ')[:170]))
    out.sort(reverse=True)
    for o in out:
        print(*o[1:])


if mode not in ('copies', 'blocks'):
    sys.exit(__doc__)
globals()[mode]()
