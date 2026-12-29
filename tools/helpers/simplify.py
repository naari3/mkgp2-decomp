#!/usr/bin/env python3
"""Drop what a game unit's source does not need, site by site.

    python3 -I tools/helpers/simplify.py [--rules a,b] [--write] FILE...

Rules (each site is kept only if every function, relocation and data byte of
the unit stays the same; a group that fails is halved until the sites that
matter are found):

    ptrcast   (T *)x           -> x              where the type already fits
    dblcast   (unsigned char)(int)(x) -> (unsigned char)(x)
    tern      c ? 1 : 0        -> c
    init      T x;  x = e;     -> T x = e;       on the next line
    opassign  x = x + e;       -> x += e;
    paren     return (e);      -> return e;      also after `=`
    default   default: break;  -> nothing        at the end of a switch
    this      this->x          -> x
    yoda      0.0f < x         -> x > 0.0f
    struct    struct T *x      -> T *x

Read the ptrcast and dblcast changes before keeping them: in code that is
never generated the bytes cannot tell `(char *)p + n` from `p + n`, and other
compilers want `(void *)function`.

Compiles in a directory of its own, so the tree's objects are not touched.
Build main.dol and run tools/host_check.py after --write.
"""
import argparse
import concurrent.futures as cf
import os
import re
import subprocess
import tempfile

NUM = r"-?(?:0x[0-9A-Fa-f]+|\d+(?:\.\d+)?f?)"
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
RULES = {
    "ptrcast": (r"\((?:const |struct |unsigned |signed )*\w+(?:::\w+)* ?\*+\)(?=[\w&(])", lambda m, s: ""),
    "dblcast": (r"(\((?:unsigned |signed )?(?:char|short)\))\(int\)", lambda m, s: m[1]),
    "tern": (r" \? 1 : 0(?=[);,])", lambda m, s: ""),
    "init": (r"^([ \t]+)((?:const |struct |unsigned |signed )*\w+(?:::\w+)* [*]*)(\w+);\n[ \t]*\3 = ",
             lambda m, s: "%s%s%s = " % (m[1], m[2], m[3])),
    "opassign": (r"\b([\w.\[\]]+(?:->[\w.\[\]]+)*) = \1 ([-+*/|&]) (?=[^;?]*;)", lambda m, s: "%s %s= " % (m[1], m[2])),
    "paren": (r"(\breturn|[^=!<>]=) \(([^()]*(?:\([^()]*(?:\([^()]*\)[^()]*)*\)[^()]*)*)\);", lambda m, s: "%s %s;" % (m[1], m[2])),
    "default": (r"^[ \t]*default:\n?[ \t]*break;\n(?=[ \t]*\})", lambda m, s: ""),
    "this": (r"\bthis->(?=\w)", lambda m, s: ""),
    "yoda": (r"(?<=[(| &])(%s) (<=?|>=?|==|!=) ([A-Za-z_][\w.\[\]]*(?:->[\w.\[\]]+)*(?:\(\))?)(?=\)| &&| \|\|)" % NUM,
             lambda m, s: "%s %s %s" % (m[3], FLIP[m[2]], m[1])),
    "struct": (r"\bstruct (?=\w+ ?\*)", lambda m, s: ""),
}


def mask(text):
    """Comments, strings and preprocessor lines blanked, lengths kept."""
    def blank(m):
        return re.sub(r"[^\n]", "\x01", m[0])
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', blank, text, flags=re.S | re.M)


def command(path):
    out = subprocess.run(["ninja", "-t", "commands", "build/GNLJ82/" + path[:-4] + ".o"],
                         capture_output=True, text=True).stdout
    line = [l for l in out.splitlines() if "mwcceppc" in l][-1]
    return line.split(" && ")[0].split(" -MMD -c ")[0] + " -i " + os.path.dirname(path)


def build(cmd, path, text, tmp):
    src = os.path.join(tmp, os.path.basename(path))
    obj = src[:-4] + ".o"
    with open(src, "w", encoding="utf-8") as f:
        f.write(text)
    if os.path.exists(obj):
        os.remove(obj)
    subprocess.run("%s -c %s -o %s" % (cmd, src, obj), shell=True, capture_output=True)
    if not os.path.exists(obj):
        return None
    od = "build/binutils/powerpc-eabi-objdump"
    code = subprocess.run([od, "-dr", "--no-show-raw-insn", obj], capture_output=True, text=True).stdout
    data = "".join(subprocess.run([od, "-sr", "-j", s, obj], capture_output=True, text=True).stdout
                   for s in (".rodata", ".data", ".sdata", ".sdata2", ".bss", ".sbss", ".ctors", "extab"))
    return re.sub(r"[@$]\w*\d+", "@", code + data)


def sites(text, rules):
    shown = mask(text)
    found = []
    for name in rules:
        rx, fn = RULES[name]
        for m in re.finditer(rx, shown, re.M):
            real = re.compile(rx, re.M).match(text, m.start())
            if real and "\x01" not in m[0]:
                found.append((m.start(), m.end(), fn(real, text), name))
    found.sort()
    out = []
    for f in found:
        if not out or f[0] >= out[-1][1]:
            out.append(f)
    return out


def apply(text, chosen):
    for a, b, new, _ in sorted(chosen, reverse=True):
        text = text[:a] + new + text[b:]
    return text


def work(path, rules, write):
    text = open(path, encoding="utf-8").read()
    todo = sites(text, rules)
    if not todo:
        return path, 0, {}
    cmd = command(path)
    with tempfile.TemporaryDirectory() as tmp:
        base = build(cmd, path, text, tmp)
        if base is None:
            return path, len(todo), {"does not compile here": 1}
        good = []

        def climb(group):
            if build(cmd, path, apply(text, good + group), tmp) == base:
                good.extend(group)
            elif len(group) > 1:
                half = len(group) // 2
                climb(group[:half])
                climb(group[half:])
        climb(todo)
    count = {}
    for g in good:
        count[g[3]] = count.get(g[3], 0) + 1
    if write and good:
        with open(path, "w", encoding="utf-8") as f:
            f.write(apply(text, good))
    return path, len(todo), count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rules", default=",".join(RULES))
    ap.add_argument("--write", action="store_true")
    ap.add_argument("files", nargs="+")
    a = ap.parse_args()
    with cf.ThreadPoolExecutor(4) as pool:
        for path, n, count in pool.map(lambda p: work(p, a.rules.split(","), a.write), a.files):
            if n:
                print(path, n, count, flush=True)


if __name__ == "__main__":
    main()
