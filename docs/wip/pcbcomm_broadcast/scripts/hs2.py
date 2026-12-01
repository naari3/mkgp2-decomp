import sys,random,os,copy; sys.path.insert(0,'/tmp/w')
import gen,sweep2,multiprocessing as mp
ST=sweep2.ST
RHS={i:s[3] for i,s in enumerate(ST)}
ISINT={1,5,6,12,13}
def lhs(i,obj):
    return obj+('header.word.scene' if ST[i][0]=='SCENE' else 'header.bytes.'+ST[i][0])
def ty(m,i):
    nat='int' if i in ISINT else 'unsigned char'
    alt='unsigned char' if nat=='int' else 'int'
    return nat if m[1]=='n' else alt
# state: {'seq':[items], 'H':[helper dicts]}; item = ('s',i) or ('h',k)
# modes: main: 'd', 'ln','la' (function local). helper: 'd','pn','pa','ln','la'
def build(S):
    pre='';decl='';body=''
    for k,h in enumerate(S['H']):
        if not h['st']: continue
        ps=[i for i in h['po'] if i in h['st'] and S['m'][i][0]=='p']
        ls=[i for i in h['lo'] if i in h['st'] and S['m'][i][0]=='l']
        ref=h.get('ref',0)
        pre+='static inline void H%d(BroadcastSlot%s slot%s) {\n'%(k,'&' if ref else '*',''.join(', %s v%d'%(ty(S['m'][i],i),i) for i in ps))
        for i in ls: pre+='    %s v%d = %s;\n'%(ty(S['m'][i],i),i,RHS[i])
        for i in h['st']:
            pre+='    %s = %s;\n'%(lhs(i,'slot.' if ref else 'slot->'), RHS[i] if S['m'][i]=='d' else 'v%d'%i)
        pre+='}\n'
    inh={i for h in S['H'] for i in h['st']}
    lines=[]
    for it in S['seq']:
        body=''
        if it[0]=='s':
            i=it[1]; body+='    %s = %s;\n'%(lhs(i,'slot->'), RHS[i] if S['m'][i][0] in 'dp' else 'v%d'%i)
        else:
            h=S['H'][it[1]]
            if not h['st']: continue
            ps=[i for i in h['po'] if i in h['st'] and S['m'][i][0]=='p']
            body+='    H%d(%sslot%s);\n'%(it[1],'*' if h.get('ref') else '',''.join(', '+RHS[i] for i in ps))
        lines.append((it,body))
    out=[b for it,b in lines]; keys=[it for it,b in lines]
    ins=[]
    for i in S['fo']:
        if i not in inh and S['m'][i][0]=='l':
            p=keys.index(('s',i)); q=max(0,p-S['lp'].get(i,99))
            ins.append((q,'    %s v%d = %s;\n'%(ty(S['m'][i],i),i,RHS[i])))
    for q,t in sorted(ins,key=lambda x:-x[0]): out.insert(q,t)
    body=''.join(out)
    P=gen.PRE; j=P.rindex('void PCBComm_BuildBroadcastSlot(void)')
    return P[:j]+pre+P[j:]+decl+body+gen.POST
NH=2
def init(rng):
    order=[0,1,2,3,4,5,6,7,11,8,12,9,13,14,10,15,16,17]
    S={'seq':[('s',i) for i in order]+[('h',k) for k in range(NH)],'H':[{'st':[],'po':list(range(18)),'lo':list(range(18)),'ref':0} for k in range(NH)],
       'm':{i:'d' for i in range(18)},'fo':list(range(18)),'lp':{}}
    S['m'][12]='la';S['m'][13]='ln'
    return S
CONST={0,4}; LOC={8,9}
def modes(i,inh):
    if i in CONST: return ['d']
    if i in LOC: return ['pn'] if inh else ['d']
    return ['d','pn','pa','ln','la'] if inh else ['d','ln','la']
def mutate(S,rng):
    S=copy.deepcopy(S)
    for _ in range(rng.choice([1,1,1,2,3])):
        r=rng.random()
        inh={i:k for k,h in enumerate(S['H']) for i in h['st']}
        if r<0.2:
            a=rng.randrange(len(S['seq'])); it=S['seq'].pop(a)
            b=max(0,min(len(S['seq']),a+rng.choice([-3,-2,-1,1,2,3]))); S['seq'].insert(b,it)
        elif r<0.4:
            i=rng.randrange(18)
            if i in inh:
                h=S['H'][inh[i]]; h['st'].remove(i)
                p=S['seq'].index(('h',inh[i])); S['seq'].insert(p+rng.choice([0,1]),('s',i)); S['m'][i]=rng.choice(modes(i,False))
            else:
                k=rng.randrange(NH); S['seq'].remove(('s',i)); h=S['H'][k]; h['st'].insert(rng.randrange(len(h['st'])+1),i); S['m'][i]=rng.choice(modes(i,True))
        elif r<0.5:
            i=rng.randrange(18); S['m'][i]=rng.choice(modes(i,i in inh))
        elif r<0.6:
            i=rng.choice([j for j in range(18) if S['m'][j][0]=='l'] or [0]); S['lp'][i]=rng.choice([0,1,2,3,4,5,6,8,99])
        elif r<0.75:
            h=rng.choice(S['H'])
            if len(h['st'])>1:
                a=rng.randrange(len(h['st'])); x=h['st'].pop(a); h['st'].insert(rng.randrange(len(h['st'])+1),x)
        elif r<0.95:
            h=rng.choice(S['H']); L=rng.choice([h['po'],h['lo'],S['fo']])
            a=rng.randrange(18); x=L.pop(a); L.insert(rng.randrange(18),x)
        else:
            h=rng.choice(S['H']); h['ref']^=1
    return S
def ev(S,tag):
    o,e=gen.compile_src(build(S),tag)
    if not o: return (999,999)
    return (gen.score2(o),gen.score(o[:105]))
def work(seed):
    rng=random.Random(seed); tag='hsb%d'%seed
    best=None; glob=(999,)
    for rs in range(1000):
        S=init(rng); 
        for _ in range(rng.randrange(0,12)): S=mutate(S,rng)
        c=ev(S,tag); stale=0
        while stale<400:
            T=mutate(S,rng); d=ev(T,tag)
            if d<=c:
                if d<c: stale=0
                S,c=T,d
            stale+=1
            if c<glob:
                glob=c; open('/tmp/w/hs2_best_%d.c'%seed,'w').write(build(S)); print(seed,c,flush=True)
        if glob[0]==0: break
    return glob
if __name__=='__main__':
    with mp.Pool(4) as p: print(p.map(work,[int(a) for a in sys.argv[1:]]))
