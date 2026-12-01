import sys, random, multiprocessing as mp
sys.argv=[sys.argv[0]]+sys.argv[1:]
import ls2, gen, an
def ev(args):
    k,state=args
    lines,err=an.trace(gen.PRE+ls2.render(state)+gen.POST)
    if not lines: return (999,999,999)
    try: c,v,m=an.evaluate(lines)
    except Exception as e: return (998,998,998)
    return (c*3+v,m,0)
if __name__=='__main__':
    random.seed(int(sys.argv[1]))
    start=eval(sys.argv[3]) if len(sys.argv)>3 else ([('L',12),('L',13),0, 1, 2, 3, 4, 5, 6, 7, 11, 8, 12, 9, 13, 14, 10, 15, 16, 17],[(12,2),(13,1)])
    pool=mp.Pool(4)
    cur=start; cs=ev((0,cur)); seen={ls2.key(cur)}; best=(cs,cur); print('start',cs,flush=True)
    for rnd in range(int(sys.argv[2])):
        nb=[n for n in ls2.neighbors(cur) if ls2.key(n) not in seen]
        if not nb: break
        sc=pool.map(ev,list(enumerate(nb)),chunksize=4)
        m=min(sc); cands=[n for n,s in zip(nb,sc) if s==m]
        cur=random.choice(cands); cs=m; seen.add(ls2.key(cur))
        print(rnd,cs,len(nb),flush=True)
        if cs<best[0]: best=(cs,cur); print('BEST',rnd,cs,cur,flush=True)
        if cs[0]==0: break
    print('FINAL',best)
