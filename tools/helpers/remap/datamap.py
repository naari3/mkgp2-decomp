"""datamap.py src/game/X.cpp OLD.json OLDSRC (from the repo root): put back data keys that
remap.py lost, matching @N by section and offset between the old and new objects."""
import subprocess,re,sys,json,os,shutil
S,OJ,OS=sys.argv[1:4]
o='build/GNLJ82/'+S.rsplit('.',1)[0]+'.o'
c=subprocess.run(['ninja','-t','commands',o],capture_output=True,text=True).stdout.strip().split('\n')[-1]
c=re.sub(r' -pragma "[^"]*"','',re.sub(r' -MMD.*','',c))+' -pragma "cats off"'
def syms(src,out):
    e=os.path.splitext(S)[1]; t=os.path.dirname(S)+'/zz_datamap'+e; 
    r=subprocess.run(f'{c} -i {os.path.dirname(S)} -c {src} -o {out}',shell=True,capture_output=True,text=True,errors='replace'); assert os.path.exists(out),r.stdout[-300:]
    T=subprocess.run(['build/binutils/powerpc-eabi-objdump','-t',out],capture_output=True,text=True).stdout
    R={}
    for l in T.split('\n'):
        m=re.match(r'([0-9a-f]{8}) .{7} (\S+)\t([0-9a-f]{8})\s+(?:\.hidden )?(\S+)$',l)
        if m and m[2] not in('*UND*','.text','extab','extabindex') and m[4]!=m[2]: R[(m[2],m[1],m[3])]=m[4]
    return R
os.makedirs("build/remap",exist_ok=True)
for f in ('build/remap/dm_o.o','build/remap/dm_n.o'):
    if os.path.exists(f): os.remove(f)
A=syms(OS,'build/remap/dm_o.o'); B=syms(S,'build/remap/dm_n.o')
old=json.load(open(OJ))[S]; p='tools/extab_user_renames.json'; s=open(p).read(); new=json.loads(s)[S]
have={v.split(':')[-1] for v in new.values()}
mp={v:B.get(k) for k,v in A.items() if v.startswith('@')}
add=[]
for k,v in old.items():
    if k[0]!='@' or v.startswith('@') or v.split(':')[-1] in have: continue
    n=mp.get(k); print(k,'->',n,v)
    if n and n[0]=='@' : add.append((n,v))
i=s.index(f'"{S}": {{\n')+len(f'"{S}": {{\n'); j=s.index('}',i); b=s[i:j]
for n,v in add: b=re.sub(r' *"%s": "[^"]*",?\n'%re.escape(n),'',b)
b=''.join(f'    "{n}": "{v}",\n' for n,v in add)+b
b=re.sub(r',\s*$','\n  ',b)
s=s[:i]+b+s[j:]; json.loads(s); open(p,'w').write(s)
