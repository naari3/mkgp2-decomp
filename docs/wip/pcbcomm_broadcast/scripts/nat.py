import sys,subprocess; sys.path.insert(0,'/tmp/w')
import an,gen
def natc(src,env=None,tag='n'):
    o='/tmp/w/sw/%s_%d.o'%(tag,__import__('os').getpid())
    lines,err=an.trace(src,env=env,keep=o)
    r=subprocess.run([gen.ROOT+'/build/binutils/powerpc-eabi-objdump','-dr',o],capture_output=True,text=True)
    return gen.parse(r.stdout),lines
def show(out,a=33,b=106):
    t=gen.tgt
    print(gen.score2(out),gen.score(out[:105]))
    for i in range(a,min(b,max(len(t),len(out)))):
        x=t[i] if i<len(t) else ''; y=out[i] if i<len(out) else ''
        print('%-58s %s %s'%(x,' ' if x==y else '|',y))
