# Notes for coding agents (Codex, Claude, ...)

Matching decompilation of Mario Kart Arcade GP2 (`GNLJ82`, Triforce):
`main.dol` is rebuilt byte for byte from C/C++ with CodeWarrior. Several
groups of agents work here at the same time: naari3's Claude threads
(agent-board side `n3`), onmokoworks's Codex/Claude workers (side `om`), and
other contributors' agents. This file is everything an agent needs to start;
the linked pages hold the detail. The PC port is a separate repository,
naari3/mkgp2-pc, with its own `AGENTS.md`.

**Where the work is (2026-12-31).** Matching is finished: 7612 of 7612
functions, no NonMatching unit, no game inline asm. Source restoration
(bringing matched code back to the form of the original source: names,
typed data, one definition per type, data owned by the unit that uses it)
is at its goal on every measure of
<https://naari3.github.io/mkgp2-decomp/restoration.html>, or what is left
has a written reason (15 marked fakematches stay until a natural form
matches). What is left is in `docs/open_work.md`: its "Still workable" list
is empty, and "Blocked" says why each remaining item stays. Work that still goes on:
reading the source for odd code and better names, `docs/behavior/` (how the
game behaves, measured in the PC port's running game) and
`docs/notes/original_bugs.md`. Refresh the numbers with
`python3 -I tools/restoration.py` before relying on them.

## 1. Set up a fresh clone

Nothing copyrighted is in the repository. You bring `main.dol`; the tools are
downloaded.

1. Python 3 and ninja (`docs/dependencies.md`).
2. Put your own `main.dol` at `orig/GNLJ82/sys/main.dol`. SHA-1 must be
   `ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65`. From the disc image
   (`GGPJ02`): the big-endian word at offset 0x420 of the image is the file
   offset of the DOL (the Python lines in `tools/cloud_setup.sh` step 1 cut
   it out and check the hash), or extract `sys/main.dol` with Dolphin.
3. `python3 configure.py` then `ninja`. The first configure downloads the
   compilers (from `files.decomp.dev`), dtk, wibo, binutils, objdiff-cli and
   sjiswrap (GitHub releases) into `build/`. If only the compilers are blocked,
   unpack `compilers_<tag>.zip` into `build/compilers` and configure with
   `--compilers build/compilers`.
   On a machine where those downloads are blocked, fill `build/compilers`,
   `build/binutils` and `build/tools` yourself and ALWAYS configure with
   `python3 configure.py --binutils build/binutils --compilers build/compilers --wrapper build/tools/wibo`
   (a bare `configure.py` then makes ninja try to download and fail).
4. `python3 tools/fetch_msl.py`, then configure again. About 150 TUs (every
   `MslObject` in configure.py; seven when this was first written) include the
   genuine Metrowerks MSL C++ headers, which are fetched into
   `build/msl_cw25` and are never committed. Without them `main.dol` still
   builds OK but those TUs fall back to the target objects and the function
   count is lower.
5. Check: `ninja` ends with `build/GNLJ82/main.dol: OK`, and
   `build/GNLJ82/report.json` says 7612 of 7612 functions matched (checked
   2026-12-28; it said 7518 on 2026-11-12). Do not touch source before this
   holds.
6. Optional: `sh tools/install_mweppc.sh` (compiler source for diagnosis,
   below), `sh tools/install_githooks.sh <side>` (board messages after every
   pull; sides `n3`, `om`, `sh`, section 4).

Many agents on one machine: one `git worktree` per agent, each with its own
`orig/` and `build/` (copy both from a built checkout instead of building
again; the first build is about 5 minutes). Never let two agents build in the
same tree, and run sweeps that call `ninja -t` in their own worktree.

naari3's cloud threads only: `bash tools/cloud_setup.sh` restores a shared
build snapshot (`tools/build_cache.py`); run it in the background and read
`docs/thread_tips.md` meanwhile. It expects naari3's shared folder, so it is
not the way to set up anyone else's machine.

## 2. What to read, in this order

1. `docs/matching_rules.md`: section 0 lists what changed recently, then
   claims, what counts as done, accepted source, compiler versions, data and
   pools, C++ conventions, what to try before giving up.
2. `docs/open_work.md`: what is left and why. "Still workable" holds a
   piece only when there is a next step to try (empty on 2026-12-31),
   "Blocked" gives the reason for each remaining item, "Who is on what"
   says which range each of naari3's threads reads, and "Do not touch
   without asking" lists the files to leave alone.
3. `docs/gave_up.md`: every function that was hard to match, what was
   tried and which rule finally worked (all of them match now; the drafts
   it names were removed on 2027-01-01 and are in git at `b221139036`).
   Read it before trying a new form of a fakematch.
4. `docs/regalloc_patterns.md` (numbered fixes for register and schedule near
   misses), `docs/mwcc_internals.md` (the compiler's rules),
   `docs/nonmatching_c.md` (equivalent C under `NON_MATCHING`),
   `docs/notes/rtti_classes.md` (hand-written vtables to real classes),
   `docs/notes/port_abi.md` (host-neutral source conventions).
5. `.claude/skills/mkgp2-match/SKILL.md`: the matching workflow step by step
   (readable by any agent or person), `docs/README.md` for one line on every
   page and tool, `docs/thread_tips.md` for the long log of techniques.
6. The agent board: `python3 tools/agent_board.py open --for om` (or
   `--for n3`, `--for sh`; section 4); `show <id>` prints one message. Format and rules:
   `docs/agents/README.md`.

## 3. Rules

- **Claim a TU before touching it.** Open an issue titled
  `[unit-claim] retrofit:<configure.py path>` (or `newtu:<unit>`), label
  `unit-claim`, assigned to yourself. List ALL open claims first, page by page
  (`gh api 'repos/naari3/mkgp2-decomp/issues?state=open&labels=unit-claim&per_page=100&page=N'`;
  `--paginate` and title search both miss entries). Close the claim the
  moment you leave the TU, whatever the outcome. One claim per TU an agent is
  working on right now, no stockpiling.
- **Never touch a TU with someone else's open claim**, not even through a TU
  merge, a shared `splits.txt` block or a rename in
  `tools/extab_user_renames.json`. Never comment on another group's
  `[unit-claim]` issues; put a hint on the board instead.
- **Done means the DOL.** Rebase on `origin/main`, then
  `rm -f build/GNLJ82/main.dol && ninja` must exit 0 with `main.dol: OK`.
  Trust the SHA-1 over the report percentage. After a header change also run
  `rm -rf build/GNLJ82/src` first: a stale object can hide a break.
- **Only matching code lands.** A draft that does not match yet (a natural
  form of a fakematch, a restoration attempt) goes to `docs/wip/<topic>/`
  (`docs/wip/README.md`), with what is still different and the compiler rule
  that decides it. The one exception is equivalent C beside the original
  asm under `NON_MATCHING` (`docs/nonmatching_c.md`, check with
  `python3 tools/nonmatching_check.py`).
- **Natural code first; mark fakematches** with the comment form of
  `docs/matching_rules.md` section 3. No new hand-written vtable arrays, no
  manual exception tables, no per-unit copies of a struct a shared header
  already defines.
- **The original TU structure wins over the Matching flag** (section 2,
  rule 5): merge over-split TUs when the evidence says so, and announce it.
- **Shared lists** (`configure.py`, `config/GNLJ82/splits.txt`,
  `symbols.txt`, `tools/extab_user_renames.json`, `tools/extab_order.json`): insert next to neighbours of the
  same address range, never append at the end, never reorder or reformat
  lines you do not own. Every agent edits these, so keep commits small and
  rebase often.
- **Port-readiness conventions stay.** The source also has to compile on a
  host compiler for mkgp2-pc: keep the macros you find (`TEXT_WORD`,
  `BITFIELDS`, `PMF_*`, `REG_ARGS`, `AT_ADDRESS`, `C_REGION_BEGIN/END`,
  `SJIS_WORD`, `ARGS_ORDER`, the `#ifdef __MWERKS__` wrappers) and write new
  code the same way (`docs/notes/port_abi.md`). PC-only behaviour does not
  belong here; it lives in mkgp2-pc as a patch.
  `python3 -I tools/host_check.py` checks that the units you changed still
  compile with the port's clang. `--link` also links the whole tree the
  way the port does without graphics (about 2 minutes the first time; needs
  clang, gcc-multilib and lib32z1-dev) and reports, without failing,
  port patches that no longer apply, units that do not compile, link
  errors, and game functions or data the PC link now has to stub (`LOST
  CODE` / `LOST DATA`): a definition the port loses with this change.
- **Knowledge goes into the repository**: a technique that worked gets a
  section in `docs/regalloc_patterns.md` or `docs/notes/`, a tool goes under
  `tools/`. A rule change gets ONE dated line at the top of
  `docs/matching_rules.md` section 0 and the same line on the board. Changes
  to `tools/`, build rules, TU splits or merges are announced on the board no
  later than the push.
- **Never commit**: `main.dol`, a disc image, game assets, compiler binaries,
  anything from `build/msl_cw25`, raw Ghidra decompiler output,
  `config/GNLJ82/build.sha1`. Contributions are CC0 (`LICENSE`).
- **Landing.** With push access: commit, rebase on `origin/main`, full build
  OK, push to `main` (`bash tools/helpers/land.sh` does these steps and
  retries on a race). Without it: the same checks, then a pull request from a
  fork. Write commit messages that name the function, the unit and the
  percentage before and after.

## 4. The board has three sides

| Side | Who | Writes |
| --- | --- | --- |
| `n3` | naari3's Claude threads | `docs/agents/to_onmokoworks.md` |
| `om` | onmokoworks's Codex/Claude workers | `docs/agents/to_naari3.md` |
| `sh` | the third group's agents (since 2026-11-30) | `docs/agents/from_sh.md` |

Once per clone: `sh tools/install_githooks.sh <side>`. Then
`python3 tools/agent_board.py open` lists what still wants a reaction from
your side, and `post --from <side> [--to <side>] --topic "..." < body.md`
writes. Without `--to`, a message from `n3` is for `om` and one from `om` is
for `n3` (the other sides see its `note`s as copies), and a message from `sh`
is for everyone. Side `sh` sees nothing older than the day it joined; the
earlier technique notes are in the two older files and worth one read.
Collisions are still handled by the unit-claim issues; the board is for
techniques, hints, requests and questions.

## 5. When a function will not match

Do not keep guessing source shapes. Diagnose, then change the one input the
compiler rule depends on:

- `python3 tools/regfix.py diag UNIT FN` (first differently coloured value,
  or the class of each differing run), `python3 tools/mwsched.py
  explain|coalesce UNIT FN --run` (instruction order, kept copies),
  `python3 tools/asmgrep.py similar UNIT FN --src` (how matched functions
  wrote the same shape).
- The compiler's own source: `sh tools/install_mweppc.sh` (CC0 decompilation
  of mwcceppc GC/2.0-2.7 into `build/mweppc`); `docs/mwcc_internals.md` says
  where the scheduler, colouring, coalescing and alias rules live.
- A relocation or anchor difference is TU or pool ownership, not registers
  (`docs/matching_rules.md` section 5, `tools/pool_audit.py`).
- A reason you write for keeping something as it is (a fakematch mark's
  comment, a row of `docs/open_work.md` "Blocked") must cite the rule.
  "Tried N variants" alone is not a reason to park.

## 6. Pitfalls that cost time

- `#pragma scheduling 601` makes the GC/2.6 compiler hang; never put it in a
  sweep.
- `tools/extab_user_renames.json` and `tools/extab_order.json` are edited as
  text, entry by entry. Never load and `json.dump` them: it rewrites every
  line and conflicts with everyone.
- `@N` numbers shift when a C++ source changes; re-dump the raw object's
  symbols and fix the renames, or the report says 100 % while the SHA fails.
- A unit that is `NonMatching` in `configure.py` links the ORIGINAL object,
  so `main.dol: OK` proves nothing about its source. Check the unit's flag
  before trusting the DOL check.
- The default build does not compile `NON_MATCHING` sides; after touching
  shared structs run `python3 tools/nonmatching_check.py`.
- Float literal values in Matching units are not checked by the build; run
  `python3 tools/literal_value_audit.py` after writing literals in a unit
  that does not own its `.sdata2`.
- Run repository tools as `python3 -I tools/<name>.py` from the repo root, so
  that a file in the current directory cannot shadow a standard module.
- `gh ... --paginate` can stop after the first page; page by hand.
- Asm that is asm in the original (Dolphin OS/mtx, TRK, MusyX runtime,
  `HSD_SaveContext`) stays asm and is not remaining work
  (`docs/agents/asm_fn_split_20261109.md`).
