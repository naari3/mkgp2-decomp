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
  AUTOINL function statements=<N> can=<form> yes|no
        an ordinary (not inline) function at the end of its definition, in a
        unit with automatic inlining (-inline auto, also deferred,auto; not
        under #pragma auto_inline off): it becomes an inline candidate when it
        has at most 30 statements (and at most 1024 bytes of locals). N counts
        the statement list before any expansion: every expression statement,
        if and goto, each member initializer, and three for a `new T(...)` of
        a class with a constructor; labels do not count. A candidate is then
        checked per call like any inline function (INLCHK), and its estimate
        is added to that of every function that calls it.
        MWCC_TRACE_STMT=<part of a name> also lists that function's statement
        kinds with their source lines (AUTOSTMT).

The same file also shows where things are generated (ObjGen_PPC_EABI.c,
CInit.c, CParser.c), in order:

  SRCFN <function> file=<source file> sect=<n>
        one function generated; under -sym on it goes to the .text of that
        file (the file its definition is in; the static initializer takes the
        file of the function generated before it). Sections appear in the
        object in the order of their first function.
  SRCNEW <source file>          first function or data object of a file
  DATA <object> size=<n> ro=<0|1> ["text"]
        one data object declared (strings as they are pooled)
  CLASSACT push|run <class>
        a class table is queued (when its key function is defined, or when a
        table without one is first referenced) / emitted. The queue is a
        stack: emitted last-queued first, after the ordinary and inline
        functions and before the template instances.

Lines of the two kinds can share a text line (two writers): filter with
a REGEX without ^, or grep -o.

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
        env = dict(os.environ, MWCC_TRACE_INLINE=tf)
        env.setdefault("MWCC_SJIS", "1")  # sources are UTF-8; the build converts them
        r = subprocess.run(cmd, cwd=mwtrace.ROOT, env=env,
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
