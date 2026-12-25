#!/usr/bin/env python3
"""Move repeated local `extern` declarations of a unit's data into its header.

    python3 -I tools/data_header.py survey                # owners by repeated names
    python3 -I tools/data_header.py plan OWNER            # names, chosen declaration, users
    python3 -I tools/data_header.py write OWNER HEADER    # add them to HEADER (made if missing)
    python3 -I tools/data_header.py use HEADER FILE [--any]  # FILE: drop its local copies, include HEADER
                                                          # (--any: also those of another type; the build decides)
    --min-users=1 (survey / plan / write): every name another file declares by hand

The data twin of tools/owner_header.py. A data symbol counts when
config/GNLJ82/splits.txt places it in OWNER and at least two other source
files declare it on a line of its own at file scope:

    extern int g_gameMode;
    extern unsigned char g_kartSlot[8];

Only one name per line, and only types that need no definition: the
builtin scalars and pointers (a pointer to `Foo` becomes `struct Foo *`,
with a forward declaration). The header gets per name the form most users
wrote. `use` drops only the local lines that read the same as the header's,
so a user that wrote another type (and gets other code from it) keeps its
own and the build tells: build and check the SHA per unit, put it back when
it fails.
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dup_decls as D  # noqa: E402
import owner_header as O  # noqa: E402

SCALAR = r"(?:(?:const|volatile|unsigned|signed|struct|short|long|int|char|float|double|void|bool|BOOL|u8|u16|u32|s8|s16|s32|f32|f64)\s+)*"
DATA = re.compile(r"^extern\s+(?!\"C\")((?:const\s+|volatile\s+|unsigned\s+|signed\s+)*"
                  r"(?:struct\s+)?[A-Za-z_]\w*(?:\s+(?:int|long|char|short))?)(\s*\*+\s*|\s+)(?:const\s+)?"
                  r"([A-Za-z_]\w*)\s*((?:\[[^\]\n]*\]\s*)*);$")
DATA_SECS = (".data", ".sdata", ".bss", ".sbss", ".rodata", ".sdata2", ".sbss2")


def data_owners():
    rng = []
    cur = None
    for line in open("config/GNLJ82/splits.txt"):
        m = re.match(r"^(\S.*):\s*$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
        if m and cur and m.group(1) in DATA_SECS:
            rng.append((int(m.group(2), 16), int(m.group(3), 16), "src/" + cur))
    own = {}
    for line in open("config/GNLJ82/symbols.txt"):
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+);", line)
        if m and m.group(2) in DATA_SECS:
            a = int(m.group(3), 16)
            for lo, hi, u in rng:
                if lo <= a < hi:
                    own[m.group(1)] = u
                    break
    return own


def parse(text):
    """(name, normalized form) of a one-name extern data line, or None."""
    t = O.builtin_types(re.sub(r"\s+", " ", text.strip()))
    m = DATA.match(t)
    if not m:
        return None
    base, star, name, dims = m.group(1).strip(), m.group(2).strip(), m.group(3), m.group(4).replace(" ", "")
    words = base.replace("const ", "").replace("volatile ", "").replace("struct ", "").split()
    ok_base = all(w in O.BUILTIN for w in words)
    if not star and not ok_base:
        return None                      # an object of a struct type: the header would need its definition
    if star and not ok_base:
        base = "struct " + base.replace("struct ", "")
    return name, "extern %s %s%s%s;" % (base, star, name, dims) if not star else "extern %s %s%s%s;" % (base, star, name, dims)


def file_scope_data(f, lines):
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
        if at_file and code.strip() == line.strip().split("//")[0].strip():
            p = parse(code)
            if p:
                res.append((i, p[0], p[1]))
        for _ in range(code.count("{")):
            extc.append(bool(re.search(r'extern\s+"C"\s*\{', code)) and depth == len(extc) and all(extc))
            depth += 1
        for _ in range(code.count("}")):
            if depth:
                depth -= 1
                extc.pop()
    return res


def local_decls(files):
    out = collections.defaultdict(list)
    for f in files:
        lines = open(f, encoding="utf-8", errors="replace").read().split("\n")
        for i, n, form in file_scope_data(f, lines):
            out[n].append((f, i, form))
    return out


MIN_USERS = 2      # --min-users=1: also names only one other file declares

def plan(owner, own=None, decls=None):
    own = own or data_owners()
    if decls is None:
        decls = local_decls(D.units())
    names = {}
    for n, uses in decls.items():
        if own.get(n) != owner or re.match(r"(lbl_|data_|sdata_|bss_|sbss_|rodata_)", n):
            continue                     # unnamed ones first get a name (tools/data_names.py)
        users = {f for f, _, _ in uses if f != owner}
        if len(users) < MIN_USERS:
            continue
        forms = collections.Counter(form for f, _, form in uses if f != owner)
        names[n] = (forms.most_common(1)[0][0], sorted(users))
    return names


def header_declares(text):
    out = {}
    for line in text.split("\n"):
        p = parse(line)
        if p:
            out[p[0]] = p[1]
    return out


def write(owner, hdr):
    names = plan(owner)
    old = open(hdr).read() if os.path.exists(hdr) else None
    have = header_declares(old or "")
    add = {n: v for n, v in names.items() if n not in have}
    if not add:
        print("%s: nothing to add" % hdr)
        return
    tags = sorted({m.group(1) for d, _ in add.values() for m in re.finditer(r"struct (\w+)", d)})
    block = ["/* Data of this unit that other units use (tools/data_header.py, from the", " * users' own declarations). */"]
    # extern "C": MWCC does not mangle data, other C++ compilers check that
    # every declaration of a name has the same language linkage
    block += ['#ifdef __cplusplus', 'extern "C" {', '#endif']
    block += ["struct %s;" % t for t in tags] + [add[n][0] for n in sorted(add)]
    block += ['#ifdef __cplusplus', '}', '#endif']
    if old is None:
        guard = "GAME_" + re.sub(r"\W", "_", os.path.splitext(hdr.split("include/game/", 1)[-1])[0]).upper() + "_H"
        text = "\n".join(["#ifndef " + guard, "#define " + guard, ""] + block + ["", "#endif /* %s */" % guard, ""])
    else:
        lines = old.rstrip("\n").split("\n")
        last = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
        text = "\n".join(lines[:last] + block + [""] + lines[last:]) + "\n"
    os.makedirs(os.path.dirname(hdr), exist_ok=True)
    open(hdr, "w").write(text)
    print("%s: %d declarations added" % (hdr, len(add)))


def use(hdr, f, any_form=False):
    forms = header_declares(open(hdr).read())
    lines = open(f, encoding="utf-8").read().split("\n")
    drop = {i for i, n, form in file_scope_data(f, lines) if n in forms and (any_form or forms[n] == form)}
    if not drop:
        print("%s: nothing" % f)
        return
    inc = '#include "%s"' % hdr.split("include/", 1)[1]
    out = []
    for i, l in enumerate(lines):
        if i == min(drop) and inc not in lines:
            out.append(inc)              # where the first local copy was: before its users
        if i not in drop:
            out.append(l)
    open(f, "w", encoding="utf-8").write("\n".join(out))
    print("%s: %d declarations replaced" % (f, len(drop)))


def main():
    global MIN_USERS
    for a in list(sys.argv):
        if a.startswith("--min-users="):
            MIN_USERS = int(a.split("=", 1)[1])
            sys.argv.remove(a)
    cmd = sys.argv[1]
    if cmd == "survey":
        own = data_owners()
        decls = local_decls(D.units())
        cnt = collections.Counter()
        for n, uses in decls.items():
            o = own.get(n)
            if o and len({f for f, _, _ in uses if f != o}) >= MIN_USERS:
                cnt[o] += 1
        for o, k in cnt.most_common(int(sys.argv[2]) if len(sys.argv) > 2 else 40):
            print("%4d %s" % (k, o))
        print("%d names in %d owners; %d local lines in all" % (sum(cnt.values()), len(cnt),
                                                              sum(len(u) for u in decls.values())))
    elif cmd == "plan":
        for n, (d, users) in sorted(plan(sys.argv[2]).items()):
            print("%-40s %3d  %s" % (n, len(users), d))
    elif cmd == "write":
        write(sys.argv[2], sys.argv[3])
    elif cmd == "use":
        use(sys.argv[2], sys.argv[3], "--any" in sys.argv)


if __name__ == "__main__":
    main()
