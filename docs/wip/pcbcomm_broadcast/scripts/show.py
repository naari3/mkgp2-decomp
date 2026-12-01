import sys; sys.path.insert(0,'/tmp/w')
import gen
def show(src,a=38,b=106):
    o,e=gen.compile_src(src,'t')
    if o is None: print(e); return
    print(gen.score2(o),gen.score(o[:105]))
    import difflib
    t=gen.tgt
    for i in range(a,max(len(t),b)):
        x=t[i] if i<len(t) else ''; y=o[i] if i<len(o) else ''
        print('%-58s %s %s'%(x,' ' if x==y else '|',y))
