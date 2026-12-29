#!/usr/bin/env python3
"""Try a small clean-up at every place it fits and keep it where the object
stays the same.

    python3 -I tools/helpers/try_rewrites.py list RULE [FILE_REGEX]
    python3 -I tools/helpers/try_rewrites.py try RULE [FILE_REGEX]

Rules:
    blocks  bare `{ ... }` blocks lose their braces. A block straight under a
            `case` label stays when it declares something, and so does one a
            `goto` jumps over (only tools/host_check.py sees that one).
    decls   `float x;` and a later `x = ...;` in the same block become one
            declaration at the assignment.
    fors    `int i;` and `for (i = 0; ...)` become `for (int i = 0; ...)` when
            nothing outside its loops reads i.
    elseif  `} else { if (...) {...} }` becomes `} else if (...) {...}`.
    compound  `x = x + y;` becomes `x += y;`.
    truth   `(a < b) ? 1 : 0` becomes `(a < b)`.
    return  `if (a < b) return 1; return 0;` becomes `return a < b;`.

`try` rewrites one place per file in each round, builds once, compares the
whole object (code, data, exception tables) with the one from before and puts
back what changed. Where `decls` refuses, the variable really was declared at
the top of its block: moving all variables of a block together (12-29, 93
blocks) never matched where moving one did not. A round takes about 3 s. Run it from the root of a built
tree, then tools/host_check.py --all.
"""
import concurrent.futures, glob, os, re, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sweep_inline import OBJDUMP, SKIP, code_of, ok, rd, sh, wr

DATA = ['.rodata', '.data', '.sdata', '.sdata2', 'extab', 'extabindex', '.ctors', '.bss', '.sbss']


def obj_of(path):
    return 'build/GNLJ82/' + path[:-4] + '.o'


def object_of(path):
    """Code, data and section sizes of the file's object; '' when it did not compile."""
    if not os.path.exists(obj_of(path)):
        return ''
    dump = subprocess.run([OBJDUMP, '-s', '-h'] + [a for s in DATA for a in ('-j', s)] + [obj_of(path)],
                          capture_output=True, text=True).stdout
    sizes = re.findall(r'^\s*\d+ (\S+)\s+(\w{8})', subprocess.run(
        [OBJDUMP, '-h', obj_of(path)], capture_output=True, text=True).stdout, re.M)
    dump = '\n'.join(l for l in dump.split('\n') if re.match(r' [0-9a-f]{4,} |Contents', l))
    return code_of(path) + dump + str([s for s in sizes if not s[0].startswith(('.debug', '.line', '.comment', '.mwcats'))])


def objects(files):
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        return dict(zip(files, pool.map(object_of, files)))


def indent(line):
    return len(line) - len(line.lstrip())


def parent(lines, i, ind):
    k = i - 1
    while k > 0 and (not lines[k].strip() or indent(lines[k]) >= ind):
        k -= 1
    return k


def block_end(lines, i, ind):
    """The line that closes the block line i (at indent ind) is in."""
    for j in range(i + 1, len(lines)):
        if lines[j].strip() and not lines[j].startswith('#') and indent(lines[j]) < ind:
            return j
    return len(lines)


def blocks(text):
    lines, found = text.split('\n'), []
    for i, line in enumerate(lines):
        if not re.match(r'^\s+\{\s*$', line):
            continue
        k = i - 1
        while k > 0 and re.match(r'\s*($|/\*.*\*/$|\*|/\*)', lines[k]):
            k -= 1
        before = re.sub(r'\s*/\*.*\*/\s*$', '', lines[k]).rstrip()
        if not before.endswith((';', '{', '}')) or re.search(r'=\s*\{$', before):
            continue
        ind = indent(line)
        if re.match(r'\s*(case\b|default\s*:)', lines[parent(lines, i, ind)]):
            continue
        end = block_end(lines, i, ind + 1)
        if end < len(lines) and re.match(r'^\s*\}\s*$', lines[end]) and indent(lines[end]) == ind:
            inner = [re.sub('^    ', '', l) for l in lines[i + 1:end]]
            found.append((i, lines[:i] + inner + lines[end + 1:], i))
    return [(i, '\n'.join(l), n) for i, l, n in found]


DECL = re.compile(r'^(\s+)((?:const |unsigned |signed |struct )*[A-Za-z_][\w:]*(?:<[^;=()]*>)?(?: ?\*+| ))\s*(\w+(?:, \w+)*);\s*$')
NOT_A_TYPE = ('return', 'delete', 'goto', 'else', 'extern', 'typedef', 'struct', 'static', 'volatile')


def decls(text):
    lines, found = text.split('\n'), []
    bare = [re.sub(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//.*', '', l) for l in lines]
    for i, line in enumerate(lines):
        m = DECL.match(line)
        if not m or m[2].strip() in NOT_A_TYPE or (m[2].endswith('*') and ',' in m[3]):
            continue
        ind, names = len(m[1]), m[3].split(', ')
        kind = m[2] if m[2].endswith('*') else m[2].rstrip() + ' '
        for n, name in enumerate(names):
            word = re.compile(r'\b%s\b' % name)
            j = next((j for j in range(i + 1, block_end(lines, i, ind)) if word.search(bare[j])), None)
            a = j and re.match(r'^(\s+)%s = (.*)$' % name, lines[j])
            if not a or len(a[1]) != ind or word.search(a[2].split(';')[0]):
                continue
            if any(re.search(r'\bgoto\b', l) for l in bare[i:j]):
                continue  # C++ does not let a goto pass an initialized declaration
            rest = names[:n] + names[n + 1:]
            head = [m[1] + kind + ', '.join(rest) + ';'] if rest else []
            new = lines[:i] + head + lines[i + 1:j] + [m[1] + kind + name + ' = ' + a[2]] + lines[j + 1:]
            if not rest and not new[i].strip() and new[i - 1].rstrip().endswith('{'):
                del new[i]
            found.append((i, '\n'.join(new), i))
    return found


INTS = re.compile(r'^(\s+)((?:unsigned |signed )?(?:int|short|char|long)|unsigned|s32|u32|s16|u16|u8|size_t) (\w+(?:, \w+)*);\s*$')


def fors(text):
    lines, found = text.split('\n'), []
    bare = [re.sub(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//.*', '', l) for l in lines]
    for i, line in enumerate(lines):
        m = INTS.match(line)
        if not m:
            continue
        names = m[3].split(', ')
        for n, name in enumerate(names):
            word, start = re.compile(r'\b%s\b' % name), re.compile(r'^(\s*(?:\} else )?for \()%s = ' % name)
            j, end, heads = i + 1, block_end(lines, i, len(m[1])), []
            while j < end:
                if not word.search(bare[j]):
                    j += 1
                    continue
                if not start.match(lines[j]):
                    heads = []
                    break
                heads.append(j)
                ind, k = indent(lines[j]), j + 1
                while k < end and (not lines[k].strip() or indent(lines[k]) > ind):
                    k += 1
                j = k + 1 if k < end and re.match(r'\s*\}\s*$', lines[k]) else k
            if not heads:
                continue
            new = list(lines)
            for h in heads:
                new[h] = start.sub(lambda x: x[1] + m[2] + ' ' + name + ' = ', new[h])
            rest = names[:n] + names[n + 1:]
            if rest:
                new[i] = '%s%s %s;' % (m[1], m[2], ', '.join(rest))
            else:
                del new[i]
                if not new[i].strip() and new[i - 1].rstrip().endswith('{'):
                    del new[i]
            found.append((i, '\n'.join(new), i))
    return found


def elseif(text):
    lines, found = text.split('\n'), []
    for i, line in enumerate(lines[:-1]):
        if not re.match(r'^\s*\} else \{\s*$', line) or not re.match(r'^\s*if \(', lines[i + 1]):
            continue
        ind = indent(line)
        end = block_end(lines, i, ind + 1)
        inner = [l for l in lines[i + 1:end] if l.strip() and indent(l) == ind + 4]
        # one if statement and nothing else: its head and the lines that close or go on with it
        if end == len(lines) or not re.match(r'^\s*\}\s*$', lines[end]) or '{' not in ''.join(lines[i + 1:i + 6]):
            continue
        if any(not re.match(r'\s*\}', l) for l in inner[1:]) or not re.match(r'^\s*\}\s*$', inner[-1]):
            continue
        if any(re.match(r'^\s*\}\s*$', l) for l in inner[:-1]) or any(l.startswith('#') for l in lines[i:end]):
            continue
        body = [re.sub('^    ', '', l) for l in lines[i + 1:end]]
        body[0] = ' ' * ind + '} else ' + body[0].lstrip()
        found.append((i, '\n'.join(lines[:i] + body + lines[end + 1:]), i + 1))
    return found


def by_pattern(pattern, make):
    """A rule from a regular expression: make(match) is the new text or None."""
    def rule(text):
        found = []
        for m in re.finditer(pattern, text, re.M):
            new = make(m)
            if new is not None:
                line = text.count('\n', 0, m.start())
                found.append((line, text[:m.start()] + new + text[m.end():], line))
        return found
    return rule


def compound(m):
    """x = x + y; only where y is one term, so that the order of a float sum stays."""
    flat, depth = '', 0
    for c in m[4]:
        depth -= c in ')]'
        flat += c if depth == 0 else ''
        depth += c in '(['
    if re.search(r' [-+&|^?<>=!]+ ', flat) or (m[3] in '*/' and re.search(r' [*/%] ', flat)):
        return None
    return '%s%s %s= %s;' % (m[1], m[2], m[3], m[4])


RULES = {
    'blocks': blocks, 'decls': decls, 'fors': fors, 'elseif': elseif,
    'compound': by_pattern(r'^(\s*)([\w.>\[\]-]+) = \2 ([-+*/|&^]) ([^;\n]+);', compound),
    'truth': by_pattern(r'\(([^()?;\n]*(?:\([^()]*\)[^()?;\n]*)* (?:[<>]=?|[!=]=) [^()?;\n]*(?:\([^()]*\))?)\) \? 1 : 0',
                        lambda m: '(' + m[1] + ')'),
    'return': by_pattern(r'^( *)if \((.*)\) (?:\{\s*)?return 1;\s*(?:\}\s*)?return 0;',
                         lambda m: m[1] + 'return ' + m[2] + ';'),
}


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('list', 'try') or sys.argv[2] not in RULES:
        sys.exit(__doc__)
    rule = RULES[sys.argv[2]]
    only = sys.argv[3] if len(sys.argv) > 3 else ''
    files = [f for f in sorted(glob.glob('src/game/**/*.cpp', recursive=True))
             if not re.search(SKIP, f) and re.search(only, f) and rule(rd(f))]
    if sys.argv[1] == 'list':
        for f in files:
            print(f, ' '.join(str(c[0] + 1) for c in rule(rd(f))))
        return
    start, before = time.time(), objects(files)
    at, seen, kept, refused = dict.fromkeys(files, 0), {f: set() for f in files}, 0, {}
    while time.time() - start < 85:
        tried = {}
        for f in files:
            old = rd(f)
            c = next((c for c in rule(old) if (c[0], c[1]) not in seen[f] and c[0] >= at[f]), None)
            if c:
                tried[f] = (old, c)
                wr(f, c[1])
                if os.path.exists(obj_of(f)):
                    os.remove(obj_of(f))
        if not tried:
            break
        sh('ninja -k0')
        after = objects(list(tried))
        for f, (old, c) in tried.items():
            if after[f] == before[f]:
                kept += 1
                at[f] = c[2]
            else:
                wr(f, old)
                seen[f].add((c[0], c[1]))
                refused.setdefault(f, []).append(c[0] + 1)
    left = {f: at[f] for f in files if any(c[0] >= at[f] and (c[0], c[1]) not in seen[f] for c in rule(rd(f)))}
    print('kept', kept, 'refused', sum(map(len, refused.values())), 'files not finished', len(left),
          'main.dol', ok(), '%d s' % (time.time() - start))
    print('refused:', ' '.join('%s:%s' % (f[9:], ','.join(map(str, r))) for f, r in refused.items()))


if __name__ == '__main__':
    main()
