#!/usr/bin/env python3
"""List every prototype whose types differ from the C-linkage definition.

Run from the repository root: python3 tools/helpers/proto_check.py
Struct tags, u8/u32 style names and the Mtx spellings are normalised; a line is
"name | prototype | def definition", the last line the number of mismatches.
How to settle one: docs/thread_tips.md, "One prototype per function".
"""
import re,glob,collections
def rd(p): return open(p,encoding='latin-1').read()
def strip(s): return re.sub(r'/\*.*?\*/|//[^\n]*',lambda m:'\n'*m.group(0).count('\n') or ' ',s,flags=re.S)
def ty(t):
    t=re.sub(r'\b(struct|class|enum|extern|static|inline|register|volatile)\b|"C\+?\+?"',' ',t)
    t=re.sub(r'\bu32\b','unsigned int',t);t=re.sub(r'\bs32\b','int',t);t=re.sub(r'\bu8\b','unsigned char',t);t=re.sub(r'\bs8\b','signed char',t);t=re.sub(r'\bs16\b','short',t);t=re.sub(r'\bu16\b','unsigned short',t);t=re.sub(r'\bf32\b','float',t);t=re.sub(r'\bBOOL\b','int',t)
    t=re.sub(r'\bunsigned (?!int|char|short|long)','unsigned int ',t+' ')
    t=re.sub(r'\bunsigned long\b(?! long)','unsigned int',t); t=re.sub(r'(?<!long )(?<!unsigned )\blong\b(?! long)','int',t)
    t=re.sub(r'\b(Mtx44Ptr|Mtx44|MtxPtr|Mtx)\b(?! ?\*)','float*',t)
    return re.sub(r'\s*\*\s*','*',' '.join(t.split()))
def par(p):
    p=p.strip()
    if p in('','void'): return ()
    o=[];d=0;c=''
    for ch in p:
        if ch in '([': d+=1
        if ch in ')]': d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    o.append(c); r=[]
    for a in o:
        a=re.sub(r'=.*','',a)
        if '(' in a: r.append('fn'); continue
        m=re.match(r'^(.*?)(\w*)\s*((?:\[[^\]]*\])*)\s*$',a.strip(),re.S); b,n,arr=m.groups()
        if not ty(b) or n in('int','char','short','long','float','double','void') : b=b+' '+n
        t=ty(b)
        if arr: t+='*' 
        r.append(t)
    return tuple(r)
D={};P=collections.defaultdict(list)
for f in sorted(glob.glob('src/game/**/*.c*',recursive=True)+glob.glob('include/game/**/*.h*',recursive=True)+glob.glob('src/triforce/*.c*')+glob.glob('src/game/**/*.inc',recursive=True)):
    s=strip(rd(f))
    for m in re.finditer(r'^((?:extern\s+(?:"C"\s+)?)?[A-Za-z_][\w \t]*?[\s\*]+)(\w+)\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*(\{|;)',s,re.M):
        r,n,p,e=m.groups()
        if re.search(r'\b(return|else|static|new|delete|typedef|goto|case)\b',r): continue
        sig=(ty(r),par(p)); ln=s.count('\n',0,m.start())+1
        if e=='{': D.setdefault(n,(f,ln,sig,m.group(0)[:-1].strip()))
        else: P[n].append((f,ln,sig,m.group(0)))
if __name__=='__main__':
    k=0
    for n in sorted(P):
        if n not in D: continue
        for f,ln,sig,t in P[n]:
            if sig!=D[n][2]: k+=1; print('%s | %s:%d %s | def %s:%d %s'%(n,f,ln,' '.join(t.split()),D[n][0],D[n][1],' '.join(D[n][3].split())))
    print(k)
