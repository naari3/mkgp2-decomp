#!/usr/bin/env python3
"""Names that are still placeholders, over every tracked source (libraries too).

tools/restoration.py already counts fn_ / lbl_ address names, unk_ / field_
members and the decompiler's param_1 / var_r31. This counts the two kinds it
does not see:

  members named by their offset   x10, flag18, word88, value20, b2B, _1C ...
                                  (unk_ / field_ ones are left to restoration.py)
  placeholder argument names      a, b, c, v, p, k, arg, p1, a0, val ... in
                                  function definitions and declarations

Each hit gets a reason when it is not a name still to give:

  members:   unread    a comment on the line says nothing reads it, or that
                       what it holds is not known
             sdk       a library member a public decompilation names the same
                       (tools/sdk_names_checked.txt)
             lib       outside src/game and include/game, no such comment
             check     no such comment
  arguments: sdk       a library argument named as the same function's in a
                       public decompilation (dolsdk2004, melee), so the SDK's
                       own name: tools/sdk_names_checked.txt, written by
                       tools/sdk_names_compare.py. Not counted as a placeholder.
             lib       outside src/game and include/game, no such decompilation
                       to compare with (the Triforce libraries, most of THP,
                       MusyX, parts of TRK)
             colour    r, g, b, a together; w, h; u, v or s, t (size and
                       texture coordinates, counted with the colours)
             matrix    m for a matrix
             callback  the void * argument of a callback
             setter    the one argument of Set* / Get* / Is* ... (the
                       function's name says what it is)
             pair      a, b / p, q of a function on two equal things
                       (Distance, Lerp, Compare, Add, ...), or a numbered
                       run p0, p1, p2
             type      one letter that is the initial of a word of its type,
                       or c for a character
                       (PathEntry *e, Vec *v, Sprite *s)
             owner     a constructor's argument that it stores in a member
                       with the same initial
             math      a vector or matrix helper (Vec*, Mtx*, Quat*, ...)
             check     none of these: a name to give when its meaning is known

    python3 tools/name_census.py             # the table
    python3 tools/name_census.py --list check [--area game_lo]   # the hits of one reason
    python3 tools/name_census.py --json

The areas are restoration.py's: game_lo (below 0x80140000), game_mid
(0x80140000-0x801D0000), game_hi (0x801D0000 and up), game_shared (include/game
and game files without .text), libs (outside src/game).
"""
import argparse, collections, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

SRC_EXT = ('.c', '.cpp', '.cp', '.h', '.hpp', '.inc')
STRIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#[^\n]*(?:\\\n[^\n]*)*',
                   re.S | re.M)
OFFSET_MEMBER = re.compile(r'^(?:x|_|m_?b?|b|w|off_?|ofs_?|var_?|member_?|data_?|val_?|word_?|byte_?|flag_?|flags_?|'
                           r'value_?|work_?|offset_?)(?:0x)?[0-9A-Fa-f]*[0-9][0-9A-Fa-f]*$')
UNK = re.compile(r'^(?:unk|field)_?(?:0x)?[0-9A-Fa-f]+$')
# coordinates and indices are names: x0 y1 u0 v1 i j n t
NOT_OFFSET = re.compile(r'^(?:[xyzuvw][0-3]|[a-z]\d)$')
PLACE = re.compile(r'^(?:[a-hj-mo-suvA-Z]|arg_?\d*|param_?\d*|p\d+|a\d+|v\d+|r\d+|f\d+|in\d+|out\d+|val\d*|'
                   r'value\d+|tmp\d*|temp\d*)$')
KW = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'catch', 'defined'}
UNREAD = re.compile(r'never|nothing|only the|not (?:known|read|used)|unknown|unused|only (?:cleared|set|zeroed)|'
                    r'cleared|not even', re.I)
PAIR = re.compile(r'(Compare|Distance|Lerp|Add|Sub|Max|Min|Dot|Cross|Mul|Swap|Equal|Concat|Blend|Mix|Interp|'
                  r'Diff|Less|Greater|Cmp|Between|Angle|Plane|Occluder|Make|Midpoint|Either|Pair|Bump)', re.I)


def _files(root):
    out = subprocess.run(['git', 'ls-files', '--', 'src', 'include'], cwd=root,
                         capture_output=True, text=True).stdout.split('\n')
    return [f for f in out if f.endswith(SRC_EXT) and '/autodata/' not in f and not f.startswith('include/MSL')]


def _sdk_checked(root):
    out = set()
    try:
        for ln in open(os.path.join(root, 'tools', 'sdk_names_checked.txt'), encoding='utf-8'):
            if ln.strip() and not ln.startswith('#'):
                path, fn, name = ln.split()[:3]
                out.add((path, fn, name))
    except OSError:
        pass
    return out


def _param_reason(area, fn, plist, names, name):
    if area == 'libs':
        return 'lib'
    base = fn.split('::')[-1]
    if {'r', 'g', 'b'} <= set(names) and name in ('r', 'g', 'b', 'a'):
        return 'colour'
    if (name == 'h' and 'w' in names) or (name in ('u', 'v') and {'u', 'v'} <= set(names)) \
            or (name in ('s', 't') and {'s', 't'} <= set(names)):
        return 'colour'
    if name == 'c' and re.search(r'(?:unsigned\s+(?:short|char)|\bchar|wchar_t|u16)\s*\*?\s*c\b', plist):
        return 'type'
    if name == 'm' and re.search(r'float\s*\*?\s*m\s*\[|Mtx\w*\s+m\b|Matrix\w*\s*[&*]?\s*m\b|float\s*\*\s*m\b', plist):
        return 'matrix'
    if re.search(r'\bvoid\s*\*\s*' + re.escape(name) + r'\b', plist) and len(names) <= 2:
        return 'callback'
    if re.match(r'(Set|Get|Is|Has|Can|Add|Scale|Resume|Trigger|Draw)', base) and (len(names) == 1 or
            re.match(r'Set', base) and name == names[-1]):
        return 'setter'
    if re.match(r'^[a-z]\d$', name) and len([n for n in names if n[0] == name[0] and n[1:].isdigit()]) >= 2:
        return 'pair'
    if PAIR.search(base) and len([n for n in names if PLACE.match(n)]) >= 2:
        return 'pair'
    m = re.search(r'([A-Za-z_][\w:<>]*)[\s\*&]*(?:const\s*)?[\s\*&]*' + re.escape(name) + r'\b', plist)
    if len(name) == 1 and m and name.lower() in [w[0].lower() for w in re.findall(r'[A-Z][a-z]*|[a-z]+', m.group(1).split('::')[-1])]:
        return 'type'
    ctor = '::' in fn and base == fn.split('::')[-2]
    if ctor or (re.match(r'cl[A-Z]', fn) and '::' not in fn):
        return 'owner'
    if re.search(r'Vec|Mtx|Math|Quat|Angle|LUT|Lerp|Matrix|Curve|Clamp|Saturate|Wrap', fn):
        return 'math'
    return 'check'


def scan(root=ROOT):
    import restoration as R
    starts = R._unit_text_starts(root)
    stems = {}
    for u, a in starts.items():
        stems.setdefault(os.path.splitext(os.path.basename(u))[0], a)
    sdk = _sdk_checked(root)
    hits = []      # (kind, reason, area, file, line, text)
    for f in _files(root):
        try:
            t = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
        except OSError:
            continue
        lines = t.split('\n')
        code = STRIP.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t)
        area = R._area(f, starts, stems)
        nl = [i for i, c in enumerate(code) if c == '\n']
        import bisect
        lineof = lambda p: bisect.bisect_left(nl, p) + 1

        def params(m, pos, decl):
            plist = m.group(2)
            parts = [re.sub(r'=.*$', '', p.strip()).strip() for p in plist.split(',')]
            names = []
            for p in parts:
                p = re.sub(r'(\[[^\]]*\]\s*)+$', '', p).strip()
                mm = re.search(r'([A-Za-z_]\w*)\s*$', p)
                if not mm or not p[:mm.start()].strip() or p[:mm.start()].strip() in ('const', 'unsigned', 'signed', 'struct', 'enum'):
                    continue
                names.append(mm.group(1))
            for n in names:
                if PLACE.match(n):
                    ln = lineof(pos)
                    why = _param_reason(area, m.group(1), plist, names, n)
                    if why == 'lib' and (f, m.group(1).split('::')[-1], n) in sdk:
                        why = 'sdk'
                    hits.append(('param_decl' if decl else 'param_def', why,
                                 area, f, ln, '%s(%s) %s' % (m.group(1), ' '.join(plist.split())[:100], n)))
        stack = []
        last = 0
        for i, c in enumerate(code):
            if c == '{':
                head = code[last:i]
                if re.search(r'\b(struct|class|union)\b', head) and not re.search(r'\)\s*(const\s*)?$', head):
                    k = 'S'
                elif re.search(r'\bnamespace\b', head) or re.search(r'\bextern\s*$', head):
                    k = 'N'
                elif re.search(r'\benum\b', head) or re.search(r'=\s*$', head):
                    k = 'E'
                else:
                    k = 'B'
                    cur = [s for s in stack if s != 'N']
                    if not cur or cur[-1] == 'S':
                        m = re.search(r'([A-Za-z_~][\w:~]*)\s*\(([^()]*)\)\s*(?:const\s*)?(?::[^{]*)?$', head, re.S)
                        if m and m.group(1) not in KW:
                            params(m, i, False)
                stack.append(k)
                last = i + 1
            elif c == '}':
                if stack:
                    stack.pop()
                last = i + 1
            elif c == ';':
                cur = [s for s in stack if s != 'N']
                stmt = code[last:i]
                if not cur or cur[-1] == 'S':
                    m = re.search(r'([A-Za-z_~][\w:~]*)\s*\(([^()]*)\)\s*(?:const\s*)?(?:=\s*0\s*)?$', stmt, re.S)
                    if m and m.group(1) not in KW and '=' not in stmt.split('(')[0]:
                        params(m, i, True)
                    elif cur and cur[-1] == 'S' and '(' not in stmt:
                        for nm in re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\w+\s*)?(?=,|$)', stmt.strip()):
                            if OFFSET_MEMBER.match(nm) and not UNK.match(nm) and not NOT_OFFSET.match(nm):
                                ln = lineof(i)
                                near = ' '.join(lines[max(0, ln - 5):ln])
                                why = 'unread' if UNREAD.search(near) else 'lib' if area == 'libs' else 'check'
                                if why == 'lib' and (f, '-', nm) in sdk:
                                    why = 'sdk'
                                hits.append(('offset_member', why, area, f, ln, nm))
                last = i + 1
    return hits


def numbers(root=ROOT):
    hits = scan(root)
    out = {}
    for kind in ('offset_member', 'param_def', 'param_decl'):
        hk = [h for h in hits if h[0] == kind]
        by = collections.Counter(h[1] for h in hk)
        hk = [h for h in hk if h[1] != 'sdk']     # the SDK's own names are not placeholders
        areas = collections.Counter(h[2] for h in hk if h[1] == 'check')
        out[kind] = {'count': len(hk), 'reasons': dict(by), 'check_by_area': dict(areas)}
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json', action='store_true')
    ap.add_argument('--list')
    ap.add_argument('--kind')
    ap.add_argument('--area')
    a = ap.parse_args()
    if a.list:
        for h in scan(ROOT):
            if h[1] == a.list and (not a.area or h[2] == a.area) and (not a.kind or h[0] == a.kind):
                print('%s %s:%d %s' % (h[0], h[3], h[4], h[5]))
        return
    d = numbers(ROOT)
    if a.json:
        print(json.dumps(d, indent=1))
        return
    for kind, v in d.items():
        print('%s: %d  %s  check by area %s' % (kind, v['count'], v['reasons'], v['check_by_area']))


if __name__ == '__main__':
    main()
