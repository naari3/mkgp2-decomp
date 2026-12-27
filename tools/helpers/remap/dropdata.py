"""dropdata.py game/X.cpp OLD.json (from the repo root): after rawall.sh, drop data keys
whose names the old json did not have and list the names that got lost."""
import re,sys,json
p='tools/extab_user_renames.json';s=open(p).read();old=open(sys.argv[2]).read()
def blk(t):
    i=t.index(sys.argv[1]+'"'); return i,t.index('}',i)
i,j=blk(old); names={m[2].split(':')[-1]:m[2] for m in re.finditer(r'"(@\d+)": "([^"]+)"',old[i:j])}
i,j=blk(s); L=s[i:j].split('\n'); K=[]
for l in L[1:]:
    l=l.rstrip(',')
    m=re.match(r'\s*"(@\d+)": "([^"]+)"',l)
    if not l.strip(): continue
    if m and '@et' not in m[2]:
        n=m[2].split(':')[-1]
        if n not in names: continue
        l=l.replace(m[2],names.pop(n))
    K.append(l)
s=s[:i]+L[0]+'\n'+',\n'.join(K)+'\n'+L[-1]+s[j:]
json.loads(s); open(p,'w').write(s); print('lost',[n for n in names if not n.startswith('@et')])
