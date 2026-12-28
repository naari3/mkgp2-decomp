#!/usr/bin/env python3
"""Functions of src/game whose whole body stands written out in another
function of the same file: candidates for a call, since the game was built with automatic
inlining.

Unlike shared_bodies.py the receiver is dropped (`s->x` and `x` are the same)
and names and numbers are all alike, so `s->angle = 0.0f;` finds
`this->angle = angle;`. The member names are kept: they are what identifies a
body. Prints callee, its line, its statement count, caller, line of the run.
Usage: written_out_calls.py [least statements, default 3]
"""
import glob
import re
import sys

KW = set("if else for while do switch case return break continue default".split())
TYPE = r"(?:const |unsigned |signed |struct )*\w+(?: \w+)?[ *&]+"


def norm(line):
    line = line.strip()
    line = re.sub(r"^" + TYPE + r"(?=\w+(?:\[\w+\])? = )", "", line)
    line = re.sub(r"\bthis->", "", line)
    # a member at the end of a chain keeps its name, everything else is `v`
    def name(m):
        text = m[0]
        if text in KW:
            return text
        if re.search(r"->|\.", text):
            return re.split(r"->|\.", text)[-1]
        return text
    line = re.sub(r"[A-Za-z_]\w*(?:\[[^\]\[]*\])?(?:(?:->|\.)[A-Za-z_]\w*(?:\[[^\]\[]*\])?)*", name, line)
    line = re.sub(r"\b(?:0x[0-9A-Fa-f]+|\d+\.\d*(?:e[-+]?\d+)?f?|\d+)\b", "N", line)
    return line


def functions(text):
    pattern = r"^[^\s#/}][^\n;=]*?([\w:~]+)\(([^;{}]*)\)[^;{}\n]*\{\n(.*?)^\}\n"
    for m in re.finditer(pattern, text, re.S | re.M):
        body = re.sub(r"/\*.*?\*/", lambda q: "\n" * q[0].count("\n"), m[3], flags=re.S)
        params = set(re.findall(r"(\w+)\s*(?:,|$)", m[2]))
        # the function's own locals fit any name of the caller too
        params |= set(re.findall(r"^\s+" + TYPE + r"(\w+)(?:\[\w+\])?(?: = [^;]*)?;", body, re.M)) - KW
        first = text[: m.start(3)].count("\n") + 1
        lines = [(first + k, norm(x)) for k, x in enumerate(body.split("\n"))]
        lines = [x for x in lines if x[1] not in ("", "}", "{") and not re.match(r"^[\w ]+[ *&]\w+(, \w+)*;$", x[1]) or x[1].startswith("return")]
        yield m[1], text[: m.start()].count("\n") + 1, params, lines


def same(callee, caller, params):
    """A callee's line against a caller's: a parameter or a local of the callee fits anything."""
    a = re.findall(r"\w+|[^\w\s]+", callee)
    b = re.findall(r"\w+|[^\w\s]+", caller)
    if len(a) != len(b):
        return False
    return all(p == q or p in params or p == "N" for p, q in zip(a, b))


def main():
    least = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    found = []
    files = glob.glob("src/game/**/*.cpp", recursive=True) + glob.glob("src/game/**/*.inc", recursive=True)
    for path in sorted(files):
        funcs = list(functions(open(path, errors="replace").read()))
        for name, line, params, body in funcs:
            if len(body) < least:
                continue
            for other, _, _, rows in funcs:
                if other == name:
                    continue
                for i in range(len(rows) - len(body) + 1):
                    if all(same(body[k][1], rows[i + k][1], params) for k in range(len(body))):
                        found.append((len(body), path[9:], name, line, other, rows[i][0]))
                        break
    for row in sorted(found, reverse=True):
        print(*row)


if __name__ == "__main__":
    main()
