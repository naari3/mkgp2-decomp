import subprocess, os, re, tempfile, sys
ROOT='/home/user/mkgp2-decomp'
EXE=ROOT+'/build/mweppc/build/GC_2_6/native/mwcceppc'
FLAGS='-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma'.split()+['cats off','-pragma','warn_notinlined off']+'-maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -i include -i build/GNLJ82/include -DBUILD_VERSION=0 -DVERSION_GNLJ82 -DNDEBUG=1 -lang=c++ -Cpp_exceptions on -use_lmw_stmw on'.split()
FN='PCBComm_BuildBroadcastSlot'
def trace(src,env=None,keep=None):
    d=tempfile.mkdtemp(prefix='an',dir='/tmp/w/sw')
    p=d+'/x.c'; open(p,'w').write(src); tf=d+'/t.txt'
    e=dict(os.environ,MWCC_TRACE=tf,MWCC_TRACE_FN=FN,**(env or {}))
    r=subprocess.run([EXE]+FLAGS+['-c',p,'-o',d+'/x.o'],cwd=ROOT,env=e,capture_output=True,text=True)
    lines=open(tf).read().splitlines() if os.path.exists(tf) else []
    if keep: 
        import shutil; shutil.copy(d+'/x.o',keep)
    import shutil; shutil.rmtree(d)
    return lines,r.stdout+r.stderr
TGT={'li':6,'b0':3,'b1':5,'b2':6,'b3':5,'role':0,'roleT':0,'host':3,'flag2v':3,'st0':4,'st1':0,'f5':0,'f5T':3,'scene':6,'word':9,'f7':4,'base':5,'lisT':3,'v23':0,'re':10,'a4':7,'a4T':8,'a8':6,'a8T':7,'ae':7,'c4':0,'ph':0,'v29':3,'s0':6,'s1':4,'s2':3,'s3':4,'s4':3,'s5':4,'s6':0,'t0':9,'t1':6,'t2':8,'t3':6}
SYM={'g_localPcbRole':'role','g_isCommHost':'host','PCBComm_BuildBroadcastSlot_bss_806D12A0':'flag2v','lbl_806D129C':'f5','g_currentSceneState':'scene','lbl_806D12AD':'f7','g_raceEnded':'re','lbl_806D11A4':'a4','lbl_806D11A8':'a8','clGame_bss_806D12AE':'ae','PCBComm_BuildBroadcastSlot_bss_806D12C4':'c4','g_isPcbHost':'ph'}
def analyze(lines):
    pre=[l.split(None,4) for l in lines if l.startswith('PCODE pre ')]
    blocks={}
    for _,_,b,ln,ins in pre: blocks.setdefault(b,[]).append(ins)
    blk=max(blocks.values(),key=len)
    name={}  # vreg -> value name
    cnt={'lbz0':0,'lbz2':0,'lbz3':0}
    chain={}
    def reg(x): return int(x.strip('!').lstrip('r'))
    slotreg=None
    for ins in blk:
        op,args=ins.split(None,1); a=args.split(',')
        if op=='LI' and a[1]=='1': name[reg(a[0])]='li'
        elif op in('LWZ','LBZ'):
            d=reg(a[0]); m=re.match(r'0\((\w+)\)',a[2])
            if m and a[1]=='r0': name[d]=SYM.get(m.group(1),m.group(1))
            elif a[2] in('35','41'): name[d]='v23' if a[2]=='35' else 'v29'
            elif op=='LWZ' and a[2]=='0': name[d]='word'
            elif a[2]=='0': name[d]='b0'
            elif a[2]=='2':
                name[d]='st0' if cnt['lbz2']==0 else 't0'; cnt['lbz2']+=1
            elif a[2]=='3': name[d]='s0'
        elif op=='LIS': name[reg(a[0])]='lisT'
        elif op=='ADDI': name[reg(a[0])]='base'
    # second pass: truncs / copies in emission order need def order; iterate until stable
    changed=True
    nxt={'b0':'b1','b1':'b2','b2':'b3','st0':'st1','s0':'s1','s1':'s2','s2':'s3','s3':'s4','s4':'s5','s5':'s6','t0':'t1','t1':'t2','t2':'t3'}
    while changed:
        changed=False
        for ins in blk:
            op,args=ins.split(None,1); a=args.split(',')
            if op=='RLWINM' and a[2:]==['0','24','31']:
                d,s=reg(a[0]),reg(a[1])
                if d in name or s not in name: continue
                n=name[s]
                name[d]=nxt[n] if n in nxt else n+'T'; changed=True
            elif op=='MR':
                d,s=reg(a[0]),reg(a[1])
                if d not in name and s in name: name[d]=name[s]+'M'; changed=True
    ig={}
    for l in lines:
        if l.startswith('IGNODE r '):
            p=l.split(); v=int(p[2]); col=int(p[4]); fl=int(p[5].split('=')[1]); nb=p[-1].split('=')[1]
            ig[v]=(col,fl,[int(x) for x in nb.split(',')] if nb else [])
    order=[int(l.split()[2]) for l in lines if l.startswith('COLOR r ')]
    return blk,name,ig,order
def evaluate(lines,verbose=False):
    blk,name,ig,order=analyze(lines)
    tcol={v:TGT[n] for v,n in name.items() if n in TGT}
    conf=[]
    for v,n in name.items():
        if v not in ig or v not in tcol: continue
        for w in ig[v][2]:
            if w>v and w in tcol and tcol[w]==tcol[v]: conf.append((name[v],name[w]))
            if w==0 and tcol[v]==0: conf.append((name[v],'R0'))
    viol=[]; done=set(); mism=[]
    for v in order:
        if v in tcol:
            used={tcol.get(w,ig[w][0]) for w in ig[v][2] if w in done and w in ig}
            used|={w for w in ig[v][2] if w<32}
            free=[r for r in [0,3,4,5,6,7,8,9,10,11,12] if r not in used]
            if free and free[0]!=tcol[v]: viol.append((name[v],tcol[v],free[0]))
            if ig[v][0]!=tcol[v]: mism.append((name[v],tcol[v],ig[v][0]))
        done.add(v)
    if verbose:
        print('conflicts',conf); print('viol',viol); print('mism',mism)
        print('unnamed',[ (v) for v in ig if 53<=v<=95 and v not in name])
    return len(conf),len(viol),len(mism)
if __name__=='__main__':
    src=open(sys.argv[1]).read()
    lines,err=trace(src)
    print(err[:300]); print(evaluate(lines,True))
