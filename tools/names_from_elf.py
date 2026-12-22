#!/usr/bin/env python3
"""Give address-named data symbols in symbols.txt the name the source uses.

Many file statics, function statics (name$N) and RTTI descriptors are
already named in src/, but symbols.txt still calls them lbl_XXXXXXXX or
Unit_rodata_XXXXXXXX.  This reads the linked build/GNLJ82/main.elf, and for
each address-named object whose address carries exactly one real name in the
elf (not @N, not ...bss.0, not itself address-named), renames the
symbols.txt entry to that name.  Local elf symbols get scope:local, which
lets several units keep the same static name (sSpeedCurves, default_class).

Skipped: old names that anything in src/, include/, tools/ (other than
tools/data_names_map.tsv), config/ json or ../mkgp2-pc/port still uses, and
global names that would collide.  tools/data_names_map.tsv is updated so
`tools/data_names.py fixup` keeps working.

Usage (after a full `ninja`):  python3 -I tools/names_from_elf.py [--dry-run]
Then rebuild and check main.dol (`sha1sum -c config/GNLJ82/build.sha1`).
"""
import collections
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYMS = os.path.join(ROOT, "config/GNLJ82/symbols.txt")
MAP = os.path.join(ROOT, "tools/data_names_map.tsv")
UN = re.compile(r"^(lbl_|fn_)|_8[0-9A-Fa-f]{7}$")


def main():
    dry = "--dry-run" in sys.argv
    nm = subprocess.run([os.path.join(ROOT, "build/binutils/powerpc-eabi-nm"),
                         os.path.join(ROOT, "build/GNLJ82/main.elf")],
                        capture_output=True, text=True, check=True).stdout
    byaddr = collections.defaultdict(list)
    for line in nm.splitlines():
        p = line.split()
        if len(p) == 3:
            byaddr[int(p[0], 16)].append((p[2], p[1]))
    lines = open(SYMS).read().split("\n")
    pat = re.compile(r"(\S+) = (\.\w+):0x(\w+); // type:(\w+)")
    existing = collections.Counter()
    plan = {}
    for l in lines:
        m = pat.match(l)
        if not m:
            continue
        n, _sec, a, t = m.groups()
        existing[n] += 1
        if t != "object" or not UN.search(n):
            continue
        real = [(x, k) for x, k in byaddr[int(a, 16)] if x != n
                and not x.startswith(("@", "...", "lbl_")) and not UN.search(x)]
        if len(real) == 1:
            plan[n] = (real[0][0], real[0][1].islower())
    if not plan:
        print("nothing to rename")
        return
    # Drop old names something still references.
    pat_file = os.path.join(ROOT, "build", "names_from_elf.old")
    with open(pat_file, "w") as fh:
        fh.write("\n".join(plan) + "\n")
    dirs = ["src", "include", "tools", "../mkgp2-pc/port"]
    dirs += [os.path.join("config/GNLJ82", f) for f in os.listdir(os.path.join(ROOT, "config/GNLJ82"))
             if f.endswith(".json")]
    used = subprocess.run(["grep", "-rowhFf", pat_file, "--exclude=data_names_map.tsv", *dirs],
                          cwd=ROOT, capture_output=True, text=True).stdout.split()
    os.remove(pat_file)
    for u in set(used):
        plan.pop(u, None)
    newcnt = collections.Counter(v[0] for v in plan.values())
    done = {}
    out = []
    for l in lines:
        m = re.match(r"(\S+)( = .*)", l)
        if m and m.group(1) in plan:
            new, local = plan[m.group(1)]
            rest = m.group(2)
            if not local and (existing[new] or newcnt[new] > 1):
                out.append(l)
                continue
            if local and "scope:local" not in rest:
                rest = re.sub(r"scope:\w+", "scope:local", rest) if "scope:" in rest else rest + " scope:local"
            done[m.group(1)] = new
            l = new + rest
        out.append(l)
    print(f"renamed {len(done)} symbols")
    if dry:
        for k, v in sorted(done.items()):
            print(f"  {k} -> {v}")
        return
    open(SYMS, "w").write("\n".join(out))
    ml = open(MAP).read().rstrip("\n").split("\n")
    keys = set()
    for i, l in enumerate(ml):
        if "\t" in l and not l.startswith("#"):
            a, b = l.split("\t")[:2]
            keys.add(a)
            if b in done:
                ml[i] = a + "\t" + done[b]
    ml += sorted(f"{k}\t{v}" for k, v in done.items() if k.startswith("lbl_") and k not in keys)
    open(MAP, "w").write("\n".join(ml) + "\n")


if __name__ == "__main__":
    main()
