# compiler_probe/

Small experiments from June 2026 on how CodeWarrior GC 1.3.2 (`mwcceppc`)
picks registers and orders instructions. They were used to find source forms
that the compiler turns into the exact code of the game; every function those
forms were meant for is matched now. The files stay as the record behind the
research notes, which explain the findings; read the note first.

| Files | What was tested | Note |
| --- | --- | --- |
| `fpnum_*.c` | numbering of floating-point scratch registers | `docs/notes/cw132-fpnumbering-phase2a-research.md`, `-validation.md` |
| `frsp_min.c`, `probe_frsp.py`, `*frsp_axis*` | where `frsp` lands next to a store of the same value | `docs/notes/cw132-frsp-storeforward-phase2b-research.md` |
| `mrsr_*.c`, `*mrsr_*` | `mr` versus `li` when a register starts from a constant | `docs/notes/cw132-mrsrinit-phase2c-research.md` |
| `sct_*.c`, `*sct_axis*` | the `subi`/`lwz` pair in the ScopedTimer destructor | `docs/notes/cw132-scopedtimer-phase2d-research.md` |
| `p2e_*` | a dead counter, per-site colouring, the matrix loop | `docs/notes/cw132-phase2e-research.md` |
| `alloc_gpr*.c`, `alloc_run.py`, `colorer_*`, `frida_colorer_*`, `enable_ir_dump.py` | the order in which the allocator colours registers (Frida hooks into the compiler, IR dumps) | `docs/notes/cw132-allocator-phase2f-research.md` |
| `measure_fns.py`, `frida_simplify_probe.js` | measurements for one function | `docs/notes/approachA-roadmap.md` |
| `probe.py`, `probe_fp.py`, `rowdiff.py`, `tmp_*.c`, `target_*.txt` | shared helpers, scratch sources and target listings | |
| `help_132_all.txt` | `mwcceppc -help all` of GC 1.3.2 | |

`run_*.py` sweep one axis of an experiment and `results_*` hold their output.
The scripts expect the compilers of the normal setup in `build/compilers`;
the Frida ones also need `frida` installed. Paths inside some of them are those
of the machine they ran on.
