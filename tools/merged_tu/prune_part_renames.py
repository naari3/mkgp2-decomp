"""prune_part_renames.py FILE: drop FILE's rename entries whose X_pN key no
longer occurs in FILE or the headers it includes (mangled keys are kept)."""
import re,sys
f=sys.argv[1]
src=open(f,newline='').read()
inc=set(re.findall(r'#include "([^"]+)"',src))
for h in inc:
    try: src+=open('include/'+h).read()
    except Exception: pass
used=set(re.findall(r'\w+',src))
p='tools/extab_user_renames.json'
L=open(p,newline='').read().split('\n')
s=L.index('  "%s": {'%f); e=s+1
while not L[e].startswith('  }'): e+=1
keep=[]
for l in L[s+1:e]:
    m=re.match(r'\s*"(\w+_p\d+)":',l)
    if m and m.group(1) not in used and not m.group(1).startswith("__"): continue
    keep.append(l)
print(e-s-1,len(keep))
keep[-1]=keep[-1].rstrip(',')
L[s+1:e]=keep
open(p,'w',newline='').write('\n'.join(L))
