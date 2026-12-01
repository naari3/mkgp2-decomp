import gen, itertools, sys, multiprocessing as mp, sweep2
ST=sweep2.ST
HO=sweep2.HO
INTS={1,5,12,13}
def body(ch,order=None,stmts=None):
    # ch: dict idx-> 0 none,1 natural,2 alt
    d='';b=''
    for i in (order or HO):
        c=ch.get(i,0)
        if not c: continue
        nat='int' if i in INTS or i==6 else 'unsigned char'
        alt='unsigned char' if nat=='int' else 'int'
        d+='    %s %s = %s;\n'%(nat if c==1 else alt,ST[i][2],ST[i][3])
    for i in (stmts or range(len(ST))):
        s=ST[i]; rhs=s[2] if ch.get(i,0) else s[3]
        if s[0]=='SCENE': b+='    slot->header.word.scene = %s;\n'%rhs
        else: b+='    slot->header.bytes.%s = %s;\n'%(s[0],rhs)
    return d+b
def run(lst):
    r=[]
    for k,ch in lst:
        o,e=gen.compile_src(gen.PRE+body(ch)+gen.POST,'p%d'%(k%4))
        r.append((gen.score(o) if o else 999,sorted(ch.items()),len(o) if o else 0))
    return r
if __name__=='__main__':
    by=[[],[],[],[]];k=0
    opts=[(0,1,2) if i in INTS else (0,1) for i in HO]
    for c in itertools.product(*opts):
        ch={i:v for i,v in zip(HO,c) if v}
        by[k%4].append((k,ch));k+=1
    print(k)
    with mp.Pool(4) as p: res=sum(p.map(run,by),[])
    res.sort(key=lambda r:r[0])
    for r in res[:20]: print(r)
