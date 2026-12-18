#!/usr/bin/env python3
"""rename_unit: give a unit another file name, everywhere it is keyed.

    python3 -I tools/rename_unit.py game/Old.cpp game/New.cpp

Moves src/<old> to src/<new> (git mv) and follows up in configure.py (the
Object line, and stem lists such as DATA_ALIGN4_TUS), config/GNLJ82/splits.txt,
tools/extab_user_renames.json (the unit's key, as text), tools/data_order.json
and the `__sinit_<file>` symbol in config/GNLJ82/symbols.txt. A change of
extension is refused when it would change the language (a .c unit built as C
to .cpp or back); a `.c` unit built with -lang=c++ may become .cpp, and its
flag is dropped. Afterwards: run configure.py, build, compare main.dol.
"""
import os, re, subprocess, sys, json

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def die(msg):
    sys.exit('rename_unit: ' + msg)

def rw(path, fn):
    p = os.path.join(ROOT, path)
    if not os.path.exists(p): return
    t = open(p).read(); n = fn(t)
    if n != t: open(p, 'w').write(n); print('  ' + path)

def main():
    if len(sys.argv) != 3: die('usage: rename_unit.py game/Old.c game/New.c')
    old, new = sys.argv[1], sys.argv[2]
    if not os.path.exists(os.path.join(ROOT, 'src', old)): die('no src/%s' % old)
    if os.path.exists(os.path.join(ROOT, 'src', new)): die('src/%s exists' % new)
    conf = open(os.path.join(ROOT, 'configure.py')).read()
    m = re.search(r'Object\(\w+, "%s"[^\n]*' % re.escape(old), conf)
    if not m: die('no Object line for %s' % old)
    line = m.group(0)
    oe, ne = os.path.splitext(old)[1], os.path.splitext(new)[1]
    cxx = lambda e: e in ('.cpp', '.cc', '.cp')
    newline = line.replace('"%s"' % old, '"%s"' % new, 1)
    if cxx(oe) != cxx(ne):
        if cxx(ne) and '"-lang=c++"' in line:
            newline = re.sub(r'"-lang=c\+\+",\s*|,\s*"-lang=c\+\+"', '', newline)
        else:
            die('%s -> %s changes the language of the unit' % (oe, ne))
    print('renaming %s -> %s' % (old, new))
    subprocess.check_call(['git', 'mv', os.path.join('src', old), os.path.join('src', new)], cwd=ROOT)
    so, sn = os.path.splitext(old)[0], os.path.splitext(new)[0]
    def fconf(t):
        t = t.replace(line, newline, 1)
        return t.replace('    "%s",\n' % so, '    "%s",\n' % sn)
    rw('configure.py', fconf)
    rw('config/GNLJ82/splits.txt', lambda t: t.replace('\n%s:\n' % old, '\n%s:\n' % new))
    rw('tools/extab_user_renames.json', lambda t: t.replace('"src/%s": {' % old, '"src/%s": {' % new))
    rw('tools/data_order.json', lambda t: t.replace('"%s"' % old, '"%s"' % new).replace('"src/%s"' % old, '"src/%s"' % new))
    mang = lambda u: re.sub(r'[^A-Za-z0-9]', '_', os.path.basename(u))
    rw('config/GNLJ82/symbols.txt', lambda t: t.replace('__sinit_%s ' % mang(old), '__sinit_%s ' % mang(new)))
    json.loads(open(os.path.join(ROOT, 'tools/extab_user_renames.json')).read())
    out = subprocess.run(['git', 'grep', '-n', '-F', os.path.basename(old), '--', 'src', 'include', 'tools/*.json', 'tools/*.txt'],
                         cwd=ROOT, capture_output=True, text=True).stdout
    if out: print('still named in:\n' + out[:2000])

if __name__ == '__main__':
    main()
