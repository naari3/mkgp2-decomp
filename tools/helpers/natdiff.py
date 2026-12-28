#!/usr/bin/env python3
"""Try an edit of a unit without touching the tree and count what changes.

    python3 tools/helpers/natdiff.py UNIT 'python code editing s' [-v]

UNIT is the path below src/ with its extension (game/car.cpp).  The code
gets the source text as `s` (and the module `re`) and assigns a new `s`.
The unit is compiled twice into a temporary directory with the unit's own
flags, as it is and edited, and every function whose instructions differ is
printed with the number of differing instructions; -v prints the diff too.
"SAME" means the edited form gives the same code (relocations against
unnamed data are ignored, so build and compare main.dol before committing).

Needs a configured build (it reads the command from ninja).
"""
import difflib
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"


def compile_command(unit, src, outdir):
    """The unit's compiler command, reading `src` and writing to `outdir`."""
    obj = "build/GNLJ82/src/" + str(Path(unit).with_suffix(".o"))
    lines = subprocess.run(["ninja", "-t", "commands", obj], cwd=ROOT,
                           capture_output=True, text=True, check=True).stdout
    line = [l for l in lines.splitlines() if f"src/{unit} " in l][-1]
    line = line.split(" && ")[0].replace(f"-c src/{unit}", f"-c {src}")
    line = line.replace(" -MMD", "")
    return re.sub(r"-o build/GNLJ82/src\S*", f"-o {outdir}", line)


def functions(obj):
    out = subprocess.run([OBJDUMP, "-dr", "--no-show-raw-insn", "-M", "gekko", obj],
                         capture_output=True, text=True, check=True).stdout
    funcs, cur = {}, None
    for line in out.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.*)>:", line)
        if m:
            cur = funcs.setdefault(m[1], [])
            continue
        if cur is None:
            continue
        line = re.sub(r"^\s*[0-9a-f]+:\s*", "", line)
        line = re.sub(r"<.*", "", line)
        line = re.sub(r"\b(b\w*\s+(?:cr\d,)?)[0-9a-f]+\s*$", r"\1", line)
        line = re.sub(r"(R_PPC\w+)\s+(@|lbl_|\.\.\.).*", r"\1", line)
        if line.strip():
            cur.append(line.strip())
    return funcs


def main():
    args = [a for a in sys.argv[1:] if a != "-v"]
    if len(args) != 2:
        sys.exit(__doc__)
    unit, code = args
    text = (ROOT / "src" / unit).read_text(encoding="latin-1", newline="")
    env = {"s": text, "re": re}
    exec(code, env)
    if env["s"] == text:
        sys.exit("the edit changes nothing")
    with tempfile.TemporaryDirectory() as tmp:
        def build(item):
            name, source = item
            src = Path(tmp) / (name + Path(unit).suffix)
            src.write_text(source, encoding="latin-1", newline="")
            r = subprocess.run(compile_command(unit, src, tmp), shell=True, cwd=ROOT,
                               capture_output=True, text=True)
            obj = src.with_suffix(".o")
            if not obj.exists():
                sys.exit(f"{name} does not compile:\n{(r.stdout + r.stderr)[:1500]}")
            return functions(obj)
        with ThreadPoolExecutor(2) as pool:
            old, new = pool.map(build, (("old", text), ("new", env["s"])))
    same = True
    for name in sorted(set(old) | set(new)):
        a, b = old.get(name), new.get(name)
        if a == b:
            continue
        same = False
        if a is None or b is None:
            print(name, "only in the", "edited unit" if a is None else "unit as it is")
            continue
        ops = difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
        count = sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in ops if op != "equal")
        print(f"{name}: {count} of {len(a)}")
        if "-v" in sys.argv:
            print("\n".join(difflib.unified_diff(a, b, "old", "new", lineterm="", n=1)))
    if same:
        print("SAME")


if __name__ == "__main__":
    main()
