#!/usr/bin/env python3
"""Re-derive provisional data names whose prefix names nothing any more.

tools/data_names.py names an object after its single user when it is first
named (<Function>_<kind>_<ADDR>, <Class>_..., <Unit>_...).  Functions and
units are renamed or merged later and those names go stale (12-28: about
1,000 of them, e.g. TornadoEffect_Tick_rodata_... once Tick became a member
function).  This script finds every such name whose prefix is no current
function, class or source file, and names it again by data_names.py's rules
(one function, else one class, else one unit).

    python3 tools/helpers/restale_data_names.py [--range LO-HI]   # print old new
    python3 tools/helpers/restale_data_names.py --range LO-HI --apply

--range keeps the objects whose users are all functions in [LO, HI) (hex),
so a lane can rename only the data of its own range; without it, objects
that only data uses are named after their single unit too.  --apply rewrites
config/GNLJ82/symbols.txt and tools/data_names_map.tsv (whole words) and
lists other tracked files under src/ and include/ that still name an old one.

The disassembly under build/GNLJ82/asm must be fresh: dtk keeps the .s of
units that are gone, so move build/GNLJ82/asm aside, `touch
config/GNLJ82/config.yml` and run ninja first (see data_names.py).
"""
import argparse, os, re, subprocess, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
os.chdir(ROOT)
import data_names as dn  # noqa: E402

PROV = re.compile(r"\b(\w+?)_(rodata|data|bss)_([0-9A-F]{8})\b")


def xref():
    refs = defaultdict(lambda: {"fn": set(), "unit": set()})
    for dp, _, fns in os.walk(dn.ASM):
        for fn in fns:
            if not fn.endswith(".s"):
                continue
            path = os.path.join(dp, fn)
            unit = os.path.splitext(os.path.relpath(path, dn.ASM))[0]
            cur = kind = None
            for line in open(path, encoding="latin-1"):
                if line.startswith(".fn "):
                    cur, kind = line[4:].split(",")[0].strip().strip('"'), "fn"
                    continue
                if line.startswith(".obj "):
                    cur, kind = line[5:].split(",")[0].strip().strip('"'), "obj"
                    continue
                if line.startswith((".endfn", ".endobj")):
                    cur = None
                    continue
                if cur is None:
                    continue
                for m in PROV.finditer(line):
                    if m.group(0) != cur:
                        if kind == "fn":
                            refs[m.group(0)]["fn"].add(cur)
                        refs[m.group(0)]["unit"].add(unit)
    return refs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--range")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    lo, hi = (int(x, 16) for x in a.range.split("-")) if a.range else (0, 1 << 32)
    syms, _ = dn.load_symbols()
    alive = set()
    for n, s in syms.items():
        if "type:function" in s["attrs"]:
            r = dn.readable(n)
            if r:
                alive.add(r[0])
                if r[1]:
                    alive.add(r[1])
            alive.add(n.split("__")[0])
    for _, _, fns in os.walk("src"):
        alive.update(os.path.splitext(f)[0] for f in fns)
    refs = xref()
    taken = set(syms)
    out, left = {}, 0
    for name, s in syms.items():
        m = PROV.fullmatch(name)
        if not m or "type:object" not in s["attrs"] or m.group(1) in alive:
            continue
        r = refs.get(name)
        if not r or (a.range and not r["fn"]):
            left += 1
            continue
        if not all(f in syms and lo <= syms[f]["addr"] < hi for f in r["fn"]):
            continue
        fns = [dn.readable(f) for f in r["fn"]]
        base = None
        if fns and all(fns):
            if len(fns) == 1:
                base = fns[0][0]
            else:
                cls = {c for _, c in fns}
                if len(cls) == 1 and None not in cls:
                    base = cls.pop()
        if base is None and len(r["unit"]) == 1:
            u = os.path.basename(next(iter(r["unit"])))
            if not dn.UNNAMED.match(u) and re.fullmatch(r"[A-Za-z_]\w*", u) \
                    and not u.startswith(("data_", "rodata_", "sdata_", "bss_", "sbss_")):
                base = u
        if base is None:
            left += 1
            continue
        new = f"{base}_{m.group(2)}_{m.group(3)}"
        if new in taken:
            continue
        taken.add(new)
        out[name] = new
    for o, n in sorted(out.items(), key=lambda kv: syms[kv[0]]["addr"]):
        print(o, n)
    print(f"{len(out)} renames; {left} stale names left (no user, or only data users when --range is given)", file=sys.stderr)
    if a.apply and out:
        pat = re.compile(r"\b(" + "|".join(map(re.escape, out)) + r")\b")
        for p in ("config/GNLJ82/symbols.txt", "tools/data_names_map.tsv"):
            text = open(p).read()
            open(p, "w").write(pat.sub(lambda x: out[x.group(1)], text))
        rest = subprocess.run(["git", "grep", "-l", "-w", "-E", pat.pattern[2:-2], "--", "src", "include"],
                              capture_output=True, text=True).stdout
        if rest:
            print("still named in:\n" + rest, file=sys.stderr)


if __name__ == "__main__":
    main()
