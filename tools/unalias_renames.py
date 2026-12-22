#!/usr/bin/env python3
"""Let compiled units keep their own names for data that symbols.txt
still calls by address.

A block of tools/extab_user_renames.json maps names of a unit's raw object
to the names symbols.txt uses.  Many entries only exist because the
symbols.txt name is an address label: "__RTTI__11clJobRunner" ->
"clJobRunner_RTTI_806CED90", "sModelName" -> "CourseMarker_data_806CF9D8".
For each such entry this renames the symbols.txt entry to the unit's own
name and drops the json entry, so the object and symbols.txt agree without
the alias.  Local symbols (as the linked elf shows the target name) get
scope:local, which lets several units keep the same name (the RTTI record
of a shared base class, a static called sModelName).

An entry is taken only when:
  - its value is address-named (lbl_..., ..._8XXXXXXX) and is a plain
    rename (no extern:/active:/global: prefix);
  - its key is a real name (not @N, not a #directive, not itself
    address-named);
  - the value is an object (not a function), named once in symbols.txt,
    at an address inside the unit's own ranges in splits.txt;
  - no other json entry maps to the same value, and nothing in src/,
    include/, other tools, config json or ../mkgp2-pc/port names it;
  - a global key does not collide with another global name.

The json is edited as text (never json.dump).  tools/data_names_map.tsv is
updated so `tools/data_names.py fixup` keeps working.

Usage (after a full `ninja`):  python3 -I tools/unalias_renames.py [--dry-run] [--functions]
(--functions also takes functions, which the unit must define itself;
--exclude=TEXT leaves the units whose path contains TEXT alone.)
       python3 -I tools/unalias_renames.py --globals [--dry-run]
(--globals handles "global:" entries; see globals_mode.)
Then `rm -rf build/GNLJ82/src`, rebuild and check main.dol.
"""
import collections
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYMS = os.path.join(ROOT, "config/GNLJ82/symbols.txt")
SPLITS = os.path.join(ROOT, "config/GNLJ82/splits.txt")
JSON = os.path.join(ROOT, "tools/extab_user_renames.json")
MAP = os.path.join(ROOT, "tools/data_names_map.tsv")
KINDS = ("object", "function") if "--functions" in sys.argv else ("object",)
UN = re.compile(r"^(lbl_|fn_|gap_|pad_|jumptable_|@|switch_|sub_|dtor_8|anon_|auto_|zz_)|_8[0-9A-Fa-f]{7}$")


def unit_ranges():
    ranges = collections.defaultdict(list)
    unit = None
    for line in open(SPLITS):
        m = re.match(r"^(\S.*):\s*$", line)
        if m:
            unit = m.group(1)
            continue
        m = re.match(r"^\s+\S+\s+start:0x(\w+) end:0x(\w+)", line)
        if m and unit:
            ranges[unit].append((int(m.group(1), 16), int(m.group(2), 16)))
    return ranges


def main():
    dry = "--dry-run" in sys.argv
    text = open(JSON).read()
    data = json.loads(text)
    ranges = unit_ranges()
    nm = subprocess.run([os.path.join(ROOT, "build/binutils/powerpc-eabi-nm"),
                         os.path.join(ROOT, "build/GNLJ82/main.elf")],
                        capture_output=True, text=True, check=True).stdout
    local = {}
    for line in nm.splitlines():
        p = line.split()
        if len(p) == 3:
            local[p[2]] = p[1].islower()

    lines = open(SYMS).read().split("\n")
    pat = re.compile(r"(\S+) = (\.\w+):0x(\w+); // type:(\w+)")
    info = {}
    count = collections.Counter()
    globals_ = set()
    for l in lines:
        m = pat.match(l)
        if not m:
            continue
        n, _sec, a, t = m.groups()
        count[n] += 1
        info[n] = (int(a, 16), t)
        if "scope:local" not in l:
            globals_.add(n)

    targets = collections.Counter()
    for unit, block in data.items():
        if isinstance(block, dict):
            for v in block.values():
                if isinstance(v, str):
                    targets[v.split(":", 1)[-1]] += 1

    plan = {}  # value -> (unit, key)
    skip = [a.split("=", 1)[1] for a in sys.argv if a.startswith("--exclude=")]
    for unit, block in data.items():
        if not isinstance(block, dict) or any(x in unit for x in skip):
            continue
        rng = ranges.get(unit[len("src/"):] if unit.startswith("src/") else unit, [])
        for k, v in block.items():
            if not isinstance(v, str) or k.startswith(("@", "#")) or ":" in v:
                continue
            if not UN.search(v) or UN.search(k) or "$" in k:
                continue
            if count[v] != 1 or info[v][1] not in KINDS or targets[v] != 1 or v not in local:
                continue
            a = info[v][0]
            if not any(s <= a < e for s, e in rng):
                continue
            plan[v] = (unit, k)

    if plan:
        pat_file = os.path.join(ROOT, "build", "unalias_renames.old")
        with open(pat_file, "w") as fh:
            fh.write("\n".join(plan) + "\n")
        dirs = ["src", "include", "tools", "../mkgp2-pc/port"]
        dirs += [os.path.join("config/GNLJ82", f) for f in os.listdir(os.path.join(ROOT, "config/GNLJ82"))
                 if f.endswith(".json")]
        used = subprocess.run(["grep", "-rowhFf", pat_file, "--exclude=data_names_map.tsv",
                               "--exclude=extab_user_renames.json", "--exclude=extab_order.json",
                               "--exclude=data_order.json", *dirs],
                              cwd=ROOT, capture_output=True, text=True).stdout.split()
        os.remove(pat_file)
        for u in set(used):
            plan.pop(u, None)

    newglob = collections.Counter(k for v, (u, k) in plan.items() if not local[v])
    for v, (u, k) in list(plan.items()):
        if not local[v] and (k in globals_ or newglob[k] > 1):
            del plan[v]
    if not plan:
        print("nothing to rename")
        return
    print(f"renamed {len(plan)} symbols")
    if dry:
        for v, (u, k) in sorted(plan.items()):
            print(f"  {u}: {v} -> {k}")
        return

    out = []
    for l in lines:
        m = re.match(r"(\S+)( = .*)", l)
        if m and m.group(1) in plan:
            v = m.group(1)
            rest = m.group(2)
            if local[v] and "scope:local" not in rest:
                rest = re.sub(r"scope:\w+", "scope:local", rest) if "scope:" in rest else rest + " scope:local"
            l = plan[v][1] + rest
        out.append(l)
    open(SYMS, "w").write("\n".join(out))
    # The order lists name the symbols too.
    for f in ("tools/extab_order.json", "tools/data_order.json"):
        fp = os.path.join(ROOT, f)
        s = open(fp).read()
        s2 = re.sub(r'"([^"]+)"', lambda m: '"%s"' % plan[m.group(1)][1] if m.group(1) in plan else m.group(0), s)
        if s2 != s:
            json.loads(s2)
            open(fp, "w").write(s2)

    # Drop the json entries, as text, unit by unit.
    jl = text.split("\n")
    unit = None
    drop = {(u, k) for v, (u, k) in plan.items()}
    keep = []
    for line in jl:
        m = re.match(r'^  "([^"]+)": \{', line)
        if m:
            unit = m.group(1)
        m = re.match(r'^\s+"((?:[^"\\]|\\.)*)": "', line)
        if m and unit and (unit, json.loads('"' + m.group(1) + '"')) in drop:
            continue
        keep.append(line)
    # Fix trailing commas: an entry followed by a closing brace has none.
    for i in range(len(keep) - 1):
        if keep[i + 1].lstrip().startswith("}") and keep[i].rstrip().endswith(","):
            keep[i] = keep[i].rstrip()[:-1]
    # A block left empty becomes {}.
    t = "\n".join(keep)
    t = re.sub(r'(\n  "[^"]+": )\{\n  \}', r"\1{}", t)
    json.loads(t)
    open(JSON, "w").write(t)

    ml = open(MAP).read().rstrip("\n").split("\n")
    keys = set()
    for i, l in enumerate(ml):
        if "\t" in l and not l.startswith("#"):
            a, b = l.split("\t")[:2]
            keys.add(a)
            if b in plan:
                ml[i] = a + "\t" + plan[b][1]
    open(MAP, "w").write("\n".join(ml) + "\n")


def globals_mode(dry):
    """--globals: entries "<name>": "global:<address label>" (a unit-local
    object that another unit references) become "global:<name>"; the
    symbols.txt entry and every src/include reference follow.  Taken only
    when the name is used by no other symbol and no other such entry, and
    ../mkgp2-pc/port does not name the label."""
    text = open(JSON).read()
    data = json.loads(text)
    ranges = unit_ranges()
    lines = open(SYMS).read().split("\n")
    pat = re.compile(r"(\S+) = (\.\w+):0x(\w+); // type:(\w+)")
    count = collections.Counter()
    info = {}
    for l in lines:
        m = pat.match(l)
        if m:
            count[m.group(1)] += 1
            info[m.group(1)] = int(m.group(3), 16)
    plan = {}
    keys = collections.Counter()
    for unit, block in data.items():
        if not isinstance(block, dict):
            continue
        rng = ranges.get(unit[len("src/"):] if unit.startswith("src/") else unit, [])
        for k, v in block.items():
            if not isinstance(v, str) or not v.startswith("global:"):
                continue
            v = v[len("global:"):]
            if k.startswith(("@", "#")) or "$" in k or UN.search(k) or not UN.search(v):
                continue
            keys[k] += 1
            if count[v] == 1 and count[k] == 0 and any(s <= info[v] < e for s, e in rng):
                plan[v] = (unit, k)
    for v, (u, k) in list(plan.items()):
        if keys[k] > 1:
            del plan[v]
    # Source references are rewritten, so the name has to be a plain
    # identifier there; and the owning unit or a header naming the label
    # means the unit declares it twice (static and extern), so skip those.
    refs = collections.defaultdict(set)
    word0 = re.compile(r"\b(" + "|".join(map(re.escape, plan)) + r")\b") if plan else None
    for d in ("src", "include"):
        for dp, _dn, fns in os.walk(os.path.join(ROOT, d)):
            for f in fns:
                fp = os.path.join(dp, f)
                s = open(fp, encoding="latin-1").read()
                for m in set(word0.findall(s)) if word0 else ():
                    refs[m].add(os.path.relpath(fp, ROOT))
    for v, (u, k) in list(plan.items()):
        r = refs.get(v, set())
        if r and (not re.fullmatch(r"[A-Za-z_]\w*", k) or u in r
                  or any(x.startswith("include/") for x in r)):
            del plan[v]
    if os.path.isdir(os.path.join(ROOT, "../mkgp2-pc/port")) and plan:
        pat_file = os.path.join(ROOT, "build", "unalias_renames.old")
        with open(pat_file, "w") as fh:
            fh.write("\n".join(plan) + "\n")
        used = subprocess.run(["grep", "-rowhFf", pat_file, "../mkgp2-pc/port"],
                              cwd=ROOT, capture_output=True, text=True).stdout.split()
        os.remove(pat_file)
        for u in set(used):
            plan.pop(u, None)
    print(f"renamed {len(plan)} symbols")
    if dry:
        for v, (u, k) in sorted(plan.items()):
            print(f"  {u}: {v} -> {k}")
        return
    new = {v: k for v, (u, k) in plan.items()}
    word = re.compile(r"\b(" + "|".join(map(re.escape, new)) + r")\b")
    out = []
    for l in lines:
        m = re.match(r"(\S+)( = .*)", l)
        if m and m.group(1) in new:
            l = new[m.group(1)] + m.group(2)
        out.append(l)
    open(SYMS, "w").write("\n".join(out))
    for k, v in new.items():
        text = text.replace('"global:%s"' % k, '"global:%s"' % v)
    json.loads(text)
    open(JSON, "w").write(text)
    for d in ("src", "include"):
        for dp, _dn, fns in os.walk(os.path.join(ROOT, d)):
            for f in fns:
                fp = os.path.join(dp, f)
                try:
                    s = open(fp, encoding="utf-8").read()
                except UnicodeDecodeError:
                    s = open(fp, encoding="latin-1").read()
                    if word.search(s):
                        open(fp, "w", encoding="latin-1").write(word.sub(lambda m: new[m.group(1)], s))
                    continue
                if word.search(s):
                    open(fp, "w", encoding="utf-8").write(word.sub(lambda m: new[m.group(1)], s))
    ml = open(MAP).read().rstrip("\n").split("\n")
    for i, l in enumerate(ml):
        if "\t" in l and not l.startswith("#"):
            a, b = l.split("\t")[:2]
            if b in new:
                ml[i] = a + "\t" + new[b]
    open(MAP, "w").write("\n".join(ml) + "\n")


if __name__ == "__main__":
    if "--globals" in sys.argv:
        globals_mode("--dry-run" in sys.argv)
    else:
        main()
