#!/usr/bin/env python3
"""Why was (or was not) an inline function expanded? Compiles one unit with the
native, trace-patched compiler and prints the inliner's decisions.

    python3 -I tools/inltrace.py UNIT [REGEX]      e.g. game/resultscene/resultscene_nm1 ChoicePanel

Needs `sh tools/install_mweppc.sh --build`. Lines (tools/mweppc_trace/trace.patch,
CInline.c; names are link names):

  INLMAX caller max=<M> total=<T> limit=<L>
        the size limit used while expanding calls inside `caller`. M starts at
        inline_max_size (512) and is halved while the caller's estimated
        expanded size T is above inline_max_total_size (7000).
  INLCHK caller <- callee est=<E> max=<M> depth=<D> form=<F> yes|no|no(form)
        one check of a call to an inline function. E is the callee's estimate:
        its statements and expression nodes plus those of every inline
        function it calls, counted until it passes M (so a "no" shows M+1 or a
        little more, not the full size). depth is the expansion pass.
        form: 0 = can never be expanded (returns or takes by value a class with
        a destructor, or is variadic), 3 = as a statement, 6 = as an expression.
  INLCHK caller <- callee no(body not seen)

A function that is not expanded is generated right behind the first function
that calls it (docs/thread_tips.md, "Why a header function is generated behind
its user and not expanded").
"""
from __future__ import annotations

import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwtrace  # noqa: E402


def trace(unit: str) -> list[str]:
    cmd, _ver, _nv = mwtrace.command(unit)
    with tempfile.TemporaryDirectory() as d:
        o = cmd.index("-o")
        cmd[o + 1] = os.path.join(d, "out.o")
        tf = os.path.join(d, "inline.txt")
        r = subprocess.run(cmd, cwd=mwtrace.ROOT, env=dict(os.environ, MWCC_TRACE_INLINE=tf),
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout + r.stderr)
        if not os.path.exists(tf):
            sys.exit("no trace: rebuild the native compiler (sh tools/install_mweppc.sh --build)")
        seen, out = set(), []
        for line in Path(tf).read_text().splitlines():
            if line not in seen:
                seen.add(line)
                out.append(line)
        return out


def main() -> int:
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    pat = re.compile(sys.argv[2]) if len(sys.argv) == 3 else None
    try:
        for line in trace(sys.argv[1]):
            if pat is None or pat.search(line):
                print(line)
    except BrokenPipeError:
        pass
    return 0


if __name__ == "__main__":
    sys.exit(main())
