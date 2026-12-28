#!/usr/bin/env python3
"""format_bodies.py FILE...: clang-format the bodies of the functions only
(4-space indent, one statement per line, braces on every if/for/while,
column limit 110, includes not sorted, comments not reflowed). File-scope
tables, struct bodies and comments stay as they are.

It changes no code: the tokens other than braces are the same, and main.dol
stays byte-identical (checked on about 30 files in 0x80140000..0x801D0000 on
12-28). A file that a mkgp2-pc port patch touches would fail that patch's
hunks, so leave those alone. For pieces pasted flush left, see
tools/reindent_flat.py, which keeps short one-line forms."""
import re,subprocess,sys,tempfile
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
    args=['--lines=%d:%d'%r for r in ranges]
    if not args: continue
    out=subprocess.run(['clang-format','--style=file:'+cf.name]+args+[f],capture_output=True,text=True,check=True).stdout
    open(f,'w').write(out); print(f,len(args))
