#!/usr/bin/env python3
"""Move repeated local function declarations into a header of the owning unit.

    python3 -I tools/owner_header.py survey                 # owners by repeated names
    python3 -I tools/owner_header.py plan OWNER             # names, chosen declaration, users
    python3 -I tools/owner_header.py write OWNER HEADER     # write the header
    python3 -I tools/owner_header.py use HEADER FILE [--loose]  # FILE: drop its local copies, include HEADER
    --min-users=1 (with survey / plan / write): every name another file declares by hand, not only repeated ones
                                                            # (--loose: also those that differ only in pointer types)

OWNER is a source path (src/game/Item.cpp). A function counts when symbols.txt
places it in OWNER's .text and at least two other source files declare it
locally (whole-line prototypes at file scope, as tools/dup_decls.py reads
them). The header gets, per name, the declaration most users wrote (types
written as `struct Tag *`, with forward declarations), inside `extern "C"`
for C-linkage names. `use` drops only the local copies that read the same as the header's
(the others stay), one unit at a time: build and check the SHA,
and put the file back when it fails (a user whose declaration differs, e.g.
`int` for a `signed char` parameter, gets different code).
"""
import collections
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dup_decls as D  # noqa: E402

BUILTIN = {"void", "int", "char", "short", "long", "float", "double", "unsigned", "signed", "const",
           "volatile", "struct", "union", "enum", "bool", "u8", "u16", "u32", "s8", "s16", "s32", "f32",
           "f64", "size_t", "BOOL"}

# The SDK's integer typedefs (dolphin/types.h) spelled as the builtins they
# name, so a header needs no include for them.
SDK_TYPES = {"u8": "unsigned char", "s8": "signed char", "u16": "unsigned short", "s16": "short",
             "u32": "unsigned long", "s32": "long", "f32": "float", "f64": "double", "BOOL": "int"}


def builtin_types(s):
    return re.sub(r"\b(u8|s8|u16|s16|u32|s32|f32|f64|BOOL)\b", lambda m: SDK_TYPES[m.group(1)], s)


def text_ranges():
    out, cur = [], None
    for line in open("config/GNLJ82/splits.txt"):
        m = re.match(r"^(\S.*):\s*$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s+\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
        if m and cur:
            out.append((int(m.group(1), 16), int(m.group(2), 16), "src/" + cur))
    return out


def owners():
    rng = text_ranges()
    own = {}
    for line in open("config/GNLJ82/symbols.txt"):
        m = re.match(r"(\S+) = \.text:0x([0-9A-Fa-f]+);", line)
        if m:
            a = int(m.group(2), 16)
            for lo, hi, u in rng:
                if lo <= a < hi:
                    own[m.group(1)] = u
                    break
    return own


def local_decls(files):
    """name -> list of (file, line index, declaration text)"""
    out = collections.defaultdict(list)
    for f in files:
        lines = open(f, encoding="utf-8", errors="replace").read().split("\n")
        for i, n in file_scope_protos(f, lines):
            out[n].append((f, i, lines[i].strip()))
    return out


def file_scope_protos(f, lines):
    res = []
    depth, extc, in_com = 0, [], False
    for i, raw in enumerate(lines):
        line = raw
        if in_com:
            if "*/" not in line:
                continue
            line = line.split("*/", 1)[1]
            in_com = False
        code = D.COM.sub(" ", line)
        if "/*" in code:
            code, in_com = code.split("/*", 1)[0], True
        at_file = depth == 0 or (depth == len(extc) and all(extc))
        if at_file:
            m = D.PROTO.match(code.strip())
            if m and m.group(1) not in D.SKIP and code.strip() == line.strip().split("//")[0].strip():
                res.append((i, m.group(1)))
        for _ in range(code.count("{")):
            extc.append(bool(re.search(r'extern\s+"C"\s*\{', code)) and depth == len(extc) and all(extc))
            depth += 1
        for _ in range(code.count("}")):
            if depth:
                depth -= 1
                extc.pop()
    return res


def normalize(decl):
    d = builtin_types(decl)
    d = re.sub(r'^\s*extern\s+("C"\s+)?', "", d).strip()
    d = re.sub(r"\s+", " ", d)
    return d


MIN_USERS = 2      # --min-users N: also names fewer other files declare (1 = every hand copy)


def plan(owner, own=None, decls=None):
    own = own or owners()
    if decls is None:
        decls = local_decls(D.units())
    names = {}
    for n, uses in decls.items():
        if own.get(n) != owner:
            continue
        users = {f for f, _, _ in uses if f != owner}
        if len(users) < MIN_USERS:
            continue
        forms = collections.Counter(normalize(t) for f, _, t in uses if f != owner)
        best = max(forms.items(), key=lambda kv: (kv[1], "(" in kv[0] and not kv[0].endswith("();")))[0]
        if best.endswith("();"):
            continue
        names[n] = (best, sorted(users))
    return names


def header_text(guard, names):
    tags = set()
    incs = set()
    body = []
    for n in sorted(names):
        d = names[n][0]
        params = d[d.index("("):]
        ret = d[:d.index(n)]
        def tagify(s):
            def rep(m):
                w = m.group(1)
                if w in BUILTIN or w == n:
                    return m.group(0)
                if os.path.exists("include/game/types/%s.h" % w):
                    incs.add(w)         # the shared type header, typedef and all
                    return m.group(0)
                tags.add(w)
                return "struct " + w + m.group(2)
            return re.sub(r"(?<!struct )(?<!class )\b([A-Za-z_][A-Za-z0-9_]*)(\s*[*&])", rep, s)
        body.append(tagify(ret) + n + tagify(params))
    out = ["#ifndef " + guard, "#define " + guard, "",
           "/* Declarations of this unit's functions that other units call (written", " * by tools/owner_header.py from the callers' own declarations). */", ""]
    out += ['#include "game/types/%s.h"' % t for t in sorted(incs)]
    out += ["struct %s;" % t for t in sorted(tags)]
    out += ["", "#ifdef __cplusplus", 'extern "C" {', "#endif", ""] + body + ["", "#ifdef __cplusplus", "}", "#endif", "", "#endif /* %s */" % guard, ""]
    return "\n".join(out)


def main():
    global MIN_USERS
    for a in list(sys.argv):
        if a.startswith("--min-users="):
            MIN_USERS = int(a.split("=", 1)[1])
            sys.argv.remove(a)
    cmd = sys.argv[1]
    if cmd == "survey":
        own = owners()
        decls = local_decls(D.units())
        cnt = collections.Counter()
        for n, uses in decls.items():
            o = own.get(n)
            if o and len({f for f, _, _ in uses if f != o}) >= MIN_USERS:
                cnt[o] += 1
        for o, k in cnt.most_common(int(sys.argv[2]) if len(sys.argv) > 2 else 40):
            print("%4d %s" % (k, o))
        print("%d names in %d owners" % (sum(cnt.values()), len(cnt)))
    elif cmd == "plan":
        for n, (d, users) in sorted(plan(sys.argv[2]).items()):
            print("%-45s %3d  %s" % (n, len(users), d))
    elif cmd == "write":
        owner, hdr = sys.argv[2], sys.argv[3]
        names = plan(owner)
        guard = "GAME_" + re.sub(r"\W", "_", os.path.splitext(hdr.split("include/game/", 1)[-1])[0]).upper() + "_H"
        os.makedirs(os.path.dirname(hdr), exist_ok=True)
        if os.path.exists(hdr):
            # an existing header keeps what it has; the names it does not declare yet
            # go in a block of their own before its closing #endif
            old = open(hdr).read()
            have = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", old))
            names = {n: v for n, v in names.items() if n not in have}
            if not names:
                print("%s: nothing to add" % hdr)
                return
            text = header_text("X", names).split("\n")
            block = text[3:text.index("#endif /* X */")]
            lines = old.rstrip("\n").split("\n")
            last = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
            open(hdr, "w").write("\n".join(lines[:last] + block + lines[last:]) + "\n")
            print("%s: %d declarations added" % (hdr, len(names)))
            return
        open(hdr, "w").write(header_text(guard, names))
        print("%s: %d declarations" % (hdr, len(names)))
    elif cmd == "use":
        hdr, f = sys.argv[2], sys.argv[3]
        def key(d):
            d = normalize(d).replace("struct ", "")
            return re.sub(r"\s*([*(),&])\s*", r"\1", d)
        forms = {}
        for line in open(hdr).read().split("\n"):
            m = re.match(r"^[^#/ ].*?\b([A-Za-z_]\w*)\(.*\);$", line)
            if m:
                forms[m.group(1)] = key(line)
        lines = open(f, encoding="utf-8").read().split("\n")
        loose = "--loose" in sys.argv
        def lkey(k):
            # --loose: any pointer parameter reads as `void *` and parameter names go;
            # the return type and the scalar parameter types stay exact.
            m = re.match(r"^(.*?)\(([^()]*)\);$", k)
            if not m:
                return k
            ps = []
            for p in m.group(2).split(","):
                p = p.strip()
                if "*" in p or "&" in p:
                    ps.append("P")
                else:
                    t = p.split()
                    ps.append(" ".join(t[:-1]) if len(t) > 1 and t[-1] not in BUILTIN else p)
            return m.group(1) + "(" + ",".join(ps) + ");"
        same = (lambda a, b: a == b or lkey(a) == lkey(b)) if loose else (lambda a, b: a == b)
        if "--any" in sys.argv:          # every local copy goes; the build decides whether its type mattered
            same = lambda a, b: True
        drop = {i for i, n in file_scope_protos(f, lines) if n in forms and same(forms[n], key(lines[i].strip()))}
        if not drop:
            print("%s: nothing" % f)
            return
        inc = '#include "%s"' % hdr.split("include/", 1)[1]
        out = []
        for i, l in enumerate(lines):
            if i == min(drop) and inc not in lines[:i]:
                out.append(inc)          # where the first local copy was: before its users
            if i not in drop:
                out.append(l)
        open(f, "w", encoding="utf-8").write("\n".join(out))
        print("%s: %d declarations replaced" % (f, len(drop)))


if __name__ == "__main__":
    main()
