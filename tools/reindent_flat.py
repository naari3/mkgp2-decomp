#!/usr/bin/env python3
"""reindent_flat.py FILE: clang-format only the functions and struct/union/enum
bodies that are mostly flush left; keeps the file's function brace style.

For merged pieces that were written with no indentation at all. Formatting
changes no code, but check the PC port patches (port/patches in mkgp2-pc):
a patched file's hunks no longer apply after it. Run it until it prints
"none" (removing empty extern "C" blocks moves the line numbers)."""
import re,sys,subprocess,os
CFG = '''BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 0
SortIncludes: Never
IndentCaseLabels: false
PointerAlignment: Right
AllowShortIfStatementsOnASingleLine: WithoutElse
AllowShortBlocksOnASingleLine: Always
AllowShortCaseLabelsOnASingleLine: true
AllowShortLoopsOnASingleLine: true
AllowShortFunctionsOnASingleLine: All
AlignTrailingComments: false
AlignConsecutiveMacros: None
AlignOperands: DontAlign
AlignAfterOpenBracket: DontAlign
ReflowComments: false
MaxEmptyLinesToKeep: 2
SpacesBeforeTrailingComments: 1
'''
import tempfile
p=sys.argv[1]; cfg=CFG
L=open(p).read().split('\n')
ranges=[]; own=att=0; i=0
def flat_body(a,b):
    body=[l for l in L[a:b] if l.strip() and not l.lstrip().startswith(('#','}','/*','*','//'))]
    flat=[l for l in body if not l[0].isspace()]
    return len(body)>=1 and len(flat)*2>len(body)
while i<len(L):
    l=L[i]
    isfunc=re.match(r'^[A-Za-z_].*\)\s*(\[\w+\])*\s*(const\s*)?(throw\(\))?\s*\{?\s*$',l) and not l.endswith(';') and not l.startswith(('if','for','while','switch','else','#')) and not re.match(r'extern\s*"C"\s*\{',l)
    isagg=re.match(r'^(typedef\s+)?(struct|union|enum|class)\b[^;]*\{\s*$',l)
    if isfunc or isagg:
        j=i if l.rstrip().endswith('{') else i+1
        if j<len(L) and (L[j].strip()=='{' or l.rstrip().endswith('{')):
            if isfunc:
                if j==i: att+=1
                else: own+=1
            k=j; d=0
            while k<len(L):
                code=re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|//.*','',L[k])
                d+=code.count('{')-code.count('}')
                if d<=0 and k>j or (d<=0 and '}' in code): break
                k+=1
            if flat_body(j+1,k) and not any(re.search(r'\basm\b',x) for x in L[i:k]):
                ranges.append((i+1,k+1))
            i=k
    i+=1
text='\n'.join(L)
n0=text.count('\n')
text=re.sub(r'\nextern "C"\s*\{\s*\n\}\n','\n',text)
open(p,'w').write(text)
if not ranges: print(p,'none'); sys.exit()
if text.count('\n')!=n0:  # line numbers moved: recompute
    os.execv(sys.executable,[sys.executable,'-I']+sys.argv)
if own>=att:
    cfg+='BreakBeforeBraces: Custom\nBraceWrapping:\n  AfterFunction: true\n'
cf=os.path.join(tempfile.gettempdir(),'reindent_flat.clang-format')
open(cf,'w').write(cfg)
subprocess.run(['clang-format','--style=file:'+cf,'-i']+['--lines=%d:%d'%r for r in ranges]+[p],check=True)
print(p,len(ranges),'blocks', 'own-line braces' if own>=att else 'attached braces')
