#!/usr/bin/env python3
"""format_bodies.py FILE...: clang-format the bodies of the functions only
(4-space indent, one statement per line, braces on every if/for/while,
column limit 110, includes not sorted, comments not reflowed). File-scope
tables, struct bodies and comments stay as they are.

It changes no code: the tokens other than braces are the same, and main.dol
stays byte-identical (checked on about 95 files in 0x80140000..0x801D0000 on
12-28). A file that a mkgp2-pc port patch touches would fail that patch's
hunks, so leave those alone. For pieces pasted flush left, see
tools/reindent_flat.py, which keeps short one-line forms.

Calls of a macro that stringifies an argument (`#cond`, as in
OSAlloc_Game.cpp's ASSERTREPORT) are left as written: clang-format would
respace the argument and so change the string in .rodata. Such macros are
found in the file itself and in every header under include/ and src/."""
import os,re,subprocess,sys,tempfile

def stringifying_macros(paths):
    names=set()
    pat=re.compile(r'^\s*#\s*define\s+(\w+)\(([^)]*)\)(.*)$')
    for p in paths:
        try:
            lines=open(p,errors='ignore').read().split('\n')
        except OSError:
            continue
        for i,l in enumerate(lines):
            m=pat.match(l)
            if not m:
                continue
            body=m.group(3); j=i
            while body.endswith('\\') and j+1<len(lines):
                j+=1; body=body[:-1]+' '+lines[j]
            params=[x.strip() for x in m.group(2).split(',') if x.strip()]
            body=body.replace('##',' ')
            if any(re.search(r'#\s*%s\b'%re.escape(q),body) for q in params):
                names.add(m.group(1))
    return names

HEADERS=[os.path.join(d,n) for root in ('include','src') if os.path.isdir(root)
         for d,_,fs in os.walk(root) for n in fs if n.endswith(('.h','.hpp','.inc'))]
GLOBAL_MACROS=stringifying_macros(HEADERS)

def drop_macro_calls(L,ranges,names):
    """Splits the ranges around preprocessor lines and calls to the given macros."""
    call=re.compile(r'\b(%s)\s*\(' % '|'.join(sorted(map(re.escape,names)))) if names else None
    skip=set(); i=0
    while i<len(L):
        if L[i].lstrip().startswith('#'):
            # a preprocessor line and its continuations stay as written
            while i<len(L):
                skip.add(i+1)
                if not L[i].rstrip().endswith('\\'): break
                i+=1
            i+=1
        elif names and call.search(L[i]):
            depth=0; j=i
            while j<len(L):
                depth+=L[j].count('(')-L[j].count(')'); skip.add(j+1)
                if depth<=0: break
                j+=1
            i=j+1
        else:
            i+=1
    out=[]
    for a,b in ranges:
        cur=None
        for n in range(a,b+1):
            if n in skip:
                if cur: out.append((cur,n-1)); cur=None
            elif cur is None:
                cur=n
        if cur: out.append((cur,b))
    return out
CFG = """BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 110
SortIncludes: Never
SortUsingDeclarations: Never
IncludeBlocks: Preserve
AllowShortIfStatementsOnASingleLine: Never
AllowShortBlocksOnASingleLine: Never
AllowShortCaseLabelsOnASingleLine: false
AllowShortFunctionsOnASingleLine: Empty
ReflowComments: false
PointerAlignment: Right
IndentCaseLabels: false
BreakConstructorInitializers: AfterColon
InsertBraces: true
Cpp11BracedListStyle: false
"""
cf=tempfile.NamedTemporaryFile('w',suffix='.yaml',delete=False); cf.write(CFG); cf.close()
for f in sys.argv[1:]:
    L=open(f,errors='ignore').read().split('\n')
    ranges=[];start=None;depth=0;isfn=False;sig='';transparent=0
    incom=False
    for i,l in enumerate(L,1):
        t=re.sub(r'"(\\.|[^"\\])*"','""',l); t=re.sub(r"'(\\.|[^'\\])*'","''",t)
        t=re.sub(r'/\*.*?\*/','',t)
        if incom:
            if '*/' in t: incom=False; t=t.split('*/',1)[1]
            else: continue
        if '/*' in t: incom=True; t=t.split('/*',1)[0]
        t=t.split('//')[0]
        for ch in t:
            if ch=='{':
                if depth==0:
                    head=sig+t.split('{')[0]
                    if re.match(r'\s*(extern\s*""|namespace\b[^()]*$)',head):
                        transparent+=1  # extern "C" { / namespace X {: look inside
                        sig=''
                        continue
                    isfn=')' in head and '=' not in head.split('(')[0]
                    start=i
                depth+=1
            elif ch=='}':
                if depth==0 and transparent:
                    transparent-=1
                    continue
                depth-=1
                if depth==0 and isfn: ranges.append((start,i))
        if depth==0:
            sig = (sig+' '+t) if t.strip() and not t.strip().endswith((';','}')) and not t.strip().startswith('#') else ''
    ranges=drop_macro_calls(L,ranges,GLOBAL_MACROS|stringifying_macros([f]))
    args=['--lines=%d:%d'%r for r in ranges]
    if not args: continue
    out=subprocess.run(['clang-format','--style=file:'+cf.name]+args+[f],capture_output=True,text=True,check=True).stdout
    open(f,'w').write(out); print(f,len(args))
