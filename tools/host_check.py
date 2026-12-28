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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true", help="check every unit")
    ap.add_argument("--update-baseline", action="store_true", help="with --all: rewrite the baseline")
    ap.add_argument("--pull", action="store_true", help="refresh build/mkgp2-pc first")
    ap.add_argument("-v", "--verbose", action="store_true", help="print every error of failing units")
    ap.add_argument("--show", action="store_true", help="print clang's own messages (with line numbers) for failing units")
    ap.add_argument("--warnings", action="store_true", help="also print clang's default warnings (never fails the check)")
    args = ap.parse_args()

    pc = pc_checkout(args.pull)
    cc = load_census(pc)
    if hasattr(cc, "configure_lang_cxx"):
        cc.configure_lang_cxx()  # fill its cache first: filled from several threads, a .c unit built with -lang=c++ can be checked as C
    head = subprocess.run(["git", "-C", pc, "log", "-1", "--format=%h %cs"], capture_output=True, text=True).stdout.strip()
    print(f"host_check: mkgp2-pc at {pc} ({head or 'not a git checkout'}); an old checkout gives other results")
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
