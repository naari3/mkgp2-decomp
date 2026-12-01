import json,re,sys
R='/home/user/mkgp2-decomp/tools/'
NEW='src/game/clEnemyHitPosture.cpp'
def remove_key(t,key):
    i=t.find('\n  '+json.dumps(key)+': ')
    if i<0: return t
    # find end of value: matching bracket
    j=t.index(': ',i)+2; open_c=t[j]; close_c={'{':'}','[':']'}[open_c]
    depth=0;k=j
    while True:
        c=t[k]
        if c=='"':
            k+=1
            while t[k]!='"':
                k+= 2 if t[k]=='\\' else 1
        elif c==open_c: depth+=1
        elif c==close_c:
            depth-=1
            if depth==0: break
        k+=1
    k+=1
    if t[k]==',': k+=1
    elif t[i-1]==',': i-=1
    return t[:i]+t[k:]
def add_key(t,key,val):
    body=json.dumps({key:val},indent=2)[1:-2]  # '\n  "key": ...'
    body='\n'.join(('  '+l if False else l) for l in body.split('\n'))
    end=t.rstrip().rindex('}')
    head=t[:end].rstrip()
    return head+','+body+'\n}\n'
ren=json.load(open('/tmp/claude-0/w/ren.json')); orders=json.load(open('/tmp/claude-0/w/orders.json'))
old=['src/game/'+x for x in 'DriveBehavior_HandleWpType.c fn_801DEAF4.c fn_801DEC3C.c fn_801DEC74.c fn_801DEE38.cpp fn_801DEEB8.cpp fn_801DEF94.cpp fn_801E4524.c fn_801E4544.cpp fn_801E4824.cpp fn_801E4AF4.cpp fn_801E5454.cpp fn_801E5724.cpp fn_801E5A00.c fn_801E5A18.cpp'.split()]+[NEW]
for fn,val in (('extab_user_renames.json',ren),('extab_order.json',{'extab':orders['extab'],'extabindex':orders['extabindex']})):
    t=open(R+fn).read()
    for k in old: t=remove_key(t,k)
    t=add_key(t,NEW,val)
    json.loads(t)
    open(R+fn,'w').write(t)
t='{\n  '+json.dumps(NEW)+': [\n'+',\n'.join('    '+json.dumps(n) for n in orders['text'])+'\n  ]\n}\n'
open(R+'text_order.json','w').write(t)
