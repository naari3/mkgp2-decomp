"""samebody.py: file-local inlines of one file whose bodies are equal after
renaming the parameters (candidates for one inline)."""
import re,collections,glob
for f in sorted(glob.glob('src/game/**/*.c*',recursive=True)):
    s=open(f,errors='surrogateescape').read()
    fs=re.findall(r'(?:static )?inline ([^;{()]*?)\b(\w+)\(([^)]*)\)\s*(?:const\s*)?\{(.*?)\n\}\n',s,re.S)
    d=collections.defaultdict(list)
    for ret,name,params,body in fs:
        b=body
        for i,pn in enumerate(re.findall(r'(\w+)\s*(?:,|$)',params)):
            b=re.sub(r'\b%s\b'%re.escape(pn),'P%d'%i,b)
        b=re.sub(r'\s+','',b)
        if len(b)>=12: d[b].append(name)
    for b,n in d.items():
        if len(set(n))>1: print(f, n, len(b))
