#!/usr/bin/env python3
"""Re-check the hand-written declarations that carry a reason.

    python3 -I tools/recheck_reasons.py [--range LO-HI]... [--outside-game] [SRC...]
                                        [--write] [--commit] [--report FILE]

A unit keeps a prototype or an `extern` of its own instead of including the
owner's header only with a comment that says why. Many of those reasons went
stale when the headers were fixed. For each unit this runs
tools/helpers/decl_to_header.py --all (every declaration, reasoned or not,
against the headers that declare the same name; a change is kept only when
the unit compiles to the same code). With --write, a unit that changed is
then checked like a push:

  * main.dol is rebuilt and must match config/GNLJ82/build.sha1;
  * tools/data_key_check.py on the unit must not find more misplaced keys
    than before (fixable ones are fixed with --write): main.dol can match
    while a literal's or a string's key names another object;
  * tools/extab_renumber.py on the unit must report ok (a stale entry with no
    RISKY one is fixed with --write; RISKY reverts the unit);
  * tools/host_check.py on the unit must report 0 new or worse.

When main.dol or extab fails, the header has moved the unit's `@N` numbers;
tools/fix_at_keys.py --rank HEAD puts the json's keys back on the same
objects and the checks run once more.

A unit that fails any of these goes back to what it was, and the report
lists the lines it had removed with the check that failed (decl_to_header
compares the unit's own code only: a header can still move data or change
what the linker sees, so main.dol differs; an `@N` that moves makes extab
RISKY; the port's clang can reject what MWCC takes). With --commit each
unit that passed becomes one commit (data_key_check and a clean build after a
header change stay the caller's job; this tool never edits a header).

For every declaration that stays, the report gives the comment it carries
now and what the header attempt said (the compiler's first message, "other
code" when it built but compiled differently, "no header" when no header
declares the name), so that the comment can be checked against it:

    src/game/Foo.c:12: Bar_Get
        reason now: KartItem.h's Bar_Get takes a clGame *; this unit passes a ...
        header try: game/KartItem.h: other code

Units: SRC files, and/or every unit whose .text starts in LO-HI
(config/GNLJ82/splits.txt, e.g. --range 80000000-800D0000), and/or with
--outside-game every unit under src/ that is not under src/game/.
"""
import argparse
import difflib
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, 'tools')
import restoration  # noqa: E402

DECL_TO_HEADER = 'tools/helpers/decl_to_header.py'


def run(cmd, timeout=3600):
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', timeout=timeout)
    return r.returncode, r.stdout + r.stderr


def units_in_range(lo, hi):
    out, unit = [], None
    for ln in open('config/GNLJ82/splits.txt'):
        m = re.match(r'^(\S.*):\s*$', ln)
        if m:
            unit = m[1]
            continue
        m = re.match(r'\s+\.text\s+start:0x([0-9A-Fa-f]+)', ln)
        if m and unit and lo <= int(m[1], 16) < hi and os.path.exists('src/' + unit):
            out.append('src/' + unit)
    return out


def units_outside_game():
    out, unit = [], None
    for ln in open('config/GNLJ82/splits.txt'):
        m = re.match(r'^(\S.*):\s*$', ln)
        if m:
            unit = m[1]
            if not unit.startswith('game/') and os.path.exists('src/' + unit) \
                    and re.search(r'\.(c|cpp|cp)$', unit):
                out.append('src/' + unit)
    return out


def reason_of(lines, i):
    """The comment on line i, or the block of comment lines right above it."""
    m = re.search(r'(//.*|/\*.*)$', lines[i])
    if m:
        return m[1].strip()
    j, got = i - 1, []
    while j >= 0 and re.match(r'\s*(//|/\*|\*)', lines[j]):
        got.append(lines[j].strip())
        j -= 1
    return ' '.join(reversed(got)) or '(none)'


def line_of(text, name):
    code = restoration.COMMENT.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), text)
    for m in restoration.FILE_SCOPE_DECL.finditer(code):
        if re.search(r'\b%s\s*[\(\[;,]' % re.escape(name), m[0]):
            # the line that holds the name, not the start of the statement
            p = m.start() + re.search(r'\b%s\b' % re.escape(name), m[0]).start()
            return text.count('\n', 0, p)
    return None


def expected_sha():
    return open('config/GNLJ82/build.sha1').read().split()[0]


def image_ok():
    run(['ninja', 'build/GNLJ82/main.dol'])
    if not os.path.exists('build/GNLJ82/main.dol'):
        return False, 'main.dol not built'
    _, out = run(['sha1sum', 'build/GNLJ82/main.dol'])
    sha = out.split()[0]
    return sha == expected_sha(), 'main.dol ' + sha[:12]


def extab_ok(src):
    _, out = run([sys.executable, '-I', 'tools/extab_renumber.py', src])
    last = out.strip().split('\n')[-1] if out.strip() else ''
    if ': ok' in last:
        return True, 'extab ok'
    if 'RISKY' in out and not re.search(r'\b0 RISKY', out):
        return False, 'extab RISKY'
    run([sys.executable, '-I', 'tools/extab_renumber.py', '--write', src])
    _, out = run([sys.executable, '-I', 'tools/extab_renumber.py', src])
    return ': ok' in out, 'extab renumbered'


def misplaced(src):
    _, out = run([sys.executable, '-I', 'tools/data_key_check.py', src])
    m = re.search(r'misplaced (\d+) fixable (\d+)', out)
    return (int(m[1]), int(m[2])) if m else (10 ** 6, 0)


def keys_ok(src, before):
    """The unit's other @N keys (literals, strings, .sdata) on the same objects."""
    for _ in range(3):
        bad, fixable = misplaced(src)
        if bad <= before:
            return True, 'data keys ok'
        if not fixable:
            break
        run([sys.executable, '-I', 'tools/data_key_check.py', '--write', src])
        run(['ninja', 'build/GNLJ82/main.dol'])
    return False, 'data keys misplaced %d (was %d)' % (bad, before)


def host_ok(src):
    _, out = run([sys.executable, '-I', 'tools/host_check.py', src])
    return '0 new or worse' in out, 'host_check ' + ('ok' if '0 new or worse' in out else 'NEW')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', nargs='*')
    ap.add_argument('--range', action='append', default=[], metavar='LO-HI')
    ap.add_argument('--outside-game', action='store_true')
    ap.add_argument('--write', action='store_true', help='keep what passes the checks')
    ap.add_argument('--commit', action='store_true', help='with --write: one commit per unit')
    ap.add_argument('--report', metavar='FILE', help='also write the report here')
    a = ap.parse_args()
    if a.commit and not a.write:
        ap.error('--commit needs --write')
    units = list(a.src)
    for r in a.range:
        lo, hi = (int(x, 16) for x in r.split('-'))
        units += units_in_range(lo, hi)
    if a.outside_game:
        units += units_outside_game()
    units = list(dict.fromkeys(units))
    if not units:
        ap.error('no units')
    report, replaced, quiet = [], 0, 0
    for n, src in enumerate(units, 1):
        before = open(src, encoding='utf-8', errors='surrogateescape').read()
        rjson = open('tools/extab_user_renames.json', encoding='utf-8').read()
        keys_before = misplaced(src)[0] if a.write else 0
        cmd = [sys.executable, '-I', DECL_TO_HEADER, '--all'] + (['--write'] if a.write else []) + [src]
        _, out = run(cmd)
        stays = re.findall(r'^  \S+: (.+?) stays \((.*)\)$', out, re.M)
        m = re.search(r'^replaced (\d+)', out, re.M)
        got = int(m[1]) if m else 0
        status = 'replaced %d' % got if got else 'nothing replaced'
        if not m:
            status = 'decl_to_header: ' + (out.strip().split('\n') or ['?'])[-1][:150]
        if a.write and got:
            checks = []
            for attempt in (0, 1):
                checks = []
                for check in (lambda: image_ok(), lambda: keys_ok(src, keys_before),
                              lambda: image_ok(), lambda: extab_ok(src), lambda: host_ok(src)):
                    ok, what = check()
                    checks.append(what)
                    if not ok:
                        break
                if ok or attempt or 'host_check' in checks[-1]:
                    break
                # the header moved the unit's @N numbers: put the json's keys back
                # on the same objects, then check again
                run([sys.executable, '-I', 'tools/fix_at_keys.py', '--rank', 'HEAD', src])
                checks_before = ', '.join(checks)
            if attempt and ok:
                checks.insert(0, 'keys fixed after ' + checks_before)
            if ok:
                replaced += got
                status += ' (' + ', '.join(checks) + ')'
                if a.commit:
                    run(['git', 'add', src, 'tools/extab_user_renames.json'])
                    msg = ('%s: owner headers in place of %d hand-written declaration%s\n\n'
                           'Their reasons no longer held: the unit compiles to the same code\n'
                           'with the header (tools/recheck_reasons.py). Same image.\n'
                           % (os.path.basename(src), got, '' if got == 1 else 's'))
                    trailer = os.environ.get('RECHECK_TRAILER', '')
                    run(['git', 'commit', '-q', '-m', msg + ('\n' + trailer if trailer else '')])
            else:
                after = open(src, encoding='utf-8', errors='surrogateescape').read()
                gone = [ln for ln in difflib.ndiff(before.split('\n'), after.split('\n'))
                        if ln.startswith('- ') and ln[2:].strip()]
                for ln in gone:
                    report.append('%s: %s\n    header try: same unit code, but %s'
                                  % (src, ln[2:].strip()[:200], checks[-1]))
                with open(src, 'w', encoding='utf-8', errors='surrogateescape') as f:
                    f.write(before)
                with open('tools/extab_user_renames.json', 'w', encoding='utf-8') as f:
                    f.write(rjson)
                status += ', reverted (' + ', '.join(checks) + ')'
                stays = re.findall(r'^  \S+: (.+?) stays \((.*)\)$',
                                   run([sys.executable, '-I', DECL_TO_HEADER, '--all', src])[1], re.M)
        print('[%d/%d] %s: %s' % (n, len(units), src, status), flush=True)
        text = open(src, encoding='utf-8', errors='surrogateescape').read()
        lines = text.split('\n')
        for names, why in stays:
            first = names.split(', ')[0]
            i = line_of(text, first)
            where = '%s:%d' % (src, i + 1) if i is not None else src
            reason = reason_of(lines, i) if i is not None else '?'
            if reason == '(none)' and why == 'no header':
                quiet += 1          # defined in an included part, or nobody owns it
                continue
            report.append('%s: %s\n    reason now: %s\n    header try: %s'
                          % (where, names, reason[:300], why))
    if a.write:
        run(['ninja', 'build/GNLJ82/main.dol'])
    print('\n'.join(report))
    print('replaced %d; %d declarations stay (and %d with no comment and no header, not listed)'
          % (replaced, len(report), quiet))
    if a.report:
        with open(a.report, 'w', encoding='utf-8') as f:
            f.write('\n'.join(report) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
