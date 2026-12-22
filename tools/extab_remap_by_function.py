# extab_remap_by_function.py OLD.o NEW.o SRCKEY : print new @N keys for the json extab/extabindex entries of SRCKEY, matched by the function each entry describes (use when helpers add extab entries and shift offsets; run from repo root with python3 -I)
import sys, subprocess, json, re


def syms(o):
    out = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-t', o], capture_output=True, text=True).stdout
    r = {}
    for l in out.split('\n'):
        p = l.split()
        if len(p) >= 5 and p[2] == 'O' and p[3] in ('extab', 'extabindex'):
            r[(p[3], int(p[0], 16))] = p[-1]
    return r


def relocs(o):
    out = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-r', '-j', 'extabindex', o], capture_output=True, text=True).stdout
    m = {}
    for l in out.split('\n'):
        p = l.split()
        if len(p) == 3 and re.match(r'^[0-9a-f]{8}$', p[0]):
            m[int(p[0], 16)] = p[2]
    return m


def table(o):
    s = syms(o); rl = relocs(o)
    t = {}
    for (sec, off), name in s.items():
        if sec != 'extabindex': continue
        fn = rl.get(off, '').split('+')[0]
        ex = rl.get(off + 8, '')
        etb = ex
        t[fn] = (name, etb)
    return t


old = table(sys.argv[1]); new = table(sys.argv[2])
inv = {}
for fn, (eti, etb) in old.items():
    inv[eti] = (fn, 0); inv[etb] = (fn, 1)
d = json.load(open('tools/extab_user_renames.json'))[sys.argv[3]]
for k, v in d.items():
    if not k.startswith('@'): continue
    v2 = v.split(':')[-1]
    if v2 not in inv and k in inv:
        v2 = k  # the build object still carries the compiler's @N names
    if v2 in inv:
        fn, w = inv[v2]
        # the old object names functions by their renamed names; try both
        n = new.get(fn)
        if n is None:
            for kk, vv in d.items():
                if vv.split(':')[-1] == fn and kk in new: n = new[kk]
        print(k, n[w] if n else '??', v, fn)
    else: print(k, '??', v)
