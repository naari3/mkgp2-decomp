import gen, itertools, sys, multiprocessing as mp, sweep4
from sweep3x import inter,F,S1,T,S2
CAND={6:(0,1),11:(0,1),12:(0,1,2),13:(0,1,2),7:(0,1),10:(0,1)}
def run(lst):
    r=[]
    for k,ch,st in lst:
        o,e=gen.compile_src(gen.PRE+sweep4.body(ch,stmts=st)+gen.POST,'p%d'%(k%4))
        r.append((gen.score2(o),gen.score(o[:105]),sorted(ch.items()),st) if o else (999,))
    return r
if __name__=='__main__':
    by=[[],[],[],[]];k=0
    keys=list(CAND)
    for c in itertools.product(*[CAND[i] for i in keys]):
        ch={i:v for i,v in zip(keys,c) if v}
        for b in inter(T,S2):
            by[k%4].append((k,ch,[0,1,2,3,4,5,6]+b));k+=1
    with mp.Pool(4) as p: res=sum(p.map(run,by),[])
    res.sort()
    for r in res[:16]: print(r)
