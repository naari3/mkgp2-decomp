#!/usr/bin/env python3
"""Free functions that take an object of a class as their first parameter
and are defined in a file that also defines members of that class.

    python3 -I tools/helpers/free_fn_census.py [--list] [--tsv OUT] [FILE ...]

Each function gets one class:

  member   nothing found against turning it into `Class::Name()`
  keep     it has to stay a free function: its address is taken (a
           callback in a table, a function pointer), the unit or a caller
           is C, or the file is SDK / library code
  tips     docs/thread_tips.md, "Free functions left as they are", names it
  unknown  a caller passes a view or `void *` (the call casts its first
           argument), or the mkgp2-pc patches name it

Without --list it prints the counts per class and per lane (by the unit's
.text address: below 0x80140000 lane 1, up to 0x801D0000 lane 2,
0x801D0000 and up lane 3; files outside src/game count as lane 1).
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT)

SDK_DIRS = ('src/dolphin/', 'src/sysdolphin/', 'src/MSL', 'src/Runtime', 'src/TRK',
            'src/musyx/', 'src/amcstubs', 'src/OdemuExi', 'src/extlib/')


def git_files(*pats):
    out = subprocess.run(['git', 'ls-files'] + list(pats), capture_output=True, text=True).stdout
    return [l for l in out.split('\n') if l]


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)
    return re.sub(r'//[^\n]*', '', s)


def unit_starts():
    starts = {}
    cur = None
    for l in open('config/GNLJ82/splits.txt'):
        if l and not l[0].isspace() and l.rstrip().endswith(':'):
            cur = 'src/' + l.strip()[:-1]
        m = re.search(r'\.text\s+start:0x([0-9A-Fa-f]+)', l)
        if m and cur and cur not in starts:
            starts[cur] = int(m.group(1), 16)
    return starts


def lane(path, starts):
    if not path.startswith('src/game/'):
        return 1
    a = starts.get(path)
    if a is None:
        return 0
    if 'card' in path.lower():
        return 2
    if a < 0x80140000:
        return 1
    if a < 0x801D0000:
        return 2
    return 3


def tips_names():
    t = open('docs/thread_tips.md').read()
    i = t.find('## Free functions left as they are')
    j = t.find('\n## ', i + 10)
    sec = t[i:j]
    return set(re.findall(r'[A-Za-z_]\w+', sec))


def main():
    args = sys.argv[1:]
    listing = '--list' in args
    tsv = None
    if '--tsv' in args:
        tsv = args[args.index('--tsv') + 1]
        args = [a for a in args if a != tsv]
    args = [a for a in args if not a.startswith('--')]
    files = git_files('src/*.c', 'src/*.cpp', 'src/*.inc', 'src/*.hpp', 'include/*.h', 'include/*.hpp')
    text = {}
    for f in files:
        try:
            text[f] = strip_comments(open(f, errors='replace').read())
        except OSError:
            pass
    classes_in = {}
    for f, s in text.items():
        if f.startswith('src/'):
            for c in re.findall(r'^\s*(?:[\w:<>,\s\*&~]+\s)?([A-Za-z_]\w*)::~?[A-Za-z_]\w*\s*\(', s, flags=re.M):
                classes_in.setdefault(c, set()).add(f)
    port = ''
    for base, _, names in os.walk('../mkgp2-pc/port/patches'):
        for n in names:
            try:
                port += open(os.path.join(base, n), errors='replace').read()
            except OSError:
                pass
    tips = tips_names()
    starts = unit_starts()
    defre = re.compile(
        r'^(?:static\s+|inline\s+|extern\s+"C"\s+|extern\s+"C\+\+"\s+)*'
        r'(?:const\s+)?[A-Za-z_][\w\s\*&:<>]*?[\s\*&]([A-Za-z_]\w*)\s*\(\s*'
        r'(?:const\s+)?(?:struct\s+|class\s+)?([A-Za-z_]\w*)\s*\*\s*(?:const\s+)?(\w+)?\s*[,)]',
        re.M)
    targets = args or [f for f in text if f.startswith('src/') and (f.endswith('.cpp') or f.endswith('.c'))]
    rows = []
    for f in targets:
        s = text.get(f)
        if s is None:
            continue
        for m in defre.finditer(s):
            name, cls = m.group(1), m.group(2)
            if cls not in classes_in or f not in classes_in[cls]:
                continue
            tail = s[m.end():m.end() + 400]
            close = tail.find(')')
            after = tail[close + 1:close + 40] if close >= 0 else ''
            if not re.match(r'\s*(const\s*)?\{', after):
                continue
            line = s[:m.start()].count('\n') + 1
            kind, why = 'member', ''
            uses = []
            for g, t in text.items():
                for u in re.finditer(r'(?<![\w:.>/])' + re.escape(name) + r'\b(?!\.h)(\s*\()?', t):
                    uses.append((g, u, t))
            addr = [g for g, u, t in uses if not u.group(1)
                    and not re.match(r'[\w\s\*&:<>,"]*$', t[t.rfind('\n', 0, u.start()) + 1:u.start()] or 'x')]
            ccallers = sorted({g for g, u, t in uses if g.endswith('.c') and u.group(1)})
            casts = []
            for g, u, t in uses:
                if u.group(1):
                    arg = t[u.end():u.end() + 60]
                    if re.match(r'\s*\(\s*(?:struct\s+)?\w+\s*\*\s*\)|\s*\(\s*void\s*\*', arg) or re.match(r'\s*\(\s*\w+\s*\*\s*\)', arg):
                        casts.append(g)
            if f.startswith(SDK_DIRS):
                kind, why = 'keep', 'SDK / library code'
            elif f.endswith('.c'):
                kind, why = 'keep', 'C unit'
            elif addr:
                kind, why = 'keep', 'address taken in ' + ', '.join(sorted(set(addr))[:3])
            elif ccallers:
                kind, why = 'keep', 'C caller ' + ', '.join(ccallers[:3])
            elif name in tips:
                kind, why = 'tips', ''
            elif casts:
                kind, why = 'unknown', 'cast first argument in ' + ', '.join(sorted(set(casts))[:3])
            elif re.search(r'\b' + re.escape(name) + r'\b', port):
                kind, why = 'unknown', 'named by mkgp2-pc patches'
            rows.append((lane(f, starts), kind, f, line, name, cls, why))
    rows.sort()
    if tsv:
        with open(tsv, 'w') as o:
            o.write('lane\tclass\tfile\tline\tfunction\tclass_of_arg\twhy\n')
            for r in rows:
                o.write('\t'.join(str(x) for x in r) + '\n')
    if listing:
        for r in rows:
            print('lane %s %-7s %s:%d %s (%s) %s' % r)
    counts = {}
    for r in rows:
        counts.setdefault(r[1], [0, 0, 0, 0])[r[0]] += 1
    print('class    total  lane1 lane2 lane3 (0 = no unit)')
    for k in ('member', 'keep', 'tips', 'unknown'):
        c = counts.get(k, [0, 0, 0, 0])
        print('%-8s %5d  %5d %5d %5d  (%d)' % (k, sum(c), c[1], c[2], c[3], c[0]))


if __name__ == '__main__':
    main()
