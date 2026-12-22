#!/usr/bin/env python3
"""Turn named strings that only one table uses back into literals in it.

MWCC creates the string literals of an initializer while it parses it, in
the order the initializer names them, and places them right before the
object. So when a unit defines `const char lbl_X[] = "..."` arrays directly
ahead of a table, in the order the table first names them, and nothing else
uses them, the original most likely wrote literals in the table. This
rewrites such tables (only the run of strings that ends right at the table
and matches its order), leaving everything else alone.

Literals of eight bytes or less would go to .sdata2 under -rostr, so a run
stops at a string that short. Always rebuild and check main.dol.

Usage: python3 -I tools/inline_table_strings.py FILE... [--dry-run]
"""
import re
import subprocess
import sys

DEF = re.compile(r'^(?:static |extern (?:"C" )?)?(?:const )?char (\w+)\[\w*\] = ("(?:[^"\\]|\\.)*");[ \t]*\n(?:[ \t]*\n)*', re.M)
EXTERN = r'^extern (?:"C" )?(?:const )?char %s\[\w*\];[ \t]*\n'
TABLE = re.compile(r'^[^\n;{}]*?\b(\w+)\s*\[\w*\]\s*=\s*\{', re.M)


def literal_len(lit):
    body = lit[1:-1]
    # Sources keep Japanese text as UTF-8; the compiler sees Shift JIS.
    try:
        body = body.encode('latin-1').decode('utf-8').encode('cp932').decode('latin-1')
    except (UnicodeDecodeError, UnicodeEncodeError):
        pass
    n = 0
    i = 0
    while i < len(body):
        if body[i] == '\\':
            i += 1
            if body[i] in '01234567':
                j = i
                while j < len(body) and j < i + 3 and body[j] in '01234567':
                    j += 1
                i = j
            elif body[i] == 'x':
                i += 1
                while i < len(body) and body[i] in '0123456789abcdefABCDEF':
                    i += 1
            else:
                i += 1
        else:
            i += 1
        n += 1
    return n + 1


def used_elsewhere(name, path):
    out = subprocess.run(['grep', '-rlw', name, 'src', 'include'], capture_output=True, text=True).stdout.split()
    return any(f != path for f in out)


def process(path, dry):
    s = open(path, encoding='latin-1').read()
    total = 0
    while True:
        changed = False
        for t in TABLE.finditer(s):
            start = t.start()
            end = s.index('};', t.end())
            body = s[t.end():end]
            # the run of string definitions right before the table
            run = []
            pos = start
            ends = {m.end(): m for m in DEF.finditer(s, 0, start)}
            while pos in ends:
                m = ends[pos]
                run.insert(0, (m.group(1), m.group(2), m.start(), m.end()))
                pos = m.start()
            if not run:
                continue
            names = [r[0] for r in run]
            refs = re.findall(r'\b(%s)\b' % '|'.join(map(re.escape, names)), body)
            first = []
            for r in refs:
                if r not in first:
                    first.append(r)
            # take the longest suffix of the run that the table names in order
            # and that nothing else uses
            k = len(run)
            take = []
            for i in range(len(run) - 1, -1, -1):
                n, lit = run[i][0], run[i][1]
                if literal_len(lit) <= 8:
                    break
                # Uses after the table are fine (later tables reuse the
                # literal); extern declarations go away.
                decls = len(re.findall(EXTERN % re.escape(n), s, re.M))
                later = len(re.findall(r'\b%s\b' % re.escape(n), s[end:]))
                if len(re.findall(r'\b%s\b' % re.escape(n), s)) != 1 + decls + refs.count(n) + later:
                    break
                if used_elsewhere(n, path):
                    break
                take.insert(0, run[i])
            while take and first[:len(take)] != [r[0] for r in take]:
                take.pop(0)
            if not take or first[:len(take)] != [r[0] for r in take]:
                continue
            lits = {r[0]: r[1] for r in take}
            newbody = re.sub(r'&?\b(%s)\b' % '|'.join(map(re.escape, lits)), lambda m: lits[m.group(1)], body)
            rest = re.sub(r'&?\b(%s)\b' % '|'.join(map(re.escape, lits)), lambda m: lits[m.group(1)], s[end:])
            s = s[:take[0][2]] + s[take[-1][3]:t.end()] + newbody + rest
            for n in lits:
                s = re.sub(EXTERN % re.escape(n), '', s, flags=re.M)
            total += len(take)
            changed = True
            break
        if not changed:
            break
    if total and not dry:
        open(path, 'w', encoding='latin-1').write(s)
    print(f'{path}: {total} strings')


if __name__ == '__main__':
    dry = '--dry-run' in sys.argv
    for p in sys.argv[1:]:
        if p != '--dry-run':
            process(p, dry)
