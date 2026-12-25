#!/usr/bin/env python3
"""Try equivalent spellings all over a function and its inline helpers.

For a natural form that is a few lines off: rewrites one place at a time
(`x == 0` / `!x`, `x != 0` / `x`, operand order, `&a[i]` / `a + i`,
declaration order, const pointer locals, local integer types (int and long
are not the same to the optimiser), a value set at
or after its declaration, `++i` / `i++`), keeps what helps and goes on from
there. Used from a small script:

    exec(open('tools/helpers/spell.py').read())
    spell('src/game/X.cpp', natural_text, 'Function_Symbol', first, last)

`natural_text` is the whole source with the natural form in it, `first` and
`last` are text positions around the function and the helpers it expands.
The tree's build object is the target. Relocation names are not compared.
Read the result before using it: a rewrite may change what the code does
when the types are not what they look like."""
import re
exec(open('tools/helpers/formclimb.py').read())

_X = r'[A-Za-z_]\w*(?:(?:->|\.)\w+|\[[\w.>-]+\]|\([\w&, .>-]*\))*'
_T = r'(?:const )?(?:unsigned |signed )?\w+'


def spellings(t, a, b):
    """(start, end, replacement) for every rewrite between a and b"""
    out = []

    def add(pat, *reps):
        for m in re.finditer(pat, t[a:b], re.M):
            for r in reps:
                n = m.expand(r) if isinstance(r, str) else r(m)
                if n and n != m[0]:
                    out.append((a + m.start(), a + m.end(), n))
    add(r'(?<![\w.>])(%s) == (?:0|NULL)(?=[\s;)&|])(?!\.)' % _X, r'!\1')
    add(r'(?<![\w.>])(%s) != (?:0|NULL)(?=[\s;)&|])(?!\.)' % _X, r'\1')
    add(r'!(%s)(?=[\s;)&|])' % _X, r'\1 == 0')
    add(r'if \((%s)\)' % _X, r'if (\1 != 0)')
    add(r'(?<![\w.>*])(%s) (==|!=|\+|\*) (%s)(?=[;)])' % (_X, _X), r'\3 \2 \1')
    add(r'&(%s)\[(\w+)\]' % r'[A-Za-z_]\w*(?:(?:->|\.)\w+)*', r'(\1 + \2)')
    add(r'\+\+(\w+)(?=[,;)])', r'\1++')
    add(r'(?<![\w.>])(\w+)\+\+(?=[,;)])', r'++\1')
    add(r'^([ \t]+(?:%s)[ *]+\w+(?:\[\w+\])?;)\n([ \t]+(?:%s)[ *]+\w+(?:\[\w+\])?;)\n' % (_T, _T),
        lambda m: None if 'return' in m[0] else m[2] + '\n' + m[1] + '\n')
    add(r'^([ \t]+(?:%s)[ ]*\*[ ]*)(\w+ = )' % _T, lambda m: None if 'return' in m[0] else m[1] + 'const ' + m[2])
    add(r'^([ \t]+)((?:%s)[ *]+)(\w+) = ([^{;]+);' % _T,
        lambda m: None if re.match(r'(return|const)\b', m[2]) else '%s%s%s;\n%s%s = %s;' % (m[1], m[2], m[3], m[1], m[3], m[4]))
    add(r'^([ \t]+)(int|unsigned int|unsigned char|u8|bool|s32|u32|short|long|signed char)( \w+(?: = [^;]+)?;)',
        *[(lambda ty: lambda m: m[1] + ty + m[3])(ty) for ty in ('int', 'long', 'unsigned int', 'unsigned long', 'unsigned char', 'short')])
    return out


def spell(src, text, fn, first, last, secs=55, workers=3, tmp='/tmp/spell', keep=4):
    """greedy with a small beam; prints improvements, returns (lines, text)"""
    score, show = scorer(src, fn, workers, tmp)
    end = time.time() + secs
    base = score(text)
    print(fn, 'natural form:', base, 'lines')
    beam, best, seen, n = [(base, text, last)], (base, text), set(), 1
    with ThreadPoolExecutor(workers) as ex:
        while beam and best[0] and time.time() < end:
            jobs = []
            for sc, t, z in beam:
                for i, j, r in spellings(t, first, z):
                    u = t[:i] + r + t[j:]
                    if u not in seen:
                        seen.add(u)
                        jobs.append((u, z + len(r) - (j - i), t[i:j] + '  =>  ' + r))
            res = list(ex.map(lambda q: score(q[0]) if time.time() < end else 99999, jobs))
            n += sum(x < 99999 for x in res)
            order = sorted(range(len(jobs)), key=lambda k: res[k])
            for k in order[:1]:
                if res[k] < best[0]:
                    best = res[k], jobs[k][0]
                    print(res[k], ' '.join(jobs[k][2].split()), flush=True)
            beam = [(res[k], jobs[k][0], jobs[k][1]) for k in order[:keep] if res[k] <= best[0]]
    print(n, 'forms built')
    print(show(best[1])[:900])
    return best
