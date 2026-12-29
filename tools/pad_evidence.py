#!/usr/bin/env python3
"""Evidence for the padding members (pad09[3], pad_1FC[8]) of src/game: does
any code reach their bytes other than by name?

    python3 -I tools/pad_evidence.py          # every pad: struct, offset, size,
                                             # ALIGN (needed before a byte or
                                             # short), raw-offset hits
    python3 -I tools/pad_evidence.py --casts  # also every pointer cast to or
                                             # from a struct that has pads
                                             # (clang AST, host_check flags)

Raw-offset hits are lines in files that name the struct and use the pad's
offset next to a pointer cast or `+ 0x`. The game matches byte for byte, so
code that reaches a pad in the original is in the source: by name, by an
offset, through a cast to another view, or by a whole-struct copy or clear.
Findings of 12-29 in docs/open_work.md ("Unknown bytes").
"""
import re, subprocess, sys, os, glob
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, 'tools')

def pads():
    global res
    out=subprocess.run(['python3','-I','tools/oddity_census.py','--list','pad_members'],capture_output=True,text=True).stdout.splitlines()
    files=[f for f in glob.glob('src/**/*.c*',recursive=True)+glob.glob('include/**/*.h',recursive=True)]
    texts={f:open(f,errors='replace').read() for f in files}
    res=[]
    for l in out:
        m=re.match(r'(\S+?):(\d+): (.*)',l)
        if not m: continue
        f,ln,code=m.group(1),int(m.group(2)),m.group(3)
        lines=open(f,errors='replace').read().split('\n')
        nm=re.search(r'\b((?:pad|gap)_?([0-9A-Fa-f]{1,4}))\b(?:\s*\[([^\]]*)\])?',code)
        name,off,sz=nm.group(1),int(nm.group(2),16),nm.group(3)
        try: size=eval(sz) if sz else None
        except: size=None
        if size is None and not sz:
            t=code.split()[0]
            size={'int':4,'unsigned':4,'float':4,'char':1,'short':2}.get(t,4) if 'short' not in code else 2
            if 'char' in code: size=1
        # enclosing struct
        depth=0;sname=None
        for i in range(ln-2,-1,-1):
            s=lines[i]
            depth+=s.count('}')-s.count('{')
            if depth<0:
                mm=re.search(r'\b(?:struct|class|union)\s+(\w+)',s) or re.search(r'\b(?:struct|class|union)\s+(\w+)',lines[i-1] if i else '')
                sname=mm.group(1) if mm else '?'
                break
        # next member
        nxt=''
        for j in range(ln,len(lines)):
            s=re.sub(r'/\*.*?\*/','',lines[j]).strip()
            if s and not s.startswith('//') and not s.startswith('*'):
                nxt=s;break
        small = size is not None and size<=3 and re.match(r'(unsigned |signed )?(char|short|bool|u8|s8|u16|s16|GXColor)\b',nxt)
        # evidence: offset literal in files mentioning struct
        hits=[]
        if sname and sname!='?':
            pats=[re.compile(r'(?<![\w])0x0*%X\b'%o,re.I) for o in ([off] if size is None else range(off,off+max(size,1)))]
            for ff,t in texts.items():
                if not re.search(r'\b%s\b'%sname,t): continue
                for k,line in enumerate(t.split('\n')):
                    if '/*' in line and re.sub(r'/\*.*?\*/','',line)==line: pass
                    code_only=re.sub(r'/\*.*?\*/','',line)
                    if re.search(r'\(\s*(unsigned )?(char|u8|s8|int|u32|short|u16|float|void)\s*\*\s*\)|\+\s*0x',code_only) and any(p.search(code_only) for p in pats):
                        hits.append('%s:%d'%(ff,k+1))
        res.append((f,ln,sname,name,off,size,'ALIGN' if small else '',hits))
def report():
    for r in res:
        print('%s:%d\t%s.%s\t0x%X\t%s\t%s\t%s'%(r[0],r[1],r[2],r[3],r[4],r[5],r[6],' '.join(r[7][:4])))

castre=re.compile(r"(CStyleCastExpr|CXXReinterpretCastExpr|CXXStaticCastExpr|ImplicitCastExpr) 0x\w+ <([^>]*)> '([^']*)'(?::'[^']*')? <(BitCast|NoOp|IntegralToPointer)>")
def run(path):
    cmd=["clang","-target",cc.TARGET]+list(cc.base_flags(path))+["-include",cc.COMPAT]
    cmd+=["-x","c++","-std=gnu++98"] if cc.is_cxx(path,cc.TARGET) else ["-x","c","-std=gnu99"]
    cmd+=["-fsyntax-only","-Xclang","-ast-dump","-fno-color-diagnostics"]
    p=subprocess.Popen(cmd+[path],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True,errors='replace')
    out=[];curfile=None;curline=0;pending=None
    for l in p.stdout:
        for m in re.finditer(r'<?((?:[\w./+-]+\.(?:c|cpp|h|hpp|inc)):(\d+)|line:(\d+))',l):
            if m.group(2): curfile=m.group(1).split(':')[0]; curline=int(m.group(2))
            elif m.group(3): curline=int(m.group(3))
        if pending:
            mm=re.search(r"'([^']*)'",l)
            if mm:
                src=mm.group(1)
                d,loc=pending
                for s in structs:
                    pat=r'\b%s\b'%s
                    if (re.search(pat,src) and not re.search(pat,d)) or (re.search(pat,d) and not re.search(pat,src)):
                        if '*' in src and '*' in d:
                            out.append('%s\t%s:%d\t%s <- %s'%(path,loc[0],loc[1],d,src))
                        break
            pending=None
        m=castre.search(l)
        if m:
            mm=re.match(r'<?((?:[\w./+-]+\.(?:c|cpp|h|hpp|inc)):(\d+)|line:(\d+))',m.group(2))
            if mm and mm.group(2): curfile=mm.group(1).split(':')[0]; curline=int(mm.group(2))
            elif mm and mm.group(3): curline=int(mm.group(3))
        if m and m.group(1)!='ImplicitCastExpr':
            pending=(m.group(3),(curfile,curline))
    p.wait()
    return out


def casts(structs):
    import host_check as h
    global cc
    cc = h.load_census(h.pc_checkout(False))
    globals()['structs'] = structs
    units = [u for u in h.all_units() if u.startswith('src/game/')]
    with ThreadPoolExecutor(16) as ex:
        return sorted(set(x for r in ex.map(run, units) for x in r))


if __name__ == '__main__':
    pads()
    report()
    if '--casts' in sys.argv:
        structs = set(r[2] for r in res if r[2] and re.match(r'^\w+$', r[2]))
        print('\n'.join(casts(structs)))
