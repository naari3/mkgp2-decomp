#!/usr/bin/env python3
"""remap.py UNIT_SRC RAWOBJ [weakshift]: data @N keys of the unit's json block from the target object's symbols by offset"""
import re,json,subprocess,sys
u,raw=sys.argv[1:3]
def L(o):
    r=[]
    for l in subprocess.run(['build/binutils/powerpc-eabi-objdump','-t',o],capture_output=True,text=True).stdout.splitlines():
        m=re.match(r'(\w+) (.{7}) (\.(?:data|rodata|sdata|sbss|bss))\t(\w+)\s+(?:\.hidden )?(\S+)$',l)
        if m and int(m[4],16):r.append((m[3],int(m[1],16),int(m[4],16),m[5],'w' in m[2]))
    return sorted(r)
b=u.replace('src/','build/GNLJ82/obj/').rsplit('.',1)[0]+'.o'
T=L(b);t={(a,x):n for a,x,z,n,w in T}
p='tools/extab_user_renames.json';s=open(p).read()
i=s.index('"%s": {'%u);j=s.index('}',i);B=s[i:j]
B=re.sub(r'\n    "@\d+": "(?!@e|logic_|length_)[^"]*",?','',B)
M={};sh={};miss=[]
tn={n for _,_,_,n,_ in T}
for a,x,z,n,w in L(raw):
    if w and n not in tn and len(sys.argv)>3: sh[a]=sh.get(a,0)+z;continue
    if n[0]!='@':continue
    k=(a,x-sh.get(a,0))
    if k in t and not t[k].startswith('gap_'):M[n]=t[k]
    else:miss.append((a,hex(x),n))
print(len(M),'missing',miss)
have=set(re.findall(r'"(@\d+)":',B))
for n in M:
    if n in have:  B=re.sub(r'\n    "%s": [^\n]*'%n,'',B)
B=B.rstrip().rstrip(',')+','+''.join('\n    "%s": "%s",'%x for x in M.items())
B=B.rstrip(',')+'\n  '
s=s[:i]+B+s[j:];json.loads(s);open(p,'w').write(s)
