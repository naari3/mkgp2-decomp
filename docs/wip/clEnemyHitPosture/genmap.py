import sys,re,json,struct,subprocess
sys.path.insert(0,'/home/user/mkgp2-decomp/tools')
from reorder_extab import Elf
R='/home/user/mkgp2-decomp/'
O=sys.argv[1]
# DOL
dol=open(R+'orig/GNLJ82/sys/main.dol','rb').read()
secs=[]
for i in range(18):
    off,addr,size=struct.unpack_from('>I',dol,i*4)[0],struct.unpack_from('>I',dol,0x48+i*4)[0],struct.unpack_from('>I',dol,0x90+i*4)[0]
    if size: secs.append((addr,size,off))
def rd(a,n):
    for addr,size,off in secs:
        if addr<=a<addr+size: return dol[off+a-addr:off+a-addr+n]
    raise KeyError(hex(a))
# target symbols
T={}
for l in open(R+'config/GNLJ82/symbols.txt'):
    m=re.match(r'(\S+) = (\.?\w+):0x([0-9A-F]+); // type:(\w+)(?: size:0x([0-9A-F]+))?',l)
    if m: T.setdefault(m.group(2),[]).append((int(m.group(3),16),m.group(1),m.group(4),int(m.group(5) or '0',16)))
def trange(sec,a,b): return sorted(x for x in T.get(sec,[]) if a<=x[0]<b)
elf=Elf(open(O,'rb').read()); syms=elf.symbols()
secname={s['i']:s['name'] for s in elf.secs}
def objs(sec): return sorted((s for s in syms if secname.get(s['shndx'])==sec and (s['info']&0xf) in (1,0) and s['name'] and s['size']),key=lambda s:s['value'])
ren={}
# functions
order=json.load(open('sys.argv[4]'))['src/game/clEnemyHitPosture.cpp']
tf=[x for x in trange('.text',0x801DE848,0x801E5A84)]
assert len(tf)==len(order),(len(tf),len(order))
fn_target={}
for m,(a,n,_,_) in zip(order,tf):
    fn_target[m]=(a,n)
    if m!=n: ren[m]=n
# dropped weak duplicates -> names defined elsewhere
for k,v in {"__dt__Q23std12length_errorFv":"ClStrPcb_Dtor","__dt__Q23std11logic_errorFv":"ClStrPcb_Mid_Dtor","__dt__Q23std9exceptionFv":"__dt__Q23std9exceptionFv",
 "what__Q23std11logic_errorCFv":"what__Q23std11logic_errorCFv","what__Q23std9exceptionCFv":"what__Q23std9exceptionCFv",
 "__dt__Q23std34_RefCountedPtr<c,Q23std9_Array<c>>Fv":"dtor_80038E30","__ct__Q23std34_RefCountedPtr<c,Q23std9_Array<c>>FPc":"SharedPtr_Init",
 "__nwa__FUl":"FUN_8003b120","__dla__FPv":"MemoryManager_Free","__nw__FUl":"Alloc","__dl__FPv":"MemoryManager_TimedFree",
 "__vt__Q23std9exception":"__vt__Q23std9exception","__vt__Q23std11logic_error":"__vt__Q23std11logic_error","__vt__Q23std12length_error":"__vt__Q23std12length_error"}.items():
    ren[k]=v
# externs (std RTTI pieces live in another TU)
ext={'__RTTI__Q23std9exception':'STLContainer_data_806CED60','__RTTI__Q23std11logic_error':'STLContainer_data_806CED68','__RTTI__Q23std12length_error':'lbl_806CED70'}
strs={b'std::length_error':'lbl_802E9898',b'std::exception':'lbl_802E98AC',b'std::logic_error':'lbl_802E98BC',b'exception':'lbl_802E98D0'}
def sdat(s): return bytes(elf.secs[s['shndx']]['data'][s['value']:s['value']+s['size']])
for s in objs('.rodata'):
    b=sdat(s).rstrip(b'\0')
    if b in strs: ext[s['name']]=strs[b]
# std base lists in .data: the ones referenced by std RTTI records
dobj=objs('.data')
for s in dobj:
    if s['name'].startswith('@') and s['value']>=0x1fc: pass
for k,v in ext.items(): ren[k]='extern:'+v
# data sections by zip
ranges={'.rodata':(0x803BD0F0,0x803BD31C),'.data':(0x804E4828,0x804E4A28),'.sdata':(0x806CFF20,0x806CFF90),'.sbss':(0x806D18C8,0x806D1910)}
skip=set(ext)|{'__vt__Q23std9exception','__vt__Q23std11logic_error','__vt__Q23std12length_error'}
for sec,(a,b) in ranges.items():
    ours=[s for s in objs(sec) if s['name'] not in skip]
    tg=[x for x in trange(sec,a,b) if not x[1].startswith('pad_')]
    if sec=='.data':  # trailing std base lists
        extra=ours[len(tg):]
        ours=ours[:len(tg)]
        # std base lists: @3115 (0xc) logic_error, @3112 (0x14) length_error
        for s in extra:
            ren[s['name']]='extern:'+{0xc:'lbl_803F56D0',0x14:'lbl_803F56DC'}[s['size']]
    if sec=='.sbss': tg=[x for x in tg if x[1]!='lbl_806D1908']+[(0x806D190C,'lbl_806D190C','object',1)]
    assert len(ours)==len(tg),(sec,[s['name'] for s in ours],tg)
    for s,t in zip(ours,tg):
        if sec!='.sbss' and sec!='.data' or True:
            pass
        if s['name']!=t[1]: ren[s['name']]=t[1]
        print(sec,s['name'],hex(s['size']),'->',t[1],hex(t[3]),file=sys.stderr)
# sdata2: match by value, in order, against pool 806DA2D0..806DA37C
pool=trange('.sdata2',0x806DA2D0,0x806DA380)
pi=0
for s in objs('.sdata2'):
    if 'localstatic' in s['name']: continue
    v=sdat(s)
    if s['name'].startswith('default_bufsize'):
        ren[s['name']]='lbl_806DA360'; continue
    j=pi
    while j<len(pool) and rd(pool[j][0],len(v))!=v: j+=1
    if j==len(pool):
        j=[k for k in range(len(pool)) if rd(pool[k][0],len(v))==v][0]
        ren[s['name']]='extern:'+pool[j][1]; print('sdata2 reuse',s['name'],pool[j][1],file=sys.stderr); continue
    if j!=pi: print('sdata2 skip',[p[1] for p in pool[pi:j]],file=sys.stderr)
    ren[s['name']]='extern:'+pool[j][1]; pi=j+1
# extab/extabindex: by function
ei=elf.secs and [x for x in elf.secs if x['name']=='extabindex'][0]
rel=[x for x in elf.secs if x['type']==4 and x['info']==ei['i']][0]
rels={}
for i in range(0,len(rel['data']),12):
    off,info,add=struct.unpack_from('>IIi',rel['data'],i); rels[off]=syms[info>>8]['name']
eisyms={s['value']:s['name'] for s in objs('extabindex')}
tei={}
a=0x800284B4
while a<0x800287D8:
    f,sz,e=struct.unpack('>III',rd(a,12)); tei[f]=(a,e); a+=12
for off in range(0,ei['size'],12):
    fn=rels[off]; eb=rels[off+8]
    if fn not in fn_target: continue
    fa=fn_target[fn][0]
    ta,te=tei[fa]
    ren[eisyms[off]]=f'@eti_{ta:08X}'; ren[eb]=f'@etb_{te:08X}'
json.dump(ren,open(sys.argv[2],'w'),indent=1)
print(len(ren),file=sys.stderr)
# orders
rn=lambda n: ren.get(n,n)
text_order=[rn(m) for m in order]
fa2name={a:n for m,(a,n) in fn_target.items()}
tents=sorted(tei.items(), key=lambda kv: kv[0])
idx_names=[fa2name[f] for f,_ in tents]
ext_names=[fa2name[f] for f,(ta,te) in sorted(tents,key=lambda kv: kv[1][1])]
ours_fns=[rn(rels[off]) for off in range(0,ei['size'],12)]
extra=[n for n in ours_fns if n not in idx_names]
print('extra extab fns',extra,file=sys.stderr)
json.dump({'text':text_order,'extab':ext_names+extra,'extabindex':idx_names+extra},open(sys.argv[3],'w'),indent=1)
