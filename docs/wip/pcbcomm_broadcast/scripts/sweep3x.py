import gen, itertools, sys, multiprocessing as mp, sweep2
ST=sweep2.ST
F=[0,1,2,3];S1=[4,5];T=[7,8,9,10,15,16,17];S2=[11,12,13,14]
def inter(a,b):
    n=len(a)+len(b)
    for pos in itertools.combinations(range(n),len(b)):
        r=[];ia=ib=0
        for i in range(n):
            if i in pos: r.append(b[ib]);ib+=1
            else: r.append(a[ia]);ia+=1
        yield r

MASK=0
def run(lst):
    r=[]
    for k,st in lst:
        o,e=gen.compile_src(gen.PRE+sweep2.body(MASK,stmts=st)+gen.POST,'p%d'%(k%4))
        r.append((gen.score(o) if o else 999,st,len(o) if o else 0))
    return r
if __name__=='__main__':
    by=[[],[],[],[]];k=0
    for a in inter(F,S1):
        for b in inter(T,S2):
            by[k%4].append((k,a+[6]+b));k+=1
    with mp.Pool(4) as p: res=sum(p.map(run,by),[])
    res.sort()
    for r in res[:8]: print(r)
