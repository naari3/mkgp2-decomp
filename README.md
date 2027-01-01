# mkgp2-decomp

[![Build](https://github.com/naari3/mkgp2-decomp/actions/workflows/build.yml/badge.svg)](https://github.com/naari3/mkgp2-decomp/actions/workflows/build.yml)
[![matched code](https://img.shields.io/endpoint?url=https%3A%2F%2Fnaari3.github.io%2Fmkgp2-decomp%2Fshield.json)](https://naari3.github.io/mkgp2-decomp/)

Matching decompilation of **Mario Kart Arcade GP2** (Triforce, JP) — `main.dol` only.

Game ID: `GNLJ82` — Namco Bandai / Nintendo, 2007.

## Progress

- Dashboard (GitHub Pages, generated each CI run on `main`):
  <https://naari3.github.io/mkgp2-decomp/>
- Per-commit `report.json` is uploaded as the `GNLJ82_report` workflow artifact.

decomp.dev への登録はまだ行っていない。登録手順は `docs/github_actions.md`
の "decomp.dev integration" に記載済みで、必要になったら有効化する。

## Scope

- **PPC code only.** No game assets (textures, dat, arc, bin, audio, etc.) are
  committed to this repository. The `orig/` and `build/` directories are
  gitignored; users must supply their own legally-obtained copy of `main.dol`.
- The goal is byte-identical reconstruction of `main.dol` from C/C++ source via
  CodeWarrior, using the [`decomp-toolkit`](https://github.com/encounter/decomp-toolkit)
  build pipeline.

## Status

Every function (7612 of 7612) is matched and `main.dol` links byte-identical
from C/C++ source. The source has also been brought back to the original's
form (classes, names, one definition per type, data in the unit that uses
it): on the
[source restoration page](https://naari3.github.io/mkgp2-decomp/restoration.html)
every measure is at its goal or what is left has a written reason, the
largest being 23 marked fakematches that stay until a natural form matches
(2026-12-31). What is left and why: [`docs/open_work.md`](docs/open_work.md).
The dashboard says 714 of 717 files are complete: the 3 others are not
source files but 48 bytes of zero data that no source defines, which the
build takes from the original (g_dvdLoadCallback, which lies in
sysdolphin's data where no unit reads it, and two .bss ranges nothing
reads; reasons in [`docs/open_work.md`](docs/open_work.md)). See the
dashboard above for live numbers.

| | Value |
| --- | --- |
| `main.dol` SHA-1 | `ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65` |
| `main.dol` size | 5,275,488 bytes |
| Entry point | `0x80003154` |
| `.text` ranges | `0x80003100..0x80005600` (boot, 9.5 KB), `0x8002BCA0..0x802E88E0` (main, 2.8 MB) |
| BSS | `0x804FE060..0x806DCF90` (1.96 MB) |
| Toolchain | CodeWarrior for GameCube: the game uses several compiler versions (GC/1.0 to GC/2.7, per library in `configure.py`); linker GC/1.3.2 |

## Setup

1. Install dependencies: see [`docs/dependencies.md`](docs/dependencies.md).
2. Place your `main.dol` (matching the SHA-1 above) at:

   ```
   orig/GNLJ82/sys/main.dol
   ```

3. CodeWarrior `mwcceppc.exe` and friends are downloaded by the first `ninja`
   from `files.decomp.dev` (`compilers_<tag>.zip`, see `config.compilers_tag`
   in `configure.py`); dtk, binutils, wibo, objdiff-cli and sjiswrap come from
   GitHub releases. If a download is blocked, see `AGENTS.md` section 1.
4. Fetch the Metrowerks MSL C++ headers (never committed; about 150 units
   need them):

   ```
   python tools/fetch_msl.py
   ```

5. Configure and build:

   ```
   python configure.py
   ninja
   ```

   The build ends with `build/GNLJ82/main.dol: OK`. Before a change goes to
   `main`, also run `python3 -I tools/host_check.py` (the PC port's clang
   check; it clones mkgp2-pc into `build/` on first use).

## Layout

```
config/GNLJ82/        # config.yml, symbols.txt, splits.txt (committed)
orig/GNLJ82/sys/      # main.dol lives here locally (gitignored)
build/                # all build output (gitignored)
src/  include/        # C/C++ source as it is decompiled
tools/                # build helpers, matching and restoration tools
docs/                 # README.md: one line for every page and tool,
                      # source_map.md (where the game's code is), matching_rules.md,
                      # behavior/ (how the game behaves, README.md lists them),
                      # formats/ (the data files the game reads, README.md lists them),
                      # unused_content.md (files, data and screens the game does not use),
                      # gave_up.md (what was tried before each function matched),
                      # regalloc_patterns.md, notes/ (notes/README.md lists them),
                      # reports/ (generated audits), archive/ (old strategies)
```

## Related projects

- [`mkgp2-pc`](https://github.com/naari3/mkgp2-pc) — the PC port: these
  sources compiled with clang as a 32-bit Windows and Linux program, with
  the PC-only changes kept as patches there. Start with its
  `docs/port/README.md`.

- [`mkgp2-patch`](https://github.com/naari3/mkgp2-patch) — Kamek patch and
  Ghidra-driven analysis (`mkgp2docs/`). Symbol names and struct layouts are
  seeded from there. The decomp side is intended to become the single source
  of truth once enough functions match.

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md) (mostly in Japanese). The shared rules
for claiming a TU and for what may land on `main` are in
[`docs/matching_rules.md`](docs/matching_rules.md); the matching workflow is in
[`.claude/skills/mkgp2-match/SKILL.md`](.claude/skills/mkgp2-match/SKILL.md).

## License

[`CC0 1.0`](LICENSE) for project scaffolding and decompiled source contributed
to this repo. No game data is included.
