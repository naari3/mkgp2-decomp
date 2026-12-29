#!/usr/bin/env python3
"""Give a function's last parameters default values and drop them at the calls.

    default_args.py HEADER FUNCTION VALUE [VALUE...]

The VALUEs are for the last parameters, in order. FUNCTION/3 picks the overload
with three parameters. Changes the declaration in
HEADER, then every call in src/game and include/game whose last arguments are
those values. Calls with a computed value keep it. MWCC compiles a default
argument like the written one, so main.dol must stay identical; build after
each function. Run it again after a rebase to
catch new calls. Run without arguments it lists the functions whose calls mostly
end in the same constants.

Only for arguments that say "nothing special" (no output wanted, the current
language, frame 0). A constant that the reader wants to see stays written.
"""
import collections
import re
import subprocess
import sys


def files():
    out = subprocess.run(["git", "ls-files", "src/game/*.cpp", "include/game/*.h", "src/game/*.hpp",
                          "src/game/*.inc"], capture_output=True, text=True, check=True).stdout.split()
    return [f for f in out if "card2.cpp" not in f and "KartParamSets" not in f]


def read(path):
    with open(path, encoding="utf-8", newline="") as f:
        return f.read()


def arguments(text, start):
    """(argument list with their spans, end) of the call whose '(' is before start."""
    depth, quote, args, begin, i = 1, None, [], start, start
    while i < len(text) and i < start + 1500:
        c = text[i]
        if quote:
            if c == "\\":
                i += 1
            elif c == quote:
                quote = None
        elif c in "\"'":
            quote = c
        elif c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                args.append((begin, i))
                return args, i
        elif c == "," and depth == 1:
            args.append((begin, i))
            begin = i + 1
        elif c == ";":
            return None, i
        i += 1
    return None, i


CALL = r"(?<![\w~:])%s\("


def list_candidates():
    calls = collections.defaultdict(list)
    for path in files():
        text = re.sub(r"/\*.*?\*/", "", read(path), flags=re.S)
        for m in re.finditer(r"\b([A-Za-z_]\w+)\(", text):
            args, _ = arguments(text, m.end())
            if args and len(args) > 1:
                calls[m[1]].append([text[a:b].strip() for a, b in args])
    constant = re.compile(r"^-?[\d.]+f?$|^[A-Z][A-Z0-9_]+$")
    rows = []
    for name, found in calls.items():
        n = collections.Counter(map(len, found)).most_common(1)[0][0]
        found = [a for a in found if len(a) == n]
        tail = []
        for i in range(n - 1, 0, -1):
            value, count = collections.Counter(a[i] for a in found).most_common(1)[0]
            if not constant.match(value) or count < 0.6 * len(found):
                break
            tail.insert(0, "%s x%d" % (value, count))
        if tail and len(found) >= 8:
            rows.append((len(found), name, n, ", ".join(tail)))
    for row in sorted(rows, reverse=True):
        print("%4d %s (%d args): %s" % row)


def main():
    if len(sys.argv) < 4:
        return list_candidates()
    header, name, values = sys.argv[1], sys.argv[2], sys.argv[3:]
    name, _, overload = name.partition("/")
    text = read(header)
    total = None
    for m in re.finditer(r"\b%s\(" % name, text):
        params, end = arguments(text, m.end())
        if overload and params and len(params) != int(overload):
            continue
        if not params or len(params) < len(values) or text[end + 1:end + 2] not in ";" and \
                not re.match(r"\)\s*(const)?\s*[;:{]", text[end:]):
            continue
        if not re.match(r"\s*(const |unsigned |signed |struct )*\w+[\s*&]+\w+\s*(=.*)?$", text[slice(*params[-1])]):
            continue
        if total is not None:
            sys.exit("%s is declared more than once in %s" % (name, header))
        total = len(params)
        spans = params
    if total is None:
        sys.exit("no declaration of %s in %s" % (name, header))
    for (a, b), value in reversed(list(zip(spans[-len(values):], values))):
        if "=" not in text[a:b]:
            text = text[:b] + " = " + value + text[b:]
    with open(header, "w", encoding="utf-8", newline="") as f:
        f.write(text)
    changed = calls = 0
    for path in files():
        text = read(path)
        out, i = text, len(text)
        for m in reversed(list(re.finditer(CALL % name, text))):
            args, end = arguments(out, m.end())
            line = out.rfind("\n", 0, m.start()) + 1
            before = out[line:m.start()]
            if not args or len(args) != total or re.match(r"\s*(static |inline |extern |virtual )*[\w*]+[\s*]+$", before) \
                    and not re.match(r"\s*(return|else|new)\s", before):
                continue
            keep = total
            while keep > total - len(values) and out[slice(*args[keep - 1])].strip() == values[keep - 1 - total]:
                keep -= 1
            if keep == total:
                continue
            cut = args[keep - 1][1] if keep else m.end()
            out = out[:cut] + out[end:]
            calls += 1
        if out != text:
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write(out)
            changed += 1
    print("%s: %d calls in %d files" % (name, calls, changed))


if __name__ == "__main__":
    main()
