import sys; sys.path.insert(0,'/tmp/w')
import gen,sweep4,nat,itertools,multiprocessing as mp
from sweep3x import inter,T,S2
def run(lst):
    r=[]
    for m,ch,st in lst:
        try:
            out,_=nat.natc(gen.PRE+sweep4.body(ch,stmts=st)+gen.POST,env={'MWCC_WHATIF_CHAIN':m})
            r.append((gen.score2(out),gen.score(out[:105]),m,sorted(ch.items()),st))
        except Exception as e: r.append((999,0,m,str(e)[:50],st))
    return r
if __name__=='__main__':
    by=[[],[],[],[]];k=0
    for m in '12':
        for ch in ({}, {12:1,13:2},{12:1},{13:2}):
            for f in ([0,1,2,4,3,5],[0,1,2,3,4,5]):
                for b in inter(T,S2):
                    by[k%4].append((m,ch,f+[6]+b));k+=1
    with mp.Pool(4) as p: res=sum(p.map(run,by),[])
    res.sort(key=lambda r:r[:2])
    for r in res[:25]: print(r)
