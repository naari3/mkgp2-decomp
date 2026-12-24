#!/usr/bin/env python3
"""Bring the @N keys of units' blocks in tools/extab_user_renames.json back
in line with what the compiler numbers today.

MWCC numbers its anonymous objects (@N: literals, extab entries, guard
variables) in creation order, so a new literal shifts every later number
and the keys of the unit's block then rename the wrong objects. main.dol
can still match (the bytes are the same), but the names in the linked elf
and the dtk objects are off, and a key that lands on a float literal
breaks the build.

For each unit given:
  - the @etb_/@eti_ keys are recomputed by tools/extab_renumber.py's own
    logic (from the target object's extabindex entries);
  - every other @N key is matched by place (a target symbol may span
    several raw objects, so the raw size may be smaller): the target object
    (build/GNLJ82/obj/..., split by dtk with the symbols.txt names) has the
    renamed object at some section offset, and the key becomes the @N of
    the raw object at the same section and offset (and size).
A unit is left alone when some key cannot be placed.  The json is edited as
text, block by block, in the format it already has (never a json.dump of
the whole file); a block whose other lines would change is skipped.

    python3 -I tools/fix_at_keys.py src/game/Foo.cpp ...   [--dry-run]
    python3 -I tools/fix_at_keys.py --shift [REF] src/game/Foo.cpp ...
    python3 -I tools/fix_at_keys.py --place [REF] src/game/Foo.cpp ...
    python3 -I tools/fix_at_keys.py --rank [REF] src/game/Foo.cpp ...

--shift is for a unit whose keys were right at REF (default HEAD) and that
only gained or lost anonymous objects in one run (new literals): it builds
the REF version of src/ and include/ in a scratch tree, and when the new
numbers are the old ones with one block of k numbers inserted (or removed)
at some point, it moves every key from there on by k. It works where the
placement above cannot (units whose data is reordered after compiling).

--place is for a unit whose keys were right at REF (default HEAD) and whose
sections keep their layout (a header change that only renumbers, such as a
new #include): it compiles the REF version and today's, and every @N key
becomes the @M that today's raw object has at the same section, offset and
size. It needs nothing from the target object, so it also places keys that
name objects of other units.

--rank [REF] is --place for a unit that gained or lost named objects (a
weak table of a template class, a local RTTI object): an object's place is
its section, its rank among the section's anonymous objects, and its size
(the two builds' objects of a section are lined up by size, so an object
gained or lost in the middle is skipped).
The @etb_/@eti_ keys get placeholder numbers (the unit's exception tables
may have changed): run tools/extab_renumber.py --write on the unit next.

Then rebuild, check main.dol, and check with tools/extab_renumber.py.
"""
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import extab_renumber as E  # noqa: E402


def placed(path: Path):
    """{(section, offset): [(size, name)]} for the object symbols of a file."""
    secs = E.section_names(path)
    out = {}
    for val, size, typ, ndx, name in E.symbols(path):
        if ndx < 0 or typ not in ("OBJECT", "NOTYPE"):
            continue
        out.setdefault((secs.get(ndx, "?"), val), []).append((size, name))
    return out


def by_name(path: Path):
    secs = E.section_names(path)
    return {name: (secs.get(ndx, "?"), val, size)
            for val, size, typ, ndx, name in E.symbols(path) if ndx >= 0}


def entry_line(k, v):
    return "    " + json.dumps(k, ensure_ascii=False) + ": " + json.dumps(v, ensure_ascii=False)


def fix_unit(src, renames):
    old = renames.get(src)
    if not isinstance(old, dict):
        return None, "no block"
    new_ext, problems, _harm = E.renumber(src, renames)
    built, target = E.src_to_obj(src)
    with tempfile.TemporaryDirectory() as td:
        r = subprocess.run(E.mwcc_command(built, td), shell=True, cwd=E.ROOT,
                           capture_output=True, text=True)
        raw = Path(td) / built.name
        if r.returncode != 0 or not raw.exists():
            return None, "compile failed"
        raw_at = {}
        raw_placed = placed(raw)
        # An MSL unit starts its .sdata2 with the two constants of <cmath>'s
        # inline sqrtf (weak, never used); the linker drops them, so the
        # target object's offsets do not count them.
        dropped = {}
        for (sec, off), lst in raw_placed.items():
            for size, name in lst:
                if name.endswith("$sqrtf__3stdFf") and "$localstatic" in name:
                    dropped[sec] = max(dropped.get(sec, 0), off + size)
        for (sec, off), lst in raw_placed.items():
            for size, name in lst:
                if E.is_anon(name):
                    raw_at[(sec, off - dropped.get(sec, 0))] = (size, name)
        raw_names = by_name(raw)
    tgt = by_name(target)
    is_data = lambda k, v: E.is_anon(k) and not v.startswith(("@etb_", "@eti_"))
    # extab_renumber's mapping can drop a data key whose number an extab
    # entry now has, so the data keys come from the old block.
    result = {k: v for k, v in new_ext.items() if not is_data(k, v)}
    for k, v in old.items():
        if not is_data(k, v):
            continue
        name = v.split(":", 1)[1] if v.startswith(("global:", "active:", "extern:")) else v
        if v.startswith("extern:"):
            result[k] = v  # the object lives elsewhere; nothing to place
            continue
        if name not in tgt:
            return None, f"{k}: {v} not in the target object"
        sec, off, size = tgt[name]
        hit = raw_at.get((sec, off))
        cur = raw_names.get(k)
        if hit is not None and hit[0] == size:
            result[hit[1]] = v
        elif cur and cur[0] == sec and cur[2] == size:
            # A unit reordered after compiling: the old key still names an
            # object of that size in that section.
            result[k] = v
        elif hit is not None and (not size or not hit[0] or hit[0] < size):
            result[hit[1]] = v  # the target symbol spans several objects
        else:
            return None, f"{k}: {v} ({sec}+{off:#x}) has no @N in the raw object"
    # Two keys landing on one @N, or an extern: object (not in the target)
    # whose number moved, would lose a rename: leave such units alone.
    if any(v.startswith("extern:") for k, v in old.items() if E.is_anon(k)) and result != old:
        return None, "has extern: @N keys"
    # An extab entry extab_renumber could not tie to a function: place it by
    # its offset in the extab/extabindex section, like the data above.
    have = set(result.values())
    for k, v in old.items():
        if E.is_anon(k) and v.startswith(("@etb_", "@eti_")) and v not in have and v in tgt:
            sec, off, size = tgt[v]
            hit = raw_at.get((sec, off))
            if hit is not None and hit[1] not in result and (not size or hit[0] == size):
                result[hit[1]] = v
    # A value the target object does not have (an extab entry of a function
    # that moved to another unit) may go.
    strip = lambda v: v.split(":", 1)[1] if v.startswith(("global:", "active:")) else v
    lost = {v for v in old.values() if strip(v) in tgt or v.startswith("extern:")} - set(result.values())
    if lost:
        return None, f"would lose {sorted(lost)[:3]}"
    return result, problems


def at_numbers(cmd, cwd, outdir, name):
    r = subprocess.run(cmd, shell=True, cwd=cwd, capture_output=True, text=True)
    raw = Path(outdir) / name
    if r.returncode != 0 or not raw.exists():
        raise SystemExit(f"compile failed in {cwd}:\n{r.stdout}{r.stderr}")
    return sorted(int(n[1:]) for _v, _s, _t, _x, n in E.symbols(raw) if E.is_anon(n))


def shift_unit(src, ref, text):
    built, _target = E.src_to_obj(src)
    with tempfile.TemporaryDirectory() as td:
        cmd = E.mwcc_command(built, td)
        new = at_numbers(cmd, E.ROOT, td, built.name)
        tree = Path(td) / "tree"
        tree.mkdir()
        arch = subprocess.run(["git", "archive", ref, "src", "include"], cwd=E.ROOT,
                              capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", str(tree)], input=arch, check=True)
        (tree / "build").symlink_to(E.ROOT / "build")
        old = at_numbers(cmd, tree, td, built.name)
    k = len(new) - len(old)
    at = None
    for a in sorted(set(new) | set(old)):
        if k >= 0:
            cand = sorted([o for o in old if o < a] + list(range(a, a + k)) + [o + k for o in old if o >= a])
        else:
            cand = sorted([o for o in old if o < a] + [o + k for o in old if o >= a - k])
        if cand == new:
            at = a
            break
    if at is None:
        return None, "the numbers did not move by one block"
    head = "  " + json.dumps(src, ensure_ascii=False) + ": {\n"
    s = text.find(head)
    e = text.find("\n  }", s)
    if s < 0 or e < 0:
        return None, "block not found"
    blk = text[s:e]
    moved = 0

    def sub(m):
        nonlocal moved
        n = int(m.group(1))
        if n >= at and k:
            moved += 1
            return '"@%d":' % (n + k)
        return m.group(0)
    blk2 = re.sub(r'"@(\d+)":', sub, blk)
    return text[:s] + blk2 + text[e:], f"{moved} keys moved by {k:+d} from @{at}"


def raw_anon(cmd, cwd, outdir, name, rank=False):
    """{@N: (section, offset, size)} of a freshly compiled object, offsets
    without the unused <cmath> constants an MSL unit starts .sdata2 with.
    With rank, the offset is the object's rank among the anonymous objects
    of its section instead (named objects that come or go do not move it)."""
    r = subprocess.run(cmd, shell=True, cwd=cwd, capture_output=True, text=True)
    raw = Path(outdir) / name
    if r.returncode != 0 or not raw.exists():
        raise SystemExit(f"compile failed in {cwd}:\n{r.stdout}{r.stderr}")
    secs = E.section_names(raw)
    syms = [(secs.get(ndx, "?"), val, size, name) for val, size, typ, ndx, name in E.symbols(raw) if ndx >= 0]
    dropped = {}
    for sec, off, size, name in syms:
        if name.endswith("$sqrtf__3stdFf") and "$localstatic" in name:
            dropped[sec] = max(dropped.get(sec, 0), off + size)
    if rank:
        out, seen = {}, {}
        for sec, off, size, name in sorted(s for s in syms if E.is_anon(s[3])):
            out[name] = (sec, seen.get(sec, 0), size)
            seen[sec] = seen.get(sec, 0) + 1
        return out
    return {name: (sec, off - dropped.get(sec, 0), size) for sec, off, size, name in syms if E.is_anon(name)}


def place_unit(src, ref, text, rank=False):
    built, _target = E.src_to_obj(src)
    with tempfile.TemporaryDirectory() as td:
        cmd = E.mwcc_command(built, td)
        new = raw_anon(cmd, E.ROOT, td, built.name, rank)
        tree = Path(td) / "ref"
        tree.mkdir()
        arch = subprocess.run(["git", "archive", ref, "src", "include"], cwd=E.ROOT,
                              capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", str(tree)], input=arch, check=True)
        (tree / "build").symlink_to(E.ROOT / "build")
        old = raw_anon(cmd, tree, td, built.name, rank)
    if rank:
        # line up each section's anonymous objects by size, so that objects
        # gained or lost in the middle do not move the ones behind them
        import difflib
        for sec in sorted({p[0] for p in old.values()} | {p[0] for p in new.values()}):
            o = sorted((p[1], p[2], n) for n, p in old.items() if p[0] == sec)
            w = sorted((p[1], p[2], n) for n, p in new.items() if p[0] == sec)
            sm = difflib.SequenceMatcher(None, [x[1] for x in o], [x[1] for x in w], autojunk=False)
            for a, b, size in sm.get_matching_blocks():
                for i in range(size):
                    new[w[b + i][2]] = (sec, o[a + i][0], o[a + i][1])
            lined = {w[b + i][2] for a, b, size in sm.get_matching_blocks() for i in range(size)}
            for _r, _s, n in w:
                if n not in lined:
                    new[n] = (sec, -1, -1)
    at = {}
    for name, place in new.items():
        at.setdefault(place, []).append(name)
    head = "  " + json.dumps(src, ensure_ascii=False) + ": {\n"
    s = text.find(head)
    e = text.find("\n  }", s)
    if s < 0 or e < 0:
        return None, "block not found"
    blk = text[s:e]
    keys = re.findall(r'"(@\d+)":', blk)
    to = {}
    stale = []
    for i, k in enumerate(keys):
        if rank and k in old and old[k][0] in ("extab", "extabindex"):
            to[k] = "@%d" % (900000 + i)    # tools/extab_renumber.py --write sets these
            continue
        if k not in old:
            if rank and re.fullmatch(r"@\d+", k):
                stale.append(k)     # named nothing at REF either: left as it is
                to[k] = k
                continue
            return None, f"{k} is not an object of the {ref} build"
        hit = at.get(old[k], [])
        if len(hit) != 1:
            return None, f"{k} {old[k]} has {len(hit)} objects in today's build"
        to[k] = hit[0]
    for k in stale:
        if sum(1 for v in to.values() if v == k) > 1:
            return None, f"{k} names no object of the {ref} build and its number is taken today"
    if len(set(to.values())) != len(to):
        return None, "two keys land on one object"
    moved = sum(1 for k, v in to.items() if k != v)
    blk2 = re.sub(r'"(@\d+)":', lambda m: '"%s":' % to[m.group(1)], blk)
    return text[:s] + blk2 + text[e:], f"{moved} keys placed"


def main():
    dry = "--dry-run" in sys.argv
    args = sys.argv[1:]
    ref = None
    if "--shift" in args:
        i = args.index("--shift")
        ref = "HEAD"
        if i + 1 < len(args) and not args[i + 1].startswith(("src/", "-")):
            ref = args.pop(i + 1)
    place = None
    rank = "--rank" in args
    if rank:
        args[args.index("--rank")] = "--place"
    if "--place" in args:
        i = args.index("--place")
        place = "HEAD"
        if i + 1 < len(args) and not args[i + 1].startswith(("src/", "-")):
            place = args.pop(i + 1)
    srcs = [a for a in args if not a.startswith("--")]
    text = E.RENAMES.read_text(encoding="utf-8")
    if place:
        for src in srcs:
            new, why = place_unit(src, place, text, rank)
            print(f"{src}: {why}")
            if new is not None:
                text = new
        json.loads(text)
        if not dry:
            E.RENAMES.write_text(text, encoding="utf-8")
        return
    if ref:
        for src in srcs:
            new, why = shift_unit(src, ref, text)
            print(f"{src}: {why}")
            if new is not None:
                text = new
        json.loads(text)
        if not dry:
            E.RENAMES.write_text(text, encoding="utf-8")
        return
    renames = json.loads(text)
    for src in srcs:
        new, why = fix_unit(src, renames)
        if new is None:
            print(f"{src}: skipped ({why})")
            continue
        old = renames[src]
        if list(old.items()) == list(new.items()):
            print(f"{src}: ok")
            continue
        head = "  " + json.dumps(src, ensure_ascii=False) + ": {\n"
        s = text.find(head)
        e = text.find("\n  }", s)
        if s < 0 or e < 0:
            print(f"{src}: skipped (block not found)")
            continue
        body = text[s + len(head):e]
        if body != ",\n".join(entry_line(k, v) for k, v in old.items()):
            print(f"{src}: skipped (block is not in the plain format)")
            continue
        changed = sum(1 for k, v in new.items() if old.get(k) != v)
        print(f"{src}: {changed} keys moved")
        renames[src] = new
        text = text[:s + len(head)] + ",\n".join(entry_line(k, v) for k, v in new.items()) + text[e:]
    json.loads(text)
    if not dry:
        E.RENAMES.write_text(text, encoding="utf-8")


if __name__ == "__main__":
    main()
