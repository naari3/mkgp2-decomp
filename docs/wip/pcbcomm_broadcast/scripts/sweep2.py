import gen, itertools, sys, multiprocessing as mp
# (target lvalue, local type, name, rhs, group)
ST=[('first.active',None,None,'1'),
('first.role','int','role','g_localPcbRole'),
('first.host','unsigned char','host','g_isCommHost'),
('first.flag2','unsigned char','flag2','PCBComm_BuildBroadcastSlot_bss_806D12A0'),
('state.active',None,None,'1'),
('state.flag5','unsigned char','flag5','lbl_806D129C'),
('SCENE','int','scene','g_currentSceneState'),
('status.flag7','unsigned char','flag7','lbl_806D12AD'),
('status.card',None,None,'card'),
('status.confirmed',None,None,'confirmed'),
('status.display','unsigned char','display','lbl_80598A60[0x23]'),
('state.raceEnded','unsigned char','raceEnded','g_raceEnded'),
('state.scratch','unsigned char','scratch','lbl_806D11A4'),
('state.scratchNext','unsigned char','scratchNext','lbl_806D11A8'),
('state.flag0','unsigned char','flag0','clGame_bss_806D12AE'),
('status.flag2','unsigned char','sflag2','PCBComm_BuildBroadcastSlot_bss_806D12C4'),
('status.host','unsigned char','shost','g_isPcbHost'),
('status.displayLow','unsigned char','displayLow','lbl_80598A60[0x29]')]
HO=[i for i,s in enumerate(ST) if s[1]]
def body(mask,order=None,stmts=None):
    d='';b=''
    hs=[i for k,i in enumerate(HO) if mask>>k&1]
    for i in (order or hs):
        if i in hs: d+='    %s %s = %s;\n'%(ST[i][1],ST[i][2],ST[i][3])
    for i in (stmts or range(len(ST))):
        s=ST[i]; rhs=s[2] if i in hs else s[3]
        if s[0]=='SCENE': b+='    slot->header.word.scene = %s;\n'%rhs
        else: b+='    slot->header.bytes.%s = %s;\n'%(s[0],rhs)
    return d+b
def run(lst):
    r=[]
    for k,m in lst:
        o,e=gen.compile_src(gen.PRE+body(m)+gen.POST,'p%d'%(k%4))
        r.append((gen.score(o) if o else 999,m,len(o) if o else 0))
    return r
if __name__=='__main__':
    by=[[],[],[],[]]
    for m in range(1<<len(HO)): by[m%4].append((m,m))
    with mp.Pool(4) as p: res=sum(p.map(run,by),[])
    res.sort()
    for r in res[:20]: print(r[0],bin(r[1]),r[2])
