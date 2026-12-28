#!/usr/bin/env python3
"""Put the functions of a source file into the reverse of their order.

    python3 tools/helpers/reverse_source.py src/game/FILE.cpp [--write]

For a unit built with `-inline deferred` the compiler generates the
functions from the last to the first, so the source runs from the highest
address to the lowest (a class starts with its constructor).  This turns a
file written in address order into the original order.  docs/matching_rules.md
(section 0, 2026-12-28 08:10Z) says which files were written that way.

Data, types, macros and includes stay in front, in their order (it decides
their place in the data sections).  Inline helpers and templates move to just
before the first function that uses them.  A section heading (a comment with
`----`) goes to the first function of its group.  Functions between
`extern "C" {` and `}` keep their linkage: a name the headers declare needs
nothing, `--linkage NAME,...` lists those that get a prefix, and `--proto
NAME,...` the free functions that are called before their definition and have
no declaration in a header.

Without --write the result is printed.  tools/helpers/reverse_check.py finds
the two lists and compares the object files.
"""
import re
import sys

COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
TYPE = re.compile(r'\s*(typedef|struct|class|enum|union|namespace)\b[^()]*$')


def bare(text):
    return COMMENT.sub('', text)


def skip(s, i):
    """The end of the comment or literal that starts at i, or None."""
    if s.startswith('//', i):
        j = s.find('\n', i)
        return len(s) if j < 0 else j
    if s.startswith('/*', i):
        return s.index('*/', i) + 2
    if s[i] in '"\'':
        j = i + 1
        while s[j] != s[i]:
            j += 2 if s[j] == '\\' else 1
        return j + 1
    return None


class Item:
    def __init__(self, kind, lead, text, c_linkage, head=''):
        self.kind = kind            # function, inline, decl, pre, open, close
        self.lead = lead            # blank lines and comments in front
        self.text = text
        self.c_linkage = c_linkage
        self.head = head
        m = re.search(r'\(\*(\w+)\(', head) or re.search(r'([~\w:<>]+|operator\s*\S+?)\s*\(', head)
        self.name = m.group(1) if m else ''


def items(s):
    out, i, n, linkage = [], 0, len(s), []
    opener = re.compile(r'extern\s+"C(\+\+)?"\s*\{')
    while i < n:
        begin = i
        while i < n:
            if s[i].isspace():
                i += 1
            elif s.startswith(('//', '/*'), i):
                i = skip(s, i)
            else:
                break
        lead, in_c = s[begin:i], bool(linkage and linkage[-1])
        if i >= n:
            out.append(Item('decl', lead, '', in_c))
            break
        if s[i] == '#':
            j = i
            while True:
                j = s.find('\n', j)
                if j < 0:
                    j = n - 1
                    break
                if s[j - 1] != '\\':
                    break
                j += 1
            out.append(Item('pre', lead, s[i:j + 1], in_c))
            i = j + 1
            continue
        m = opener.match(s, i)
        if m:
            linkage.append(m.group(1) is None)
            out.append(Item('open', lead, m.group(0), in_c))
            i = m.end()
            continue
        if s[i] == '}':
            linkage.pop()
            j = re.compile(r'\}[ \t]*(/\*[^\n]*?\*/|//[^\n]*)?[ \t]*\n?').match(s, i).end()
            out.append(Item('close', lead, s[i:j].rstrip() + '\n', in_c))
            i = j
            continue
        j, depth, parens, seen_paren, assigned, brace = i, 0, 0, False, False, -1
        is_function = False
        while True:
            k = skip(s, j)
            if k is not None:
                j = k
                continue
            c = s[j]
            j += 1
            if c == '(':
                parens += 1
                seen_paren = seen_paren or depth == 0
            elif c == ')':
                parens -= 1
            elif c == '=' and depth == 0 and parens == 0 and 'operator' not in s[i:j]:
                assigned = True
            elif c == '{':
                if depth == 0 and brace < 0:
                    brace = j - 1
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0 and parens == 0 and seen_paren and not assigned \
                        and not TYPE.match(bare(s[i:brace])):
                    is_function = True
                    break
            elif c == ';' and depth == 0 and parens == 0:
                break
        m = re.compile(r'[ \t]*(/\*[^\n]*?\*/|//[^\n]*)?[ \t]*\n').match(s, j)
        if m:
            j = m.end()
        head = bare(s[i:brace]).strip() if is_function else ''
        kind = 'decl'
        if is_function:
            kind = 'inline' if re.search(r'\binline\b|\btemplate\b', head) else 'function'
        out.append(Item(kind, lead, s[i:j], in_c, head))
        i = j
    return out


def join_conditionals(all_items):
    """An #if ... #endif region with one function in it moves with it."""
    out, k = [], 0
    while k < len(all_items):
        x = all_items[k]
        if x.kind == 'pre' and re.match(r'#\s*if', x.text):
            depth, end = 0, k
            while True:
                t = all_items[end]
                if t.kind == 'pre':
                    depth += bool(re.match(r'#\s*if', t.text)) - bool(re.match(r'#\s*endif', t.text))
                    if depth == 0:
                        break
                end += 1
            region = all_items[k:end + 1]
            inside = [t for t in region if t.kind == 'function']
            if len({t.name for t in inside}) > 1 or inside and any(t.kind in ('open', 'close') for t in region):
                raise SystemExit('a conditional region with several functions: ' + ', '.join(t.name for t in inside))
            if inside:
                region[0].lead, lead = '', region[0].lead
                out.append(Item('function', lead, ''.join(t.lead + t.text for t in region), x.c_linkage, inside[0].head))
            else:
                out += region
            k = end + 1
            continue
        out.append(x)
        k += 1
    return out


def split_heading(lead):
    """(heading, rest): the last `----` heading in a lead and what follows it."""
    found = [m for m in COMMENT.finditer(lead) if '----' in m.group(0) and '\n' not in m.group(0)]
    if not found:
        return None, lead
    m = found[-1]
    return m.group(0), lead[:m.start()].rstrip('\n') + '\n' + lead[m.end():].lstrip('\n')


def reverse(s, linkage=(), protos=()):
    all_items = join_conditionals(items(s))
    first = next((k for k, x in enumerate(all_items) if x.kind == 'function'), None)
    if first is None:
        return s, []
    # a heading belongs to the functions up to the next one
    group, heading = -1, {}
    for x in all_items:
        title, rest = split_heading(x.lead)
        if title and x.kind != 'pre':
            group += 1
            heading[group] = title
            x.lead = rest
        x.group = group
    # a function's comment that stands in front of its includes stays with it
    waiting = ''
    for x in all_items[first + 1:]:
        if x.kind == 'pre' and x.text.startswith('#include') and x.lead.strip():
            waiting += x.lead.rstrip('\n') + '\n'
            x.lead = '\n'
        elif x.kind in ('function', 'inline') and waiting:
            x.lead = waiting + x.lead.lstrip('\n')
            waiting = ''
        elif waiting and x.kind == 'decl':
            x.lead = waiting + x.lead.lstrip('\n')
            waiting = ''
    functions = [x for x in all_items if x.kind == 'function']
    helpers = [x for x in all_items if x.kind == 'inline']
    front = [x for x in all_items if x.kind not in ('function', 'inline')]
    words = {id(x): set(re.findall(r'\w+', bare(x.text))) for x in functions + helpers + front}
    placed, out = set(), []

    def key(x):
        return x.name.split('::')[-1].lstrip('~')

    def pull(x, members=True):
        """Emit the helpers x needs, in their own order."""
        todo, need = [x], set()
        while todo:
            y = todo.pop()
            for h in helpers:
                if '::' in h.name and not members:
                    continue
                if id(h) not in placed | need and h is not x and key(h) in words[id(y)]:
                    need.add(id(h))
                    todo.append(h)
        out.extend(h for h in helpers if id(h) in need)
        placed.update(need)

    text, blocks = [], []
    defines = re.findall(r'(?m)^#\s*define\s+(\w+)', s)
    for x in front:
        gone = re.match(r'#\s*undef\s+(\w+)', x.text)
        if gone and defines.count(gone.group(1)) < 2:
            continue            # its users stand behind it now
        n = len(out)
        if x.kind == 'decl':
            pull(x, members=False)
        text += [h.lead + h.text for h in out[n:]]
        if text and not text[-1].endswith('\n') and not x.lead.startswith((' ', '\n')):
            text.append('\n')
        text.append(x.lead + x.text)
    out.clear()
    result = re.sub(r'(?m)^extern\s+"C"\s*\{\s*\}[ \t]*(/\*[^\n]*?\*/)?\n?', '', ''.join(text)).rstrip('\n') + '\n'
    declared = [x for x in functions if x.name in protos]
    if declared:
        result += '\n' + ''.join('%s%s;\n' % ('extern "C" ' if x.name in linkage and not re.match('extern|static', x.head) else '',
                                              re.sub(r'\s+', ' ', x.head)) for x in declared)
    last = None
    for x in reversed(functions):
        n = len(out)
        pull(x)
        if x.group != last:
            if x.group in heading:
                blocks.append(heading[x.group])
            last = x.group
        for h in out[n:]:
            blocks.append((h.lead.strip('\n') + '\n' + h.text).strip('\n') if h.lead.strip() else h.text.strip('\n'))
        needs = x.name in linkage and x.name not in protos and not x.text.startswith(('extern "C"', 'static'))
        prefix = 'extern "C" ' if needs else ''
        body = prefix + re.sub(r'^extern "C\+\+" ', '', x.text)
        blocks.append((x.lead.strip('\n') + '\n' + body).strip('\n') if x.lead.strip() else body.strip('\n'))
    out.clear()
    for h in helpers:               # used by nothing: they stay behind the data
        if id(h) not in placed:
            pull(h)
            placed.add(id(h))
            out.append(h)
    result += ''.join('\n' + (h.lead.strip('\n') + '\n' + h.text).strip('\n') + '\n' for h in out)
    return result + '\n' + '\n\n'.join(blocks) + '\n', functions


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) < 1:
        raise SystemExit(__doc__)

    def names(option):
        return tuple(sys.argv[sys.argv.index(option) + 1].split(',')) if option in sys.argv else ()
    text, _ = reverse(open(args[0], encoding='utf-8').read(), names('--linkage'), names('--proto'))
    if '--write' in sys.argv:
        open(args[0], 'w', encoding='utf-8').write(text)
    else:
        sys.stdout.write(text)


if __name__ == '__main__':
    main()
