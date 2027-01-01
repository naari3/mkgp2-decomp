# tools/

Every tool here, with one line on what it is for, is listed in
[docs/README.md](../docs/README.md#tools) (grouped: build and CI, landing and
hooks, compiler diagnosis, sweeps, data ownership, names, types, readable
source, PC port, disc, Ghidra). Each tool's docstring has its usage.

Run everything from the repository root, Python with `python3 -I` (an old
helper named `queue.py` once shadowed the standard `queue`). Most tools need a
finished build (`ninja`, so `build/GNLJ82/asm` and `report.json` exist).

Do not move or rename the build tools (`project.py`, `ninja_syntax.py`,
`download_tool.py`, `decompctx.py`, `transform_dep.py`, `changes_fmt.py`,
`extab_slices.py`, `reorder_extab.py`, `postprocess_*.py`, the two extab
jsons, `fetch_msl.py`, `build_cache.py`), the CI and Pages scripts
(`gen_progress_page.py`, `gen_restoration_page.py`, `progress_history.py`,
`progress_metrics.py`, `restoration.py`, `verify_publication.py`,
`test_operations.py`), `helpers/b.sh`, `helpers/land.sh`, `check_units.py`,
`helpers/missing_names.sh`, `githooks/`, `install_githooks.sh`,
`agent_board.py` or `host_check.py`: configure.py, CI, land.sh, the hooks,
the board and mkgp2-pc call them by path.

## Where results go

| What | Path |
| --- | --- |
| sweep logs (autopipe, shapesweep, regfix, leversweep) | `docs/sweeps/` by default; commit one only when a page cites it |
| rewrite-rule hits (`rewrite_rules.py`, `regfix.py`, `shapesweep.py`, `autopipe.py`) | `tools/patterns/hits.jsonl` |
| drafts | `docs/wip/` |
| regenerated: `rewrite_rules.py backfill` | `build/patterns/hits_backfill.jsonl` |

The jsonl logs use git's union merge driver (`.gitattributes`), so parallel
appends rebase cleanly.

Outside the repository (`$MKGP2_SHARE`, default `/mnt/project-files`, the
Claude project folder) are only: the game ISO and the compiler zip that
`tools/cloud_setup.sh` needs, the live work-queue state and the
`setup/GRIND_STOP` switch, and an optional prebuilt `setup/mwccdbg/retrowin32`
that `mwccdbg_install.py` would otherwise build with cargo.
