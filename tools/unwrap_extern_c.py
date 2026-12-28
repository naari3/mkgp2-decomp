#!/usr/bin/env python3
"""unwrap_extern_c.py FILE...: drop extern "C" { } wrappers whose top-level contents are only member
function definitions, static functions/data, type definitions, comments
and preprocessor lines (none of which take C linkage)."""
import sys,re
TOP_OK=re.compile(r'^(static\b|struct\b|class\b|typedef\b|enum\b|union\b|template\b|namespace\b|#|//|/\*|\*|\}?\s*$)')
MEMBER=re.compile(r'^[\w\s\*&<>,:~]*?\b\w+(<[^>]*>)?::~?\w+\s*\(')
def strip_strings(l):
    return re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'','""',l)
for f in sys.argv[1:]:
    L=open(f,errors='ignore').read().split('\n')
    out=[]; i=0; n=0
    while i<len(L):
        if L[i].strip()=='extern "C" {':
            depth=1; j=i+1; ok=True; incomment=False; pend_member=False
            while j<len(L):
                raw=L[j]; s=strip_strings(raw).strip()
                if incomment:
                    if '*/' in s: incomment=False
                    j+=1; continue
                if s.startswith('/*') and '*/' not in s: incomment=True; j+=1; continue
                if depth==1 and s and not s.startswith('}'):
                    # a top-level line inside the block
                    if not (TOP_OK.match(s) or MEMBER.match(s)):
                        # continuation of a previous member signature line?
                        if not pend_member: ok=False
                    pend_member = bool(MEMBER.match(s)) and '{' not in s and ';' not in s
                if not s.startswith('#'):
                    depth+=s.count('{')-s.count('}')
                if depth==0: break
                j+=1
            if j<len(L) and ok and L[j].strip()=='}':
                out.extend(L[i+1:j]); i=j+1; n+=1; continue
        out.append(L[i]); i+=1
    if n: open(f,'w').write('\n'.join(out)); print(f,n)
