#!/usr/bin/env python3
"""Check that units still compile for the PC port's host compiler (clang).

The PC port (https://github.com/naari3/mkgp2-pc) compiles this source tree
with clang for a 32-bit x86 target. Its `port/tools/compile_census.py` runs
`clang -fsyntax-only` with the port's compatibility headers; this script runs
the same check from here, against a checkout of mkgp2-pc, so that a change
which keeps main.dol identical but breaks the host build is seen before it
lands. Nothing PC-specific lives in this repository: the flags and the
compatibility headers come from the mkgp2-pc checkout.

    python3 -I tools/host_check.py                    # units changed vs origin/main
    python3 -I tools/host_check.py src/game/Foo.cpp   # these units
    python3 -I tools/host_check.py --all              # every unit (about 10 s)
    python3 -I tools/host_check.py --all --update-baseline

mkgp2-pc checkout: $MKGP2PC, else ../mkgp2-pc, else build/mkgp2-pc (a
shallow clone made on first use; `--pull` refreshes it).

`--link` also links this tree the way the PC port does without graphics
(mkgp2-pc `port/tools/link_census.py ... --link`, about 2 minutes the first
time, then only changed units) in build/pc-link, a tree of links to this
checkout with mkgp2-pc's `port/` in it. It reports, and never fails on:
port patches that no longer apply here (left out, `PATCH MISS`), patches
whose source file is gone, units that do not compile, whether the link
succeeds, and game functions or initialised data that the link has to
stub although mkgp2-pc main does not (`LOST CODE` / `LOST DATA` from its
`stub_diff.py` against `port/tools/stubs_nogfx.txt`): a definition this
tree lost for the port, or one the next sync must carry over. Needs the
whole `port/` and the Aurora submodule of the mkgp2-pc checkout (the
clone in build/mkgp2-pc gets them), clang, and 32-bit libraries
(gcc-multilib, lib32z1-dev).

Known failures are listed in tools/host_check_baseline.txt (unit, number of
errors). A unit fails the check only when it is not listed there or has more
errors than listed; a listed unit that got better is reported so that the
baseline can be lowered (`--all --update-baseline`).

`--warnings` also prints clang's default warnings for the units (the census
runs with -w, so nothing else shows them). They never fail the check; those
left in src/game and src/triforce, and why, are in docs/thread_tips.md,
"Host compiler warnings".

"initializer-string for char array is too long" is ignored: the port
converts UTF-8 string literals to Shift-JIS before compiling
(port/tools/sjis_literals.py), which this check does not do.

Rules for fixing what it finds: docs/thread_tips.md, "Host compiler check".
"""
import argparse
import collections
import concurrent.futures
import importlib.util
import os
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASELINE = os.path.join(ROOT, "tools", "host_check_baseline.txt")
DIRS = ["game", "sound", "ui", "util", "resource", "triforce", "sysdolphin"]
IGNORED = ("initializer-string for char array is too long",)
PC_URL = "https://github.com/naari3/mkgp2-pc"


def pc_checkout(pull):
    for cand in (os.environ.get("MKGP2PC"), os.path.join(ROOT, "..", "mkgp2-pc"),
                 os.path.join(ROOT, "build", "mkgp2-pc")):
        if cand and os.path.exists(os.path.join(cand, "port", "tools", "compile_census.py")):
            if pull and cand.endswith(os.path.join("build", "mkgp2-pc")):
                subprocess.run(["git", "-C", cand, "pull", "-q", "--depth", "1"], check=False)
            return os.path.abspath(cand)
    dest = os.path.join(ROOT, "build", "mkgp2-pc")
    print(f"cloning {PC_URL} into build/mkgp2-pc (once)", file=sys.stderr)
    subprocess.run(["git", "clone", "-q", "--depth", "1", "--filter=blob:none", "--sparse", PC_URL, dest], check=True)
    subprocess.run(["git", "-C", dest, "sparse-checkout", "set", "port/tools", "port/compat"], check=True)
    return dest


def load_census(pc):
    spec = importlib.util.spec_from_file_location("compile_census", os.path.join(pc, "port", "tools", "compile_census.py"))
    cc = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(cc)
    cc.ROOT = ROOT  # configure.py and the sources are ours
    compat_inc = "-I" + os.path.join(pc, "port", "compat", "include")
    cc.BASE = [compat_inc if f == "-Iport/compat/include" else f for f in cc.BASE]
    cc.COMPAT = os.path.join(pc, "port", "compat", "mwcc_compat.h")
    old_base_flags = cc.base_flags
    cc.base_flags = lambda path: [compat_inc if f == "-Iport/compat/include" else f for f in old_base_flags(path)]
    return cc


def all_units():
    out = []
    for d in DIRS:
        for base, _, names in os.walk(os.path.join(ROOT, "src", d)):
            out += [os.path.relpath(os.path.join(base, n), ROOT) for n in names if n.endswith((".c", ".cpp"))]
    return sorted(p.replace(os.sep, "/") for p in out)


def changed_units():
    r = subprocess.run(["git", "diff", "--name-only", "origin/main", "--"], cwd=ROOT, capture_output=True, text=True)
    names = set(r.stdout.split())
    r = subprocess.run(["git", "diff", "--name-only", "HEAD", "--"], cwd=ROOT, capture_output=True, text=True)
    names |= set(r.stdout.split())
    units = {n for n in names if n.startswith("src/") and n.endswith((".c", ".cpp")) and os.path.exists(os.path.join(ROOT, n))}
    headers = [n for n in names if n.endswith((".h", ".hpp", ".inc"))]
    if headers:
        # a changed header: check the units that include it (by file name)
        bases = {os.path.basename(h) for h in headers}
        for u in all_units():
            try:
                text = open(os.path.join(ROOT, u), encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            if any(b in text for b in bases):
                units.add(u)
    return sorted(units)


def raw_errors(cc, path):
    """clang's messages for one unit, with the command compile_census uses."""
    cmd = ["clang", "-target", cc.TARGET] + cc.base_flags(path) + ["-include", cc.COMPAT]
    cmd += ["-x", "c++", "-std=gnu++98"] if cc.is_cxx(path, cc.TARGET) else [
        "-x", "c", "-std=gnu99", "-Wno-error=implicit-function-declaration", "-Wno-error=implicit-int",
        "-Wno-error=int-conversion", "-Wno-error=incompatible-pointer-types"]
    r = subprocess.run(cmd + [path], cwd=ROOT, capture_output=True, text=True, errors="replace")
    return "\n".join(l for l in r.stderr.splitlines() if ": error:" in l or ": fatal error:" in l)


def raw_warnings(cc, path):
    """clang's default warnings for one unit's own lines (the census uses -w)."""
    cmd = ["clang", "-target", cc.TARGET] + [f for f in cc.base_flags(path) if f != "-w"] + ["-include", cc.COMPAT]
    cmd += ["-x", "c++", "-std=gnu++98"] if cc.is_cxx(path, cc.TARGET) else ["-x", "c", "-std=gnu99"]
    r = subprocess.run(cmd + [path], cwd=ROOT, capture_output=True, text=True, errors="replace")
    return [l for l in r.stderr.splitlines() if ": warning:" in l and l.startswith(path + ":")]


def read_baseline():
    base = {}
    if os.path.exists(BASELINE):
        for line in open(BASELINE, encoding="utf-8"):
            line = line.split("#", 1)[0].strip()
            if line:
                path, n = line.split()
                base[path] = int(n)
    return base


def link_check(pc):
    """--link: see the module docstring. Prints a report; returns nothing."""
    if os.path.exists(os.path.join(pc, ".git")) and subprocess.run(
            ["git", "-C", pc, "sparse-checkout", "list"], capture_output=True, text=True).returncode == 0:
        subprocess.run(["git", "-C", pc, "sparse-checkout", "disable"], check=False)
    if not os.path.exists(os.path.join(pc, "port", "extern", "aurora", "lib")):
        subprocess.run(["git", "-C", pc, "submodule", "update", "--init", "--depth", "1", "port/extern/aurora"], check=False)
    tree = os.path.join(ROOT, "build", "pc-link")
    os.makedirs(os.path.join(tree, "build"), exist_ok=True)
    for name in sorted(os.listdir(ROOT)) + ["port"]:
        if name in (".git", "build"):
            continue
        dst = os.path.join(tree, name)
        target = os.path.join(pc, "port") if name == "port" else os.path.join(ROOT, name)
        if os.path.islink(dst) and os.readlink(dst) != target:
            os.remove(dst)
        if not os.path.lexists(dst):
            os.symlink(target, dst)
    head = subprocess.run(["git", "-C", ROOT, "log", "-1", "--format=%h"], capture_output=True, text=True).stdout.strip()
    print(f"host_check --link: this tree ({head}) with the patches and port/ of {pc}, in build/pc-link")
    gone = []
    pdir = os.path.join(pc, "port", "patches")
    for d, _, fs in os.walk(pdir):
        for f in fs:
            if f.endswith(".patch"):
                src = os.path.relpath(os.path.join(d, f), pdir)[:-len(".patch")]
                if not os.path.exists(os.path.join(ROOT, src)):
                    gone.append(src)
    env = dict(os.environ, MKGP2PC_PATCH_MISS="warn")
    started = time.time() - 1
    r = subprocess.run([sys.executable, os.path.join(tree, "port", "tools", "link_census.py")] + DIRS + ["--link"],
                       cwd=tree, env=env, capture_output=True, text=True)
    out = r.stdout + r.stderr
    misses = sorted({l.strip() for l in out.splitlines() if l.startswith("PATCH MISS")})
    # (a unit that does not compile leaves an .abi-error file with clang's messages)
    errdir = os.path.join(tree, "build", "pc-census")
    not_built = []
    for f in sorted(os.listdir(errdir)) if os.path.isdir(errdir) else []:
        if f.endswith(".abi-error"):
            first = [l.strip() for l in open(os.path.join(errdir, f), encoding="utf-8", errors="replace") if "error:" in l][:1]
            not_built.append(f[:-len(".abi-error")].replace("__", "/") + (": " + first[0].split(ROOT + "/build/pc-link/")[-1][:200] if first else ""))
    linked = [l.strip() for l in out.splitlines() if l.startswith("link: ")]
    print(f"  patches whose source is gone here: {len(gone)}")
    for g in gone:
        print(f"    {g}")
    print(f"  patches that no longer apply here (left out whole): {len(misses)}")
    for m in misses:
        print(f"    {m[len('PATCH MISS: '):]}")
    print(f"  units that do not compile: {len(not_built)}")
    for n in not_built:
        print(f"    {n}")
    print(f"  {linked[-1] if linked else 'link: not made'}")
    if linked and not linked[-1].startswith("link: ok"):
        after = out.split(linked[-1], 1)[1].splitlines()
        for l in [l for l in after if "undefined reference" in l or "error" in l][:20]:
            print("    " + l.strip().split("/build/pc-link/")[-1][:200])
    if not linked:
        # why link_census stopped: its own lines, without the patch notes
        why = [l for l in out.splitlines() if l.strip() and not l.startswith("PATCH MISS")][-40:]
        print("    " + "\n    ".join(why))
    base = os.path.join(pc, "port", "tools", "stubs_nogfx.txt")
    stubs = os.path.join(tree, "build", "pc-census", "stubs.c")
    # stubs.c is written before the link, so it is there when only the link failed
    if linked and os.path.exists(base) and os.path.exists(stubs) and os.path.getmtime(stubs) >= started:
        d = subprocess.run([sys.executable, os.path.join(tree, "port", "tools", "stub_diff.py"), base, stubs],
                           cwd=tree, capture_output=True, text=True).stdout
        print("  stubbed here, not in mkgp2-pc main:")
        print("    " + "\n    ".join(d.strip().splitlines()))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true", help="check every unit")
    ap.add_argument("--update-baseline", action="store_true", help="with --all: rewrite the baseline")
    ap.add_argument("--pull", action="store_true", help="refresh build/mkgp2-pc first")
    ap.add_argument("-v", "--verbose", action="store_true", help="print every error of failing units")
    ap.add_argument("--show", action="store_true", help="print clang's own messages (with line numbers) for failing units")
    ap.add_argument("--warnings", action="store_true", help="also print clang's default warnings (never fails the check)")
    ap.add_argument("--link", action="store_true", help="also link this tree as the PC port does and report lost definitions (never fails the check)")
    args = ap.parse_args()

    pc = pc_checkout(args.pull)
    cc = load_census(pc)
    if hasattr(cc, "configure_lang_cxx"):
        cc.configure_lang_cxx()  # fill its cache first: filled from several threads, a .c unit built with -lang=c++ can be checked as C
    head = subprocess.run(["git", "-C", pc, "log", "-1", "--format=%h %cs"], capture_output=True, text=True).stdout.strip()
    print(f"host_check: mkgp2-pc at {pc} ({head or 'not a git checkout'}); an old checkout gives other results")
    if args.link:
        link_check(pc)
    units = all_units() if args.all else (args.units or changed_units())
    if not units:
        print("host_check: no changed units")
        return 0

    def run(u):
        _, errs = cc.check(u, True, cc.TARGET)
        return u, [e for e in errs if not e[1].startswith(IGNORED)]

    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count()) as ex:
        results = dict(ex.map(run, units))

    if args.update_baseline:
        if not args.all:
            raise SystemExit("--update-baseline needs --all")
        with open(BASELINE, "w", encoding="utf-8") as f:
            f.write("# Units the host compiler (clang, PC port) rejects today, and their error count.\n"
                    "# Written by `python3 -I tools/host_check.py --all --update-baseline`; see tools/host_check.py.\n")
            for u, errs in sorted(results.items()):
                if errs:
                    f.write(f"{u} {len(errs)}\n")

    base = read_baseline()
    worse, better = [], []
    for u, errs in sorted(results.items()):
        n, b = len(errs), base.get(u, 0)
        if n > b:
            worse.append((u, n, b, errs))
        elif n < b:
            better.append((u, n, b))
    failing = sum(1 for e in results.values() if e)
    print(f"host_check: {len(units) - failing} / {len(units)} units accepted; "
          f"{len(worse)} new or worse, {len(better)} better than the baseline")
    for u, n, b, errs in worse:
        print(f"  NEW {u}: {n} errors (baseline {b})")
        for path, msg in (errs if args.verbose else errs[:3]):
            print(f"      {path}: {msg}")
    for u, n, b in better:
        print(f"  better {u}: {n} errors (baseline {b}); lower it with --all --update-baseline")
    if args.show:
        for u, *_ in worse:
            print(f"==== {u}")
            print(raw_errors(cc, u))
    if args.warnings:
        with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count()) as ex:
            warns = [w for ws in ex.map(lambda u: raw_warnings(cc, u), units) for w in ws]
        kinds = collections.Counter(w.rsplit("[", 1)[-1].rstrip("]") if w.endswith("]") else "other" for w in warns)
        print(f"host_check: {len(warns)} warnings: " + ", ".join(f"{k} {n}" for k, n in kinds.most_common()))
        for w in warns:
            print(f"  {w}")
    return 1 if worse else 0


if __name__ == "__main__":
    sys.exit(main())
