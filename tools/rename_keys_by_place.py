# rename_keys_by_place.py OLDRAW.o NEWRAW.o SRCKEY : print old and new @N for the
# tools/extab_user_renames.json keys of SRCKEY, matched by (section, offset) between two
# raw compiles (own_pool.compile_unit output, before the renames and data reordering of
# the normal build). OLDRAW = the unit before the edit, NEWRAW = build/own_pool/game__X.o.
import sys, subprocess, json


def syms(o):
    out = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-t', o], capture_output=True, text=True).stdout
    by_name, by_place = {}, {}
    for l in out.split('\n'):
        p = l.split()
        if len(p) >= 5 and p[-1].startswith('@') and ('O' in p[1:3] or p[2] == 'O'):
            sec = p[-3]
            key = (sec, int(p[0], 16))
            by_name[p[-1]] = key
            by_place[key] = p[-1]
    return by_name, by_place


on, op_ = syms(sys.argv[1])
nn, np_ = syms(sys.argv[2])
d = json.load(open('tools/extab_user_renames.json'))[sys.argv[3]]
for k, v in d.items():
    if not k.startswith('@'): continue
    place = on.get(k)
    print(k, np_.get(place, '??') if place else '??', v, place)
