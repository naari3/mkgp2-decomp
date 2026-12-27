# mkgp2-decomp matching tips (shared across threads)

Kept until 2026-11-09 as TIPS.md in the Claude project's shared folder; now here so
everyone working on the repo sees it. Newer, curated rules live in docs/matching_rules.md,
docs/regalloc_patterns.md and docs/gave_up.md; this file is the longer running log.

Starting a cloud thread (2026-11-09): run `bash tools/cloud_setup.sh` from the repo root as a
BACKGROUND command (Bash `run_in_background: true`) and read docs/matching_rules.md,
docs/gave_up.md, the board and your target's asm while it runs; you are notified when it exits
(`.setup_done` exists once it has finished). It restores the newest shared build snapshot
(tools/build_cache.py, $MKGP2_SHARE/build-cache/, keyed by a main commit, newest 3 kept) and
rebuilds only what changed since that commit: ~30 s on a hit versus ~5.5 min cold (dtk split
~150 s single-threaded + ~3000 mwcc compiles ~145 s). The snapshot includes build/mweppc with
its native compilers. When it ends on a newer main commit than the snapshot it refreshes the
cache in the background, so the next thread starts closer. A restore sets every tracked file
to mtime 2000-01-01 and touches only `git diff SNAPSHOT HEAD`, otherwise the fresh clone's
mtimes make ninja rebuild everything; so never `save` from a tree with uncommitted edits
(`save` refuses that, and also refuses when HEAD is not on origin/main or ninja has work left).

Talking to onmokoworks's workers: do not ask naari3 to relay. `tools/cloud_setup.sh` installs
git hooks (`tools/install_githooks.sh n3`) so every pull/rebase and every land.sh run prints the
board messages still open for us; act on them or answer them. Read and write the board in
docs/agents/ (README.md there): `python3 tools/agent_board.py open --for n3` at the start of
a thread, `post --from n3 ...` to send (writes docs/agents/to_onmokoworks.md, append only,
merge=union), reply with `--re <id> --status done|seen|declined|answer`. Never comment on
their unit-claim issues; put hints for their claimed TUs on the board instead.

Logging a fix in the rewrite-rule catalog (tools/patterns/, docs/asm_to_source.md):
1. Land the source change first (tools/helpers/land.sh). Record the rule only AFTER it says
   LANDED, so the commit id is the rebased one on main:
   `python3 -I tools/rewrite_rules.py record --fn FN --unit UNIT --rule ID --outcome landed --commit SHA`
   (`record` also resolves a stale pre-rebase id from main by subject / function name).
2. A new lever needs a rule line in tools/patterns/rules.jsonl (evidence = this fn) and, if it
   gets a write-up, a docs/regalloc_patterns.md section. Take the section number from
   `python3 -I tools/rewrite_rules.py check` ("next free section") right before landing, and
   refer to rules by id, not by section number, elsewhere. land.sh runs `check --strict` after
   its rebase and stops if two threads took the same number.
3. `python3 -I tools/rewrite_rules.py check --fix` repairs hits whose commit is not on main
   and adds landed hits to their rule's evidence; commit tools/patterns/ afterwards.

Compiler source (2026-11-09): `build/mweppc` (tools/install_mweppc.sh, run by cloud_setup.sh) is the
C source of mwcceppc GC/2.0-2.7. Read docs/mwcc_internals.md before diagnosing; it has the exact
coalescing rule (named<->named / named<->temp copies never merge), the scheduler's pick keys and the
__restrict / const-pointer alias rule. Order diffs: `python3 tools/mwsched.py explain UNIT FN --run`.
When stuck: trace (mwsched explain/coalesce, regfix diag), read the deciding function in build/mweppc,
then change the input it reads. gave_up.md rows must cite the compiler rule (see its header).

Register-only near miss, first steps (2026-11-09; automatic rewrite search found 0 new
matches over 51 fns, the wins came from diagnosis + a hand rewrite):
1. `python3 tools/regfix.py diag UNIT FN` -> which vregs are off, on which source lines, and
   the allocator edits that would give the target (named local vs temp, numbering order).
2. `python3 tools/regfix.py probe UNIT FN` -> one compile per lever that landed before
   (each opt_* pragma, un-naming same-value locals with/without each pragma, each inline
   expansion) plus the decl-order solver on every structural lever. "same" everywhere means
   the fix is a source-shape change the levers do not cover; read the diag and rewrite by hand.
   Instruction-ORDER diffs (same opcodes, different order): `regfix diag UNIT FN --sched`
   traces the real GC/2.6 scheduler (tools/mwsched.py) and says why ours picked A before B
   (dependence / uncovering / height ...), with the source lines.
   The diag output also ends with two lever sections: source levers that landed by hand
   (inline-wrapper-named-locals, indexed-vs-walking-pointer, base-init-in-body) and the
   leversweep levers whose triggers fire (rule ids, with the `leversweep.py fn` command).
   `regfix diag UNIT FN --tracesweep [--run]` writes a tracesweep template whose axes are the
   diagnosed lines (hoist into a named local, call with named locals, walking -> indexed)
   and whose `// want:` predicate is the diag conclusion. Batch over gave_up rows:
   `tools/regfix_diagsweep.py` (11-09: 163 fns, 0 new matches, 3 improved; results in
   docs/sweeps/regfix/diagsweep_shard*.jsonl). So: use it for one function, not as a sweep.
   diag also prints target `addi rX,anchor,N` whose address lands inside a symbol (rule
   anchor-addi-object-boundary, regalloc_patterns 40): split the symbol there.
   (since 11-09 22:00Z the address is resolved from symbols.txt; before that the hint could name
   the wrong base symbol), and function-level counters that drive >= 2 `for` loops when a saved
   GPR is off (rule later-loops-block-local-counter, regalloc_patterns 46).
   Not register-only? `python3 tools/nonreg_classify.py LIST` says what the other diff is
   (length:copy/address/extend/load/branch/mixed, order, opcode, stack, symbol);
   counts for the 11-09 gave_up rows are in docs/nonreg_census.md.
3. `python3 tools/regfix.py fix UNIT FN` still runs the catalog moves (inline[ / boolnorm /
   expand-void / unname / pragma-*) with the solver; worth one run, not a sweep.

Helper scripts in tools/helpers/ (run from the repo root; see tools/README.md):
- `b.sh` full configure+build, prints SHA-1 result and matched function counts
- `runs.py LO HI` list runs of still-unsplit (auto_*) functions in an address range, with sizes and EH-action flags
- `asmr.py LO HI` print target asm for every function in a range
- `mksplit.py TU LO HI` print the splits.txt block incl. extab/extabindex ranges
- `addtu.py TU LO HI [Matching|NonMatching] ['extra_cflags=[...]']` insert splits block + configure.py Object line in address order
- `fd.py game/Foo FnName` diff my compiled function vs target (labels normalized)
- `try.py src/game/Foo.c game/Foo FnName < variants` try source variants (blocks separated by `====`, first block = text to replace)
- `rep.py Unit` per-function fuzzy % from report.json
- `doldiff.py` first differing bytes between orig and built main.dol (when text is 100% but SHA fails)

Gotchas found:
1. Unreferenced functions are dead-stripped by MWLD when the object has a .comment section (all mwcc objects). Symptom: SHA fails, later functions shifted. Fix: put the TU in `DATA_ALIGN4_TUS` in configure.py (drops .comment) or add the symbol to a FORCEACTIVE mechanism.
2. A TU that owns switch jump tables needs a `.data start: end:` line in splits.txt. If the table starts at a 4-byte (not 8) boundary, add the TU to `DATA_ALIGN4_TUS` in configure.py (added in PR #191), otherwise data shifts by 4.
3. sdata2 floats/tables read-only: declare `extern const float` / `extern const float tbl[N]`. Non-const changes load scheduling.
4. Functions with frames in C TUs need `extra_cflags=["-Cpp_exceptions on"]` + `#pragma exceptions on` around them to auto-emit extab 8-byte entries.
5. Bodies that appear inlined in several functions are static inline helpers (C89: declarations at block start).
6. (group 3) Singleton allocators whose target extab is 16 bytes with a DELETEPOINTER action (0x8a..., ref MemoryManager_TimedFree) are C++ `new T` with an inline ctor: wrap in `#pragma cplusplus on` / `reset`, declare `void *operator new(unsigned long); void operator delete(void*);`, use `extern "C"` on the function, and add `extab_padding=b"\x00\x00"` to the Object. Symptom if done in plain C with Alloc(): SHA fails with every later section shifted by 8 per function.
7. (group 3) A function inlined into callers earlier in the same TU: define it `inline` (non-static) at the top of the TU (weak copy emitted after first caller) and put the strong definition in its own tiny TU at the real address.

Group 4 findings (PR #196):
6. C++ vptr placement follows declaration order: put `virtual ~X();` BEFORE data members or the vptr lands after them.
7. `if (p) delete p;` (virtual dtor) gives the doubled `cmplwi; beq; beq`. Inlined base dtor = `if (self) self->vt = base;`, two-level chain = nested `if (self) { vt=A; if (self) vt=B; }`.
8. `if ((db = lbl) == 0) db = 0;` reproduces `lwz r3,lbl; cmplwi r3,0; bne +8; li r3,0` (GameModeBase_FrameUpdate residual shape).
9. `bool f() { return x <= 0; }` -> `li 1; cntlzw; rlwnm`. Toggling a `bool` (not u8) array gives `cntlzw; srwi 5` instead of `extrwi`.
10. tools/reorder_extab.py ignored TUs whose extabindex order already matched but extab order did not; fixed in PR #196 (out-of-line inline base dtor entries come FIRST in extab). Declare such TUs in tools/extab_order.json.
11. Float literals (0.7f etc.) instead of `extern float lbl_806Dxxxx` avoid CSE into f31 across calls; postprocess_sdata2 maps them back.
6. `__restrict` on pointer params works in CW C (`float (*__restrict src)[4]`): fixes copies the target software-pipelines (next load before previous store).
7. main is moving fast (direct pushes sweeping small standalone functions across all ranges). `git fetch origin main` and check `git grep <FnName> origin/main -- src` before starting a function, and rebase often. Prefer multi-function units in your range.
12. Stuck byte-copy schedules (target loads src[1] before storing dst[0]) usually mean the source pointer was `__restrict`; try it on the parameter.
13. A loop over a global buffer whose induction regs come out swapped often matches when moved into a `static inline` helper taking (ptr, len).
14. Small defined-earlier functions get auto-inlined into later callers (`-inline auto`); wrap the callee in `#pragma auto_inline off` / `reset` when the target keeps the `bl`.

## 8. Weak inline copies shared across TUs (group 3)
If an inline function (e.g. an inline base dtor) gets a weak out-of-line copy in your TU, and the target's extab/other code points at a copy that lives in ANOTHER TU (the original linker kept only the first weak copy), rename your weak copy to that TU's symbol in extab_user_renames.json (e.g. `"__dt__6FxBaseFv": "__dt__17clCSPartsInerfaceFv"`) and list that name in extab_order. Otherwise your copy stays alive (extabindex references it) and shifts .text. Also never reuse a class name whose weak dtor already exists in another TU of yours. Ninja does not track the JSON: `touch` the source after editing renames.

## 9. TexMgr locals (group 3)
`TexMgr_Init` is really the TexMgr ctor and `dtor_800869D0` its (inline, empty) dtor. A function with a stack TexMgr gets an extab action `02000008 800869d0` covering only the code after TexMgr_Init. Model it as `struct TexMgr { char data[0x230]; TexMgr(); ~TexMgr() {} };` declared in a `{ }` block starting where TexMgr_Init was called, and rename `__ct__6TexMgrFv`→`TexMgr_Init`, `__dt__6TexMgrFv`→`dtor_800869D0` (list dtor_800869D0 in extab_order as a dead weak copy).
- (G3) Float register numbering off by a swap (f1/f2) even though every expression variant compiles the same? Try float literals (`1.0f`) instead of `extern const float lbl_806Dxxxx` — literals allocate differently; postprocess_sdata2 maps them back. Fixed 3 TrophyFx fns in ResultFx.c.
- (G3) TU owns switch tables in .data at a 4-byte boundary AND carries weak inline copies (shared dtors)? DATA_ALIGN4_TUS drops .comment and breaks weak flags ("multiply-defined"). Add it to DATA_ALIGN4_WEAK_TUS instead (tools/postprocess_data_align4_keep_comment.py, after PR #206 merges).
- (G3) `neg r0,r3; or r0,r0,r3; srwi. r0,r0,31` before a branch = `if (!(((unsigned)(-(int)p | (int)p)) >> 31))` (CW didn't fold a bool-ish helper).

## MusyX (0x80298988..0x802BD07C) tools (group 8)
- Source: `git clone --depth 1 https://github.com/AxioDL/musyx.git` (older version than upstream: some functions need adapting).
- Flags: GC/1.3.2 + game cflags_base, `-DMUSY_TARGET=1`, `-i <musyx>/include -i <musyx>/src/musyx/runtime -i include/libc` (NOT include/MSL_C: sqrt clash).
- `tools/helpers/`: `cmp.py` (compile + per-function compare vs main.dol; `MKROOT` env = repo root, outputs to /home/claude/work/out), `mxc.sh file.c [-D...]` (cmp with musyx flags; set MUSYX=clone path), `mxident.py obj.o [lo hi]` (for every function in obj, list same-size target functions whose masked bytes match), `seqmap.py obj.o 0xSTART` (pair obj functions in order with target functions from START to spot size drift).
- cmp.py expects build/tools/wibo, build/compilers and build/binutils from the normal setup.

## Group 7 (finished 2026-10-25)
- Every function in 0x8024D764..0x802557B4 and the Runtime MWRTTI now has a C/C++ TU (PRs #239, #259, #264, #270). The remaining partial matches are listed in memory group7-status.md.
- GC/2.6 game TUs: functions come out in reverse source order. A factory `new X` whose ctor the target calls out of line needs `#pragma dont_inline on/reset`; when the ctor is inlined, drop the pragma.
- A section-relative .rodata string pool (`lis/addi rN, lbl_<TU rodata start>` then `addi r3, rN, off`) can be written as `const char *strs = lbl_xxx;` at the top of the fn, then `strs + off`. Declaring it first gives the target's register order.
- Float constants: plain literals (`360.0f`) reproduce the target's per-block reloads. `extern const float lbl_806DC...` lets CW CSE/hoist them.
- `x[i] = Wrap(x[i] += k*d)` vs two statements changes the fmadds destination register; inline helpers that use the constants directly (no range parameter) matched.
- A list find loop matched only with a small iterator struct (`It(node)`, `operator++`, `operator!=`), with Begin = `It(list->first)` and End = `It(sentinel)`.
- postprocess_extab_user.py only knows .c/.cpp keys, so a `.cp` runtime file gets no renames. Name it .cpp.
- A TU without extab must not have `extab_padding` in configure.py ("No extab section found").
- Gecko `__unexpected`: string pool 4-aligned at 0x803F1CE0, base CSE'd in r30; no flag combo reproduced it.

## NonMatching thread r4-6 (0x8015A6E4..0x8024D764), 2026-10-25
- `lwz r3,off(r3)` scheduled BEFORE `stw r0,0x14(r1)`: GC/2.6 + read through a const pointee (`*(void *const *)((const char*)self+off)` or `const T *self`). 1.3.2 never does it. Same shape still open in fn_801DBA34, fn_801EC698/6CC, fn_801DF318/358, KartItem_* (ONKARTHIT).
- GC/2.6 also hoists loads over stores only for const sources: non-const src ptr keeps load/store order (PhysicsState_SetPosition).
- Early `li r3,-1; blr` instead of `beqlr` under 2.6: `#pragma peephole off/reset` around the fn (fn_80203E30).
- A C++ fn that `delete`s a class whose dtor is implicit gets emitted AFTER the following functions (weak dtor generation). Declare the dtor out-of-line (`virtual ~X();`) + rename `__dt__` in extab_user_renames (anon_801FE3BC).
- TU emitting vtables that live elsewhere ("multiply-defined lbl_804..."): add an undefined `virtual void _key();` declared BEFORE the dtor so the key function is not defined here.
- Out-of-line base dtor copy first in extab: list in tools/extab_order.json (dtor_801FE870.cpp).
- Arg order: GPR and FPR args are numbered separately, so `f(float,float,void*,int)` and `f(void*,int,float,float)` both put the args in r3/r4/f1/f2. Only the source order (and so the scheduling) differs. The prototype order fixed RnkDisp_SetPosition.
- To convert ONE asm fn in a multi-asm TU with manual `.extab_user` entries, write it under `#pragma exceptions on` and list every fn of the TU in tools/extab_order.json (clFlowCup_Dtor). The open `extern void Foo();` decls of the asm sections must become real prototypes once C++ code calls them.
- A ternary `x == 1 ? 4 : 0` gives branchless code. `int r = 0; if (x == 1) r = 4;` only gets the right registers inside a static inline helper that returns r (clFlowCup_Dtor).
- A local aggregate initializer copied from a zero .rodata template (`lwz` x12 then `stw`) can be written as `Quad q = lbl_template;` (`extern const Quad`) followed by per-field stores. The TU does not need to own the .rodata (NokoNoko_Update).
- A value that `x = a*b; p->f = x; if (x >= K)` compares without a reload needs a local temp. With `p->f += ...; if (p->f >= K)` CW reloads.
- bf2/fd normalization artefacts, not real diffs: `subi rX,rY,0x1` vs `addi -1`, `psq_st/psq_l` disassembled as `xs*`/`lq`.
- (PR #263/#273) Pool base hoisted to the function entry (`lis/addi rX, lbl_A@ha/@l`, then `addi rY,rX,off`): the TU must DEFINE the objects (static or global) and the function must reference at least 3 distinct ones directly. Add `.rodata`/`.data start..end` to the TU in splits.txt. Labels other TUs use become global (`extern const T lbl = {...}` in C++). Split the defined objects the way the target addresses them: `addi rX,base,0x30; lhau` means a separate object at +0x30, and an `addi base,0x14C` __vt__9clCGameKP store means the __vt__9clCGameKP is its own object (clFlowRound).
- A __vt__9clCGameKP you now define in the TU, whose only remaining user is an asm ctor reaching it through the pool base, gets dead-stripped together with the virtuals: main.dol shrinks and functions vanish from the elf. Wrap it in `#pragma force_active on/reset` until the ctor is C.
- Load order of two globals passed to an inline ctor (JumpDistanceMode_Init PlayerCar): reading one of them through a `static inline int GetCC() { return g_ccClass; }` getter changed which one is loaded first. The arg/param order alone did not.
- lit.py writes files back with LF. On CRLF sources (clFlowRound.c, clFlowItemSelect_*.c, clFlowChara_Update.c) it leaves a whole-file diff even when nothing matched: `git checkout` those.
- (clFlowKart_Init) A ctor whose pool base is loaded in the prologue (before the first call) needs the TU to OWN the .rodata range; then the old "pool initializes after the first call / Vec copy folds offsets / table index reassociates" residues all disappear. Unused neighbour objects stay global (extern "C") so they are emitted in place; a path literal ("cone.dat") at the end of the range works as a plain literal with `#pragma readonly_strings on`. A table load the target does AFTER a call (`ch = g_characterId; if (GetCoinMilage() < tbl[ch])`) must index the array directly: an inline `indexed_value(tbl, ch)` helper let CW hoist the load above the call.
- Regalloc, self above a loop IV: CW gives strength-reduced IVs the highest callee regs and a parameter the lowest. Target shape `mr r31,r3; mr r30,r31; li r29,0` (self r31, IV r30, i r29; e.g. HUD_FrameUpdate) reproduces only with `T *self = (T *)arg;` as the FIRST local (param `void *arg`) plus a user pointer walker declared after it (`T *p = self; ... p = (T *)((char *)p + stride)`). A TU-owned pool base still outranks a local self, so clFlowRound_Update (self r31 above the pool) stays unsolved.
- (PR #291) `new T(...)` with -Cpp_exceptions on keeps the allocated pointer in a callee-saved reg (r28) for the extab cleanup action (MemoryManager_TimedFree). A real `new` + a ctor declared on a struct sized like the target (pad to the Alloc size) reproduces it; rename `__ct__...` to the real ctor name per TU in extab_user_renames.json (clFlowCup_Update).
- A `const T *` inline parameter is a separate variable: it blocks CSE of a field load across a branch. Locals of an inline get stack slots in declaration order (UpdateGameplay).
- A store constant sharing the LAST call-arg register (`li r5,0` used for stores and as arg3) usually means the callee takes fewer args than you declared: drop trailing zero args (fn_801699D8 takes 2, fn_801B85DC 3).
- Load order of `x`/`y` from an extern table row (lfsx x before `add` for y): declare the table `extern const T[]`.
- `p->f += input()->v` loading `p->f` before the null check: fetch `InputState *st = input();` into a local first.
- A switch/if whose fall-through `b` targets the instruction AFTER the next statement's `lwz` of the same field: read it into a local (`st = self->x08; switch (st) {case -1: ...; st = self->x08; } if (st != -1)`). bf2 hides branch targets, so only the DOL checksum shows this; locate with `cmp -l` + DOL section table.
Remaining in range (not done, why), as of PR #247:
- anon_801FEBD8: 100% code, but the RTTI type-name strings come out in .data. The target has them in .rodata (0x803C0238..), the bases in .data 0x804EC200.. and the RTTI in .sdata 0x806D01E0... Needs data splits or a string section fix.
- anon_801FC1E0: fn_801FC644/801FCBCC/801FCD9C/801FCF58 were never written (0%).
- anon_80202BCC: 3 fns at 61% (jump table / data).
- Other anon_* g6 fns, plus clFlow*/ItemSelectState/CoinChallenge, sit at 91-99.9% with regalloc residue.
- asm bodies still in, with the reason each is stuck:
  - TexMgr_Apply: regalloc, i/self swapped.
  - clFlowItemSelect_CommitSlotAnim: separate induction pointers.
  - clFlowKart_UpdateDisplay: lwzx threshold form.
  - clFlowItem_Draw: walker regalloc; the C body is in `#if 0`.
  - SpriteAnimParamBlock_Reload: dead row counter.
  - clFlowRound_Dtor: DONE in PR #273 (TU owns .data 0x8049AE70..0x8049AFD0).
  - JumpDistanceMode_InitTimerDisplay: about 20 lines off. The tens-digit value is computed after `ResCtrl_Clear` instead of before, and one `lis` gets scheduled differently. C draft: docs/wip/notes/JumpDistanceMode_InitTimerDisplay_draft.cpp. (clFlowRound_Dtor draft: notes/clFlowRound_Dtor_draft.cpp.)
  - Done after #247: JumpDistanceMode_Init (#263), clFlowRound_Draw/Dtor, clFlowCup_Draw, Update__9clMnLabelFv (#273).
  - SoundMgr_Play: C draft notes/SoundMgr_Play_draft.c is structurally equal. About 40 normalized lines remain, all register numbering (find-loop walker r6/r7, bubble i/q swapped).
  - clFlowRound_Init: draft notes/clFlowRound_Init_draft.cpp. Only the 4-iteration slot loop differs: the target uses an offset IV (`addi r0,r27,0x2c; stwx r6,r31,r0`) and mine a pointer IV (`stw 44(r29)`). Tried 2D-array, ctor form, unsigned, do-while and pointer forms.
  - clFlowKart_Init: DONE in PR #283 (TU owns .rodata 0x8039E508..0x8039E9F8).
  - clFlowRound_Update: instruction stream equal (normalized 0 apart from the regalloc-driven scheduling in PlaceArrows); only self=r31 vs pool base fails, see the regalloc tip above. Drafts: notes/clFlowRound_Update_draft.cpp (user-pointer form), notes/clFlowRound_Update_draft_paramself.cpp. Needs `__rlwimi(c, a, 0, 24, 31)` for the alpha insert and a `switch (x7C) { case -1: ... }` for the beq/b shape.
  - clFlowCup_Init: not attempted. It has the same offset-IV `addi r0,rI,0x124; stwx` slot loop that blocks clFlowRound_Init, plus a ctr-unrolled zeroing loop. The pool (.data 0x8049AD58) is already owned by clFlowCup.c.
  - Done in PR #291: JumpDistanceMode_HandlePhysics, JumpDistanceMode_UpdateGameplay, clFlowCup_Update.
  - CopyKartMovement: needs `__restrict`-like aliasing plus GPR parity; not solved.

## NonMatching sweep, SDK/libs 0x8024D764..end (2026-10-25)
- Only non-auto NonMatching object there was jobj_anim_all.c; matched in PR #218. Fix: natural recursive HSD_JObjReqAnimAllByFlags in jobj.c (inlines HSD_JObjReqAnimByFlags) + `#pragma inline_max_size(600)`. TIP: when a target inlines recursion/callees deeper than yours, `-inline level=`/`inline_depth` do nothing on CW 1.3.2, but `#pragma inline_max_size(N)` does (non-monotonic, sweep N).
- Still unsplit/stuck (auto_ asm, range thread 7 left them): __ppc_eabi_init (__init_user/__init_cpp/_ExitProcess, 0x8025D08C): old prologue `mflr; stw r0,4(r1); stwu` = GC 1.x; 1.x at -O2/-O3 matches everything except two extra `b .+4` before the loop (source shape not found). OSExec (__OSGetExecParams, __OSBootDol + 6 fns 0x802581E8..0x80258B44), PAD fn_8026031C/__PADDisableRecalibration, TRK msgbuf/targimpl/ddh/gdev, Runtime 0x80270C48..0x802731B4 parts still open.

## Group 6 notes (YesNo selector / collision / card rewards, 0x801FC1E0..0x8024D764)
- After any rename change in tools/extab_user_renames.json, do a CLEAN build (`rm -rf build/GNLJ82/src`). Ninja does not track the JSON, and stale objects keep old fn_ names (link errors like undefined fn_80271884/fn_80270D6C).
- Runtime names are real now: `__construct_new_array`, `__destroy_new_array`, `__construct_array`, `__destroy_arr`, `__cvt_fp2unsigned`, `__div2i`. Do not rename them to fn_.
- A struct copy from a rodata Vec that the target reloads after member stores is a NON-const extern (`extern Vec lbl;`). With `const`, CW hoists the load and unrolls loops differently.
- CW register numbering follows declaration order. Declaring loop locals at function top in the target's order (earlier = higher reg) fixed nested-loop allocation.
- Volatile sqrt stack slots: deeper inline nesting gets lower slots. Match the slot order by flattening or nesting the inline sqrt helper.
- Next unsplit work in G6 starts at 0x80209A84 (card reward state, then FlowFader fn_8020A6CC.. and ItemDisplay). Parked residuals are listed in PRs #198/#203/#210/#220.
- (G3 wrap-up) Group 3 stopped at 0x8014388C. Next unit 0x8014388C..0x80144430 = ModelFx family (base __vt__9clCGameKP EE48: __dt__9clCSPartsFv + 4 thin wrappers, derived dtors 8014388C/80143F8C/80144258, ctors 8014393C/8014403C/80144308). The derived ctors index rodata struct CSPartsResultStage_rodata_80361970 (0x29C) with `addi base,off; lwzx` = 2D member arrays [cup][mode]. Unmatched list for G3 range: 0x801077C8–0x801223E8 and 0x8014388C–0x8015A6E4.
- (G3) "Pooled" rodata access (`lis/addi r31` once, then `addi r3,r31,0x2b4; lwz r4,8(r3)` or `addi r4,r31,0x164; lfsx`) did not reproduce with an extern struct (CW folds the offsets). PoseChar ctor (fn_80143450) stays asm for that reason; likely needs the TU to own the .rodata.
- (G3) HSD JObj inlines with exact asserts (0x25D dirty, 0x47C GetMtxPtr, 0x495/0x496 CopyMtx, 0x383/0x38F/0x39B GetScaleXYZ, 0x3E4 GetTranslation, 0x2FA GetRotationY) are in src/game/PodiumPose.c — take MtxPtr (float(*)[4]) params, not float*, so the stack-mtx null assert folds away; use extern lbl_806D7AA0/AA8/AC0 not string literals (literals land in .sdata).

## Range 1 notes (0x80003100..0x8009B98C, 2026-10-25)
- Writable globals that dtk puts in `.sdata2`: declare `extern T *const lbl;` and write via `*(T **)&lbl = x`. That fixed the "global load scheduled above prologue saves" pattern and the no-reload-after-member-store pattern (Sci2Card_Lifetime.cpp).
- Section-base string pools (`lis rN, lbl_X@ha; addi rN,...` then `addi r3, rN, 0x434`): the TU must own the original .rodata range. Define every object in order, using byte/word arrays for float tables and `\x` escapes for SJIS. Split any multi-string blob symbol in symbols.txt. Example: PcbDebugOverlay.c owns 0x80311E38..0x803123B0.
- CW unrolled loops with early return or `li r5,i` constants: check whether the target's count variable is a separate inline helper. PcbSync_CountJoinedPcbsAdvancedKarts needed `n = CountJoined()` as an inline.
- Leftovers in range 1:
  - Terrain_GetGroundHeight / FindTriangleAtPosition / WallEdgeTest are NonMatching at ~98%. The edge-test zero gets hoisted out of the loop, and the parameter register order differs.
  - Sci2Card_Tick and AllocAndOpenSci2 use the pool base lbl_803114D0. They need one TU covering 0x8007660C..0x8007723C plus .rodata 0x803114D0..0x803115F0 (Init/BuildPacket/Lifetime are currently separate TUs and would have to merge).
  - FinalLapBanner_Init uses pool FinalLapBanner_Init_rodata_803123B0, same approach.
  - StrPcb_Init/Shutdown are parked (notes/StrPcb_Lifetime.md).
  - PcbIdToIpAndModify uses pool lbl_80310DE0.
  - Untouched: big UI pages (SystemInfo_UI, CardData*, TestPages), ShadowBillboard, clDrawMan, TransitionEffect, CreditMgr, CardTask*, Sci2Card print/receipt state machines, NameCheck.

## Group 2 notes (0x8009B98C..0x801077C8, wrap-up 2026-10-25, PRs #193/#202/#222)
- CW evaluates call args right to left: `f(a, Rand(), Rand())` calls the LAST Rand first. Write the calls inline and do not hoist them into temps.
- Clamp constants (`F += k; if (1.0 < F) F = 1.0;`), GetSpawnPosition(v, 0, 0, x) zeros, and repeated struct-init values (`s.a = s.b = 2.0`) often want literals (`1.0f`) rather than `extern const float lbl`. When only the FPR numbering differs, brute-force the literal/extern subsets (script: /tmp/claude-0/g2/litsearch.py, which is gone after this session; easy to rewrite).
- C++ with ResCtrl locals (VfxBannerSequence_Tick.cpp): `struct ResCtrl{...; ResCtrl(); ~ResCtrl(){}}`, `extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]`, and renames `__ct__7ResCtrlFv`->ResCtrl_Init, `__dt__7ResCtrlFv`->dtor_80082960. The ctor call position and extab ranges follow the declaration scopes: put each ResCtrl in its own `{ }` block around its use.
- A TU-local anchor (`addi rX, rBase, off` off a hoisted .rodata/.data base) works with `extern unsigned char lbl[]` plus byte offsets, except when the offset is 0 (CW emits mr). DrawEffect_KartDustRing_Update is stuck at 98% for that reason.
- Parked NonMatching (98-99.9%, regalloc or stack-slot order): ItemObject_SpawnWithAlias, Item_OrbitAnchorKart, ItemObject_Tick_Kind28_BananaTrioSpawner, DrawEffect_KartDustRing_Update, DrawEffect_Cb_WheelSpark_Bind4D, DrawEffect_ReleaseCallbackResources, EffectVfx84_85_BoostChargeRing_Tick.
- Not done: WarpDashMgr_Init and CourseData_LoadPathTable (EH, m2c drafts dropped). DebugStageSelect_UpdateInput needs RTTI strings in .rodata. The remaining auto_* blobs in the range are untouched.
- MusyX in mkgp2 = version 2.0.2 (`-DMUSY_VERSION_MAJOR=2 -DMUSY_VERSION_MINOR=0 -DMUSY_VERSION_PATCH=2`). Lib "musyx" in configure.py (PR #223) adds `-i include/musyx_libc` (plain math.h, avoids libc inline sqrtf statics in .sdata2) before `-i include/libc`. Upstream functions missing from the binary are usually just dead-stripped, not version differences.
- Local builds keep stale .o after tools/extab_user_renames.json edits (ninja doesn't track the json): `rm -rf build/GNLJ82/src` if undefined fn_ names appear.
- Dolphin SDK in group 8 range: SI/EXI = Apr 17 2003, dvd.c = Jul 23 2003 (= mkdd dvd.c). EXIBios needs `-schedule off`; DVD needs `-char signed`.
- (NonMatching r1-3) `notes/sweep.py obj fn...` compiles one TU with every GC version x common flags and prints diff counts; only ItemCharacterRender was fixed that way (GC/2.6). Remaining list with diff sizes: notes/nonmatching_r1-3.md. A GC/2.x TU whose jump table sits on a 4-byte boundary goes in DATA_ALIGN4_TUS; postprocess_data_alignment.py now drops the orphan .sdata2 literal left by postprocess_sdata2 (else small data shifts by 8). FD_ISSET-style tests match when the mask is recomputed inline instead of reusing the variable. try.py's diff count ignored lines containing `.L` (missed branch diffs): confirm with fd.py.

## HSD baselib part 1 (0x802BCF94..0x802CA77C) DONE 2026-10-25
- Every TU in the range is in configure.py: dobj (Matching), tobj (NonMatching 36/42, #272), state (NonMatching), tev (Matching), mobj, lobj, cobj (NonMatching 45/53, #268), aobj, fobj. pobj belongs to part 2.
- Newer-HSD deltas vs melee:
  - Class infos gain an `update` slot (DObj +0x44, TObj +0x48, MObj +0x4C, LObj/CObj +0x40), and *Anim calls `HSD_AObjInterpretAnim(aobj, x, METHOD(x)->update)`.
  - Update funcs clamp with an inline `if(x<=lo)return lo; if(x>=hi)return hi; return x;`.
  - TObj has `u16 desc_id` at +0x4A.
  - Assert line numbers shift per file. `tools/asfix.py obj map src` in the thread rewrote them automatically from `li r4` diffs.
- MWLD here does NOT always dead-strip unreferenced statics (tev kept HSD_TevStage2Index and ChanUpdateFunc; I had to delete them). Lay out sbss with globals first, then statics in reverse declaration order.
- Still NonMatching:
  - state: SetupChannelMode, SetMaterialColor
  - mobj: MakeTExp, InfoInit
  - lobj: SetupInit, SetupSpecularInit, GetLightVector
  - cobj: top/bottom-half camera, SetCurrent, upvec2roll, roll2upvec, SetUpVector, SetRoll, InfoInit
  - tobj: TObjUpdateFunc, MakeTextureMtx, TObjSetupMtx, SetupTextureCoordGen, TObjMakeTExp, AssignResources
  Most of these are register or schedule differences. TObjUpdateFunc (0x5CC vs 0x2FC) has real extra code.
- The vendored headers in libs/melee/src/sysdolphin/baselib are what the build uses. Keep any header edit in sync there.

## MusyX part 3 (0x802AE204..0x802B6DCC) — DONE (PR #227)
- Units: synthvoice, synth_ac, synth_adsr, synth_dbtab (data-only TU, .data 0x804F64B8..0x804F6C40), synth_vsamples, s_data, hw_dspctrl, hw_volconv, snd3d. Whole upstream files, each owning its data; unreferenced statics/functions are dead-stripped by the linker, so splits ranges just cover what the target keeps.
- hw_volconv/snd3d need `-fp_contract off`. snd3d uses the libc inline sqrtf (copied into the .c; its weak _half/_three are dropped at link) and `em->flags & 0x180` (upstream gates it on version >2.0.2).
- After changing splits.txt, `touch` the .c: ninja doesn't rebuild the object, and postprocess_sdata2 then leaves stale *UND* lbl_ refs.
- Rebasing symbols.txt renames across busy main: re-apply renames by address with a script instead of resolving conflicts by hand.

## MusyX part 4 (0x802B6DCC..0x802BCF94, done: PRs #230, #245)
- File order: snd_init 0x802B6DCC, snd_math 0x802B6F38, snd_midictrl 0x802B7098, snd_service 0x802B93A8, hardware 0x802B967C, hw_aramdma 0x802BA730, hw_dolphin 0x802BB460, hw_memory 0x802BB9B0, reverb_fx 0x802BBA3C, reverb 0x802BBAD8, chorus_fx 0x802BC754..0x802BCF94 (then HSD dobj.c). snd3d.c (ends 0x802B6DCC) belongs to part 3.
- Upstream 2.0.2 sources mostly match as-is. Unused functions can stay in the file: MWLD dead-strips them.
- A file with several static arrays (snd_midictrl, hw_aramdma) must OWN its .bss/.sbss/.data: with `extern` arrays each one gets its own lis/addi and the function grows (one `...bss.0` base register in the original). Derive ranges from `nm -n -S obj` sizes + the target symbol of the first variable.
- `-fp_contract off` per object for snd_math, hardware, reverb (fmadds/fnmsub otherwise).
- Tail-call-only tiny functions (hwInitStream, hwFrameDone, salStartAi...) are byte-identical duplicates: name them by source order, not by mxident.
- (SDK sweep, 2026-10-25, later) Matched: __ppc_eabi_init (GC/1.0 + `#pragma peephole off` gives the odd `b;b;b`), OSExec (dolsdk2004 verbatim), fn_8026031C = DEMOPuts (`-char signed`), Pad.c (__PADDisableRecalibration only), Gecko_ExceptionPPC (PR #249: pikmin2 source, GC/2.6 `-RTTI on -str nopool`, weak std::exception copies renamed to game's __dt__Q23std9exceptionFv/fn_80038E1C/lbl_803F5710, `extab_padding=b"\x02\x55"` for uninitialized catch(...) padding; `dtk extab clean` wipes any patch you make in postprocess, so padding must come from extab_padding). Also: postprocess_extab_user.py only looks up `.c`/`.cpp` keys, so a `.cp` TU never gets its renames.
- Still open: MWRTTI __dynamic_cast (__dynamic_cast, + bad_cast dtor/what __dt__Q23std8bad_castFv/fn_80271600, TU 0x80271340..0x8027160C, rodata 0x803F1C78..0x803F1CC8, sdata 0x806D0B68..0x806D0B78, data 0x804F47A8..0x804F47C8). Draft at docs/wip/notes/MWRTTI.draft.cpp is structurally identical; only 2 register swaps left (rtti r11<->r12, base offset r12<->r31). Local declaration order matters a lot here (d_offset before bases, a `name` local): brute-forcing decl permutations got it from 187 to 48 diff lines.

### Range 1 notes, part 2 (2026-10-25, thread 4u7gci)
- `cntlzw rX; li r4,1; rlwnm r3,r4,rX,31,31` comes from `x <= 0`. For an int return, write `return --n <= 0 ? 1 : 0;`, because a bare `<=` in C++ adds a clrlwi.
- Float constants that are reloaded in every basic block are literals (`0.0f`), not `extern const float`, because the extern version gets CSE'd. postprocess_sdata2 only names them correctly once the code layout matches.
- A member whose dtor is inline but which has no ctor makes the enclosing inline ctor keep a `this` copy (`mr r26`) for cleanup. To avoid it, store the member as raw `unsigned char m[N]` and destroy it with `((T *)m)->~T();`. This keeps the nested `addic.` null checks.
- You can clean-build against the latest main without touching your working tree. Run `git worktree add /tmp/x <sha>` and merge origin/main there. Symlink build/{compilers,binutils,tools} and orig/GNLJ82/sys into the worktree, then run configure + ninja.
- cLNormal3DWrap.cpp: all 28 functions are 100%, but the TU is still NonMatching. The target uses virtual dtors with RTTI, and the names are in .rodata (this CW puts them in .data). It also emits the weak template base dtor last in the TU, while ours comes right after the ctor.
- Sci2Card_Tick (separate NonMatching TU): it was 98.9% while it sat inside the pool-owning TU. Strings addressed from a pool base only get the shared `r31` base when the pool is defined in the same TU.
- (G3) Item tick leaf TUs (0x80107xxx..0x8011Dxxx, `game/fn_XXXX.c`, `-Cpp_exceptions on`): sdata2 (r2) floats as `extern const float` (non-const blocks load hoisting); sdata (r13) as plain `extern float`. If a const is held in f31 across a call or loads are scheduled differently, use float literals (postprocess_sdata2 renames them back) — fixed 4 more fns. A C switch's jumptable: add `.data start:jt end:jt+4*n` to the leaf's split; if jt%8==4 also add the TU to DATA_ALIGN4_TUS. Case order in source = order of case bodies by address (duplicated bodies aren't merged, e.g. `case 0,4,6,9,5,7,8`).
- (G3) `lbz; cmpwi r0,1` (no extsb) = `*(char *)(p + off) == 1`; `lbz; extsb; cmpwi` = `(signed char)`; `cmplwi` = unsigned char.
- (NonMatching r1-3, PR #255) `tools/helpers/lit.py src/game/Foo.c game/Foo FnName [k]` (needs fd.py beside it; fd.py writes to /tmp/claude-0/d) tries every subset (up to k) of `lbl_806Dxxxx` float uses in one function as literals (value read from the DOL) and keeps a 0-diff result. It fixed 17 of 88 FPR-allocation residuals in one unattended run (effects/KartFx ticks). Run it first on any NonMatching that only differs in FPR numbers. decomp-permuter (C only) works with notes' mkperm-style compile.sh but is slow (~1 it/s) and its score is misleading here.

## MusyX part 1 + THP (0x80298988..0x802A36F0): seq/synth DONE (PR #232), THP 20/26 (PR #251)
- seq.c/synth.c: upstream 2.0.2 with per-object `-fp_contract off`. seq.c SetTickDelta needs `(float)fmod(...)`/`(float)floor(...)` and an explicit `double fmod(double,double);` prototype.
- THP decoder 0x80298988..0x8029C33C = `src/thp/THPDec.c` (lib `thp`, GC/1.2.5, cflags_base + `-fp_contract off`), NonMatching. It is an OLDER THP than dolsdk2004/melee: custom THPFileInfo layout (see the struct comments), IDCT is C loops around asm blocks. melee's THPDec.c helps for the parsers only.
- CW inline asm: a hardcoded `r0` inside an asm block stops the compiler from using r0 anywhere in the function. Use a `register u32 tmp` instead (this fixed THPDecDecode).
- Register vars: allocation follows declaration order (first-declared callee-saved one gets the highest reg). Volatile loop vars are also assigned in declaration order. For float consts: `register f32 bias, cc2c6a, cc2c6s, cc2, cc4;` then assign in load order.
- Perf-counter idiom (fn_8029B54C/BA2C/BCF0): THPPerfRec[10] at THPDec_bss_806A4A40, macro with `{ u32 d = end-start; u32 m = max; if (d > m) m = d; max = m; }` (a ternary gives the wrong branch shape). The array must be `extern`: if it is defined in the TU, mwcc hoists its address to the function entry.
- Left (all regalloc/order): __THPHuffDecode/Tab (`add r0,valPtr,Vij` operand order, 2 lines each), fn_8029B54C (vs computed in j's reg, 2 lines), __THPDecodeBlock, fn_80299D58 (68 lines, ws<->itmp0 and cc4<->bias swaps; WIP docs/wip/notes/thp/fn_80299D58.wip.c with //DB..//DE decl block), __THPGetBit (loop shape).
- Brute-force tools: docs/wip/notes/thp/{hill.py,permsel.py} swap/permute decl lines between `//DB` and `//DE` and score with cmp.py (`--only` that function). asm2c.py turns dtk asm into a CW asm body with a register->var map.

## HSD baselib part 3 (0x802DA1A8..0x802E88D0) DONE 2026-10-25 (PRs #229/#246/#254/#276)
- Range contents: wobj, fog, perf, list, object, quatlib, memory, shadow, archive, random, bytecode, class, hash, texp, texpdag, debug (HSD, melee-based, `sysdolphin_melee` lib), then **zlib 1.2.1** (0x802E53E4..0x802E88D0: adler32, crc32, zutil, inflate, inftrees, inffast; lib `zlib` in configure.py), plus `triforce/jvsboot.c` (fn_802E5380, JVS bring-up).
- zlib: the stock 1.2.1 source (github madler/zlib tag v1.2.1) matches with GC/1.3.2 `-O0,s -inline off -Cpp_exceptions on`. The target has extab entries for C code; without exceptions on, the extab/extabindex sections shrink and main.dol FAILs while every function still shows 100%.
- **objdiff fuzzy can show 100% for a unit whose functions are still named fn_XXXX in symbols.txt** (it pairs by name and falls back loosely). Rename the target symbols first, then trust the score. The main.dol SHA is the real check.
- MWLD dead-strips unreferenced functions and also data objects, so extra melee functions are harmless. Strings live in one pooled .data object, though, so drop the static strings and asserts of functions mkgp2 doesn't have (otherwise later string offsets shift).
- A zero local aggregate initializer (`GXColor c = {0};`) puts its template in .sbss2 (fog.c). Local aggregate initializers in general are loaded from an @NN template at the point of declaration, so declare them in an inner block where the target first loads them (jvsboot.c).
- The bytecode `sinf`/`asinf`... calls hit the double MSL functions: use `static inline float mk_sinf(float x){ return sin(x); }` wrappers (they give the frsp after the call). A plain `#define sinf sin` misses the frsp.
- `if ((f0 = f0) == 0.0F)` was needed once to get the target load order (bytecode atan2 case).
- mkgp2 HSD vs melee: TETev has an extra `a_range` byte; TECnst `comp`/`ctype` are u8, with a `range` byte (size 0x14). texpdag has a new range pass (`CalcRange`, called from HSD_TExpSimplify). Recursive `HSD_TExpUnref` written as a switch gets inlined 2 levels like the target.
- Left over (NonMatching): texp TExp2TevDesc (callee-saved register permutation only) and HSD_TExpSetReg (float-constant hoisting, `x<0?0:x` as srawi/andc). texpdag: assign_reg/order_dag/CalcDistance/MakeDag are 97-99.7% (temp register swaps); SimplifySrc 88%, SimplifyThis 96%, SimplifyByMerge 33% (mkgp2 version is 0x17C8 bytes vs melee 0xA04), HSD_TExpSimplify reg swap.
- Helper scripts (ephemeral, /home/claude/work/hsd): tv.py (try line variants, keep the best), asl.py (align HSD_ASSERT line numbers to the target), blmap.py, refs.py (data/callees referenced by a target range).
- (G2) objdiff can show a switch function at 100% even when the case bodies are in the wrong order. The jump table relocs pair loosely, so only main.dol catches it (bytes differ inside the .data jump table). Fix it by ordering the case labels in the source by the address of their bodies.
- (G2) u64 kart status flag test `lwz 0x304; lis/li r5,0; and/and/xor/xor/or.; bne; b; li r5,1` (bool shares the mask's zero register): write it as `static inline u8 has_flag(KartStatus *st, u64 mask) { u8 r; if ((st->flags & mask) == 0) r = 0; else r = 1; return r; }` taking the STATUS POINTER (`KartStatus *st = *(KartStatus **)(drv + 0x304)`), not the u64 value. A later `st->flags & 2` reuses the loaded words. Passing the u64 by value gives `beq; li 1` or a different coloring. Fixed Teresa_TrackToKart_Sub.

## Group 8 Triforce AM/net (0x8028250C..0x80294E6C) DONE 2026-10-25 (PRs #282, #300)
- Triforce AM TUs (amsock/amsrv/acsocket/amuart/amsys...) use GC/1.3.2 `-inline noauto` + `-use_lmw_stmw on`.
- Leftover NonMatching (all register allocation): amnet 10 fns, amsrv fn_80291134/fn_8029121C, acsocket 12 (target keeps Buf in a reg, `addi r26,r5,0`), amuart fn_8029345C, amsys AmSys_Init (r3/r4 swap) + fn_80293DD4 (switch state machine with fallthrough).
- MWCC idioms found: branchless index clamp only matches as a macro `&a[(s) & -((u32)(s) <= 63)]` (inline fn shifts regs); `beq; b` on a single compare = one-case `switch`; struct assignment gives lwz/stw pairs without memcpy; bitfields give rlwimi; `x = FALSE; x = (cond);` pattern; `~flags & N` gives `not` + beq; take `p = &arr[0]` local instead of repeated global struct access; expression grouping `off + (len + 0x1F)` avoids CSE.
- perm.py prints BEST but restores the original file: apply the order by hand.
- (G2) `(float)sin(x)` inside a float expression gave swapped FPR operands (fmadds/fmuls order) in every form I tried; an inline wrapper `static inline float sinf(float x) { return sin(x); }` fixed it. For `(1 + sin) * 0.5` the target wanted `/ 2.0f` (CW turns it into a *0.5 with a different operand order). Fixed Dispatch16To1d and Dispatch24To29.
- (G2) CW evaluates nested call arguments right to left: target `alias = Lookup(); kart = GetTarget(); f(drv, kart, alias)` came from `f(drv, GetTarget(self), Lookup(id))` written inline; a named `alias` temp swapped two saved registers (ChainShell_GrabAndArc_Sub).
- (G2) When the code after a state switch runs only for one state (other states return), put that common code INSIDE that case and end with `break;`. A `return;` per case plus a code tail after the switch leaves dead `b` instructions (Teresa_GrabAndArc_Sub).
- (G2) Stack-slot order for by-value Vec temps: the function's own temps go on top in source order; temps and locals of inline helpers go below them, and deeper inline nesting goes lower still. Scalars (int/float locals whose address is taken) go below all aggregates. So when a target's copies sit in "odd" order, split the code into inline helpers until the depths match (ItemObject_Tick_Kind3dTo3f_GreenShell: rebound/fade helpers at depth 1, the shatter burst at depth 2 via a one-line wrapper for the other cases).
- (G2) SoundMgr_PlaySE_Positional / _WithChannel, Item_BounceOffWall, DrawEffect_ItemHitBurst_Spawn, Item_ProbeLateralGroundPitch etc. take Vec by value: declaring them that way gives the target's per-call stack copies in the right order, with no named locals (Dossun_State1And2_HeldOrFly).
- (G2) `lbz; clrlwi` for an anim id from a table int: write `tbl[i].anim & 0xFF`, not `(unsigned char)tbl[i].anim` (the cast moved the mulli) (ItemObject_Tick_DispatchShellGroup).
- (G2) Doubled `b .Lend; b .Lend` after an if/else that both return: the source was `if (c) {...} else {...; return;} return;` (Dossun_State1And2_HeldOrFly).

## Leftover follow-up (2026-10-25, PR #348)
- RTTI type-name strings: `#pragma readonly_strings on` in a `-RTTI on` C++ TU moves the `@NN` class-name strings from .data to .rodata, as in the target. The type_info objects stay in .sdata and the base lists in .data. anon_801FEBD8 / cLNormal3DWrap still need TU merging plus ownership of those shared RTTI ranges. For example, 0x803C0238.. holds the clMn* names for 0x801FEBD8..0x80201xxx, so the real class names are clMnTimeLightsSpr, clYTaskInterface and so on.
- cLNormal3DWrap weak base dtor order: defining the template dtor out of class at the end of the file moves __dt__31clNodeManager<Pc,P10clNormal3D>Fv last, but Mgr_Dtor then no longer inlines it (0x104 instead of 0x130). Still open. (thread B, later) With real virtual dtors + `-RTTI on` + `#pragma readonly_strings on` at the end of the TU, `-inline noauto,deferred` and the functions written in REVERSE address order, every function size, .data (base list, derived vt, base vt), .rodata (names) and .sdata (type_info) order match the target; owning .rodata 0x80312810..50, .data 0x803FE458..80, .sdata 0x806CEFD0..E0. Only the weak base dtor copy still lands right after the ctor (10 bytes of bl offsets differ). dtk refuses a split TU for the weak copy ("reversed extab group"). WIP: wip/cLNormal3DWrap_rtti_deferred_wip.cpp + .patch.
- acLib (#348): merging the 3 TUs and owning .bss/.sbss matched fn_80255640. The `bge end; b dflt; b dflt` tree came from `case 1: ... case 0: break; case 2: default: ...`.

## Fakematch rule (naari3, 2026-10-26)
- A fakematch is code that matches but is not what a human would write, for example permuter output like `if (x && x && x) {}`, `(0, v)`, or an offset in a variable. It is allowed, but mark it with a `/* fakematch (...): why */` comment, and put the natural code the original most likely had in that comment, e.g.
  `/* fakematch (permuter): the dummy test fixes the block order.\n * Natural code: inner = a * b * *(float *)(p + 0x10C); */`
- Example: src/game/Item_OrbitAnchorKart.c, src/game/ItemHandheldRender.c.
- Permuter pipeline notes: [near-miss thread], PRs #349-#356. Seeding a second permuter pass from the best first-pass output found 4 more matches.

## Lessons from onmokoworks' native C++ splits (main 2026-10-26, 0x8023CC74..0x8024D244, 82/90 fns, no asm/manual EH)
Source: their commits + docs/notes/*-20261026.md. They took UNSPLIT auto_* ranges straight to genuine C++ with compiler-generated EH.
- Small TUs: 1-5 functions per TU (one class lifecycle, or even one function). Each gets its own splits.txt block (extab + extabindex + .text) and `Object(..., extab_padding=b"", extra_cflags=["-Cpp_exceptions on"])`. The empty extab_padding only routes the TU through the postprocess rename hook; no manual EH is involved.
- The compiler's anonymous EH labels (`@67`, `@68`, ...) can be renamed in tools/extab_user_renames.json to the target names (`"@67": "@etb_8001E368"`, `"@68": "@eti_8002B598"`). That is what lets a C++ TU with automatic EH link at the target's extab addresses. The @N numbers shift whenever you add or move a declaration, even if the code bytes stay the same, so re-dump the .o symbols after every header edit.
- Rename the mangled C++ names to the existing target symbols in the same JSON: `__nw__FUl`->Alloc, `__dl__FPv`->MemoryManager_TimedFree, `__vt__X`->lbl_..., `__ct__/__dt__`->the existing fn. Weak inline-dtor copies (VHolder, FlowFaderI, ResCtrl) are aliased to the copy that already lives in another TU, so the linker drops the duplicate text/EH/index. Template mangling counts the whole name: `__dt__21VHolder<10FlowFaderI>Fv` (21, not 20). Check the real name with `nm` before you write the mapping.
- Pick the source shape from the target's EH actions: DELETEPOINTER means a real `new T(...)` with an inline ctor. DESTROYBASE / DESTROYMEMBER means an inline base ctor or dtor plus member objects. SPECIFICATION islands mean `throw()` members (e.g. VHolder members); the owner itself has none. DESTROYLOCAL means a stack ResCtrl / TextManager in a `{}` scope.
- Reuse the shared class models in include/game/FlowScene.h (VHolder<T>, FlowSceneList, SceneListImpl, FlowFaderI/F, ResCtrl). Write only a narrow, per-TU "view" struct for the owner's fields. Two classes with the same layout are still different types, so give each view its own name (ODR).
- `(constant == x) == 1` keeps the fcmpu/mfcr/extrwi boolean sequence. `-use_lmw_stmw on` is set per TU.
- Verify each live EH/index record on its own. The aggregate extab % includes discarded weak copies, so a low aggregate can be fine. A full DOL SHA match is the real test.
- Stop rule they follow: after 3 structural attempts, keep the function NonMatching in its own TU. No permuter or asm fallback.

### Applying this to the ~480 inline-asm game functions
- 521/549 of them sit in "asm + manual `.extab_user`" TUs (see notes/leftover_survey.md). These TUs already run through the postprocess rename hook. You can convert one function at a time: write it as real C++ under `#pragma exceptions on`, delete its manual extab_/extabindex_ entries, and map the compiler's `@N` labels to the same `@etb_/@eti_` names the manual entries used. Keep the TU's other asm functions as they are, and list every function of the TU in tools/extab_order.json (clFlowCup_Dtor pattern).
- When the asm TU's extab order is NOT reversed, split it into per-class TUs as above instead of growing one big TU. This shrinks the regalloc/ordering blast radius and avoids reorder_extab work.
- The FlowScene.h / VHolder / ResCtrl models cover most of the scene/flow/card code in G5/G6. Check them before you invent new structs.

## asm → C++ conversion thread (2026-10-26, PR #360 KartTireFX)
- Only 41 of the ~460 remaining inline-asm game fns have real EH actions; ~305 have an empty 8-byte extab, so EH was never what kept them asm. Inline asm already counts as matched: converting gains no function count, only real source (+data %). Commit only 100% conversions.
- Whole-TU conversion works best on TUs that are 100% asm and untouched (no earlier C attempt). KartTireFX (13 fns) went to 100% C++ with owned .rodata.
- `-inline deferred` explains a target .rodata whose function-local aggregate initializers appear first and in REVERSE function order: write the functions in reverse address order, build with `-inline deferred` (text + extab come out reversed = target order), .rodata stays in parse order. Inline-expanded literals (assert strings in JObj inlines) land last.
- HSD JObj inlines for this version (KartTireFX.cpp): MtxIsDirty assert 0x25d, SetRotationX 0x2a4/0x2a5, SetScale 0x316/0x317, GetMtxPtr 0x47c, CopyMtx 0x495/0x496. The SetMtxDirty macro form gives the `cmplwi; beq; bne; __assert` shape.
- A reload of the dst jobj after `HSD_JObjGetMtxPtr(src)` = helper inline taking (jobj, mtx) called as `Helper(self->dst, GetMtxPtr(self->src))` (args evaluated right to left). Register order of a `root = f(); Dirty(root);` local flips vs `DirtyInline(f())`.
- `if (p) delete p;` keeps the explicit null check before a non-virtual out-of-line dtor call; bare `delete p` drops it.
- Removing an unused inline shifts the compiler's @N numbers: re-dump nm and update the renames after any source edit.
- Small near-misses parked (EH matched exactly, body not): clItemBox_FactoryCreate (lwz hoisted above stw r31), ItemObjectManager_Init (`mr r30,r0` vs direct addi), BtMode_Init (needs the bt-mode file's .rodata pool 0x80320960, i.e. a merged BtMode_Dtor+VSMode_Init+BtMode_Init+__dt__11clGameWorldFv TU).
- (asm→C thread, #361-#364) Early-return `bge L; b end` / `beq L; b end` pair (instead of one inverted branch): the check is the LAST operand of an `||` early return, e.g. `if (!fn(&v) || v.z < c) return;` or `if (!obj || !visible || (flags & 2)) return;`. A separate `if (...) return;` gives the single inverted branch. Value-returning version: `if (x != 0) return x;` (MJObj_InitMember_RGBA).
- (asm→C thread) `lbz; cmpwi` with no extsb = plain `char` field (char is unsigned here but the compare stays signed). C++ virtual calls (`lwz r12,0(r3); lwz r12,N(r12)`): `#pragma cplusplus on` in the .c with extern "C" functions (CardTaskManager_Tick). Some TUs need `-use_lmw_stmw on` when the asm used stmw.
- (asm→C thread) Range test `cmpwi r,HI; bge skip; cmpwi r,LO; bge do; b skip` = a `switch` with consecutive cases LO..HI-1 sharing one body (ItemSelect_GiveItemOrQueueDrop: `case 0x7b: ... case 0x87: state = 3;`). An `if (x >= LO && x < HI)` gives the wrong register choice and no `b`.
- (asm→C thread) Multi-dim table offsets (`mulli a,0x1c20; mulli b,0x320; ...; lfs 0x15c0(r)`) matched only as a real array cast: `(*(float (*)[3][9][2][2][50])(base + 0x15c0))[a][b][c][d][e]` (TaRecord_GetTime_*). The flat `base + a*0x1c20 + ...` sum swaps the add operands.
- (asm→C thread, #366) `addi r0, r3, lbl@l; stw r31; mr r31, r0` (instead of `addi r31, r3, lbl@l` right after the save) = the loop walks a pointer. Index the global instead: `memset(lbl + i * 0x1c, ...)`, `Free(g_mediaBuffers[i].data)`. This fixed SyncSlot_Reset and FreeMediaBuffers, which were parked for that prologue.
- (asm→C thread, #366) C++ implicit `operator=` (memberwise struct copy) makes CW emit the calling function LAST in .text. Write the memberwise `operator=` in the class body to keep source order. 8-byte members copied as `lwz r5; lwz r0; stw r5; stw r0` = `unsigned int w[2]` array members (HeapStats BootState).
- (asm→C thread, #366) A shared .rodata string pool base (`addi r31, r4, lbl@l`, then `addi r3, r31, 0x6ac`) that the TU does not own: `char *str = (char *)lbl;` declared first, with the first use written `&str[0x6ac]` (HeapStats_DumpForTag). `const char *` or `str + off` on the first use lets CW rematerialize lis/addi at every call.
- (asm→C thread) Map extab @N names by function, not by object offset, when tools/extab_order.json reorders a TU: `objdump -r -j extabindex obj` lists fn -> @N. An extab record referenced from .data needs `"@N": "global:@etb_..."`.
- (asm→C thread) Parked after a few probes: AssocTree_Init (lbz scheduled after the two zero stores), card_send_read_cmd_init (if/else re-tests the u8 result), Vec3_Lerp (fmadds order), plus the list in memory asm-to-cpp-thread.

## cperm.py: text permuter for C AND C++ TUs (R5 thread, 2026-11-07)
- `tools/helpers/cperm.py` (no pycparser, so C++ works). Run from the repo root after a normal build:
  `python3 cperm.py src/game/Foo.cpp game/Foo fn_XXXX --minutes 10 --out /tmp/cp_fn` (regions auto-detected: the target fn, found by name or via its mangled name in tools/extab_user_renames.json, plus every `inline` helper in the file; override with `--region '<unique line prefix>'`, repeatable). `--cc 2.6` overrides the compiler.
- It compiles with the TU's own ninja command (incl. postprocess_extab_user / sdata2), disassembles with dtk and hill-climbs a weighted asm diff (same mnemonic 1, other op 3, insert/delete 5). ~50 compiles/s on 4 cores for small TUs. Best sources go to OUT/best_NNNNN.cpp; it stops at 0.
- Mutations: swap adjacent statements, move/split declarations, commute + * & | == != ^ operands, flip comparisons, `!= 0` <-> `? 1 : 0`, ++/-- pre/post, hoist a member read into a local, retype a local, extra `{}` scopes, `register`.
- Temp copies are written next to the source as `src/<dir>/.cperm_wN.<ext>` (needed for relative includes); do not `git add -A` while it runs.
- A 0 is only a candidate: copy it in, clean up the fakery (mark fakematch per docs/per_fn_matching_strategy.md), rebuild, and check the full main.dol SHA. `@N` rename shifts are invisible to the score (see the TitleNameHud gotcha: re-dump `objdump -t` of the raw .o and fix tools/extab_user_renames.json).
- `cbatch.sh LIST MINUTES OUTDIR` runs it over "src obj fn" lines; results in OUTDIR/log.txt.

## R2 thread (2026-11-07): register-swap fixes that worked
- Callee-saved GPR/FPR swaps inside a loop or block: move that block into a `static inline` helper that takes the object pointer (e.g. `Slot_Tick(ks->karts[i])`, `RYPair_Spawn(p)`, `Popup_CountIdle(o)`). Inlined params get allocated differently; fixed fn_8015D9F0, fn_80160588 and most of fn_8015CD74.
- `u8 flag = 0; if (a || b) flag = 1;` reg swap -> `bool flag = a || b;` (fn_80160E04).
- `if (Get())` producing `bne; li r0,0; b; mr r0,rX` = inline `return !p ? 0 : p;` (the `if (!p) p = 0` form gives a single bne).
- Three pointers into one row (`r,g,b`) allocated in reverse: declare `b; g; r = tbl[i]; b = r + 2; g = r + 1;` (fn_8015D4F8).
- A u8 arg used directly (no clrlwi on entry): declare the param as `unsigned char`, including in pass-through callers.
- A function whose target uses a *different* label for the same double magic constant (lbl_806D8840 vs lbl_806D86D0): tools/postprocess_sdata2.py now retargets those relocs (commit 871a9a6). Rebuild the .o after editing the tool (ninja does not track it).
- An extra var copy like `float d = y - k; alpha -= d * c;` can flip FPR order of a sub/mul pair.
- 8-byte `subi r3,r3,N; b target` functions are CW multiple-inheritance thunks. Write `struct B0 { pad; virtual void key(); }; struct B1 { virtual ~B1(); virtual ... }; struct C : B0, B1 { virtual void key(); overrides... }; void C::key() { delete this; }` so the __vt__9clCGameKP and its `@N@method__1CF...` thunks are emitted in the TU, then map the thunk and its callee names in tools/extab_user_renames.json. The TU needs `.cpp`, `extab_padding=b""` and `-Cpp_exceptions on` (the key function must generate an extab, otherwise `dtk extab clean` fails). Function-level 100%; TU stays NonMatching (commit 1ed4905).

## autosweep.py: unattended sweep of mechanical fixes (2026-11-07)
- `tools/helpers/autosweep.py` (needs cperm.py beside it). Run from the repo root after a full build:
  - `autosweep.py list` lists NonMatching fns per NonMatching TU, skipping TUs named in any open `unit-claim` issue (title or body; `--all` keeps them).
  - `autosweep.py cc --flags --jobs 4 --out /tmp/as` rebuilds each TU with GC/1.2.5n,1.3,1.3.2,1.3.2r,2.0,2.5,2.6,2.7 x {none, -use_lmw_stmw on, -inline deferred, -fp_contract off} and reports HIT (a fn reaches 0 and no fn gets worse) or `impr` (total diff drops). ~5 min for 148 TUs on 4 cores. `autosweep.py apply game/Foo 2.6 ["-use_lmw_stmw on"]` edits the Object line.
  - `autosweep.py perm --max-score 40 --minutes 5 --out /tmp/as` runs cperm.py on every report-NonMatching fn with score <= N, smallest first, using the best compiler from `cc`. Resumable (skips fns with OUT/perm/<fn>/done); wrap it in `timeout` under a harness-tracked background Bash (2h max).
- Scoring normalizes `.L_` labels, `@N`, `jumptable_*` and relocated symbol operands (`X@ha/@l/@sda21` -> `S@..`), because objdiff tolerates name drift (lbl_X vs ...bss.0). cperm.py got the same normalization, so switch tables and data-symbol renames no longer block a 0.
- First full run (main 8ea9e21, 148 unclaimed TUs, 241 fns): **no compiler-switch hits left** (other threads already harvested them). Largest drops, worth a manual look with that compiler: ranking_display 1310->514 (1.3), fn_801F27B4 1922->1133 (1.2.5n), fn_801C9288 2338->1668 (1.2.5n), CollisionFile_Load 79->30 (1.3), fn_801ECA14 118->78 (1.2.5n). 86 fns are within score 40.

## More patterns from R5 (2026-11-07 afternoon)
- Extra dead `b` after `cmpwi 0; bge case0; b end; b end`: write `switch (s) { case 2: break; default: break; case 0: ...; }` (no case 1 even if 1 does nothing). Matched KartWheelSmokeOrbital_Tick, same as EffectStarBurst.
- `lwz r0,p; cmplwi; bne L; li r0,0; L:` (pointer null-check select): write `!p ? 0 : p`. `p ? p : 0` gives `beq; b; li`. Matched TransitionEffect_GetOrCreate.
- TU whose fns are all 100% but fails SHA when flipped to Matching: check the .o function order vs target (objdump -t). MWCC sometimes emits functions in reverse source order; swap the definitions in source (HudFind).
- Quick win scan: units in report.json whose functions are all 100% but configure.py says NonMatching -> flip each, incremental ninja (~5s), keep the ones with main.dol OK (10 TUs in aa1df21).
- Real C++ ctor shape `lis r6/addi r6 base vt; stw r6; addi r0 own vt; stw r0`: base class with `virtual ~Base();` (declared only), derived ctor out of line, rename ctor/vtables in extab_user_renames.json, EH-free -> add TU to the ctor-bridge list in configure.py (accepts "objview/..." paths now).

## asm → C thread B (2026-11-07, clFlowItem_Draw/Update matched)
- Regalloc-only residues on loops over sub-objects: write each sub-object's work as a small `static inline` taking the sub-object pointer (IconPack_Draw(icons), ItemGrid_Draw(grid), ItemSel_Begin(sel)). The strength-reduced walker of a loop that is the LAST use of the inline parameter then reuses the parameter register (no `mr rX, rY` copy), and an inline parameter can share a callee-saved reg with an unrelated local (clFlowItem_Update: sel shared r31 with &g_playerData). Plain locals never did this.
- Later loops in the same inline with their own scoped counter (`for (int k = 0; ...)`) instead of reusing `i`: a shared `i` merges the webs and shifts every callee-saved color by one.
- Fast iteration: compile one-line/whole-file source variants with the TU's own `ninja -t commands` line in parallel and diff the fn (normalize `bl`/@ha/@l/@sda21). ~50 variants in under a minute found both.
- (thread B, clFlowItemSelect_Init 12dc847) The reverse case also happens: `li rA,0; mr rB,rA; mr rC,rA` (one zero copied into several loop counters/IVs) needs counters SHARED at function scope (`int i, j;` reused by those loops); scoped `for (int i` gives separate `li`. Hill-climb which loops share: flip one loop's `int` at a time.
- `lwz r0,g; cmpwi r0; mr rX,r0` vs target `lwz rX,g` for a clamped global copy: write `if ((c = g) < 0 || c >= 13) c = 0;`.
- Two array args to an inline ctor loaded in the wrong order: declare the read-only table `const` (`extern const int clFlowItemSelect_Init_rodata_8039B3C8[3]`).
- A free-standing draft can be diffed without touching the TU: compile it with the TU's ninja command line into a scratch dir and diff the mangled name against the target fn (bl targets normalized).

## Pooled-data `lis` scheduled early in a ctor = the TU owns its .rodata (R2, 2026-11-07)
- Symptom: target ctor does `lis rA, base_vt@ha; lis rB, own_vt@ha; stw r0; lis rC, lbl_POOL@ha; ... addi rX, rC, lbl_POOL@l` (pool lis/addi interleaved with, or ahead of, the __vt__9clCGameKP stores and member-ctor calls), while ours puts the pool lis/addi after them. `pool + 0x5a4` on an `extern const char lbl_POOL[]` can never reproduce it.
- Cause: the original TU defined that rodata itself and CW addresses it through the section anchor (`...rodata.0`). Fix: give the TU a `.rodata start:..end:` split covering the whole pool (start = the base the code uses, end = where the next TU's rodata starts), define every object in the TU with its exact bytes (strings as literals, tables as typed arrays; pointers in tables as real initializers), and reference the objects by name, not via `base + off`. Any symbol other TUs (or auto sdata/data) reference must keep its `lbl_XXXXXXXX` name (extern "C").
- The class's other functions (draw/update/dtor, often separate split TUs right before the ctor) belong to the same TU: merge them (one source, one split entry, drop their Object lines). If some of them need `-use_lmw_stmw on` and the ctor does not, wrap them in `#pragma use_lmw_stmw on` / `reset`.
- Landed: f7f294f SoundProp (objview/fn_8018A70C + its dtor), 16b4f8d Cave16A (mapeffect, + Scene_8016ACD4). Candidates with the same shape: Jungle16A, objview __ct__11clWCYukinkoFv/fn_801967F0/fn_8018CFC4/fn_80187410, resultscene ResultPartY ctor __ct__15clStaffrollTaskFi (pool resultscene_rodata_803682B0, rodata 0x803682B0..0x80369238, two pointer tables at 0x80368EAC/0x80369054).
- Byte dump helper: read the DOL at a VMA (parse the 18-entry DOL header) or copy the `.obj` blocks from build/GNLJ82/asm/auto_06_*_rodata.s.
- Outcome of the 4-thread permuter sweep (2026-11-07 11:40-14:20; 89 fns with score <= 40, then 17 with 41..150): **cperm found 0 matches**. Only improvements came out (acBind 43->4, AI_CalcTargetSpeed_PairTracking 34->14, BackupWriteRecord 64->31, RankLog_OnMatchEnd 23->8, BaseReq_GetBoardInfo 26->12, HSD_TExpSimplify 32->16). The shard threads still landed matches by hand: RaceScene_FrameUpdate (f36235a), and TObjInfoInit / HSD_TObjSetup after merging 10 tobj TUs (0195f28). Takeaway: random text permutation is used up here. What remains needs structural changes (TU merges, shared section bases, class layout), not more permuter time. To reseed from a best output, copy it into the source's own directory (relative includes) and run `cperm.py src/<dir>/.seed_fn.c <obj> <fn>`.

## PMF constant temporaries in .data + `-inline deferred` order (R2, 391b111 clItemBox)
- If a __sinit copies 12-byte {0, -1, fn} records from `.data` (base reg + offsets, with a second
  pointer reg like `addi r11, r29, 0x48` as the destination), those records are mwcc's compiler
  temporaries for member-function-pointer constants (`&Cls::Method`). Write a real
  `typedef int (Cls::*Step)(); Step tbl[] = { &Cls::A, ... };` and rename `A__3ClsFv` to the
  C symbol in tools/extab_user_renames.json. Every other `&Cls::A` in the TU (ctor
  `step(&Cls::A)`) adds a temp too, so all of those functions must be in the same TU.
- The temps are created at parse time (source order). If the target's order does not
  match the text order, compile with `-inline deferred` (which emits functions in reverse
  source order) and write the source in reverse address order.
- When you merge TUs whose extab was referenced from auto data, keep the
  `"@N": "global:@etb_<addr>"` rename for the new @N (see the nm output for extab offsets).

## Local declaration order decides register coloring (asm→C thread B, 2026-11-07)
- For a diff that is only a register permutation (e.g. one loop pointer r25 vs r26), move every local to C-style declarations at the top of the function and brute-force their ORDER. CW numbers user variables by declaration order, and that number breaks coloring ties. CharaSelect_SetupCharacterDisplay (4 lines, R1 had tried permuter + GC/2.6) matched with 1 of 1500 random orders (664ab80). Keep a comment that the order is load-bearing.
- Script: write N shuffled copies, then `xargs -P6` over a compile+diff helper (~25 compiles/s on 4 cores). It does NOT move compiler temps (CSE'd `kart*4`, pool bases): clFlowKart_UpdateDisplay and clFlowRound_Update did not budge.
- Over-split class TU merge recipe (clFlowChara 07e057e, 8 TUs): one .cpp in .text order with per-function `#pragma exceptions on/off` and `#pragma use_lmw_stmw on/reset`; unify duplicate extern "C" prototypes (use void* params and casts at call sites); rename clashing local typedefs; move the old TUs' tools/extab_user_renames.json entries under the new path; list every function (plus weak inline dtors such as `dtor_800869D0`) in tools/extab_order.json. A __vt__9clCGameKP only reached through a pool base (`base+0x224`) needs `#pragma force_active on`, or mwld deadstrips it together with the virtuals. After a json change, delete the .o (ninja does not track the json).

## One shared loop index across several loops (R2, 032ddac)
- Effect_KartAuraCompound_Update was 94.7% with the regs of the hoisted `li 0`/`li 1` constants swapped and a `li r29,0; mr r31,r29` index init. Declaration-order brute force did nothing. Using ONE function-scope `int i;` for all three `for` loops (instead of `for (int i ...)` in each) matched it exactly. Try this whenever a function has several sibling loops and only constant/index registers are off.

## Dead `b` after an early return = an unrolled 1-iteration loop (R2, bb39da1)
If the target has `li r3,1; b end; b next` (an unreachable branch) and the data is indexed by a channel with count 1, write the original loop `for (chan = 0; chan < 1; chan++)`. In ambackup_nm3, one loop per if/else branch matched; one loop around the whole if/else hoisted the address constants instead.
- (thread B, 2026-11-07) 0x8020E2D8..0x8020F220 (anon_8020E2D8/E3D0*/fn_8020E388/E3AC, the "FadeLogo" classes) was ONE RTTI TU (the duplicate clYTaskManager name/type_info is just CW emitting the template twice; earlier note saying "two TUs" was wrong). Real names from the type_info: PopupRoot=clYTaskInterface, PopupTask=clCTaskInterface, FadeLogoScene=clTimeupDisp, TaskListBase=clYTaskManager<clCTaskInterface>, FadeTaskBase=clTimeupInterface, FadeLogo=clTimeupTime, TaskListImpl=clCTaskManager. A full RTTI re-merge was abandoned (data/rodata/sdata emission order never matched). Instead nm2 was flipped in place (6621d03): keep every __vt__9clCGameKP out of the TU with undefined key stubs (`virtual void _keyB();` etc., new slots appended last so offsets don't move; a stub must be declared FIRST in the class to beat a non-inline dtor as key function), and when a weak inline copy (here ~TaskListBase, fn_8020EC70) would otherwise only be emitted with the __vt__9clCGameKP (at TU end), emit it in place with a same-layout twin class whose non-inline dtor has the same body and whose __vt__ is renamed to the real lbl_. Linking a TU that emits RTTI/vtable data you don't own shifts all .data (local @NNN names + __RTTI__ can't dedupe). Update (lane 3, 2026-12-01): it is two TUs after all, `clTimeupDisp.cpp` (0x8020E2D8..0x8020F02C) and `clCTaskManager.cpp` (0x8020F02C..0x8020F220), both real classes now; see docs/notes/rtti_classes.md, "clTimeupDisp".

## pragmasweep.py: compiler x opt_* pragma x declaration-order sweep (2026-11-07, mid-range thread)
- In the repo: `tools/pragmasweep.py`. Run from the repo root after a normal build. It never edits the repo: each variant is compiled from a scratch copy next to the source with the TU's own `ninja -t commands` line (about 0.01 s per compile with wibo, so ~220 variants take 2 s).
- One function: `python3 tools/pragmasweep.py fn game/Foo FN [--decl 200] [--cc 1.3,2.6] [--k 2]`. It tries GC/1.2.5n,1.3,1.3.2,2.0,2.6,2.7 (the TU's own first) x {no pragma, each of opt_common_subs / opt_propagation / opt_lifetimes / opt_dead_assignments / opt_loop_invariants / opt_strength_reduction / peephole / scheduling `off`, and every pair}. The pragmas are wrapped around the function with `#pragma push/pop`. `--decl N` then tries N orders of the plain declarations at the top of the body on the 3 best settings. Output is ranked by diff lines, and the best source goes to /tmp/pragmasweep/<FN>.best.<ext>.
- C++ members are found through tools/extab_user_renames.json (target name -> mangled) and, if needed, `--demangled 'Class::Method()'`.
- All near misses: `python3 tools/pragmasweep.py batch --min 80 --decl 60 --md docs/pragmasweep_results.md` (resumable cache in /tmp/pragmasweep/cache.json; the table also shows who claims each TU).
- To apply a hit: set `mw_version` on the Object, put the pragmas right before the function (or copy them from the best source), clean build, and check main.dol.
- Hits so far: fn_80204218 13 -> 4 (GC/1.3 + opt_propagation off), CollisionFile_Load 79 -> 4 (GC/1.3 + opt_propagation off); R5 matched BackupWriteRecord the same way (72618d2).
- cLNormal3DWrap weak base dtor (R1 thread, 2026-11-07 17:20): on top of the deferred WIP, none of these put __dt__31clNodeManager<Pc,P10clNormal3D>Fv last while Mgr_Dtor still inlines it. Tried: explicit instantiation (`template class ...;`) at the top; an explicit specialization instead of the template; an out-of-class inline definition at the top, at the end, or between Ctor and Dtor; `#pragma auto_inline on` around the definition; `-inline auto/on/level=8,deferred`; a dead static function referencing it (static functions are not stripped); and every GC compiler version (1.0..1.2.5n even put it 7th). The rule is simple. An inline dtor's out-of-line copy is emitted right after the first compiled function whose codegen references it (Mgr_Ctor's EH cleanup). A non-inline or later-defined dtor is emitted last but never inlined.
- SOLVED cLNormal3DWrap (R1, 8c62f13): to emit a weak template base dtor LAST while the derived dtor still inlines it, turn the template into an explicit specialization (`template <> class clNodeManager<char *, clNormal3D *> {...}`, same mangled name). Declare the dtor in class, and define it out of class and NON-inline before every function, wrapped in `#pragma auto_inline on` / `off`. A non-inline function is emitted where it is defined (with -inline deferred and reversed source, defined first = emitted last). auto_inline lets the derived dtor inline it even under noauto. Then put its extab entry where the target has it (after the ctor) with tools/extab_order.json. A template member defined out of class is never inlined, because it is instantiated at the end of the TU. Careful with sed on configure.py: a global substitution on "-inline ..." silently changes other TUs' flags (e.g. clItemBox -> undefined @etb at link).

## Small form changes that moved near-misses (R2, 5ab64ec / 597cbc8)
- Shift-then-mask helpers: `u32 a = Step() << 1; ... return (a & M1) | (b & M2) | (c & 3);` allocated differently from `u32 a = Step(); return ((a << 1) & M1) | ...` (random_nm1 30 -> 4 diff lines).
- Float literal vs extern const: `1.0f` as a call arg (two identical args) or a `15.0f` clamp changed load order and fadds operand order even though both resolve to the same sdata2 label. Try both spellings per site.
- Inline wrapper `TaskIter Remove(TaskIter it) { return it = entries.erase(it); }` reproduces a result -> param slot -> caller copy chain (Draw__14clCTaskManagerFv wip3).

### Weak inline copy placement via `#pragma defer_codegen on` (from R5, RaceDigits __ct__9clRecDispFii)
Put `#pragma defer_codegen on` right before the last functions (e.g. `inline Base::~Base(){...}` then `Derived::~Derived(){}`).
The inline defined after its user still inlines, and its out-of-line weak copy is emitted after the users, at the end of the file.
Don't enable it for the whole file, because that reverses emission order.
If a ctor inlining the dtor pulls the weak copy forward, route through a different (e.g. inline pointer) ctor.
Alternative used for cLNormal3DWrap: an explicit specialization with a non-inline def wrapped in `#pragma auto_inline on/off`.

- (R2 2026-11-07, PCBComm_UpdateSyncPhase5) If the target has `li r31, sym@sda21; mr r5, r31` but mine rematerializes `li r5, sym@sda21`, write the copies as chained assignments (`p = base = sym;`) instead of `base = sym; p = base;`. Dropping a small local (`int v = first + 2;`) and writing the expression at its use can fix an unrolled-loop r5/r6 swap.

- (R2 2026-11-07, ItemHitPropagation) If the target reloads `p->field` where mine reuses an earlier load, and the earlier load sits in an inline helper, have the helper read it through a different struct type with the same layout, e.g. `((KartObj*)p)->field`. mwcc doesn't CSE loads across distinct member types, and freeing that register can fix a whole run of r3/r4 shifts. A dead duplicate `b end` right after a switch's compare tree comes from an empty `case N: break;` placed before `default: break;`.

### Section-anchor addressing (`addi rX, rBase, 0x0` / `addi rX, r31, off; lwzx`) (R2, 2026-11-07)
If the target loads a data/rodata base once (lis/addi into r31) and then makes pointers with `addi rX, r31, off`, including an explicit `addi ..., 0x0`, those are separate objects that live in **this TU's own section**. mwcc addresses every object defined in the TU (static or global) relative to the section anchor. You get the same code only when the TU owns that range in splits.txt and defines the objects as real arrays/structs. Writing `(char*)lbl_X + off` folds the offset into displacements and never matches. Example: CoursePropCtor __ct__9clKPCharaFv went 97.39 -> 100 by taking over the unowned `.data 0x80491150..0x804911C4` (docs/onmoko_patches/CoursePropCtor.patch). A global object that other TUs still reference by name can stay a global definition. To find candidates, grep near-miss target asm for `addi r\d+, r\d+, 0x0$`.
- pragmasweep caveat (2026-11-07 23:50): the ranking is unified-diff lines, not objdiff %. A big line drop can still LOWER fuzzy % (jvsio JvsTx_OnTransferDone 102→59 lines but 96.5→84.8%). Rebuild and check report.json before keeping a pragma.
- pragmasweep `--objdiff` (2026-11-08): scores every variant with objdiff-cli on the raw .o, as (100 - fuzzy%) * 100, so 348 = 96.52%. The ranking then matches report.json. Use it for anything that isn't a near-zero diff.

## `addi rX, rBase, 0x0` from one big const table = several pooled objects (2026-11-08, mid-range thread)

If the target loads a table address once (`lis/addi r30, lbl_X@l`) and then
passes `addi r4, r30, 0x0`, `addi r4, r30, 0x28`, `0x40`... to memcpy etc.,
`lbl_X` is not one array. It is several TU-owned objects, and the TU pools
them off one section base. (CW pools when a function touches 3+ objects of
the section; the first object sits at offset 0, so you get `addi …, 0x0`.)
Split the array into one object per offset the target uses, define them in
order in the owning TU, reference each by name, and update symbols.txt.
Example: amnet fn_8028D8CC, amnet_setup_nm_rodata_803F2798[36] -> 5 tables (99.83 -> 99.97).
This does NOT explain the acsocket `lwz r5, bufOff; addi r29, r5, 0x0`
copy: there the source register is a loaded value, not a section base.
That one is still open (opt_lifetimes off gets acModifyMyIPaddr to 97.88
with only that addi left).

## TU boundary audit (tools/tu_audit.py, main 935a1487, 2026-11-08)
- `python3 tools/tu_audit.py --claims claims.txt` (after ninja) writes docs/tu_boundary_audit.md: MERGE (private .rodata/.sdata2 literals, jump tables, static fns used by >1 TU => one original TU; "smallest merge" per near-miss fn), SPLIT (TU data clusters line up with a function cut), OWN (unowned data used by one TU), SINIT, CC (prologue style vs mw_version; currently clean). `validate` re-finds the tobj/cobj/lobj/texpdag merges, RaceHud split and RankPanel rodata. (Superseded 2026-11-09 18:47Z: a merge that takes the Matching flag from some TUs is no longer held back or discounted. Land it when main.dol is OK and the count of 100% functions rises, matching_rules section 2 rule 5; clFlowCourse itself was merged in 5d5f466.) OWN rows are the cheapest wins.

- (mid-range 2026-11-08, 5154888 DNFlash Spawn) Target walks a const table with a real pointer (`addi rP, rBase, 0x414; lfs 0(rP); lfsu 4(rP); lfs 4(rP)`) and `addi r4, rBase, 0x408; lfsx` while ours folds everything to `lfs 0x414(rBase)`: the tables are separate objects in a pooled .rodata that another TU owns (splits: which TU's .rodata covers the label). Merge the function into the owner TU and index the real objects (`lbl_X[i]`, not a struct overlay or a pointer param of an inline). A struct overlay of the same bytes always folds the offsets.

- (mid-range 2026-11-08, 590a109 MinimapHud::UpdateMarkers 85->97.6) Target keeps float locals in stack slots across calls (`stfs f0,0xc(r1)` at init, `lfs ..(r1)` after calls) while ours keeps them in FPRs: pass them to the inline helper as POINTERS (`void F(T *h, float *px, float *pz)` + `F(this, &px, &pz)`). Reference params (`float &px`) get scalar-replaced like plain locals; pointer params keep the address-taken slots.

## Long straight-line copy runs: the scheduler works in 26-statement regions (asm->C (A), 2026-11-08)
In a long run of `dst->x = src->x;` copies (lwz/stw pipelined as "lwz; lwz; stw; lwz; stw ..."),
MWCC (GC/2.6 here) restarts scheduling every 26 statements, so the pipeline breaks
(`stw; stw; lwz; lwz`) at fixed statement counts, not at fields. If the break lands
on the wrong word, change how many statements cover the words: e.g. a pair copy plus
two word copies replaced by one 16-byte struct copy moved the break to the right
place (PlayStats_CopyStatsBlock 98.64 -> 100, 4493f6f8). Count the target's
pipeline breaks and make each run exactly 26 statements.

## Automation helpers (2026-11-08, "Find automatable steps" thread)
- `bash tools/helpers/land.sh [--queue ID] [--dry-run] [--clean]`: run with your change COMMITTED. Fetch + rebase on origin/main, build, check ninja rc AND `main.dol: OK`, print totals + per-changed-TU function %, push to main (retry; re-rebase on races), `queue.py done ID`. On SHA failure it runs extab_renumber on changed TUs and prints the first differing DOL bytes. It does not touch claims: close your issue yourself.
- `python3 tools/extab_renumber.py src/game/Foo.cpp [--write]` (main 1a1b08d): fixes the `@N -> @etb_/@eti_` keys of one TU after literals/decls shift the numbers. `--all-changed` checks every TU changed vs origin/main. RISKY = an old @N now names a .sdata2 literal (broke main.dol in b853d71). Only --write TUs you hold the claim for. `--all-changed` does not see a TU whose included header (or .inc) changed: after a header edit, run it over every TU that has `@et` keys (12-25 lane 1 found 7 such TUs stale on main, ChallengeGoalCamera RISKY; the list: TUs of tools/extab_user_renames.json that still exist, about one minute for all 407).
- `python3 -I tools/helpers/flipcheck.py [--claims titles.txt] [--try]`: NonMatching TUs whose functions are all 100% (skips TUs with inline asm); --try flips each in configure.py, builds, reports, reverts. Also prints `queue.py done` commands for open queue items already at 100%. First run flipped fn_801046C4 (5f96fe9).
- main 7858633 (PR #2906, merged 2026-11-08): ninja tracks tools/extab_user_renames.json / extab_order.json (per-TU slices, restat) and the postprocess scripts. The `rm -rf build/GNLJ82/src` clean step is no longer needed; the first build after pulling rebuilds everything once.

### u8 clamp temp coloring (asm-A, GXChannel_PushChannelColors 0815728c)
If the target clamps into a temp and then `clrlwi`s into the value (`li r0,0xff / srawi r0 / andc r0 / clrlwi r6,r0,24`), write
`int val; ... val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;`. A `u8 val` gives the same instructions but recolors the whole function, and `val &= 0xFF` as its own statement puts the clamp straight into val.
For `a.r = a.g = val` chains, the store evaluated first (the rightmost) reuses the early-loaded index register and the rest reload it: pick the chain order to match.

### TU owns .data with a __vt__9clCGameKP it can't emit (asm-A, clMiyoshiCardCreate, wip/asm-a/miyoshi_tick_data_1insn.patch)
When a switch jump table sits after other .data objects that belong to the TU (tables, __RTTI__12clGameSingle, __vt__9clCGameKP), define them all as plain C data in address order before the function, and add the `.data` split. The compiler's own switch table (`@N`) then lands right after them. A __vt__9clCGameKP the compiler won't emit (undefined key function) can be defined as `void *__vt__11Class[] = {...}` and referenced by its mangled name. The same goes for dtor slots (`__dt__11ClassFv`). The existing extab_user_renames entries map both to the target names. .data came out 100% on the first try.

## KartPreview ctor (autopipe3, 2026-11-08): signs of a real C++ ctor in an "asm + manual extab" fn
- Early return whose `mr r3,this` is hoisted ABOVE the test (`mr r3,r28; ...; lwz r0,..; cmpwi; blt epilog; cmpwi; blt body; b epilog`, test value in r0 not r3) = a real C++ ctor with `if (a < 0 || a >= N) return;`. An extern "C" function returning `p` never hoists it.
- EH actions `0x0A80001A MemoryManager_TimedFree` + `0x8680001C dtor_X` per allocation = `m = new T(...)` inside a ctor whose base has an out-of-line dtor. Model it like PreviewModel.c: `struct Base { void *vptr; Base() { vptr = lbl_base_vt; } ~Base(); };` (rename `__dt__4BaseFv` -> dtor_X), derived ctor stores its own vptr, `#pragma cplusplus on` + `extern "C" {}` around the TU's C functions, map `__nw__FUl`/`__dl__FPv`/`__ct__...` and the new `@N` extab/extabindex in tools/extab_user_renames.json, delete the manual extab. This took __ct__13clCSKartModelFiUc from 59 diff lines to 4 (wip/kartpreview_ctor/).
- In C++ mode, TU-owned `const` objects referenced from other TUs need an `extern const ...;` declaration first (const = internal linkage in C++), or the link fails with undefined lbl_.

### Open pattern: "first access folded, rest through a materialized pointer" (asm-A, 2026-11-08)
DIAGNOSED (mid, 11-08): this is a compiler-local static object reached via the section anchor. See docs/regalloc_patterns.md §13. The fix is to own the pooled section and define real `static const` locals; pointer arithmetic on an extern pool can never produce it.
Seen in at least 4 near-misses: CSPartsHolders fn_8014D038 (rot=base+0xEF4: x via 0xef4(base), y/z via r3),
PCBCheck_RecvLinkData (addi r27,base,0x204; addi r27,r27,0x2c), EffectVfx29_30_Item4SubFlame_Tick
(&keys[i] in r4, keys[i] off r3), KartFx_BoostExhaustRayTick (struct copy `KartFx_BoostExhaustRayTick_data_8041A280[1] = resources->colors`:
first 3 words off r31, last 3 off r3=r31+0x534). Our MWCC always folds every access into displacements.
Not fixed by: pragmas (opt_* / peephole / scheduling / optimization_level), GC/1.0..2.7, auto_inline,
copy/assign ctors on the element type, separate pointer variables. If you crack it, it likely fixes all four.
- (autopipe3, CoinSystem_UpdateAll asm->C) Write float constants as LITERALS (`360.0f`), not as `extern const float lbl_806D7428`: the extern form changes FPR coloring and load order everywhere (140 -> 34 diff lines on a 0xC9C fn). Score drafts with sda21 names normalized: postprocess_sdata2 only maps literals to the right lbl_ once the instruction offsets line up, so raw diffs show wrong names until then. A TU whose switch table sits in a shared .data blob needs `.data start:<table> end:<table+4n>` in splits.txt.

- (R4 11-08, 5eeda5b) Switch compare-tree branch direction: for `cmpwi x,1; beq case1; blt L; b L`
  where ours has `bge` in place of `blt`, the case set is wrong, not the layout. `case 0: break;` gives
  bge; empty cases on the upper side (`case 2: case 3: break;`) give blt with identical code size.

## mwcc-debugger: why a register went where it did (2026-11-09)
`python3 tools/mwccdbg_install.py` once, then `python3 tools/mwccdbg.py <unit> <fn>` (about 10 s, one run at a time: fixed gdb port).
It dumps MWCC's AST / per-pass PCode / colouring order (GC/1.3.2 code is debugged with GC/2.6: identical output checked on dtor_801F8214) and lists, in colouring order, the virtual registers whose register differs from the target, with the first one marked. Colouring goes from the highest vreg number down and picks the lowest free register, so the fix is about vreg NUMBERING (creation order in the backend), not decl order of inlined locals (renamed to @NN temps). Dumps: build/mwccdbg/out/<fn>/.

## leversweep: today's hand levers as triggered rewrites (11-09)

- `python3 tools/leversweep.py fn UNIT FN --show` tries every lever whose trigger fits the objdiff
  diagnosis; `batch --min 90` runs all near misses (174 fns in about 4 minutes); `selftest` replays
  three past landings; `summary` rewrites `docs/sweeps/leversweep/summary.md`.
- Levers work per scope: the function body and every TU inline it calls (3 levels deep).
- Result of the first batch: 1 match (PCBCheck_ProcessLinks, dead-def-split, a5a84ae), about 30
  line-count improvements, of which only 8 raise objdiff %. Fewer diff lines often LOWERS objdiff %.
- Added 19:50: `mul-fuse` (§39, both directions: products through an inline mul helper, or helpers /
  single-use product locals written back so they fuse, plus fp_contract on/off) and `local-array-init`
  (5eca6fc, both directions; only tables defined in the TU, extern tables would need their values).
  Batch over 169 near misses: 0 matches, 1 small objdiff gain (ExplosionTumble_Init).
- Added 21:20: lever `single-expr` (0b362350; local assigned once and read once -> one expression,
  also inside TU inlines) and `leversweep.py detect` (regalloc_patterns 40, detect only): lists near
  misses whose target forms `addi rX, anchor, N` for an N our build never forms, in
  `docs/sweeps/leversweep/anchor_detect.md`. Full rerun after the TU merges (169 fns): 0 matches;
  TaMode_Init 99.63 -> 99.66 landed.
- Not automated (need a decision a regex cannot make): rolled loop + unroll budget (which loop),
  base __vt__9clCGameKP store in the ctor body, avoiding IRO CSE temps, pool-owner TU merges.
- Do not run bare `python3 configure.py`: it regenerates build.ninja with the compiler download
  rule (blocked host). Use `--binutils build/binutils --compilers build/compilers --wrapper build/tools/wibo`.

### tools/merge_tus.py: merging a run of over-split C TUs (2026-11-09, race voice unit)
- `python3 tools/merge_tus.py plan --first ADDR --last ADDR` lists the TUs and flag differences; `apply` writes one source (each TU preprocessed with its own flags, identifiers suffixed `_pN`), and rewrites splits.txt, configure.py, extab_user_renames.json and extab_order.json; `prune-renames` after the first ninja. The docstring has the details.
- merge_tus.py lessons from the Sci2Card 23-TU merge (11-09): (1) the merged Object line needs `extab_padding=b""`, otherwise the extab postprocess never runs and the `_pN` renames are not applied; (2) `prune-renames` must be given an object built BEFORE the renames took effect (it is now safe to run twice); (3) `--pool file.c --pool-sec .rodata:START:END` puts a data2c pool at the top, then fix the object boundaries by hand: every `addi rX,anchor,N` in the target is an object start (§40), so split the data2c blobs there and add the symbols to symbols.txt; (4) tables the functions use with a real type must be defined with that type in the pool (drop the per-section typedef/extern), casts through `&lbl` compile differently; (5) inline asm bodies and each TU's own `#pragma` lines survive the merge now.
- merge_tus.py and C++ (test-menu merge, 11-09): `.c` and `.cpp` TUs can be mixed; each section is wrapped in `#pragma cplusplus on/off`, declarations inside `extern "C" { }` count as top-level, C++ keywords are never suffixed. `--pool-global` keeps data2c's scope instead of making every pool object `static`: use it when most functions name ONE pool object (`lis/addi sym`, must stay a global) and only a few use the anchor; then make just the anchored objects `static` by hand (CardCreate_Page). data2c lists the externs the pool needs on stderr: prepend `void f();` / `extern char lbl[];` lines. A merge does not have to cover the whole original TU: units that own no data section can stay split and reference the pool by extern (13 of 36 merged). Classes with mangled members are not handled (the `_pN` suffix would change the mangled names).
- merge_tus.py, fn_801B7EF8 merge (11-09, 18 units, C/C++ with classes): (1) exceptions / lmw / -O4,s of each section now come from the TU's real compile command, because a lib group can set `-Cpp_exceptions on` for every unit (missing this gave `new` without the exception-safe saved register and dropped extab entries); (2) `prune-renames` also maps mangled names whose class names got the `_pN` suffix (`__ct__16CourseSprite_p17Fiii` -> the TU's old rename of `__ct__12CourseSpriteFiii`), so run it after the first ninja and build again; (3) a .bss pool shared by sections goes at the top, unsuffixed, inside `#pragma cplusplus on` + `extern "C" { }`: a C TU lays .bss out in first-use order, C++ in definition order; sections that declared the objects with their own types get `#define name_pN ((T **)name)`.
- Inline-wrapper lever seen three times in `Sci2Card_BuildRetryReceiptLine`: when the target keeps call results in the "wrong" saved registers or does not coalesce a copy, wrap the call (or a two-arm `if` returning a pointer) in a `static inline` returning the value; the inline result is a frontend temp numbered differently from named locals (414 -> 114 -> 4 diff lines). The last 4 lines (address of the scratch buffer created before the destination address) went away by writing 25 unrolled byte stores as `for (i = 0; i < 25; i++) buf[i] = 'A'; buf[i] = 0;`.
- The 53 race voice TUs (0x801A1798..0x801B70EC) are now `game/voice/RaceVoice.c`. The merged text is preprocessed output: tidy a section only when you work on it, and keep the `_pN` suffix on names that differ between sections.
- After a merge, read the target's `addi rX,anchor,N` offsets to find the real object boundaries of the pool (regalloc_patterns 40) before touching the functions. tools/data2c.py emits the pool objects (now also `.string16` and mixed word/relocation objects).
- Editing symbols.txt triggers a full resplit (more than 2 minutes): run ninja with a long timeout.
- Rebase conflicts in the two extab json files are per-TU keys: take origin/main and re-apply only your TU's key.
- regfix model (11-09 late): three more allocator rules, all local dumps (276) now
  reproduce. (a) r31 reserved as frame pointer (it shows up as a neighbour) = 28
  free GPRs, not 29 (fn_801E4AF4). (b) a function that spills is coloured twice;
  the dumps now hold the LAST pass, and spill temporaries of that pass are never
  the stuck-simplify pick (`regalloc-*-meta.txt`, fn_8018B31C). (c) inline asm that
  names machine registers retains them: fewer free registers, detected from spill
  costs being present (THPDec fn_80299D58). Old dumps: delete
  `build/mwccdbg/out/FN` or rerun diag to regenerate.

### tools/reloc_only_detect.py: near misses that differ only in relocations (11-09)
- `python3 tools/reloc_only_detect.py [--min 90] [--md docs/sweeps/reloc_only.md]` compares our object with the target per function (instruction words with the relocated bits masked). A hit has identical code and only a relocation symbol/addend differs: split the pool symbol in symbols.txt at the listed offsets (6cbe52d8) or fix pool ownership. After 6cbe52d8 the whole project has 0 such functions; rerun after symbols.txt or pool changes.
- §43 (`new T(...)` written as Alloc + ctor call) has no candidate left among the >= 80% near misses (scan of `x = Alloc(..); if (x) ...` in near-miss bodies: CardCreate_Page only, and its diff is the .data anchor, see gave_up). No leversweep lever added.
- leversweep lever `block-local-counter` (regalloc_patterns 46, 11-09): wraps the later loops of a shared function-level counter in `{ int i; for (...) }` (plus per-loop variants and "first counter declared last"). Batch over the >= 85% near misses: fires on 2 functions only (Draw__16clRBShootingStarFv, fn_8018B31C), 0 matches. Draw__16clRBShootingStarFv gets every register (24 -> 4 lines) but objdiff drops to 96.4 because the `li r29,0; mr r31,r29` IV-init copy is still missing (same finding as the gave_up row).
- `python3 tools/fmt_args_detect.py [--all] [--md docs/sweeps/fmt_args.md]` (rule debug-format-arg-count, regalloc_patterns 49): compares the `%` conversions of each varargs call's format string (read from the DOL through the literal, `lbl_X`, or `pool + 0xNN`) with the arguments passed. 11-09: 0 mismatches inside near-miss functions; `--all` lists 26 in matched code (mostly calls whose first `%` string is not the format, plus `"%s retry %d"` with one argument in FileLoader_LoadBin/Open, harmless there).
- fn_801C9288 merged into game/clFlowRound.c (11-09, Matching): a near miss that sits right before its data owner's TU is worth retrying after the owner's compiler/flags were corrected. On GC/1.3.2 as its own TU it was 91.3% and the 11-08 merge draft 89.7%; inside the TU on its real flags (GC/2.6, -inline deferred, defined ahead of Draw under `#pragma defer_codegen off`) the same source gave 96.8%, and the rest was a declaration-order sweep of the three case-block locals (`int anim; param; pos;`, assigned pos, param, anim) plus `opt_common_subs off` for the reloaded offset constant. The callers in the TU kept calling it (no auto-inline).

- merge_tus.py `--suffix-base N` + `--pool-external` (11-09): extend an already merged TU. Run `apply` on the
  new range into a scratch unit with the same pool file, then append its sections to the merged file, join the two
  splits.txt blocks and the two entries in extab_user_renames.json / extab_order.json, drop the scratch Object line,
  build, `prune-renames`, build. Pool tables indexed as `table[i].field` need the real element type at the
  definition (hoist the section's struct above the pool); `(*(T (*)[])&lbl)[i]` over a `void *[]` definition
  gives `addi r0,r3,0 / slwi r3,r4,3` instead of `addi r3,r3,0 / slwi r0,r0,3`.
- Unreferenced string literals in the target's .rodata (debug format strings between two referenced objects): put them in a never-called `static` function at the right source position. MWCC emits the function and its strings, mwld strips the function; keep the strings with an `"@N": "active:lbl_XXXXXXXX"` rename (tools/postprocess_extab_user.py sets the force_active flag in .comment; `scope:global`/`force_active` in symbols.txt gets rewritten away by dtk). `"#align4": ".rodata"` in the same rename block pins a section to 4-byte alignment. Example: src/game/EnmyFaceEffect.cpp.
- Vtable sits between two functions' switch tables in .data (not at the end of the TU's .data): the TU was built with `-inline deferred -RTTI on`, where each __vt__9clCGameKP/RTTI name is emitted with the class's key function. Reverse the function order in the source (deferred emits last-defined first). Example: src/game/EnmyFaceEffect.cpp (clEFacePoly __vt__9clCGameKP, jump tables, clEFacePolyEffect __vt__9clCGameKP). Rule `deferred-__vt__9clCGameKP-key-function-order`.
- A unit whose functions are all 100% but which cannot be flipped: compare exception tables per function with the split object (`objdump -t/-r` on `build/GNLJ82/obj/UNIT.o` vs `build/GNLJ82/src/UNIT.o`, entry size per function). Smaller entries on our side mean missing actions: DELETEPOINTER = the site is a real `new T(args)` (declare a small class whose ctor is renamed to the init function), DESTROYBASE = the class has a base with a dtor, DESTROYLOCAL with no dtor call in the code = the local's class has an empty inline dtor (`ResCtrl` / dtor_80082960); the PC range of that action gives the block scope of the local. A weak dtor whose table entry sits first in the target goes into tools/extab_order.json. Worked example: src/game/DbgMenu.cpp.
- Flip fails with main.dol LONGER than the target: a weak inline copy (`__dt__...` in `objdump -t`, flag `w`) has no rename to the address of the shared copy, so mwld keeps it as a new function. Rename it in tools/extab_user_renames.json (template arguments change the mangled length, e.g. `__dt__21VHolder<10FlowFaderI>Fv`). Flip fails with main.dol SHORTER: an unreferenced object was stripped; a file-scope `const` array is internal in C++ (write `extern const`) and needs `#pragma force_active on/reset`. Examples: DNLensflare.cpp, FAllDisp.cpp (11-09).
- float literals, not `extern const float lbl_806Dxxxx` (FlashFadeOverlay_Draw 99.65 -> 100, 11-09): a constant read
  through an extern is a memory load the optimizer cannot treat as a constant, so its vreg is created and coloured
  differently (14 FPR operand rows here). tools/postprocess_sdata2.py renames the anonymous literal symbols to the
  target's `lbl_` names, so literals need no .sdata2 split. With literals the natural shape matched:
  `u0 = k * (16.0f - u); pu = k * (16.0f + u); u1 = 1.0f - pu;` (a named product local stops the fnmsubs fusion).
- tools/float_literal_sweep.py (11-09): blanket `extern float` -> literal over 56 near misses: 1 better
  (KartMovement_Init 782 -> 739), 0 matches, most slightly worse, because those bodies were shaped around the extern
  loads (named `one`/`scale` locals, split statements). The literal is a precondition, not the fix: on
  FlashFadeOverlay_Draw the plain swap changed nothing (44 diff lines), the match came from rewriting the block in
  its natural form afterwards (statement groups in 6 orders x named/unnamed product, scored with objdiff).
  Use `float_literal_sweep.py UNIT FN` to get the literal text, then reshape by hand. Table: docs/sweeps/float_literal.md.
- `python3 -I tools/flagsweep.py [flags]` recompiles every NonMatching unit with extra compiler flags and lists functions that get closer. 11-09 run with `-inline deferred` over 126 units: no function improves (most get worse), so the EnmyFaceEffect gain (UpdBanana__17clEFacePolyEffectFv 99.81 -> 100) needs the full recipe (deferred + reversed function order + real classes), not the flag alone. Try other flags (`-use_lmw_stmw on`, `-RTTI on`, `-opt ...`) with the same tool.
- merge_tus append pitfalls (last test-menu pages, 11-10): (1) never run `prune-renames` before the merged file compiles: it
  prunes against the stale object and drops every new rename (rebuild them from `nm` + `merge_tus.unsuffix_mangled`, chaining
  through the unsuffixed entry, e.g. `__ct__15ServiceMenu_p34Fi` -> `ServiceMenu_Init`); (2) `__declspec(weak)` gets suffixed
  (`weak_p27`): strip it; (3) a section that switches to `#pragma cplusplus off` half way needs `struct T_pN` in the pool casts.
- The containers in the game are the real Metrowerks MSL C++ (`std::deque`, `Metrowerks::cdeque`, `std::vector`, `std::length_error`); the genuine CW GC 2.5 headers compiled with GC/2.6 reproduce them exactly (7 stuck deque functions at once). Do not hand-write them: `python3 tools/fetch_msl.py`, name mapping and instantiation-order rules in `docs/notes/msl_cpp.md`.
- KartMovement_RotateByYaw 100% (11-10), matrix/vector inline shapes worth porting to other kartmove near misses:
  (1) vector transform: copy the input first and store straight into the vector, one expression per component with the
  translation on the left, `float x = v->x, y = v->y, z = v->z; v->x = m->m[3][0] + (z*m->m[2][0] + (m->m[0][0]*x + y*m->m[1][0]));`
  (named `rx/ry/rz` accumulators with `+=` statements gave 26 FPR vregs off; matrix loads are CSE'd over two inlined
  calls, so every numbering detail shows); (2) Identity = 2-D zero loop + `a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;`;
  (3) Multiply with `Matrix44 product; float *out = (float *)product.m; int j; int index; int i; float value;` and
  `out[index+j] = value` / `index += 4`; (4) `float c, s;` declared before `double radians`; (5) the member update
  (`k->yaw += angle`) before the first inline call.
- leversweep lever `chain-assign-split` (11-10): `a = b = c = K;` as separate statements in both orders. Fired on 7 near
  misses, 2 small gains, 0 matches.
- fn_8019A9BC 98.11 -> 100 (11-10), FPR-only diff with more live floats than volatile registers. Read the target's
  saved registers as "coloured last = lowest number": (1) float literals (constants become shared temps);
  (2) statements whose loads/constants sit in LOW volatile registers were created LATE: `QuatMatrix(&rotation, &q)`
  moved above the block that saves `position` and zeroes the translation (189 -> 104); (3) the nine quaternion
  products are declared in the classic order `xx yy zz xy xz yz wx wy wz` (the fmuls order in the asm is the
  scheduler's, not the source's; the saved/volatile split gives the decl order) (104 -> 43); (4) the value in the
  LAST saved register (`w`, f25) is a function-level named local, not an inline local: `float c = (float)cos(..); q.w = c;`
  in the caller (43 -> 0).
- Empty counted loop that the target keeps (`li r0,12; mtctr; bdnz` with no body, fn_8019C6B4): write it counting DOWN,
  `for (int i = 12; i > 0; i--) {}` (or `i != 12`, `while (n--)`). The `i < 12; i++` form is deleted by IRO, the others
  survive to the backend, which turns them into the bare ctr loop.
- PCBComm_Process 95.8 -> 99.22 (11-10), recipes: (1) `li rX,1; mulli rX,rX,SIZE` (a constant index that was not
  folded) = the statement sits in a one-trip loop whose counter feeds the index with an offset:
  `for (n = 0; n < 1; n++) f(base, n + 1);` (`g[n]` alone folds; `n - 1` gives `li 0; mulli`); (2) `add rP,base,off;
  lwzu rV,FIELD(rP)` = a pointer local that is reassigned to the field address (`sel = base + off; sel = (T *)&sel->field;`),
  a fresh `T **p = &sel->field` folds into `lwzx`; (3) `addi rB,anchor,OBJ; addi r0,off,FIELD; lhzx` = the field offset
  written before the index: `(u8 *)obj + FIELD + i * sizeof(T)`; `obj + (off + FIELD)` folds FIELD into the anchor offset;
  (4) saved registers of locals that live in two blocks: declare them once at function top, before the first
  initialised local (`update`), in the order of the target's registers (r30 first). Tool: scratch `opd.py`-style scoring
  (diff with registers masked) finds the instruction shape first; objdiff score only after the shape is right.
- `leversweep.py fn|batch --pairs N` (11-10, regalloc_patterns 62): after the single-lever pass, 3-way merges the best N
  variants per lever that changed the diff with those of every other lever (non-overlapping edits only) and scores the
  pairs. Results of the 99.x run: docs/sweeps/leversweep_pairs/.
- leversweep lever `void-to-int` (11-10, regalloc_patterns 66): `void f()` -> `int f()` / `unsigned char f()` with no
  return statement (TU prototypes rewritten; a header prototype makes the variant fail, change the header by hand).
  Run over every 99.x near miss + gave_up row with a void definition: 63 void functions fired, 0 better; 17 could not be tested because a header declares them.
- leversweep `--pairs 3` over the 99.x set + gave_up rows (11-10): 134 functions, 514 pair variants, 0 matches; 4
  functions had a pair as their best asm-line score, none of them a better objdiff percentage. Table:
  docs/sweeps/leversweep_pairs/summary.md.

- ExplosionTumble_Init 94.86 -> 97.91 (11-10): the fn_8019A9BC recipe transfers to other kart-movement
  TUs (cos in the caller as a named local, classic product order, NormalizeCopy reading y and x before
  the struct copy). Naming the quaternion components as locals `x, z, y, w` in the matrix inline gave
  the last few points; the tail's saved FPR order (w=f29 in the target) did not move with any
  declaration order.
- PCBComm_Process 99.22 -> 99.31 (11-10): read the target's saved-register sharing to get the colouring
  order (here `off` shares r24 with `accepted`, whose 0 value is dead inside the accept block, so
  `accepted` was coloured before `off`), then move declarations until mwtrace COLOR lines show that
  order. A walking pointer declared as a block local after the other block locals went last as wanted.
  Open: a frontend CSE temp cannot be numbered below a named local with any lever known so far.
- PCBComm_Process 99.31 -> 99.95 (11-10): three small recipes.
  (a) A CSE temp that must colour after a named local: make it a named block local declared right
  after that local, and write every use so that nothing folds: `(u8 *)&arr[0].field + off` gives
  `addi r0,base; add rX,r0,off` + displacement, `(u8 *)arr + K + off` gives `addi r4,base; addi r0,off,K; lhzx`.
  (b) r4/r5 swapped between an address temp and a value used three times: drop the value's named
  local and repeat the expression (the CSE temp colours before the address temp).
  (c) `addi r4,base; mr r3,r4; add r4,r4,n` for memcpy(dst, base + n): `src = base; dst = src; src += n;`.
- `-inline deferred` string order (JointTracks / MapAnim.cpp, 11-10): a `static inline` helper pools its string
  literals where the CALLER is generated; a plain `static` helper that deferred auto-inlining swallows pools them
  at its own source position (it is still compiled; mwld strips the unused copy). Line numbers that DEscend with
  the address (0x1ED, 0x1B1, 0x18E, 0x164) are the sign of a deferred TU: reverse the source order and put the
  helpers between the functions. A TU without `-rostr` puts literals in .data, not .rodata.
- ExplosionTumble_Init 97.91 -> 98.90 (11-10): count asm diff lines, not the objdiff percent, while
  hunting registers: the NormalizeCopy form that makes both expansions register-exact LOWERED the
  percent (97.18) until the other blocks were fixed too. Frontend CSE temps of repeated loads
  (`up.x`, `v.y`, ...) are numbered by STATEMENT order, so permute the statements of a cross product
  (6 orders) before anything else; result locals are propagated and do nothing. Values that overflow
  the volatile FPRs go to saved registers lowest-first, so "w in f29" means w is coloured first of the
  overflowers: an inline return value plus direct `q->x` reads did it.

- 11-10 clNormal3D_SetScale 100: three saved values (table r31, count r30, loop cursor r27) where the cursor
  must OPEN a new saved register. An inline local (frontend temp) is always coloured before the caller's named
  locals, so the cursor took the freed r30. Fix: write the inline's loop out in the function and declare its
  locals as named locals `node; i; table; count; cursor;` (last declared = lowest vreg = coloured last).
  Sweep all declaration orders (120 here, 2 gave 0 diff lines). leversweep inline-to-named-locals could not
  do it (all variants failed to compile in this `.c` + `#pragma cplusplus` TU), so try by hand when it reports compile_fail.

- 11-10 leversweep `inline-to-named-locals` now has a `deep` mode (nested block locals and `for (int i` of the inline
  become named locals; first k at the function front, the rest right before the expanded code, all orders) and no
  longer renames struct members. It reproduces the clNormal3D_SetScale match by itself. Batch over 106 near misses:
  0 matches, clNormal3D_Exec 130 -> 94 lines (by hand 78, 99.47). Hill-climbing the declaration order of ALL
  inline locals written out was worse than writing out only the inline the diag points at.
  Sweep pitfall: check that the variant compiled (grep FAILED), a stale .o gives a constant score.
- 11-10 `tools/oob_read_detect.py` (regalloc_patterns 90 detector): lists .text relocations `symbol+addend` in our
  objects whose addend is past the symbol's size in symbols.txt (a struct/array view laid over a neighbour).
  First run on all near misses: only fn_801A6538, and those were symbols.txt splitting 8-byte OSTime objects and a
  6-byte struct into halves (merged; objdiff % unchanged because it resolves by address). So §90 has no further
  candidates among today's near misses; rerun after new asm -> C conversions (`--md docs/sweeps/oob_read.md`).

## shapediag: what kind of diff is it, when it is not register-only (2026-11-10)

`python3 tools/regfix.py diag UNIT FN` used to stop with "not a register-only
diff". It now prints the output of `tools/shapediag.py` at that point, so one
command gives hints for any near miss. Standalone:

    python3 tools/shapediag.py fn UNIT FN [-v] [--src ALT_SOURCE] [--ours OBJ]
    python3 tools/shapediag.py batch --md docs/reports/shapediag_census.md
    python3 tools/shapediag.py classes | selftest | replay

It needs no compiler model: objdump of both objects, alignment with register
names abstracted, then every differing run is put in a class (about 40:
`order:args`, `order:const`, `order:store`, `order:load`, `order:expr`,
`order:loopstep`, `order:epilogue`, `order:regswap`, `copy:target-extra`,
`copy:direction`, `load:target-reloads`, `address:pool`, `saved-regs`,
`select:*`, `loop:ctr`, `call:inline`, `reloc:symbol`, `stack:offset`, ...)
and each class prints the levers that fixed it before, with the
regalloc_patterns / matching_rules section. `--src FILE` compiles a variant
with the unit's command, so you can ask "what kind of diff does this rewrite
leave" without touching the tree.

- Read the classes top down: structural ones (saved registers, calls, loops,
  pools) are printed first because they usually cause the others.
- `opcode counts, target minus ours` in the header is the quick sign
  (`lfs+3` = a second load set, section 87; `mr+1` = a kept copy, section 76).
- Relocations are compared by where they point (name, or position in the
  object's own section), so an anchor / `@N` on our side is not a diff. A
  `reloc:symbol` row that names a `jumptable_*` for a float load means stale
  `@N` renames in tools/extab_user_renames.json (found and fixed for
  clFlowCourse.cpp this way).
- It is a clue, not a rewriter, and big shuffled blocks (below about 95%)
  produce noise after the first two or three classes.
- New pattern: add a lever line (or a detector) to `CLASSES` in the tool and a
  case to `SELFTESTS` / `REPLAY`; update docs/regfix_coverage.md.
- Census of all current non-matching functions: docs/reports/shapediag_census.md.

### shapediag replay over every recorded fix (2026-11-10)

`python3 tools/shapediag_replay.py run` takes every landed fix that has a
commit (tools/patterns/hits.jsonl + the Codex table in regalloc_patterns.md,
263 cases), extracts the tree just before the fix, compiles the TU with that
tree's own command and asks shapediag what the diff was. `report` rates it
against `EXPECT` (rule -> classes that carry that lever). Result in
docs/reports/shapediag_replay.md, rows in docs/sweeps/shapediag/replay.jsonl:
228 of 263 reproduce; 89 of those are register-only (regfix territory), 139
differ in the instruction sequence. Rated: 82 hit, 4 miss, 15 colouring levers
where shapediag showed another (real, but secondary) class, 3 structural
levers invisible in the code (pool/data merges). The Codex notes were used to
add about 25 lever lines to the classes (inline helper per operand, literal
vs extern for reloaded constants, full switch case domain, `== 1` vs `> 0`).
When a new fix lands with a hits.jsonl row, rerun `run` (restartable) and
check that its row is a hit; if not, add the lever to the class it fired.
Needs history: `git fetch --shallow-since=2026-10-24 origin main`; the
trees take about 10 GB with `--keep`.
- extab vs .text order (2026-12-02): the original game objects were built with debug info (`-sym on`). With it, MWCC puts every function whose body comes from another file (header inline/template functions, and whatever is generated while that file is current, e.g. thunks) into a cloned `.text` section per file (ObjGen_BestSection, `CurFile != AllFiles`), placed after the main file's `.text`. extab and extabindex stay in generation order. mwld keeps each `.text` section in order and the extabindex is address-sorted, so "a weak dtor first/last in extab but elsewhere in .text" is this effect. Fix a TU naturally by adding `"-sym on"` to its extra_cflags, putting header functions in headers and the TU's own functions in the main file in generation order, then deleting its tools/extab_order.json entry (clFloatCntSchedule). Turning `-sym on` on for every TU breaks the DOL (TUs were shaped without it), so do it per TU. `.c` TUs with hand-written `.extab_user` entries still need their declaration.

## Renaming symbols and units (2026-12-03)
- `python3 -I tools/rename_fn.py [--write] OLD=NEW ...` renames a function or data symbol in symbols.txt, src/, include/ and the three tools JSON files that list function names (text edits only). It refuses a name that already exists.
- `python3 -I tools/rename_unit.py [--write] --auto` renames every `fn_<addr>.c(pp)` unit whose function now has a plain name (git mv, configure.py, splits.txt, tools data); give `OLD=NEW` when the unit holds more than one function.
- After either: `rm -rf build/GNLJ82/src`, full build, `cmp` main.dol, then land.sh. Put the evidence for a name in a comment next to the definition.
- `python3 -I tools/hand_merge.py OUT.c PIECE.c ...` joins over-split units as they are (no `_pN` renaming) and rewires splits.txt and configure.py; then fix what the compiler and the main.dol compare report. Seen on acsocket (16 pieces): `#pragma pop` does not restore `#pragma cplusplus on` (use `cplusplus reset`), and a piece that ends with an open `#pragma push` leaks its options into the pieces after it.
- Order of uninitialised globals in the object (amjvs, amcoin, TaPassword, 2026-12-03): one defined before its first use is emitted where it is first used; the ones defined after all their uses (or never used in the TU) come last, in reverse order of definition. amcoin_state.c turned out to be the data of amcoin.c: defining Coin, Event and StrBuf at the end of amcoin.c (after all their uses) gives the target's reverse order, and the two format strings are const globals at the top (12-23). amcoin_tables.c was its .rodata (DefaultConfig, CoinTable) and is merged too; amuart_state.c likewise into amuart.c. A 4-byte gap in .sbss between two pieces (dvdlow_data.c) is the alignment between two real translation units: do not merge across it.
- Game-side merges (debugdraw 4 -> 1, dlistutil 13 -> 5, 2026-12-03): pieces that share a private header merge at once after `hand_merge.py --dedupe`; pieces with different private headers (three copies of the same types under other names in dlistutil) first need those headers unified, so merge per header family and leave the rest for a later pass.
- Per-item merges (lane 3, 2026-12-03, 43 items in src/game/Item_*.c, ItemObject_*.c, TaruItem.c, BombItem*.c, BoomerangItem.c): the pieces declare the same callee with different struct views (`Item *` / `ItemObject *` / `TaruItem *`, `Vec` / `Vec3` / `float *`). A `void *` parameter in the one remaining prototype, or a `(void *)` cast at the call, changes no code. Not so for a struct passed by value in one piece and by address in another: keep the pointer prototype and send the by-value sites through `static inline F_ByValue(..., Vec v) { F(..., &v); }` (TaruItem.c, Item_GunyaGummi.c, Item_Kumo.c, Item_PumpShot.c all matched that way). Watch for a callee left with no prototype after the duplicates are dropped: floats then go out as doubles (`lfd`, TaruItem_Dispatch_25). A table first declared `extern const` and defined further down the same file lands in .data: define it above its first use (BoomerangItem.c). Item_OjamaFrame.c needs a file-wide `#pragma auto_inline off` (the tick would inline the homing step). Rename the pieces' entries in `DATA_ALIGN4_TUS` (configure.py) to the merged unit, or the jump table moves by 4.
- C++ and mixed merges (lane 3, 2026-12-03): extern "C" prototypes that differ only in struct views are "illegal function overloading" in C++; keep one with `void *` parameters, and where a prototype clashes with the definition from another piece, drop the prototype and cast at the call (GabyouItemUpdate.cpp, HomingMarker.cpp). In a unit built with `-inline deferred` the out-of-line functions come out in reverse source order, so pieces that come first in the target go last in the file, reversed (TextRow_* in clCpop.cpp); keep `#include`d .inc files where the owning piece had them, since they place functions and extab. A piece that defines a .rodata table used by a later piece can make that later piece address the table off a section base instead of by symbol: leave the table owner as its own unit (HomingTarget_Update.cpp). C pieces after a `#pragma cplusplus on` piece need `#pragma cplusplus reset`, and a header first included in C mode cannot later be completed as a C++ class (clNormal3D via ItemObjectPool.h): split the group at the first C++ piece, or read the C++ header first, under `#pragma cplusplus on` / `reset` at the top of the merged file, so the C part finds the tag already defined (lane 2, 12-04: ItemObjectManager.c with ItemObject_SpawnWithAlias, nokonoko/NokoNoko.c with NokoNoko_Init). tools/merge_renames.py rebuilds the rename block of a hand merge.
- `-inline deferred` merges (lane 3, 2026-12-04): the inliner runs at the end of the file, so the `#pragma inline_depth` in force there applies to every function; `push`/`pop` around one piece does not scope it. Pieces that need different depths cannot share a unit (DebugDrawMObj.c / MObjBuffer.cpp with `inline_depth(3)` / DListUtil.c stay three units). A C piece merged into a .cpp needs `extern "C"` on its definitions and on the prototypes it uses, or the linker reports the name undefined (ResolveJointByName in Object_AnimBinding.cpp).
- A small function that the merged unit suddenly inlines into a later caller (ClampU8 into ClStream_FadeOut, where the target has a `bl`) was not in the caller's translation unit: cut the merge there (clstream 19 -> SoundHeap.c + ClStream.c, 2026-12-03).

- Pieces of one original file that carry different `mw_version` values are a
  sign that only one of them is right. ambackup had five pieces on the
  library default (GC/1.3.2) and two on GC/1.3; the whole file matches as
  one unit under GC/1.3 (one `*= 2` had to become `<<= 1`, because 1.3 does
  not reduce the multiply). Try each version on all the pieces before
  concluding that the versions mark a TU boundary.
- A helper that the target calls (`bl`) but that sits earlier in the same
  file gets auto-inlined once the pieces are joined. If none of the file's
  small functions are inlined in the target, a file-wide
  `#pragma auto_inline off` is the faithful setting (game/bbox/BBox.c).
- `-inline deferred` emits a file's functions in reverse source order, so a
  group of pieces whose callers inline functions that sit *later* in the
  address order is one deferred-inlining TU written the other way round.
  miyazakiconsole/DbgMenu.cpp (14 pieces) matched as one unit once the
  functions were listed last-address-first and `MenuItem::~MenuItem`,
  `Menu::Clear` and `Menu::~Menu` became ordinary non-inline definitions at
  their place in that order. `ga.py` compares by name and does not see a
  wrong function order: check `powerpc-eabi-nm -n` on the object.
- mobjclass is three deferred-inlining files, not one: AdjustColorMObj.cpp,
  MObjBuffer.cpp and TObjTranslate.cpp. Joined into one unit, 15 of the 17
  functions match, but MObjBuffer needs `inline_depth(3)` and the two tree
  walkers on either side need the default depth; with deferred inlining the
  depth in force at the end of the file applies to every function, so a
  push/pop around part of the file does nothing. A depth conflict like this
  is a TU boundary.
- When C++ pieces are joined, their `tools/extab_user_renames.json` entries
  for inline helpers shared with other files (`DObjGetNext__FP8HSD_DObj` ->
  `DObjGetNext`) have to be carried over to the new unit's path; entries
  that only bridged names between the pieces can go.
- game/mapeffect/WeatherSystem.c is one deferred-inlining file that also
  holds the `SoundMgr_` front-end wrappers (they used to sit in src/sound/).
  Written with the real `ClSound_` signatures, the wrappers match without
  the `MORE_REG_ARGS` forwarding trick, and WeatherSystem_Update matches
  calling them directly (deferred inlining expands them) instead of keeping
  static inline copies. When a piece carries hand-made inline copies of
  functions that live a few hundred bytes away, suspect a deferred TU.
- `-inline deferred` works for C files too; no C++ is needed.
- Pieces of one file that differ only in `-use_lmw_stmw on` are one TU with
  the flag on: MWCC uses stmw/lmw only from a certain number of saved
  registers, so the small functions come out the same either way
  (DrawEffectCallbacks.c, 27 pieces). Try the file-wide flag before
  wrapping pieces in `#pragma push / use_lmw_stmw on / pop`.
- A spawner callback that addresses its children from `self + 0xCC` is using
  the effect's 0x100-byte work area (types/DrawEffect.h): take
  `DrawEffectWork *work = &self->work;` once and index `children[]` from it.
- Effect code passes `Vec` BY VALUE to `Mtx44_TransformVec3`,
  `VfxSlot_SetPositionFromVec`, `VfxSlot_SetRotationXYZFromVec`, `Vec3_Lerp`
  and the ground probes: the `c1 = pos; f(&pos, m, &c1)` named copies in the
  sources are stand-ins for those argument temporaries. MWCC lays the
  temporaries out below every named local, in order of use (first use
  highest). So in one function either every such call is spelled with a named
  copy (declared in order of use, last) or every one is by value; mixing the
  two moves stack slots. Where a file needs both, keep the pointer prototype
  and call the by-value sites through a `static inline f_ByValue(..., Vec v)`
  wrapper: its parameter is allocated like an argument temporary
  (DrawEffectItemFx.c). A proper restoration would make the prototypes
  by-value in DrawEffectAccess.h (44 users).
- `-inline deferred` C++ class files: Jyugemu flags (JyugemuFlag.cpp,
  JyugemuReverseFlag.cpp) follow the MapEffectFA pattern; when a member
  only matches as "wrapper calling an inline member", keep the inline member
  (JyugemuFlag::Update) rather than a C-linkage wrapper.
- The effect code 0x800B53BC..0x800CC130 is one C translation unit (shared
  .rodata block, C struct copies by word; compiled as C++ the same copies go
  through the FPU). Its `.cpp` pieces are C written in C++ syntax: convert
  them with `for (int i ...) {}` -> `{ int i; for (i ...) {} }` (a block per
  loop keeps the register allocation; one shared counter does not), name the
  unnamed parameters, typedef the struct tags, then merge. Done so far:
  DrawEffectKartFx.c (0x800B53BC..0x800B8054), DrawEffectItemFx.c
  (0x800BD1BC..0x800C80C0), DrawEffectCallbacks.c (0x800C80C0..0x800CC130);
  DrawEffectKartFx.c now holds 0x800B53BC..0x800C80C0 (the 19 KartFx*.cpp
  pieces and the former DrawEffectItemFx.c); only DrawEffectCallbacks.c is
  still apart, for the reason below. The float pool of the TU
  (autodata/sdata2_806D51BC.c, sdata2_806D52E0.c: the `lbl_806D5xxx` the
  code names are its literals) can only come home after that join.
- Converting those pieces: C++ `bool` helpers become `int`; `const Vec3 &t =
  f(m, v)` becomes a block-local `Vec t` filled through the by-value wrapper;
  an inline by-value wrapper changes the order arguments are evaluated in
  when the call has more arguments after the struct (Vec3_Lerp: declare it
  by value instead); a named pool constant passed inside a loop gets hoisted
  into a saved FP register where the literal (`0.0f`) is reloaded each time,
  so a piece that needed a non-const `extern float lbl_...` wants the
  literal; FAbs_FloatAsDouble returns float for this TU.
- The tables of that TU that look like named constants are local aggregate
  initialisers (`float periods[4] = { 30, 45, 60, 75 };` inside the case
  that uses it): written that way the copy matches (`lis/addi` and loads
  off that register, where a visible `const` definition gives `lwzu`), and
  locals take their stack slots in order of declaration, block-locals and
  by-value temporaries included. What blocks the last join
  (with DrawEffectCallbacks.c, 2026-12-03): the table of
  DrawEffect_Cb_KartItemTrail_4Phase lies at 0x8032A7D0, before the tables
  of the function in front of it (RalySmokeVariant, 0x8032A7E0), so as a
  local initialiser it lands 0x30 too late, and as a `const` defined above
  it the copy changes. It stays defined in DrawEffectKartFx.c and declared
  non-const `extern` in DrawEffectCallbacks.c until the order MWCC emits
  these tables in is understood (the block 0x8032A430..0x8032A7E0 is not in
  function order either). Also tried: the table inside a `static inline`
  helper defined in front of RalySmokeVariant; the code matches but the
  helper's locals take the lowest stack slots, where the target has the
  table in the highest (0x20), so it is a local of the function itself. The strings 0x8032A890..0x8032A9F8 in
  autodata/rodata_8032A890.c are this TU's joint names
  (Effect_DriftExplosion_Res7A table in .data).
- An autodata unit inside a range to merge: hand_merge.py has no Object
  line for it; paste its definitions into the file at the right place,
  drop its splits.txt entry and its line in autodata/align4.txt, extend the
  file's section range. `X[1] = { {..} }` there is a plain object.

- Hand-called destructors (2026-12-03, lane 1): `Object_DtorWithGXSync(m, 1)`
  and other `X_Dtor(p, 1)` calls on a typed C++ member become `delete m` /
  `if (m) delete m;` byte-identically, once the unit's json has
  `"__dt__10clNormal3DFv": "Object_DtorWithGXSync"` (or the class's own key).
  Type the member first: `delete` on a `void *` compiles silently, frees
  without calling the destructor and breaks the DOL. Keep the explicit call
  where the call site adds a null check the target lacks (clGameBattle).
- A class shared by a factory (mapeffect.cpp, ChallengeDemo_Create.cpp) and
  its own unit goes in types/clXxx.h with forward-declared pointer types;
  inline members that use unit-local types move to `inline X::f()` in the
  unit. A holder template whose out-of-line destructor must stay in another
  header's `-sym on` .text section cannot be swapped for VHolder.h
  (TransitionEffectMembers.h), and a unit that must not see
  clMapEffectParts' inline destructor keeps its local base (clCGameDemoDN).
- `tools/at_label_remap.py snapshot` before an edit, `apply --write` after,
  when the DOL breaks only through @N renumbering; snapshot from a build of
  the unedited tree, or keys get dropped.
  A new type in a shared header renumbers @N in every unit that includes
  it, even units that never use the type (CardCreate_Page.cpp lost its
  RTTI-name relocations that way): snapshot all includers, not only the
  files you edit.
  Renaming functions (tools/rename_fn.py) leaves the labels as they are,
  but `apply` can still renumber keys from the old names (12-25: two extab
  keys in CardCreate_Page.cpp, extab 93 %): when the report drops after
  `apply`, drop its change to tools/extab_user_renames.json.

### Effect callbacks 0x800C80C0..0x800CE4C4 are one file (12-03)

- The 19 pieces after `DrawEffectCallbacks.c` are C on `DrawEffect` now and
  live in that file. `CameraView` got `world` (matrix at 0); use
  `lbl_805DF3D0.world` / `.view` / `.eye` instead of casts.
- `VfxSlot.resource` is a signed char; a `switch` over it that the original
  compiled without `extsb` needs `(unsigned char)` (FourSpark).
- A matrix local declared in a `case` block of the C++ piece (`inverse` in
  KartTrailRes3A) takes its stack slot in order of appearance: hoist it
  between the function-level locals that surround it.

### TU boundaries from the float pool: `tools/float_pool_bounds.py` (12-03)

- CW (GC/1.3.2, checked with a test file) keeps ONE copy of each float or
  double literal per translation unit, shared by all its functions, in order
  of first use (an inline function's literals appear where it is first
  expanded). So a function that loads a value from a new .sdata2 address
  although the same value was already in use at a lower one starts a new TU.
- `python3 -I tools/float_pool_bounds.py [LO HI]` lists these boundaries
  (398 in the game); `--check` lists units of splits.txt that span one
  (docs/reports/float_pool_bounds_check.txt, 50 on 12-03). Before joining
  pieces, run it over the range: never merge across a boundary. Runs between
  two boundaries are candidates only, a TU without literals is invisible.
- False positives: a named const (an array like `{10.0f, 0.0f}` or a
  float defined at file scope) is data, not a pooled literal, so a later
  literal of the same value is not a new TU. BBox.c (0x80189C10),
  clMnYesNoWindow (lbl_806DAB00/08 arrays) and FaceEffect (kGlowOffset at
  0x806DB6E0) are such cases. A repeat of a value first read in an EARLIER
  unit only means that unit's pool is shared: clMnLabel's first function
  FlowFaderF_ctor read clMnBackTask's 0.0f and belonged to clMnBackTask.
- The effect region 0x800B53BC..0x800CE4C4 is SEVEN TUs, not one: boundaries
  at 0x800C27D4, 0x800C4C30, 0x800C64A8, 0x800C9BE8, 0x800CABEC, 0x800CC1DC.
  0x800C64A8..0x800C9BE8 is one TU across 0x800C80C0, where the two files
  DrawEffectKartFx.c and DrawEffectCallbacks.c meet today.
  Both files are being cut again at the real boundaries.

### Effect region cut at its seven TUs (12-03)

- Files (address order): DrawEffectKartFx.c 0x800B53BC, DrawEffectSmokeFx.c
  0x800C27D4, DrawEffectHitFx.c 0x800C4C30, DrawEffectItemFx.c 0x800C64A8,
  DrawEffectBurstFx.c 0x800C9BE8, DrawEffectCallbacks.c 0x800CABEC,
  DrawEffectCoinFx.c 0x800CC1DC (ends 0x800CE4C4).
- These TUs were compiled with `-inline deferred`: their .rodata runs
  AGAINST the function order (see the deferred tip above). That was the
  "table order" that blocked the join at 0x800C80C0: with the functions
  last-first and the flag, the 4Phase period table is a plain local
  initialiser and comes out in front of RalySmokeVariant's tables.
  All seven are written that way now (last function first).
- TU0 starts at KartFx_MasterTick (0x800B510C), not 0x800B53BC: its pool
  entries 0x806D51DC.. are that function's.
- Each TU's .sdata2 is [small local initialisers][literal pool], 8-aligned:
  KartFx 0x806D51A0, SmokeFx 0x806D53E0, HitFx 0x806D54A8, ItemFx
  0x806D5550, BurstFx 0x806D5640, Callbacks 0x806D56F8, CoinFx 0x806D5770
  (ends 0x806D5850). Six of them own the whole range now: the constants are
  literals (`tools/pool_literals.py FILE LO HI`) and the compiler lays the
  pool out as in the target, which is the proof that the boundaries are right.
- KartFx owns only 0x806D51A0..0x806D51BC. Its pool starts with eight
  literals (2, 0, 1, 0.1, 5, 3, 0.2, 0.05) that no single function reads in
  that order, in front of the ones of the first function: something was
  compiled before KartFx_MasterTick and is not in the binary (my reading: a
  function at the end of the source that the linker dead-stripped). Writing
  one to place them would be an invented function, so 0x806D51BC..0x806D53E0
  stays in autodata and postprocess_sdata2 names the literals.
- Literal versus named constant, what changed when the pool came home:
  `x != 0.0f` loads the literal first where the target loads x first: write
  `if (x)` (and `if (!x)` for `== 0.0f`); a double local compared with a
  float zero wants the local declared float; `a * 0.5f` after `a += b`
  is `a / 2.0f`.
- Order of the literals inside one expression is NOT left to right:
  `4.5f * (float)sin(k * (90.0f * p))` creates 4.5 before 90 whichever
  side the constant is on. The target had 90 first, which takes two
  statements (`grow = (float)sin(...); scale = 4.5f * grow;`).
- ga.py compiles on its own: build/GNLJ82/src/.../X.o is stale until ninja
  runs. And its small diff counts are not always relocation spelling: check
  with the dol, or filter `@ha/@l` and compare what is left.
- `tools/split_unit.py UNIT... --at ADDR=NEW.c` cuts units at function
  addresses (shared declarations copied and pruned, splits.txt and
  configure.py updated). Check afterwards: small data that a part owns out
  of line (.sdata2 local initialisers) gets the whole span and must be
  set by hand; a part made from two files can have clashing prototypes.
- `tools/reverse_fns.py FILE` rewrites a unit last function first with
  prototypes in front; add "-inline deferred" to its Object line.
- Some local initialisers (the one in KartTwoPlaneRing_Tick at 0x806D5640,
  `joints` at 0x806D51B4) land in .sdata2 in front of the TU's
  literal pool, not in .rodata.
- Do NOT `autodata.py drop` + `gen` a unit to shrink it: gen writes the
  objects again from the declarations and loses every type someone gave
  them by hand (TwinYaws, the TestMenu JointTable...). Cut the definitions
  out of the file by hand (or with split_unit.chunks, as 56d53cd57's repair
  did), rename the file when its start moves, and edit splits.txt and
  autodata/align4.txt.
- `float_pool_bounds.py --groups` (docs/reports/float_pool_groups.txt): units
  that read the SAME pool entry are one TU, with everything between them.
  83 runs, 479 units on 12-03. This is proof, not a hint, so it is the work
  list for joining pieces; `--check` (units that span a boundary) is the
  list for cutting. Entries read from both sides of a boundary are left
  out: named constants, or code borrowing another TU's literal.

## Math library TU: game/MathLib.c, 0x800D2D24..0x800D6568 (2026-12-03)
- 41 single-function units (Vec3_*, Mtx44_*, Matrix4*, Vec2, Rand_Range*) shared one float pool (0x806D5920..0x806D5960), so they are one TU. Their mixed `mw_version` settings (1.3, 1.3.2, 2.0, 2.6, 2.7) were approximations: the whole TU compiles with **GC/2.0** and `-Cpp_exceptions on`, no pragma. When pieces of one TU needed different compilers, try every compiler on the merged file (`tools/pragmasweep.py fn UNIT FN` on a few functions shows the common one quickly).
- **Pointer to const changes scheduling under GC/2.0**: with `const float *source` the loads are hoisted over the stores (`lfs f1; lfs f0; stfs f1; ...`), with `float *source` each copy stays `lfs f0; stfs f0`. Matrix4_Copy and the matrix parameter of Mtx44_GetZAxisScale are not const. Suspect this before reaching for `#pragma scheduling off`.
- Merge recipe used: rename every piece's static/inline helpers to `NAME__<piece>` first (pieces carry different helpers under one name), join, compile, then collapse helpers whose bodies are identical. Type clashes between the pieces' private prototypes: keep the first prototype and cast at the few call sites.

## Sprite effect TU: game/DrawEffectSpriteFx.c, 0x800B0654..0x800B4C28 (2026-12-03)
- 29 units (VfxSpritePopup .. DebrisArray) read one float pool and one .rodata anchor, so they are one TU: GC/1.3.2, reversed source + `-inline deferred`, like its seven neighbours. It owns .rodata 0x80328EB8..0x80329908 and .sdata2 0x806D5018..0x806D5168. KartFootEffect.c stays apart: its .rodata lies after this TU's although its code is later too.
- The .rodata order gives the source order away: under deferred, a local aggregate initialiser is emitted where its function is parsed, a file-level table where it is defined. Two functions copying from ONE initialiser (0x803292E0, the voice-line ids) means one inline function with the local table, called from both (NameSprites_Select).
- To move tables into local initialisers one at a time, first put every remaining file-level table right before the function it belongs to, in address order; then each conversion keeps the section order.
- Still file-level and read through struct views of the section anchor: the ribbon, carrot-render, shard and twin-render tables. The first 255 words (0x80328EB8) are a table nothing in the TU reads, the same size as the one at the head of DrawEffectKartFx's .rodata: probably a `static const` table from a shared header.
- By-value struct arguments: the pieces disagreed on prototypes (pointer in some, struct by value in others). A block-scope prototype may differ from the file-scope one (`{ extern void F(void *, Vec, Vec, float); F(...); }`), and gives the native by-value call. An inline wrapper that takes the struct by value loads a float argument too early, and a call through a cast function pointer becomes an indirect call.
- Pieces with constructors or `new` keep `#pragma cplusplus on` / `reset` around the function; class headers are included inside such a region at the top so the classes have their members everywhere.
- Literal pitfalls met here: `-lbl_X` must not become a negative literal (the target negates at run time: `edge = 50.0f; ... < -edge`, or `n = 0.02f; n = -n;`); a constant used several times in one block and kept in a register wants a local (`zero = 0.0f; h = 0.02f;`); `x / 64.0f` instead of `x * 0.015625f` changes operand order; an expression written out in the loop (`dims[0] / 2.0f / 64.0f * (sx / 2.0f)`) let the compiler hoist it with the target's register order where named locals did not; `a += 1.0f` loads the member first, `a = a + 1.0f` the literal.
- `x | 0xFFFFFFFFFFFFFF00LL` truncated to int gives `li r0,-0x100; or` under GC/1.3.2 (the piece had used GC/2.6 for that).
- tools/pool_literals.py does not understand `extern "C" const float a, b;` lists: remove those by hand.

## Sprite slot TU: game/SpriteSlot.c, 0x800D6568..0x800D748C (2026-12-03)
- 19 units share the 0.0f/1.0f pool at 0x806D5960; the whole file compiles with GC/2.0 (the pieces had mixed versions).
- `0.0f + x` written with a literal is folded away, while the target keeps the `fadds`. The addition comes from an inline function called with 0.0f (`SpriteSlot_SelectRow(self, 0, 0.0f)`): an inlined parameter is not folded. A piece that used an `extern` float for a pooled zero in an addition is a hint for such an inline.
- A `static` helper that every caller inlines still gets an out-of-line copy unless it is `static inline`. The function-by-function comparison does not notice an extra function, only the dol comparison does.
- The source uses plain literals (0.0f, 1.0f, "jobj.h", "jobj" with `-rostr`, which puts strings of up to 8 bytes in .sdata2), but the TU does not own its .sdata2 0x806D5960..0x806D5978 yet: the compiler pools 1.0f before 0.0f, the game has 0.0f first. tools/postprocess_sdata2.py turns the literals into references to the autodata objects, so the build still matches.
- What was learned about pool order (all of GC/1.3.2..2.7 agree): entries are numbered in the order functions are emitted and, inside a function, in source order of the expression, not in the order of the final loads (`g(o, x, 0, 1.0f, 0.0f, 0.0f)` loads f3 before f2 and still pools 1.0f first). Literals of inline functions count where they are expanded; an unused inline, a dead initialiser, default arguments and locals holding the constant change nothing; `static const float` objects are folded to literals, non-static ones are emitted and folded as well. With `-inline deferred` the order follows emission (reverse source) too. So the first emitted function that uses a float decides, and here that is SpriteSlot_SetAnimFrameAndApplyScale with 1.0f first. The likely explanation is a function emitted before it and stripped by the linker; that cannot be restored without inventing one, so the pool stays in autodata.
- Trap while testing: `ninja -t commands` keeps the old flags until configure runs again (b.sh), so a flag edited in configure.py is not in the command line yet.

## 2D draw TU: game/misc3d/Draw2D.cpp, 0x80167744..0x80169978 (2026-12-03)
- 24 units (Time_GetClockDigit .. Draw2D_Sprite) share the pool at 0x806D89E8; the whole file is GC/2.0 (three pieces already were; under GC/1.3.2 `0xFFFFFF00 | (unsigned char)x` does not give `li -0x100; rlwimi`).
- Include order matters after a merge: game/FlowScene.h defines TEXTMANAGER_EXTERN_DTOR before it includes TextManager.h, which made every text function call the destructor. The class headers come first.
- The `__rlwimi(-0x100, a, 0, 24, 31)` intrinsic in five text functions was a stand-in for the inline `PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha)` that the RGBA functions already used. Draw2D_TimeRGBA's private copy of the digit function is Time_GetClockDigit inlined.
- Open: the TU's .rodata is 0x8036A390..0x8036C8B0 (Draw2D_TimeRGBA addresses its table from the base 0x8036A390) and runs against the function order, so the original was compiled with deferred inlining and the zeroed 256-character buffers are local initialisers. Zero blocks nothing refers to lie between them (0x100 after Draw2D_TextF0's, 0x200 after Draw2D_TextF0RGBA's, 0x200/0x600/0x200/0x6A8 after the wide ones): most likely buffers of text functions the linker removed. Until those can be written the block stays in autodata, and the float pool too (its order, 640/480 first, does not follow the emitted functions either).

## Steering board TU: game/StrPcbDevice.c, 0x80036E7C..0x80038778 (2026-12-03)
- 7 units (StrPcb_Tick .. StrPcb_Lifetime_nm1) are one TU: GC/2.0, `-inline deferred` (source written last function first), `-sym on`, `-rostr`. It owns .sdata2 0x806D23D8..0x806D2420: floats, the two int-to-float doubles and the strings "" and "E20" come out in the game's order from plain literals.
- The pieces had needed GC/1.3, GC/2.6 and three flag sets between them; one compiler fits all once the file is whole.
- `~StrPcbBuffer` is inline in the class. StrPcb_Shutdown expands it, and the out-of-line copy the constructor's exception table needs (dtor_8003871C) lands after the TU's own text with `-sym on` (without it, right after the constructor).
- `~Stopwatch() {}` is inline too and this TU emits a weak copy named dtor_8002F978; the linker keeps the first copy in link order (the one at 0x8002F978) and drops this one. So functions that are emitted and then dropped do exist in this game: a lead for the pools whose order starts with a constant no surviving function uses first (Sprite slot TU, 2D draw TU).
- game/StrPcb.c (dtor_80036E40, right before this TU) is a different, older unit with a misleading name; it was left alone.

## Draw utility TU: 0x80181790..0x801869C8, now three units (2026-12-04)
- The 15 units DebugDraw .. LUT_Sin12Bit share one float pool and are one TU compiled with `-inline deferred` (GC/1.3.2): every function matches in one reversed file except JObjTree_SetMObjBuffers. It is kept as game/miyazakishare/DebugDrawMObj.c (4 units), game/mobjclass/MObjBuffer.cpp (unchanged) and game/miyazakishare/DListUtil.c (10 units) until that function is solved.
- JObjTree_SetMObjBuffers expands itself three levels deep in the game, while its two sister walkers (JObjTree_SetAdjustColorAlpha, JObjTree_TranslateTObjs) go five deep. MObjBuffer.cpp gets that with `#pragma inline_depth(3)`, which cannot be used in the whole TU: with deferred inlining the value at the end of the file applies to every function (a value set inside `#pragma push`/`pop` has no effect at all). Tried without success: global depths 2 and 4..8, one to three inline wrapper levels on each of the three call sites, early-return forms of the three functions, a wrapper around the allocation. The real source must make this chain cost more than it does as written now.
- Reversing a merged file whose pieces were already deferred: those pieces are written last function first already, so reversing the whole file flips them the wrong way. The function-by-function comparison pairs by name and does not notice; compare the symbol order of the built object with the target's.
- Type views unified on the way: DListVec is Vec3, BoundsVec is DListVec, DListPObj is HSD_PObj, DListVtxEntry and DListAttrEntry are VtxAttrEntry. The three private dlist headers still carry three copies of the same inline helpers (CmdSize, ReadPosition, MatrixDirty, SetupMatrix) under different names: a later clean-up.
- DObjGetNext/DObjGetMObj are non-static inline functions whose out-of-line copies these units emit weak; the linker keeps the copies at 0x801869C8.

## Object collision TU: game/clObjCollChecker.cpp, 0x80207E3C..0x80209330 (2026-12-04)
- 6 units (CollisionTest .. CollisionObject), all GC/2.6 with `-use_lmw_stmw on`, are one file that owns .sdata2 0x806DABA8..0x806DABC8 from plain literals (0.0f, the 0.5 and 3.0 of the inlined sqrt, 1.0f, -1.0f).
- Two pieces had their own Col_Support; the one that reads the type through the `Col_GetType` accessor fits every caller.

## Item roulette child sprite TU: game/ItemSelectChildSprite.cpp, 0x8023DCEC..0x8023EF38 (2026-12-04)
- 5 units (Draw, Methods, Update, Dtor, Ctor) are one file in text order with `-use_lmw_stmw on` for the whole file (two pieces had it, the other three do not save enough registers to care). It owns .sdata2 0x806DBDA8..0x806DBDC8.
- A function that calls a function template is not emitted where it is written: its code comes out later (here right before the next function with a destructor call), so the merged object had ApplyLayout after the four small methods. `SetPartPos` is now two plain overloads and the order is the source order. When the symbol order of a merged C++ file is off by one function, look for a template first.
- Pool lead that paid off: the pool is 1.0, 2.0, 0.0, 0.8, ... but no surviving function uses 2.0 before 0.0. The overlay on/off block of `Update` (2.0, 1.0, 0.0) is a plain `static` function written between ApplyLayout and OnItemDecided. The compiler expands it in Update, still emits the stand-alone copy at its source position (which numbers the 2.0), and the linker drops the copy. `inline` and `static inline` forms do not number the literal there. Try this for other pools that start with a value used "too late".

## Jump distance game TU: game/clCGameDN.cpp, 0x80210A50..0x80213D58 (2026-12-04)
- The four JumpDistanceMode units (PredictLanding, UpdateGameplay, HandlePhysics, InitTimerDisplay) were GC/1.3.2 pieces around the GC/2.6 `-inline deferred` class file. All four compile to the same code with the class file's flags, so the whole range is one TU: source order is TimerDisplay constructor, clCGameDN constructor .. Draw, HandlePhysics, UpdateGameplay, PredictLanding, and the text is that reversed. To test a piece under another unit's flags take the compiler command of that unit (`ninja -t commands build/GNLJ82/src/<other>.o`) and compile the piece with it.
- It owns the whole pool .sdata2 0x806DAD68..0x806DAE18 from literals (autodata sdata2_806DAD70.c is gone). Two things were needed. PredictLanding keeps its 50.0f in a local `const float off`, the bare literal swaps two registers. And AddDistance is a plain `static` function written after UpdateGameplay with the unit on `-inline deferred,auto` (was `deferred,noauto`): the compiler expands it at both calls, still emits the stand-alone copy between PredictLanding and UpdateGameplay, and that copy numbers the sqrt doubles, 3.6f and 100.0f before UpdateGameplay's own 6.0f and 0.8f. Same lead as the roulette child sprite TU: a pool value that comes "too early" belongs to an emitted-then-dropped static function.
- The `@NNN` keys of this file in tools/extab_user_renames.json name anonymous strings that autodata pointer tables reference (sdata_806D0398.c). Any edit that adds or removes a literal or string before them renumbers them: recompile the file alone and read the new numbers with `objdump -t | grep " O "` (match by section and offset).
- Type views unified: PredictLanding uses clCGameDN (its `marker` was the intro camera's pos/vel), the movement copy is the file's KartMovement with the few members the simulation reads, CarObject gained `move` at 0x28.

## Item box TU: game/clItemBox.cpp, 0x8005D954..0x8005F5CC (2026-12-04)
- 11 units (the debris responder, the four step functions, ResetTimer/IsPickedUp) plus the DebrisResponder destructor unit in front of them joined the `-inline deferred` class file. Everything compiles to the same code with GC/2.6 (SpawnDebris needed it, nothing else minds), so the unit is GC/2.6 now. Source order is the old class file followed by the pieces last function first.
- It owns .sdata2 0x806D29A8..0x806D2A10 from plain literals with no extra work (autodata file renamed sdata2_806D2A10.c).
- `clItemBox_IsPickedUp` returns `bool`: as C++ an `int` return of `state == 3` adds an 8-bit extract, the C piece did not have it.
- `"@NNN": "global:@etb_80007BBC"` in the rename file is the third extab entry of the old class file; after the merge it is the entry at extab offset 0x70 (find it with `objdump -t` on the object compiled alone, the extab symbols are the `.hidden @NNN` rows of size 8).

## Battle next-race scene TU: game/clCSSceneNextRaceBT.cpp, 0x802253EC..0x80226640 (2026-12-04)
- The `_nm1` (constructor) and `_tail` (Destroy, Create, NetJoinPopup) units are appended in text order; the unit owns .sdata2 0x806DB358..0x806DB3D0 (autodata cut into sdata2_806DAE20.c and sdata2_806DB3D0.c). clCSSceneNextRaceBTTimer.cpp (the static initializer behind it) stays its own unit, see docs/open_work.md.
- Third pool solved by dropped static functions: 480, 240, 130 sit before NetJoinPopup::Update's values and the 250 of the constructor after them. The dimmer box and the title box of the constructor are `static SpriteBox *MakeDim(ResCtrl *rc)` and `MakeTitle(ResCtrl *rc)` written before Update; the middle box (the one at 250) is built in the constructor itself.
- A first attempt with one helper for all three boxes matched code and pool but left one byte wrong in extab: the unused upper half of a pc-range entry (`0018 0058` in the target) is not padding that `extab clean` rewrites, it follows how the function was expanded (0x18 without helper and with the two helpers, 0 or 7 with the single helper). A one-byte extab difference after a merge means the inline structure is still not the original one.
- When cutting an autodata file in two, the second half needs the `#include` lines and those `extern` declarations of the first half that its own definitions use.

## Rival face TUs: game/EnmyFaceEffect.cpp and game/EName3D.cpp (2026-12-04)
- EnemyFace_exact5.cpp (clEFacePoly::Trigger, 0x8022BF2C) is the last function of EnmyFaceEffect.cpp's source (deferred, so first in the text). It is written like the file's Draw, as `extern "C" void Trigger__12clEFaceModelFi(FaceDrawModel *self, int arg)`: the file's own FaceDrawModel view and types/clEnemyFace.h's clEFaceModel cannot be included together yet (Vec3c, KartRender are defined twice). Unifying those views is open.
- EnmyFaceEffect's pool (0x806DB5E0..0x806DB680) is not owned. With every label replaced by its literal the object has the right set of values in the wrong order: the target numbers 10, -30, -0.25, 0.75, 0.025 right after FaceDrawModel_Draw's values and 0.04, 0.0333 before 8.0, the plain build has them later. Lead: dropped static helpers again (see the three TUs above), probably the per-item set-up blocks of clEFacePolyEffect::Start/Update.
- EName3D.cpp, FaceRing_Reset.c and ENo3D.cpp are one deferred GC/2.6 TU (0x802300CC..0x80230644): source order is clENo3D (ctor, dtor, SetPos, Draw, Reset), then clEName3D. It owns .sdata2 0x806DB680..0x806DB6DC. What was the label `lbl_806DB6B8` (-35.0) is the first element of a two-float `static const` table (-35, -51) that sits in .sdata2 because it is 8 bytes; the 8-byte character names of the name tables are there for the same reason (-rostr). An unreferenced float right after a referenced one in the pool is a hint for such a small table.
- The empty function at 0x80230400 is `clENo3D::Update` (once `Reset__8FaceRingFv`, when clEnemyFace.cpp called it through a FaceRing stand-in).
- clMnSystem01Battle, clMnSystem01Single, clMnSystem01 and clMnSystem were one TU (joined into clMnSystem.cpp 2026-12-18, lane 2), with the autodata pieces in front of them (the clEzTopInterface/clSceneInterface names, RTTI records and hierarchy). Clues: Single used Battle's class-name string, three of them were in DATA_ALIGN4_TUS (their .data started mid-TU), and the four .rodata pieces are contiguous from the 8-aligned 0x803C3508. Source order is the reverse of .text (deferred): clMnSystem, clMnSystem01, Single, Battle. Single had been matched without `-inline deferred,noauto`; with its functions reversed it builds the same under the TU's flags. `tools`-free check of a join: compile the joined file raw and map every data symbol to the target symbol at (section start + offset); here all of them landed on the right address first time.
- clCardErrCheck.cpp is MnCardSys.cpp (the `__FILE__` string of its two DebugPrintf calls, autodata rodata_803BFEF8.c). Its .rodata starts there, 8-aligned: "MnCardSys.cpp", "clYTaskManager<clMnTaskInterface>", "clCardErrCheck"; since 12-24 (lane 2) the unit owns it: the file name is a literal in both calls, the inline clMnTaskManager constructor makes the compiler emit the template's weak table and RTTI, and the linker drops both (another unit's copy is kept) but not the name in the target; the build keeps the name with `"@N": "active:lbl_803BFF08"` in tools/extab_user_renames.json, the same as an unreferenced literal. `#align4` is gone.
- HudFlow.cpp / HudResultFlow.cpp / HudAlternate.cpp (clResultType00/01/02, tools/extab_order.json entries; tried 2026-12-18, lane 2): with `-sym on` and `Destroy() { delete this; }` inline in the class header, HudFlow's extab comes out in the target order without the entry, but the non-virtual-base destructor thunk `@8@__dt__14clResultType00Fv` stays in the file's own .text, so it lands in front of Destroy instead of behind it (one extabindex word off by 8). Something must make the thunk come from the header too.
- KartAlertPanel.cpp (2026-12-18, lane 2): `base + 0x50C/0x524/0x534` from 0x803F0AD8 was the compiler's pooled .rodata base. The unit now owns .rodata 0x803F0AD8..0x803F1020 (speed table + three zeros, the 26 character-name literals of the two name tables, a Vec2[4] offset table, a 12-byte "no name" NameBuf, "clRubStar", "Super Star End/Start"), .data 0x804EF0C8..0x804EF140 and .sdata2 0x806DC0A8..0x806DC0F8, with `-rostr -inline deferred` and the functions reversed: that is what puts the RTTI name "clRubStar" in front of Refresh's strings (the class name is made when the first function, the constructor, is read; the literals when each function is generated). "Super Star Restart" and "Stop" joined 12-22 (Restart is a plain static StarRestart() defined after OnItem, see "Static helpers place their literals" below). Left in autodata/rodata_803F1048.c (force_active in config.yml, nothing reads them): "clCounterInterface"/"clFloatCounter" are not emitted (the original's clFloatCounter probably had its table emitted here).
- HUD and flow units taking their pools (2026-12-18, lane 2): RacePopups, SpeedHud, TitleNameHudUpdate, HudManager, ItemViewer, KartChoiceFinish, CoinMilage, clCSOrgKartModel own their .sdata2 now (floats as literals, short strings as literals under -rostr). Two things to watch: a pool whose int-to-float double sits after an odd number of floats needs `"#preserve_comment": "1"` once the unit has `global:` renames (RacePopups, TitleNameHudUpdate: without it the double is packed 4 bytes early); and `x * 0.125f` creates 0.125 before the 8.0f of `(t - 8.0f)`, where the target has 8.0 first: write `/ 8.0f` and let the compiler make the reciprocal (FlowPanel_Update). The 17 words at 0x806DC178 are HudManager's part masks (g_hudPartMask0..16, game/HudPartMask.h). clCSOrgKartModel needed `-rostr` (the character names are 6..8-byte literals in .sdata2) and `t = animTime; t += 1.0f` for the old `animTime + lbl` load order.
- FlowPanel.c (2026-12-18, lane 2): now `-inline deferred -rostr` with the regions in reverse; the two panel text tables are `FlowPanelEntry[32]` with Japanese literals and the unit owns .rodata 0x8039ECC8..0x8039FCB0 and the table pair in .sdata. Its pool (.sdata2 0x806DA1A8..0x806DA200, inside the shared autodata sdata2_806DA080.c) is still extern: the target pool runs " ", "", then the constructor's 0.9/-4/-2.3/0.75, then SetPos's 1.0 and the rest in code order, i.e. the constructor's constants are made before any other function's although it is generated last. Not found yet how; the two volatile-Y fakematches (SetPos, Open) are still needed under deferred.
- EnemyFace.cpp (tire sprites) and clEnemyFace.cpp were one TU, built like clEnemyFace with `-RTTI on -rostr -inline deferred` (joined 2026-12-18, lane 2). The clue: clEnemyFace's class-name strings sat at the end of EnemyFace's .rodata, behind the tire-sprite strings, and EnemyFace had a copy of the speed table, EnmyFaceEffect another (so EnmyFaceEffect stays a TU of its own). Under deferred generation the tire functions come last in the source (Load, Release, Queue, Draw), and the compiler's own class names land exactly where the hand-written `lbl_803DA6E0`/`6EC`/`700` were.

## Boot TU: game/BootDispatcher.cpp, 0x8002D7DC..0x8002F9B4 (2026-12-04)
- Frame.c (4 per-frame functions), Game_Shutdown.c and HeapStats.c were pieces of BootDispatcher.cpp: BootDispatcher had `static inline` copies of all five bodies. The real functions now stand in front of it (text order) and BootDispatcher calls them; automatic inlining gives the same code, so the copies are gone.
- Destructor order (dtor_8002F910 = ~BootNotice, dtor_8002F978 = ~BootWait): their exception tables follow BootDispatcher's, their code follows the last function of the file. Two things give that. A declaration between two functions (an `extern "C" { ... }` block is enough) makes GC/2.6 emit the inline instances it still has queued, so the block of declarations behind BootDispatcher must stay there. And with `-sym on` inline functions that come from a header get a `.text` section of their own behind the file's code, so the two classes live in BootDispatcher_classes.h. In the .cpp file itself they are emitted right after BootDispatcher; with no declaration behind BootDispatcher both code and tables go to the end. HeapStatsDtors.h held hand copies of these two destructors; the compiler emits the real ones now.
- An implicit `operator=` (plain struct assignment, here the 4-byte clear colour) makes the compiler emit the function that contains it late, after the following functions. The target copies the colour byte by byte, which is a written member-wise `operator=`: with it Frame_PostDrawOverlay is emitted in place (BootColor in BootDispatcher_private.h).
- The 0x58 bytes at 0x802E9650 that HeapStats owned as a byte array are four strings: DebugLog_LvIdMsg's format and three ("all alloc memory %d[kb]", "max alloc memory %d[kb]", "memory block     %d") that nothing uses, written as `static const char[]` like the file's other strings.
- (12-04 later: the 0.0f is BackupBuffer_InitAsTexture's, see "Boot TU, second part" at the end.) Pool 0x806D2290..0x806D22C0 is this file's and is not owned yet. With literals and `-rostr` the object gives "" , 1e6f, the tick double, 1/60, 1.0f, "%02d" (a plain literal lands in the right place only with `-rostr`), 1/1024, the signed double: everything except a 0.0f at 0x806D22A0 between the double and 1/60. It must come from BootDispatcher's own body or from Frame_Begin/Game_Shutdown, in code that leaves no instruction. Tried without effect (the literal is not pooled): an unused local, a dead first assignment, an unused float parameter of an inline, a loop-carried elapsed variable. A float member of BootWait set in a constructor pools it but stores it.

## Homing marker TU: game/HomingMarker.cpp, 0x801721B0..0x80173F5C (2026-12-04)
- HomingTarget_Update.cpp (the marker draw, the handle update and the .rodata tables) is the front of HomingMarker.cpp. The file is built with `-pool off`: the three colour tables are defined in the file, yet HomingTargetRef_Update addresses each one by its own symbol. With pooled data (the default) the compiler keeps one base register for the file's .rodata and the function gets a bigger frame (879 differing instructions); as two units this was hidden because the tables were `extern` there.
- A `const` object that is declared `extern`, used, and only then defined goes to .data instead of .rodata, so "define the tables after the function" is not a way to get unpooled access.
- One view of the marker types: the local Marker/MarkerPart of the update piece were SharedRef/RefSub (RefSub.h declares the part setters, the file defines them), and the file's own EffectObj/EffectSlot/SharedEffect (with constructors) replace the three plain headers here.
- It owns .sdata2 0x806D8D90..0x806D8E28. The last 4 bytes (0 after 6.0f) are alignment padding in front of the next TU, not a value: autodata had it as a 2-float table. The next autodata file (sdata2_806D8E28.c) starts with an 8-aligned object.

## Ending scene TU: game/resultscene/resultscene.cpp, 0x8015BF18..0x8015E928 (2026-12-04)
- clCSSceneEnding_Update.cpp (clCSSceneEnding::Update with the inline constructors of the message and accolade tasks) is the last function of the deferred file's source, so it is appended at the end. It matched under the file's flags at once; clCSSceneEnding_private.h is gone.
- Appending at the end leaves the `@NNN` numbers of anonymous data alone only if no declaration in front changes; here they moved. Remap by compiling the old and the new file and pairing the anonymous symbols per section in offset order.
- The file owns .sdata2 0x806D8650..0x806D8798 from literals. Two literal forms had to be found, both visible as a swapped pair in the pool or a swapped operand: `alpha -= (y - 300.0f) / 32.0f` (not `* 0.03125f`: the compiler makes the reciprocal itself and numbers it after 300) and `(fade += 1.0f) > 30.0f` (not a copy in a local).
- The pool starts with three short strings ("OA", "(WiZ)", "JINCO") that only the staff roll record table points to (g_resultMessageRecords in autodata data_80490080.c; resultscene_init.cpp is that table's static initializer). They are defined as arrays at the top of the file for now. Lead: the record table with its string literals and resultscene_init.cpp belong in this file too; the long names are in the 0x408+ bytes of .rodata that the file still holds as a byte array.
- Like the homing file, the last 4 bytes before the next TU (0 after 0.7f at 0x806D8794) are alignment padding, and the six strings behind it (" ", "%d00円", ...) open the next TU's pool: a pointer table at 0x80368EB4 in that TU's .rodata uses them.
- Three things outside the source decide this unit's link and all had to follow the merge: tools/extab_order.json lists the unit's extab order (the new first function goes in front; dropping the `@etb_` label renames is fine, they do not order anything); the unit stays in EXTAB_ALIGN4_TUS; and once the pool is owned the rename entry needs `"#preserve_comment": "1"`, because the rename step reorders the symbol table and a double literal otherwise loses its 8-byte alignment record (mwld then packs it right behind the float in front: every later pool value moves by 4).

## Face rank display TU: game/KartChoice.cpp (was KartChoiceRequest.cpp, 0x8023B7E4..0x8023C394; KartChoiceSelect.cpp joined in front 12-04) (2026-12-04)
- KartChoiceChildDraw.cpp (ChoiceChild_Draw) and KartChoiceChildDtor.cpp (clFaceRank ctor/dtor) are the front of the deferred clFRnkDisp file's source: clFaceRank constructor, destructor, ChoiceChild_Draw, then clFRnkDisp. Under the file's flags (`-inline deferred,noauto -RTTI on -rostr`) code, .rodata, .data and .sdata all come out in target order, and the weak `__vt__16clCDispInterface` between the two vtables is dropped at link.
- It owns .sdata2 0x806DB980..0x806DB9A8 from plain literals (autodata cut into sdata2_806DB6E0.c and sdata2_806DB9A8.c). The 0.2/0.9 pair in front (0x806DB970..) is KartChoiceSelect.cpp's, 0.5/255/30 behind is clGameOver's (KartChoiceFinish.cpp).

## Sprite handle TU: game/SpriteHandle.cpp, 0x8011D890..0x801223E8 (2026-12-04)

- Resource_LoadTexUV.c, ResourceSlot.c, SpriteHandlePool.c and SpriteHandle.cpp are one file (one float pool from 0x806D6D88). All of it builds under GC/2.6 with `-lang=c -Cpp_exceptions on -sym on`; the "GC/1.3.2 units" only looked that way because ResourceSlot.c lacked `-use_lmw_stmw on` and SpriteHandlePool.c had its own weak copies.
- The hand-written extab of SpriteHandle_CreateEx is gone. It existed because the two former units each had their own copy of the profile accumulator class (ScopedAccum / AccumTimer) and the linker kept the wrong weak destructor. With ONE class, defined in SpriteHandle_lists.inc (so under -sym on its weak destructor lands in that file's section, 0x80122068) and included before the first function that uses it (SpriteHandle_DrawLayer), the compiler's own table is the target's and the destructor's extab comes right after DrawLayer's, as in the target. The unit's tools/extab_order.json entry is gone too. General rule: a hand-written extab that names a weak destructor is a hint that two units holding copies of one class are one TU.
- tools/reorder_extab.py finds the unit by the SET of function names in the object's extabindex. Two entries with the same name (two copies of one destructor after a merge) make the declared order silently not apply; check with `objdump -r` on extabindex for duplicate names.
- ResourceSlot_Load and PreloadResource (solved 12-04, was a marked `auto_inline off` fakematch): target PreloadResource expands itself four levels deep and calls ResourceSlot_Load at each level; as written, Load is light enough to be auto-inlined at level 0, which then leaves depth for only two self levels. Two compiled-out assertions (`((void)0);`, marked ASSUMED) in Load make it too heavy to inline and everything matches, with the two TEX helpers as plain `static` functions. One is not enough; 2 to 32 all work. Inliner pragmas, C++ mode, `inline` keywords and hand-expanding the helpers did not (the last leaves Load 14 lines off). See "Draw utility TU, solved" for the rule.
- The pool 0x806D6D88..0x806D6DD8 is owned (12-04; the 4 zero bytes at 0x806D6DD4 are the padding in front of the 8-aligned next file, game/autodata/sdata2_806D6DD8.c). What the literal order needed: in Resource_LoadTexUV the two `+= 0.5f` stand before `fx = 1.0f / w` (pool starts 0.5, 1.0); in SpriteHandle_CreateEx `iw`/`ih` are declared first and assigned after the `+= 0.5f` lines (same pool order, and the registers of the two constants swap otherwise); in SpriteHandle_UpdateClipFlags the half size is `s->texW / 2.0f` (with `* 0.5f` the constant becomes the first fmadds operand; as an extern float it did not). The former g_glyphClipMinXY / MaxX / MaxY "globals" were the literals 0, 640 and 480 of this pool.

## Draw utility TU, solved: game/miyazakishare/DListUtil.c, 0x80181790..0x801869F8 (2026-12-04)

- This replaces the "three units" notes above (the `-inline deferred` paragraph, the mobjclass paragraph and "Draw utility TU ... now three units"): DebugDrawMObj.c, MObjBuffer.cpp, DListUtil.c, objview/DObjGetNext.c and objview/DObjGetMObj.c are ONE unit with no `inline_depth` pragma and no renames.
- How far a recursive function expands into itself is not only `inline_depth`: the inliner also weighs the statements of the chain it expands, and it counts statements that leave no code. Measured with JObjTree_SetAdjustColorAlpha's shape (tree walker -> per-DObj loop -> leaf): a leaf of up to 6 plain call statements gives 4 fully expanded levels, 8 gives 3, 30 stops the leaf being inlined at all; `;` alone is not counted, but an expression statement such as `x;` or `((void)0);` is. Three `((void)0);` anywhere in the JObjTree_SetMObjBuffers chain (walker, JObj_SetMObjBuffers, MObj_SetBuffer) turn its default expansion into the target's, with the sister walkers untouched.
- `((void)0);` is what a compiled-out `assert()` leaves, so the three functions carry one `MOBJBUF_ASSERT(...)` each, marked ASSUMED in the source (which conditions were asserted cannot be recovered). General rule: when a function expands one level less than a sister of the same shape, try compiled-out assertions before `inline_depth`, wrappers or `auto_inline` pragmas. The same fixed SpriteHandle.cpp's ResourceSlot_Load / PreloadResource. It also replaced `#pragma inline_depth(7)` in nokonoko/BBox_HideAll.c (one assertion each in BBox_HideEntries and BBox_HideAll; the default depth under -inline deferred is deeper than 7, so a function that expands LESS than the default is a candidate).
- KartItem.c (12-04): its unit flag `-inline noauto` is gone; the only function the default inliner pulled in was ItemHandler_Star (into RenderObj_ItemStateMachine). Four compiled-out assertions in ItemHandler_Star keep it out of line; three are not enough.
- `-inline noauto` survey (12-04): EffectSteering.c and clMnTaskInterface.cpp build identically without it (flag dropped). Still needed: BBox.c (BBox_Insert inlines BBox_EnsureChild and the BBox ctor; BBox_Clear inlines DeleteOuter twice but no longer ~BBox / BBox_FreeEntries, so the expansion depth changes too), clFlowEntryBT.cpp (clFlowEntryBT_Update inlines Step; Step needs ten compiled-out assertions to stay out of line, nine are not enough, so the flag stays), clCSScenePlayDemo.cpp (DemoRace_Tick: same calls, one load offset differs; not found yet).
- `#pragma auto_inline off` sweep (12-04): Item_OjamaFrame.c (one assertion in OrbitKart), StarItem.c (one in Item_SpawnHitBurstParticles), ItemEffectBus.c (four in Commit, three are not enough) and StrPcbDevice.c (one in StrPcb_InputTick) lost the pragma. StrPcbDevice.o now also emits a weak `~Stopwatch` copy that the linker drops (main.dol unchanged). clGame.c builds identically with plain `-inline deferred` (was `deferred,noauto`). Kept, with what was measured: AnimState.c (without the pragma the in-class PoolAnimState constructor is no longer inlined into AnimStatePool_Alloc; assertions in AnimState_Init and an explicit `inline` do not change that), ShadowCaster.cpp (needs 32 assertions in each of four functions), clFlowItem.cpp RefillChoice_MoveCursor (8 assertions), clInputJAMMA.cpp / clPCGrass.cpp / clFlowCourseBanner.h `dont_inline` (no assertion count up to 8 restores the caller; clPCGrass needs 32).
- `noauto` sweep (12-04, every game unit with `-inline noauto` or `-inline deferred,noauto`, one at a time, main.dol checked): 33 units build identically without `noauto` and lost it (`deferred,noauto` became `deferred`, a plain `-inline noauto` was dropped). Still needed, each changes main.dol: SceneRoleRender.cpp, clMrrDisp2.cpp, ISESlot.c, clFlowRoulette.cpp, RankLog.cpp, clFlowNamcam.cpp, ReverseChallenge.cpp, clMnCardT01.cpp, clMnPopup.cpp, clMnSystem01Battle.cpp, clMnSystem01.cpp, clMnSystem.cpp, clFlowEntryBT.cpp, clTimeupDisp.cpp, clCTaskManager.cpp, csSceneCoinMilage.cpp, RacePopups.cpp, clCSSceneCardBrowse.cpp, clFlowEntry.cpp, clFlowCard.cpp, clCSSceneCourceAdj.cpp, clCSScenePlayDemo.cpp, resultscene/resultscene_nm1.cpp, kartmove/KartMovement.cpp, bbox/BBox.c. Skipped: clFlow.cpp, clCSSceneAccoladeTA.cpp (claimed).
- DObjGetNext and DObjGetMObj were units of their own right after the group, with `inline` copies and renames in three units. They are ordinary functions defined first in this file (source order DObjGetMObj, DObjGetNext): deferred inlining still inlines them into the walkers and emits them last, in reverse order.

## clNormal3D group 0x80030D48: Object.c now holds clNormal3D.c (2026-12-04)

- game/Object.c and game/clNormal3D.c are joined (0x80030D48..0x80032AAC). Object_CopyFieldsRotPosScale is a real `inline` function again instead of `extern inline` plus a second definition: with Object_CopyFieldsRotPosScale, ObjectTree_BlendOrCopy and ObjectTree_BlendOrCopy_Timed in ONE C++ region, and everything _Timed needs declared in front of the inline function, the weak out-of-line copy is emitted behind _Timed (0x8003267C). In C mode, or with a `#pragma cplusplus on` between the two functions, it comes out in front of _Timed.
- Still four more units in the group (clNormal3D_Exec.cpp, Object_DriveAnimAndSkin.cpp, Normal3DScale.c, Object_AnimBinding.cpp). The blocker is Object_DriveAnimAndSkin, which sits in the middle. Measured 12-04 with clNormal3D_CountJObjs defined in front of it:
  - The all-in-one helper PrepareRotations is not inlined as soon as ANY definition of CountJObjs with a loop is visible (recursive or not, a call to another function instead of the recursion included); a three-line CountJObjs lets it inline. PrepareRotations itself calls CountJObjs out of line in that state, so it is the helper's own inlining that is refused, not its size: `#pragma inline_max_size` 300..4000 changes nothing, compiled-out assertions (the DListUtil.c / SpriteHandle.cpp answer) in CountJObjs, the helper or the function change nothing either (in CountJObjs they only reduce its own 8 self levels), and defining CountJObjs behind the helper does not help.
  - With the CountJObjs call and the allocation written in the function body and the passes in helpers (`SaveAll(self)` / `ResetAll(self)`, each declaring its own index and calling the by-reference helpers), the function has the target's size and is 8 lines off: the clear loop's index is r28, the target has r29, the register the save loop's index uses. One shared index variable, one helper with a `bool`, swapped branches, a count temporary and a helper taking the count as a parameter all stay at 8 or get worse.
- clNormal3D_Exec.cpp is joined to Object.c too (12-04, 0x80030D48..0x800331E0). What it took: ObjectDrivePrivate.h declares clNormal3D_CountJObjs with `void *` like Object.c, and its `#define SCOPEDTIMER_DIVISOR lbl_806D2360` is under `#ifndef` (Object.c includes ScopedTimer.h earlier with the literal). The joined object emits one extra weak `__dt__11ScopedTimerFv` (0xA4, between ObjectTree_BlendOrCopy_Timed and Object_CopyFieldsRotPosScale) because clNormal3D_Exec's exception table names the destructor; the linker keeps the first copy (0x8002CCD8, FlowDispatcher) and drops this one, so main.dol is unchanged. That is how the original must have worked as well: an object whose text is 0xA4 larger than its split is fine when the surplus is a weak duplicate. Renames `@1264`/`@1265` are the Exec extab pair.
- Object_DriveAnimAndSkin, plain form (12-04): the three loops written directly in the function body with one reused `int i` (no helpers, no by-reference index) give the target's `li rI,0; mr rOff,rI` pairs in the clear loop by themselves (the offset is the optimizer's induction variable, not a source variable), but the best of 108 declaration-order / loop-form combinations is 138 lines off. The helper version above (8 lines) stays the closest.
- Object_DriveAnimAndSkin, second round (12-04, 600 more combinations, harness /tmp/w/fk style: CountJObjs in front, call and allocation in the body, passes in one helper `Passes(self, bool fresh)`): the target's clear loop uses r29 (index) and r27 (offset) and skips r28, the save loop's joint register. Declaring `joint, index, offset` in the helper and handing index and offset to the clear loop by reference gives r29/r28 (6 lines off, best so far); a clear loop with its own offset gives r28/r27 (8). Sharing the joint variable with the clear or restore loop, sharing the offset with the save loop (128 or more: the save loop's registers follow the declaration order then), plain indexed clear loops and declaring the variables in the function body (36 or more) are all worse. Nothing found that occupies r28 across the clear loop.
- DListUtil.c owns its pool 0x806D9260..0x806D9298 (12-04): all labels became literals in one pass and the order came out right at once. The two assertion strings "jobj.h" / "jobj" sit in .sdata2 between the floats, which needs `-rostr` on the unit (string literals of 8 bytes or less then go to .sdata2 in order of first use); the same holds for the lbl_806D2348 / lbl_806D2350 strings of the clNormal3D group when its pool gets owned.

## Pool ownership in bulk: tools/own_pool.py (2026-12-04)

- `python3 -I tools/own_pool.py --list` shows the units whose .sdata2 literals are read by no other unit and sit in one run of an autodata file; `--all --skip REGEX` converts them. Per unit: the labels become literals in every file that names them (float, double, float array with constant index, ASCII string; the type is taken from the `extern` in the sources, the autodata type is a guess), the unit is compiled before and after, and it is taken only when every function is byte-identical to the target object, every literal lands on the address the target reads, the pool bytes are the run's bytes and every other section is unchanged. Then the autodata file is cut and splits.txt gets the range. A unit that fails is restored and the reason printed. Landed 12-04: 14 units (f23691856), then 69 more. 12-18: 21 more; ItemBanner.cpp passed the tool but broke the link (its `unsigned char alpha[2] = {0, 0}` initializer is an .sbss2 object that tools/postprocess_sdata2.py folds into the pool only while the unit reads no literals of its own, so .sbss2 grew by 8): after `--all` always check the DOL and drop a unit that shows up in .sbss2. A pool that opens with a table or pointer the code reads as data (not a literal): define that object in the unit, in front of its first function and keeping the `extern`, and run own_pool.py (with `--lo` when strings stand in front): it leaves labels the unit defines alone and resolves pointers in .sdata2 against symbols.txt (clDNBress int[2], FlowDispatcher BUILD-string pointer + "", clFlashViewer "OFF"/"ON" + pointers). CardPrintFlow (8 kana-row pointers) and clMnYesNoWindow/clEnemyFace still fail on literal order. Named string tables: when a file defines each string as `const char lbl_X[] = "..."` and lists them again by address in one table, in the same order and nowhere else, the table can hold the literals (under `-rostr`, which a file with no other code literals can take): the strings land in the same order in front of the table. Done for ResourceTable (4808), ItemModelTables, ItemClassTable, Sprite.cpp, ClSound (BGM .dsp names), NokoNoko. CourseTables too (12-18), once g_langTexts moved up to right after its first two objects, so that its literals come before the challenge rows.
- After a run ALWAYS do a clean build (`rm -rf build/GNLJ82/src`). Incremental builds lied in both directions: ninja compiles units while dtk is still rewriting the target objects, and tools/postprocess_sdata2.py then passes the raw object through (pool not renamed, link shifts) or keeps a stale result. build.ninja also keeps old flags until configure.py runs again, so a trial compile can see a `-rostr` that configure.py no longer has.
- What the runs taught (each one broke the link or the layout once):
  - tools/postprocess_sdata2.py decides from the TARGET object whether a literal stays in the unit; a built object from before the split change gives `undefined: lbl_806Dxxxx` or `multiply-defined`.
  - `"@N": "extern:lbl_806Dxxxx"` entries in tools/extab_user_renames.json turn the unit's own literal back into a reference to the shared pool: the tool drops them for the run it converts.
  - New literals renumber the unit's `@N` objects, and a changed header renumbers every unit that includes it. The tool carries the keys over by (section, offset) for the unit and for every unit ninja's deps list for a rewritten file, and refuses when such a unit's object changes at all.
  - `#define lbl_A lbl_B` (another unit aliasing its label to share a header): the tool refuses; game/objview/clMRAirShip.cpp had two, removed by hand (the header now holds the string literals and the unit has `-rostr`).
  - MWCC gives .sdata2 alignment 8 not only for doubles but also for a `char` array of 8 bytes. An autodata tail that starts at an address that is not a multiple of 8 and holds such an object shifts everything behind it by 4. The same fact is TU evidence: a unit whose pool needs alignment 8 but starts at 4 mod 8 (clNormal3D_Construct.c at 0x806D237C, CObjViewport.c at 0x806D22E4) is not the start of a TU.
  - Padding inside a pool (a float, 4 bytes of padding, a double): mwld closed it for game/TaMode_FrameUpdate.cpp and game/clSpriteViewer.cpp (the double moved down by 4), but not for 8 other units of the same shape in the same build (MemoryManager_TimedFree, CalcSoundDirection, RaceContext, ShadowAreaMgr, clKPThunder, TaPassword, ClStream, snd_math). Not understood. The tool refuses the shape; the two units were put back (their ranges are the small files sdata2_806D4830.c and sdata2_806DA058.c).
  - TaMode_FrameUpdate.cpp with literals but WITHOUT its pool also broke the link (4 zero bytes in front of its third extabindex entry), so its sources went back to the named constants too.
- Reasons of the units left over after the second run (12-04): 33 declare a label as something else (ints, `char[2]` built from numbers, 8-byte doubles declared as two ints), 26 get another literal order, 13 end 4 bytes before an autodata tail that is not certain to be 8-aligned, 8 compile a longer pool than the run, 5 change another section.

Third batch (2026-12-04, 12 units): a pool that ends 4 bytes before an
8-aligned neighbour is now taken when the tail of the autodata file can be
made 8-aligned (`__attribute__((aligned(8)))` on its first object) or when
the next unit owns a pool whose built .sdata2 has alignment 8. `check()` used
to return `PAD8` before comparing the text, so such units reached the build
unchecked: fixed. TornadoEffect_Tick showed that a literal is not always
equal to the extern it replaces: `old + lbl` gave `fadds f0,f31,f0`, `old +
0.1f` (and `0.1f + old`) gave `fadds f0,f0,f31`; a local `float step = 0.1f`
restores the order. The tool rewrites CRLF files with LF.

Units left with "pool bytes differ (order of literals)" (26): the pool is in
generation order, so for these the source order of the functions is not the
original one even though .text matches (ISESlot.c: pool 0.0, 8.0, -1.0, 1.0,
10.0 says ISESlot_FrameUpdate was generated before
ItemSpawner_TimedRemapAndSpawn, whose .text is earlier). The pool is a
second witness of the generation order next to extab. Tried on ISESlot.c
and not the answer: all functions in reverse source order with `-inline
deferred,noauto` gives the same .text and extab and the same pool (1.0,
10.0, 0.0: under deferred the pool follows generation, not parsing). What is
left is the `-sym on` shape of docs/matching_rules.md (an included file
whose .text section exists before its first function is generated).

Literal order solved for cmd.cpp (InputCmdDetect.c, joined with
InputCmdSamples.c): the helpers were `static inline` here, and the pool had
their literals grouped per helper, in an order no arrangement of inline
functions gives (inline expansions put their literals in the caller, in call
order; tried: every definition order, `-inline deferred`, C++, `-sym on`,
every compiler version). They are ordinary `static` functions that `-inline
auto` expands: MWCC still generates each one at its place in the source,
which creates its literals there, and mwld drops the unreferenced copies
(code and extab) from the link. So the pool gives the source order of the
helpers: ClearSamples (0.0), ScanDoubleAccel (0.3, 0.8), ScanAccelAddBrake
(0.7, "cmd.cpp"), ScanAccelAndBrake (0.5), then the three real functions.
Reading a pool this way: a group of literals that belongs to one inlined
helper and sits before its caller's own literals means "plain static
function defined before the caller". Turning every `static inline` of the
other 26 units into `static` without reordering fixed only CreditMgr.c; the
rest need their helpers put in pool order by hand (/tmp scripts are gone:
the loop was sed + `tools/own_pool.py UNIT`).

PathCursor.c the same way: the pool has the two doubles of the square root
between the first function's literals and the -1.0f of the later ones, so the
square root is a plain static function defined after
Path_CountWaypointsAndSnapGround. Not done on purpose: SpriteSlot.c (pool
0.0, 1.0; the first function creates 1.0 first, so a 0.0-only function was
generated before it, and writing one would be inventing it), the item units
(BananaTriple.c and its neighbours are lane 3's). To read a unit, make its
`static inline` helpers plain, compile, and list each function's literals in
symbol order next to the target pool.

Labels that are not floats (the "declared as something else" units): a
small const aggregate in the pool is a block-scope `static const` of the
function (DrawNamCamImage.c: `static const GXColor white = {0xFF, 0xFF,
0xFF, 0xFF};` lands at the pool's first slot). That unit still fails for
another reason worth knowing: `tan(lbl)` with a float label loads a float,
but `tan(0.7853982f)` is folded into a double literal, so a float label
passed to a double parameter cannot simply become a literal.

"compiled pool is longer than the run" often means an over-split unit:
DrawEffectPool.cpp, VfxSlotMgrShutdown.cpp and VfxSlotMgr.cpp each had the
profile timer's 1000000.0f and conversion double, the dol has them once
(0x806D4FDC, 0x806D4FE0), so they are one file; CourseObjectManager_Init.cpp
(the start-up next to the shutdown, same globals) went in with them. The
former units' private types stay under other names (MgrVec, MgrSlot) with
casts at the shared C prototypes.

Two more things the pool order showed (clTPLLoad.cpp, joined with
G2DSprite_GetWrapSize.c, 2026-12-04):
- Under `-sym on` every source file has its own .text section and the main
  file's section is first in the object, whatever is generated first (an
  included file's functions follow even when they are generated earlier).
  This gives "first in .text, generated last" without a helper file; it was
  not needed here in the end.
- Literals that sit in front of the first function's own (640, 480 before
  OverlayView_Setup's 0.0) come from a function generated earlier that the
  linker removed. Under `-inline deferred` that is a definition after the
  last one in the file. Writing it means inventing it, so the unit keeps its
  extern labels; the comment at G2DSprite_GetWrapSize has the details.

`OWN_POOL_PADOK=1` skips the inner-padding rule, which has false positives
(clPlaneHitManager.cpp, CreditMgr.c and TornadoEffect.c link fine;
TaMode_FrameUpdate.cpp and clSpriteViewer.cpp really lose 4 bytes): only the
clean build decides. When a helper becomes a function, extab and extabindex
grow; remap_keys follows their `@N` keys by function.

Fourth batch (12 units): the tool now reads `extern "C"` declarations,
compares every .text section of a `-sym on` object, and remaps numbered
local names (`__arraydtor$66`) like `@N`.

## Joining units mechanically: tools/join_units.py (2026-12-04)

`python3 -I tools/join_units.py game/A.c game/B.c ...` joins units that are
adjacent in .text into the first one: sources concatenated in the order
given, each former unit a block that carries only the settings that differ
from the first unit's command line (`#pragma push`, `exceptions`,
`use_lmw_stmw`, `readonly_strings`, `cplusplus on`, `pop`), split ranges
merged, configure lines removed, rename keys moved. Autodata units that sit
between the units in splits.txt are not arguments: leave them out.

- First use: 12 PcbConn / TCPConn units became `game/PcbConn.c` and matched
  on the first build. What had to be fixed by hand was only what two blocks
  declared differently (a second `struct` for the same timeout, a prototype
  with `int` against `unsigned int`).
- When the joined file does not compile at once the tool leaves
  `tools/extab_user_renames.json` alone; move the keys by hand (the `@N`
  numbers change: list the new object's symbols by section and offset).
- Where to stop a join: evidence for one file is a label read by several of
  the units (here the strings "select", "close", "open", "connect" at
  0x806D31A8..). `TCPConn_LogError`, `TCPConnLeaf.c` and
  `TCPConn_AllocTxBuffer.c` follow in .text but are called by the listener
  units too and share nothing with the connection code, so they were left as
  they are.
- Not done in PcbConn.c: the blocks still each have their own view of the
  connection object, and one block is C++ (`PcbConn::~PcbConn`). The whole
  file is probably one C++ class; unifying it needs the mangled names of all
  its functions in the rename table.
- Signs that two adjacent units were NOT one file (lane 2, 12-24): the
  target's .sdata2 holds the same constant twice, once in each unit's run
  (CardPrinterChecker_States and _Draw both have the int-to-float double
  0x43300000_80000000; one TU pools it once), or a weak function the first
  unit emits sits in front of the second unit's functions
  (`__dt__17clFlowCCInterfaceFv` before FlowCardCheck_hooks.cpp: a unit's
  weak functions follow all of its own text).
- Before a join, check for C stand-ins of C++ (`PMF_CALL`, `__ct__...` /
  `__dt__...` written as C functions, `__ptmf_null`, a view struct with a
  hand-written `operator=`): joined with `--cpp` they compile but change
  their code (struct copies, `cmpwi` for `cmplwi` against character
  literals, return types of prototypes that differ between the old units).
  Such a group needs the C++ rewrite, not a join. A join that keeps C
  blocks in a C++ file (or `#pragma cplusplus on` in a C file) and matches
  is not the original file either.
- Moving `@N` keys of several old units into the joined one: map each old
  key through the old unit's tools/at_label_remap.py snapshot (extab by the
  function the entry covers, data by its bytes) to the joined object's
  numbering; take the snapshots of every old unit before the join.
- A unit that matches with `-inline auto` may match with `-inline noauto`
  too; try that before refusing a join over the flag (the Sci2Card C units
  did).

## RsContinue00.cpp: the continue screen (2026-12-04)

`game/ContinueScene.cpp` is now ContinueScene.cpp + ContinueScene_nm1.cpp +
ContinueScene_tail.cpp + ContinueSceneTimer.cpp (.text 0x8024D764..0x8024E344).
What decided the shape:

- The old units defined `CoinCounter`'s constructor, destructor and `Show`
  twice: `inline` copies in front of the task and the real ones in `_tail`.
  The target has [task functions][CoinCounter::Update, Draw, Show, dtor,
  ctor][__sinit], every CoinCounter call expanded. That is `-inline
  deferred` with the source in the reverse order: CoinCounter methods first
  (ctor, dtor, Show, Draw, Update), then the task (ctor, dtor, Create,
  Finish, Select, Cancel, Confirm). One definition each, same style as
  BattleContinueScene.cpp.
- Under `-inline deferred` the task's own functions would be expanded into
  each other too (Create took the whole constructor). The target does not, so
  `#pragma auto_inline off` stands after the CoinCounter methods. ASSUMED:
  the pragma is the smallest thing that gives this, not something seen.
- The static initializer of `g_continueTimerStart` is the last function of
  the file by itself (no `-sym on`): the definition just goes in the file.
  `__sinit_ContinueSceneTimer_cpp` in symbols.txt became
  `__sinit_ContinueScene_cpp`.
- `extern:` / `global:` renames make llvm-objcopy reorder the symbol table.
  tools/postprocess_extab_user.py puts the linker attributes back by name
  since 12-27 (it was the `"#preserve_comment"` option before). Without that the 8-byte alignment record of the pool double landed on an
  extab entry and mwld put 4 bytes in front of it (dol 0x20 longer, first
  difference inside the unit's extab).
- `tools/fcmp`-style check used before touching the tree: compile the
  candidate to build/own_pool/exp, compare every function with the dol at
  the address symbols.txt gives it (relocated words by opcode only). All
  functions equal means only tables and link order are left.

Not done, with what is known:

- `clRsContinueTask::Update` (ContinueSceneTick.cpp) and `::Draw`
  (ContinueSceneDraw.cpp) belong to the same file; they are still built
  with GC/1.3.2. With GC/2.6 `Draw` is equal already. `Update` with the real
  `counter->Draw()` has the same size and differs only in where the base of
  the unit's .rodata is loaded: the target loads 0x803EFEA0 at function
  entry. That is the compiler's pooled data addressing (one base per section
  and function), so the file's .rodata starts at 0x803EFEA0 and the strings
  must be real literals of this file at the same offsets (+0x768 "Please
  insert", +0x984, +0x998 "more %dcoin(s)", +0x9C0 "GPContinue : %d,
  imamura/RsContinue00.cpp - %d"). The 0x924 bytes in front (float and
  pointer tables, autodata rodata_803EFEA0.c) are then const tables of this
  file or of headers it includes.
- (12-22) Those headers are the same four CardCreditFlow.cpp includes, in
  the same order: speed_curves.h (255 floats), a 3-float zero vector,
  shared_param_table.h (42 ints), popup_tables.h (title anims, then the JP
  and EN texts and tables). Checked value by value against
  lbl_803EFEA0 (258 floats, 70 ints). popup_tables.h also explains the
  .sdata2 head 0x806DBFE0..0x806DC00C: its short texts (" ", "%d00円",
  "作る", "する", "しない", "Please") pooled with readonly strings, read
  by nothing; CardCreditFlow's pool 0x806DBE08 starts with the same six.
  After them come the file's own floats (CoinCounter prompt 244, 450, 400,
  the conversion double, 0, 60, 346, 454, 193). So the pool can only be
  owned by the joined file; the Update jump-table order below still blocks.
- The RTTI names at 0x803F0800 ("clRsContinue00", "clSceneInterface") are
  SceneRoleRender.cpp's .rodata and lie inside that range: SceneRoleRender
  (.text 0x8024CFE8..0x8024D36C, right in front of Draw) is the scene class
  of the same file, and the task class is probably not called
  clRsContinueTask in the original.
- In the target the jump table of Update (0x804EEFBC) is in front of the
  task's vtable; a deferred single file puts it behind (as in
  BattleContinueScene.o). Not explained yet; it blocks joining Update as the
  file is now.

### More joins of 2026-12-04

- `game/acLib.cpp` = acLib.cpp + acLib_nm1.cpp + acLib_tail.cpp
  (join_units.py, nothing to fix).
- `game/RoundResult.cpp` = RoundResult_Delete.c + RoundResult.cpp +
  RoundResult_nm1.cpp. The class's `operator delete` is declared in the
  class and defined first in the file: the out-of-line copy at 0x8024F40C
  and the expansion in RoundResult_Destroy come from the one definition
  (before: a C function in its own unit plus an inline copy in a macro).
- A static initializer that only follows one unit's text is that file's own
  `__sinit`: BattleContinueSceneTimer.cpp and clCSSceneNextRaceBTTimer.cpp
  are folded into their files (define the dynamic const in the file, give
  the unit the `.ctors` and `.sbss` ranges, rename `__sinit_<old>_cpp` in
  symbols.txt). PathFollowerCooldown.cpp is folded into PathFollower.cpp
  (12-04). Left: the clMnCard
  ones (lane 2; CardCreditFlow needs `-sym on`, see docs/open_work.md).

### Batch joins (2026-12-04)

Candidates: units adjacent in .text with the same name stem and the same
flags (list made from splits.txt and configure.py). Each group went through
`tools/join_units.py`, then a compile and a per-function comparison with
the dol; a group stays only when the file compiles as it is and every
function is equal. A callee that is now visible to its caller and was not
expanded in the target shows up as a difference, which is the evidence
against that join. The full build still decides: ZoneList.c +
ZoneList_Attract.cpp passed the function comparison and the dol differed
(text, extab, .rodata, .data of the unit), so it was taken out again. Cause
(2026-12-04): the weak functions of ZoneList.c (~clAreaDataSimple,
clAreaDataSimple::Contains) sit at 0x80123D90, in front of the clAttract
functions; a file's weak functions come after all its own, so the file ends
there and clAttract is the next file. The boundary is real. The function
comparison goes by symbol, so it does not see a function in another place:
check the order of the object's functions too.

Joined: NamCam.c (3 units), CoinEvent.cpp (2), PcbIdToIp.c (2), TaRecord.c
(2), SoundMgr_SE.c (2), CSParts_PlayTrack.c (2), misc3d/Backup_Region.c
(2), misc3d/RainScreen.c (3), PlayerProgress_MarkCourse.c (2),
SpritePairOwner.cpp (2), TaskBuckets.cpp (2). Files named after one
function were renamed to the stem.

Not joined, only because two blocks declare the same thing differently
(fix the declarations, then join): QuadFrame_FromPackedCorners +
FromCornerPtrs, MemoryManager_Alloc + TimedFree + New,
Backup_LoadFromMemoryOrInit + PublishShadowCopy + GetMinutesSinceBoot,
PlayStats_Accumulate + Counters + Session, ZoneVisibilityUpdate +
ZoneVisibility, PcbLink_Destroy + GetInstance, CupRoundTable_Destroy +
GetInstance, SpriteAnimParamBlock + SpriteAnimHandle*. Units built with
`-inline deferred` need the blocks in reverse order, which join_units.py
does not do (ChallengeDemoTornado + Ura, the DrawEffect*Fx units).

After a failed build with renamed or removed units,
build/GNLJ82/config.json is stale: configure.py stops with "Missing
configuration for ..." and trial compiles report "no compile command".
Put the tree back to main and run `bash tools/helpers/b.sh` once.

Lanes for joins since 12-04: thread B below .text 0x801D0000, lane 2 at
0x801D0000 and above plus card / Flow / menu / HUD / text units.

Second batch (same day; the first batch is commit 49b0bc075, whose title
"splits order" is a slip): candidates whose flags differ only in
`-Cpp_exceptions on`, `-use_lmw_stmw on`, `-rostr` (join_units.py writes
the pragmas). Joined: Scene3D.c (GetCameraPos + SetupProjection), MJObj.c
(InitMember + SetColor), SuikaBallObj.c (+ Render), ShadowTree.c (Free +
Clone). SoundMgr_SE.c + PlaySE_Positional + CountActiveSEInstances passed
the function comparison but the joined object had one extab entry and 4
bytes of pool less than the units (whole dol shifted by 0x20): taken out;
the batch check compares section sizes with the split ranges since then. Stopped by declarations that differ between the blocks: Object.c +
Object_DriveAnimAndSkin.cpp, NamCam_PollImage.c + NamCam.c,
InputCmdDetect.c + InputCmdLifetime.cpp, AutoDrivePath_Free + Load,
Backup_Clear* (3), PlayStats_Clear + ShutdownStub + LoadOrInitForBoot,
csAnim.c + csAnim_Reset.c, RainScreen.c + objview/RainScreen_Ctor.cpp.
PathCursor.c + ResetToPath + Free + InitFromPath compiles but the check
has no address for the stripped static `PathCursor_Sqrt` (teach
batchjoin's check about stripped locals, then it probably joins).

Hand-fixed joins (12-04): CourseBgm.c (Free + Load; the two blocks typed
`g_autoDrivePath` differently), Backup_Clear.c (ClearBookkeeping + ClearHiScores
+ ClearAll), PlayStats_Clear.c (+ ShutdownStub + LoadOrInitForBoot),
PlayStats.c (Accumulate + Counters + Session; the `BackupShadow` view of
g_backupData became `(PlayStats *)g_backupData.stats`), NamCam.c (+
GetImageHandle; the callers passed `int *` for its `char **`),
SoundMgr_SE.c (+ PlaySE_Positional + CountActiveSEInstances), PathCursor.c
(+ ResetToPath + Free + InitFromPath).

A unit that has an extab range in splits.txt but no `-Cpp_exceptions on`
(Backup_ClearHiScores, SoundMgr_PlaySE_Positional) got its table some other
way; join_units.py now treats such a block as `exceptions on` and the
compiler makes the entry. That was the cause of the SoundMgr_SE failure
above.

Lane 2 joins at 0x801D0000 and up (12-04): HudManager.cpp (16 units),
PathFollower.cpp (+ cooldown __sinit), PathData.c, clEnemyParam.cpp (7),
CreditHud.cpp (5), PlayerData_GrantItem.c (4), PlayerData.c (6),
PlayerData_LoadFromCard.cpp, CardSession.cpp, DisplayBuffer.c,
FlowPanel.c (+ SetText), clMslDisp.cpp, KartChoice.cpp, CardPrintFlow.cpp
(+ CardPrintConfig's __sinit), and the batch ones (LampTester, EnemyItemTable,
AIItemSlot, PathRule, ModelBank, ItemModelSet, ItemAliasSprite, ItemUnlockGrid,
ItemLocalized, CardChar, RaceDigitList, lobj, texpdag). What came up:

- A `__sinit` ends its file: units after it in .text belong to the next TU
  (PathFollower_Render.. went to PathData.c, SceneRoleTransitions stays out
  of CardPrintFlow.cpp).
- C units inside a C++ file: put their bodies in `extern "C" { }` and check
  each one first with the file's flags (compile both ways, compare .text).
  A leaf function gets no extab entry either way, so a unit without extab
  can still sit in an exceptions-on file (AI_GetItemList).
- A joined unit needs an `extab_padding=` argument whenever any rename in
  tools/extab_user_renames.json applies: only the extab rules run
  postprocess_extab_user.py (`extab_padding=b""` is enough). Without it the
  renames silently do nothing and the link misses `CreditHud_Update` etc.
- A header that defines `const` tables included into a C++ file gives them
  internal linkage: AI_CalcLapSpeedBonus_pool.h now marks the tables other
  files read with POOL_EXTERN.
- Joining shows two views of one object: AIBaseSpeed had its fields as
  max, min against the table { 145, 160 } and GetBaseSpeedMax reading the
  second one; it is { min, max } now. PlayerData 0x19B ("pendingItem" in
  GrantSpecialItems) is the card title.
- Two copies of one inline that compile differently stay as two (PlayerData.c
  RankReached / RankReachedSigned, PlayerData_GrantItem.c Resolve /
  CheckRemapBytes): merging them changed one function.
- Not joined: KartChoiceFinish.cpp (its `-sym on` changes the request code),
  FlowCardCheck.cpp + _hooks (`-sym on` / `-inline deferred,auto` against
  plain), PlayerData_CupRank + AllCupsCleared3rd (GC/1.2.5n only), the
  continue screen (ContinueSceneDraw/Tick + SceneRoleRender: the .rodata pool
  from 0x803EFEA0, see "RsContinue00.cpp" above). The PlayerData units read
  one message pool at 0x8039C718 from 0x801D4DC0 to past 0x801D6DF0, so they
  are probably one file in the original; the GC/1.2.5n unit in the middle
  stops that join for now.

Lane 2, second round (12-04): EnemyItemTableAux.c / PathFollowerAux.c /
EnemyParamAux.c, KartInfoPanel.cpp (5 units, owns its kinds table now),
UISeHelpers.c (+ the three UI_PlaySe units), ItemTables.c (8 item table
accessors), CoinMilage.cpp (CoinBonus, AddCoinsFromExtraStage, CoinReward,
CoinMilestoneTable: imamura/CoinMilage.cpp by its debug string), clCpop.cpp
(+ TextRow_SetAlpha, FlowFaderI_ctor), SpriteGroupCreate.cpp (+ CreateOnce,
IsCardValid, CardSlotFlag), RaceDigitList.cpp (+ RaceFloatListInsert,
RaceDigitPositions), CupRoundTable.c (its getters moved out of
GlyphLookup.c), CollisionFile.cpp, clButtonLamp.cpp (StatusOutput_Update +
PcbLink), TexMgr.cpp (+ TexMgr_ApplyAlign), PlayerData_GrantItem.c
(+ GetCoinMilage, PlayerProgress_MarkCourse). What came up:

- A singleton release/get pair with nothing else is still a unit when its
  pointer sits alone in an 8-byte .sbss slot (the aux singletons); a pair
  after a class's methods ends that class's unit (clButtonLamp,
  CupRoundTable).
- Without `-rostr` a string literal goes to .data; CoinMilage.cpp needed it
  to own its debug string in .rodata.
- Under `-sym on` a function defined in another file (an .inc) gets its own
  .text section after the main file's; with `-inline deferred` the one
  first in the source comes last. clCpop.cpp's out-of-line clIntCounter
  constructor sits in clCpop_counterctor.inc for that.
- configure.py's `_inject_jvs_metrics_ctor_bridge` was gated on the
  CoinReward_fader edge; once that unit was gone, jvsio lost its renames
  and the link failed (undefined g_jvsCmd). It gates on jvsio now.
- Weak inline copies that land in the middle of a joined unit's .text are
  fine: the linker drops them (KartInfoPanel's TextManager dtor).
- Not joined: clMnCardFadeLength (clMnCardT02's inline Finish comes before
  the initializer, so the initializer is a unit of its own),
  clMnCardRenewFadeLength (same shape), TaskBucket_Init (JointTracks),
  FaceIcon_Reset (nothing ties it to EName3D), PlayerData.c into
  PlayerData_GrantItem.c (Construct's typed pool view changes its code).
- After the pause (12-18): clMnCardT0Interface_m2.cpp joined into
  clCardErrCheck.cpp (renames regenerated with tools/extab_renumber.py
  --write; its jumptable/literal keys by hand), RankDispControls_tail.cpp
  renamed clRnkDisp.cpp (it is the whole class). The survey of 0x801D0000
  and up is complete: what is left there is listed above as not joinable.

Backup.c (12-18, lane 2): Backup_LoadFromMemoryOrInit + PublishShadowCopy +
GetMinutesSinceBoot + card_backup (card.c). g_backupData and
g_backupShadowCopy are BackupData now; the publish code reads the packed
`BackupWords` view through `BACKUP_WORDS(obj)` (game/BackupShadowCopy.h).
PublishShadowCopy's `time` store has to go through that view as well, or
&g_backupData is not kept in r14 across OSGetTime. Then TaRecord.c,
Backup_Clear.c, OperationClock.cpp (C in `extern "C"`),
ServiceMode_UpdateScheduleGate.c and Backup_PublishShadowCopy_Inline.c
joined it (0x80074190..0x80075690): .sbss 0x806D1120.. holds
g_backupAvailable, g_backupWriteDelay, g_backupBusy and
g_taLastInsertedRank in one block, and .bss has g_backupData,
g_backupShadowCopy, g_operationClock and g_backupReadDesc in a row, so
the record, its time attack table and the clock are one file. FrameUpdate
(it matches under GC/2.6 as well; GC/1.3.2 was not needed) and
Backup_Shutdown followed. The copy routines read the record through three
views; a cast per access (`*(View *)&g_backupData`) makes FrameUpdate's
inline copy too big to inline and changes the scheduling, so
g_backupData/g_backupShadowCopy are declared in Backup.c as the union
BackupRecord { BackupData d; BackupWords w; FrameBackup f; } and each
routine names its view. GameBoot_Init.cpp (g_backupWriteDelay,
g_backupReadDesc, lbl_806D1118/111C) comes right after and probably belongs
to it too, but it is C++ with a third copy view (BootBackup, with a virtual
member for the 8-byte pair); a `*(BootBackup *)&g_backupData` cast view
changes its stack layout and block copies (257 lines), so it is not joined
yet. PcbIdToIp.c (0x80073F6C..) joined Backup.c: it and GameBoot_Init read
the same string pool lbl_80310DE0. The file's data are probably
autodata/rodata_80310DE0.c (strings), data_803FDF50.c (holds
g_defaultHiScoreNames) and sdata_806CEF68.c (the schedule gate bytes),
which sit right after clMenuInput.cpp's. Tried and not possible as is: csAnim.c +
csAnim_Reset.c. Dropping the separate `CSAnim_Reset` and letting the
compiler's own out-of-line copy of the inline stand puts that copy right
after its first caller (after CSAnim_ResetTrack), the target has it as the
last function of the file after the constructor.

DrawEffect*Fx (7 units, `-inline deferred`, .text 0x800B510C..): seven files,
not one. Each unit's pool has its own copy of the common values (0.0, 1.0,
0.0174533 appear again in SmokeFx, HitFx, ItemFx, BurstFx, Callbacks and
CoinFx); one file would have each value once. KartFx's own pool
(0x806D51BC..0x806D53E0, two autodata files) cannot come home: see "Sprite
effect" notes above ("KartFx owns only 0x806D51A0..0x806D51BC"). Checked
again 2026-12-04: eight literals (2, 0, 1, 0.1, 5, 3, 0.2, 0.05) precede
those of KartFx_MasterTick. Under `-inline deferred` no source construct
puts a literal in front of the first generated function (tried: unused and
used inlines with dead branches, `const float` at file and block scope,
double-to-float folds, local initialisers); only a function generated before
MasterTick does, and none is in the binary. The sequence appears nowhere else
in .sdata2, and KartFootEffect.c (the unit before, not deferred) reads its own
pool at 0x806D5168.

Third batch (2026-12-04): Terrain_FlagsToTypeId.c (+ Terrain_TractionSlip),
AnimState.c (+ AnimState_GetTotalWeight), VfxLaugh.c (VfxLaugh_Tick +
VfxLaughInner_Tick, the inner one now on DrawEffect instead of a private
view), RaceContext.c (RaceContextSlotGet + RaceContext + RaceContextSlot_Dtor:
one `Slot_IsAlive` returning unsigned char serves every caller, the Dtor is
declared with its real `void *` return and cast where the array runtime wants
a destructor), KartPreviewObj.c (+ KartPreview_Draw). join_units.py did not
see configure lines that end in a comment (`#g2`): fixed.

Fourth batch (2026-12-04): EffectState.cpp (+ EffectState_HasContent.c) and
CoinEvent.cpp (+ CoinEvent_PlaySE_0x13.c). join_units.py now takes a C unit
into a C++ first unit (the block goes inside `extern "C" { }`). Not joined:
DbgScene_InitAnimSlotArray.cpp + DbgScene_CopyMatrix3x4Transpose.c (the first
is DbgMenu.cpp's static initializer, the end of that file, so the boundary is
real); nokonoko/BBox_HideAll.c + bbox/BBox.c (inline flags differ).

Lane 1 batch (2026-12-04, .text 0x800A0000..0x80140000): ItemAlias.c (+
ItemObject_NullTick, ItemAliasTable_LookupSlotIndex,
ItemTable_PopulateAliasedSlots), ItemTracker.c (+ ItemObject_GetByteAt0xEC,
WriteVectors, SetByte18c), HandOverItem.c (HandToHandTick + Tick),
ItemObject_Tick.c (+ AwaitInitThenFree), BombItem.c (+
DropAndSpawnExplosionTick), Terrain_FlagsToTypeId.c (+ FlagsToDebugString),
and the Item_Tick_* units into the item file in front of them:
Item_RarryX (+ BikuuriBallBurst), Item_BossGaraga (+ Killer2Shot, Hou2),
Item_BikuuriBall (+ Bero), Item_PumpShot (+ Pump), Item_GunyaGummi (+
EiyoDrink), Item_BikuriHako (+ Magnet, BananaTrain), Item_Kamen (+
MameDrink). What had to be fixed was always the same: a second copy of the
inline ItemObject_TickTimer, prototypes that disagree (float * against Vec
*, float[16] against Mtx44), and the PC-only `_ByValue` wrappers of
Mtx44_TransformVec3 / SpriteSlot_SetTransform: a by-value call written as
explicit copies passed by address gives the same code when the copies are
declared in the order of their stack slots. Item_Tick_Triple.c is not
joined to Item_BikuuriBall.c: its .data does not follow on (autodata gap at
0x80421D64).

Fakematch pragmas after the GC/2.6 default (2026-12-18, lane 1): each
`#pragma` that sits under a fakematch comment was taken out alone and the
dol rebuilt (18 of them: opt_propagation, opt_common_subs,
opt_dead_assignments, opt_lifetimes, opt_loop_invariants, use_lmw_stmw,
auto_inline, ppc_unroll_factor_limit, ppc_unroll_instructions_limit in
clMnPopup, RaceHudResultTA, PCBCheck, CardCreate_Page, clFlowRound,
CardSaveData_Parser, clMnYesNoWindow, clGame, PlayerData_LoadFromCard,
clFlowCourse, clFlowCard, Sprite, KartMovement, amsrv, acsocket x4). Every
one is still needed: the compiler switch did not make any of them
redundant. Skipped: pack, force_active, exceptions off, scheduling 601 and
the two clGame ones already tried. Plain-code retries that also failed:
WarpDashMgr, PowItem, Terrain, RivalRun (notes in their comments), clGame
first-driver store (plain loop over seven slots, with RACE_SLOTS or
g_raceKartSlots, and with `slot = 0` moved: 18 to 22 diff lines, one more
saved register).

Natural-form retries 2026-12-22 (lane 1, GC/2.6 default): clMrrDisp2
projection copy (copy then scale: 12 diff lines in CalcCenter),
csSceneCoinMilage flash cast (plain temporary: register changes),
amnet trace slot (`&g_amNetTrace[n & 7]`: 6 and 15 lines in two
functions), ItemAliasSprite Draw (`DrawPrimarySprite(this)`: 21 lines).
None lands; the comments' explanations hold under GC/2.6 as well.

"Different mw_version" between adjacent units is a hint, not a wall
(2026-12-04): try the whole group with the other compiler before giving up.
- PlayStats.c: PlayStats.c and PlayStats_Clear.c were built with GC/1.3.2,
  PlayStats_CopyStatsBlock.c between them only matches with GC/2.6. The other
  two are byte-identical under GC/2.6 too, so the file is a GC/2.6 file: one
  unit now, 31 functions.
- AssocTree.c (AssocTree_FreeAll + AssocTree + AssocTree_DeallocateNode +
  Allocator_DestroyEntry_Noop, 0x80089834..0x80089C58): same story,
  AssocTree_Init needs GC/2.6 (no GC/1.3.2 source form found: member stores
  come out in another order), the rest does not care.
- cLNormal3DWrap.cpp is byte-identical under GC/2.6 as well and now built with
  it; cLNormal3DWrap_Mgr_GetPeakActiveCount (the function in front of it) is
  its last function in the source (`-inline noauto,deferred`).
- AssocTree: done 12-23 ("cLNormal3DWrap: the node manager holds a real
  std::map" below). Then: The eight functions are the red-black tree of the map in
  clNodeManager<K, V> (include/game/types/clNodeManager.h) and sit right after
  cLNormal3DWrap.cpp, whose manager uses it: almost certainly template
  instances of that file. Restoring the template in the header would let
  cLNormal3DWrap.cpp emit them and AssocTree.c disappear.
- After changing mw_version in configure.py, regenerate build.ninja
  (`python3 configure.py --binutils build/binutils --compilers build/compilers
  --wrapper build/tools/wibo`) before trusting tools/own_pool.py trial
  compiles: they take the command line from ninja.

### One compiler for the game (2026-12-04)

Adjacent units with different `mw_version` could not be joined, and the game
had 66 such boundaries below 0x801D0000. Scan: every game unit compiled with
GC/2.6 instead of its own version and its .text compared with the built
object (scratch script, 8 jobs, about ten minutes). Result: 616 of 627
GC/1.3.2 units identical, also both GC/2.5, both GC/2.7, 3 of 7 GC/2.0 and 1
of 2 GC/1.3 units. The runtime (Runtime.PPCEABI.H) is GC/2.6 as well. So the
five game lib blocks now default to GC/2.6, the per-unit `mw_version="GC/2.6"`
is gone (136 lines) and the clean build is byte-identical.

Units that still need another version (explicit in configure.py). Each is a
place where the source is probably shaped for the wrong compiler:
- GC/1.3.2: JointTracks.cpp, clCamera.c, GameMode_TitleSelect.cpp,
  JumpDistanceMode_CopyKartMovement.c, clTimeupDisp.cpp, clCTaskManager.cpp,
  clCGameKP.cpp, NamCamFlow.cpp, mapobject/mapobject.cpp,
  miyazakishare/DListUtil.c, objview/clWater.cpp
- GC/2.0: STLContainer.cpp, CarBodyDamage.cpp, MathLib.c
- GC/1.3: Cull_SphereInFrustum.cpp; GC/1.2.5n: PlayerData_AllCupsCleared3rd.c
- The explicit GC/2.0 on SpriteSlot.c, StrPcbDevice.c and misc3d/Draw2D.cpp,
  GC/2.5 on PlayerData_RecordRoundClear.c and PtrVector_ConstructFill.cpp,
  GC/2.7 on ZoneList.c and ZoneList_Attract.cpp and GC/1.3 on
  CollisionFile_Load.cpp are gone too: same object under GC/2.6.
The resource / util / sound lib blocks and HSD were not scanned.

Follow-up (2026-12-04, lane 1): JointTracks, clCTaskManager, clCGameKP and
STLContainer gave the same object under GC/2.6 and lost their override. The
other 13 were tried under GC/2.6 (diff lines in the unit): clCamera 12,
mapobject 16, AllCupsCleared3rd 17, JumpDistanceMode_CopyKartMovement 18,
DListUtil 27, MathLib 28, Cull_SphereInFrustum 48, clItemBoxManager 72, clWater
145, GameMode_TitleSelect 154, CarBodyDamage 222, NamCamFlow 306, clTimeupDisp
333. The ones read closely look like real compiler differences, not source
shaped for the wrong compiler, so they keep their version:
- clCamera CObj_LinePath_Step, mapobject clModelGroup ctor, clItemBoxManager
  DoublyLinkedList_EraseRange: the target reloads through the pointer after
  each store or call (`matrix[3]`, `entry->defs`, `*last`); GC/2.6 keeps the
  value in a register. Loop rewrites (`for (; defs[i].type != -1;)`) do not
  change it.
- DListUtil Curve_QuadBezier: GC/2.6 hoists all loads to the top; target is in
  statement order. Reordering the temporaries changes nothing.
- MathLib Matrix4_Multiply: GC/2.6 unrolls the inner loop by 2 with a 30-reg
  prologue; target unrolls by 4 (GC/2.0).
- JumpDistanceMode_CopyKartMovement: the plain `dst->f = src->f;` form is
  close under GC/2.6 but the r0/r5 phase flips at 0x40 and two pairs swap
  (466 lines); the 1.3.2 version with the a/b temporaries stays.
  (12-22: solved. The function is KartMovement's implicit copy
  constructor, generated in clCGameDN.cpp behind its constructor. It needs
  the full member list in KartMovement.h (scalars as their own types,
  vectors and matrices as aggregates, so they copy as words) and CarElem's
  user constructor/destructor so the copy is memberwise, not a block copy.
  TimerDisplay's constructor became `inline` so the two come after
  clCGameDN's constructor in reverse statement order: TimerDisplay, copy.)
  Which member types keep that copy byte-identical (12-23, tried in
  clCGameDN): a Vec3-derived member with only a destructor (MovementVector)
  or with an out-of-line constructor and destructor (CarTrivial written as
  `struct CarTrivial : Vec3 { CarTrivial(); ~CarTrivial(); }`) still copies
  as words; a class with its own float members and a constructor/destructor
  copies them as lfs/stfs (wrong). MovementSettings and MovementState as
  member classes are fine, but MovementSettings' named pad_23 is copied
  too: leave padding unnamed. So KartMovement.h can take the constructor's
  real member classes (carobject_init_private.h) once CarTrivial derives
  from Vec3.
  Solved 12-26: the constructor, the destructor and the copy all come from one
  class. The vectors are Vec3c members (their empty inline destructor is
  dropped everywhere but in the constructor's exception table), and the
  member at 0x1AC is a class DERIVED from Vec3c (MovementOffset: Vec3c plus
  scale and decay) with NO destructor written. The one the compiler makes
  lands in the section of Vec3c.h's functions, where the target has it. A
  destructor written by hand gets a section of its own at the end of the
  object, and a separate wrapper struct (the old MovementState) makes
  ~KartMovement call it.
  Lesson: a 0x3C destructor next to Vec3c's inline functions that belongs to
  no known class is probably the implicit destructor of a class derived from
  Vec3c. With -sym on, the inline functions of each HEADER go to a .text
  section of their own in order of first use; the ones written in the .cpp
  stay behind their first user in the main section.
- PlayerData_AllCupsCleared3rd: 1.2.5n strength-reduced pointer increments.
The large diffs in the others are whole dtors/templates moving (inline and
emission order), not tried further.

Fifth batch (2026-12-04, after the GC/2.6 default): Rand.c (+
RandSeedDebug_SetEnable, ReplayRandCursor), InputMgr.c (InputMgr_GetPlayer +
InputObj_TickAndDispatch.cpp + InputMgr.c), FileLoader_LoadBin.c (+
DVDFile_LoadSync), GlobalTimer.c (+ FreeMediaBuffers, InitGlobalTimer),
TCPConn.c (TCPConn_LogError + TCPConnLeaf + TCPConn_AllocTxBuffer), and
Scene3D.c by hand: CObjProject.c, CObjProjectPoint.c (which #included
CObjProject.c under a macro to get one function of it), CObjUnproject.c,
CObjViewport.c and Scene3D.c each had a private view of the same object; one
file on Scene3DView now, 0x80030010..0x800304E0. The batch script also checks
that every function sits at its target offset in the object.

Sixth batch (2026-12-04):
- clRomAccessors.c takes Archive_GetCurrent.c and clRomDtor.c (the C part,
  then `#pragma cplusplus on` for the accessor that needs the class and the
  destructor).
- model.c (the name its assert gives), 0x8003A22C..0x8003A760:
  clModelM_Construct.c, MObj1.cpp, MObj.cpp, model_jobj_ClassInit.c and
  MJObj.c, one set of types now. Learned on the way: the word an MObj1 keeps
  at 0x20 is a pointer to the owning MJObj's rgba (the code loads it), not
  four colour bytes. MJObj_ColorFloat.c (MJObj_SetColorRGBA_Float, the
  function in front) is NOT part of it: it calls MJObj_SetColorRGBA through a
  prototype with four `unsigned char` parameters (self is loaded first, then
  the four `clrlwi`), while model.c defines the function with `int`
  parameters and clamps them. Two prototypes, so two files; casts at the call
  or a byte-parameter inline both narrow before loading self.
- "Missing configuration for game/X" from configure.py and "no compile
  command" from the trial compile after units were renamed or removed: run
  `ninja build/GNLJ82/config.json` once (dtk split again), then configure.

Seventh batch (2026-12-04). Evidence FOR a join, stronger than names: two
units that read the same unowned .rodata object (a string pool base, or one
string literal) are one file. Scratch scan: for every symbol defined in an
autodata .rodata unit, the units whose objects have a relocation to it.
- NamCam.c now starts at AcError_LogIfError (0x8004895C) and holds
  NamCam_LoadImage and Asset_LoadAndDecompressByType: all of them index the
  pool at NamCam_rodata_802EB4E0 (GET request template at +0, messages after).
- clRom.cpp, 0x80034A3C..0x80035220, from clRomAccessors.c,
  FileLoader_LoadBin.c, clRomOverlay.c, resource/ResourceLoading.c,
  clRomLifecycle.c and FileLoader_Open.cpp. The retry message lbl_802E9800 is
  used by the out-of-line constructor and by its copy inside FileLoader_Open.
  Written as the class: `clRom::clRom`, `clRom::~clRom` once each; the
  compiler expands the constructor into `new clRom(name)` and the destructor
  into the three `delete`s by itself, which the former units imitated with
  inline copies. 15 functions equal at the first try. The `resource` lib
  block in configure.py is gone (its one unit was SetResourceLoadingFlag).
- QuadFrame.cpp: QuadFrame_FromPackedCorners + QuadFrame_FromCornerPtrs. The
  two trivial deleting destructors around it (StrPcb_988.c in front,
  StrPcb.c behind) look like weak destructors that end the file before and
  this one; their classes are not known, so they stay.
- Still open from the scan: CardRW_ErrorDisplay.c + CardCreate_Page.cpp
  share lbl_8030E598. Done 12-18 (lane 2): Flow_TransitionTo joined
  FlowDispatcher.cpp (it compiles the same under `-sym on`), PcbIdToIp ..
  Backup_Shutdown are game/Backup.c (GameBoot_Init.cpp still apart, see
  "Backup.c" above).
- DONE 12-04: the clNormal3D run 0x80030D24..0x80034A3C is
  game/clNormal3D.cpp, see "clNormal3D is one file" below.

Eighth batch (2026-12-04): a C unit followed by the C++ unit of the same
class. Recipe: the joined file is the .cpp; the C part goes inside
`extern "C" { }` unchanged, then the C++ part. What C++ wants changed in the
C part: a cast where a `void *` was assigned to a typed pointer. Plain
`static` helpers stay plain: as C the compiler expanded them and dropped
them, as C++ it also emits them (with exception table entries) in front of
the first function, and the linker strips those copies, so the dol is the
same while the object is longer than the split range (the batch script's
order check reports it: ignore it for this case and let the full build
decide). Making them `static inline` instead changes the literal pool order
(InputCmd.cpp: wrong .sdata2).
- PathManager.cpp = PathManager.c + PathParticipantArray_Dtor.c +
  PathManager_Init.cpp.
- LakituStart.cpp = LakituStart.c + Object_RenderJObjIfWithinRange.c (both
  written on the class now; LakituStartView.h is gone) +
  LakituStartCountdown.cpp. The former "render within range" unit and the
  countdown compare the same variable lbl_806CEDBC.
- InputCmd.cpp (cmd.cpp of the original) = InputCmdDetect.c +
  InputCmdLifetime.cpp + InputCmdLeaf.c.
MemoryManager_Alloc / TimedFree / New are joined too (see "The allocator
file").

ChallengeDemoTornado.cpp + ChallengeDemoUra.cpp are two files, not one:
joined, the object has one `__RTTI__11clJobRunner` / `__RTTI__11clCGameDemo`
and one copy of each pool value, the target has two of each (.sdata 0x48
against 0x38, .sdata2 0x78 against 0x48). Duplicate RTTI objects or pool
values inside a candidate range are the sign of a file boundary; the batch
check's section sizes catch it.

More of 12-04: ZoneVisibility.cpp = ZoneVisibilityUpdate.cpp +
ZoneVisibility.cpp (one prototype of ResolveJointByName too many). Not
joined, with the reason:
- MemoryManager_Alloc + TimedFree + New: joined later the same day, see
  "The allocator file".
- InputCmdDetect.c + InputCmdLifetime.cpp: the first is C, the second
  derives a C++ struct from the C view. The original is one C++ file
  (cmd.cpp); joining means making the whole file C++ and adding the mangled
  names of its functions to the rename table.
- QuadFrame_FromPackedCorners.c + QuadFrame_FromCornerPtrs.c: the second is
  C++ in a .c file and the first calls it with `float *` arguments.

## clNormal3D is one file: game/clNormal3D.cpp (2026-12-04, fable thread)

- Ten units (LinkedNode_GetField10_OrFallback.c, Object.c,
  Object_DriveAnimAndSkin.cpp, Normal3DScale.c, Object_AnimBinding.cpp,
  Normal3DLoad.c, Object_DtorWithGXSync.c, clNormal3D_Construct.c,
  Normal3DFlatten.c, Object_ReleaseAnimResource.c) are one file,
  0x80030D24..0x80034A3C, 52 functions. Proof: with every `extern lbl_`
  written back as a literal (`0.0f`, `"jobj.h"`, `"scale"`, `1e+06f` of
  ScopedTimer, `"rotate"`, `"mtx"`, `-1.0f`, the four long strings and the
  `Quat quat = { 0, 0, 0, 0 }` initialiser) the compiled .sdata2 is the
  target's 0x806D2340..0x806D2380 byte for byte and .rodata is
  0x802E9780..0x802E9800. No unit of the ten could own that pool alone: the
  floats and short strings interleave in function order.
- One set of flags for the whole file (`-Cpp_exceptions on -use_lmw_stmw on
  -rostr`): every per-unit pragma went away except `opt_lifetimes off` around
  clNormal3D_Exec. The per-unit views (clNormal3DTree, ObjectJObjView in this
  file, ObjectRotationView, ColorObject, JointOwner, Normal3DLoadView,
  GXSyncObject, Object, JObjView, AssetRow, PublicRows) are `clNormal3D`,
  `HSD_JObj`, `AnimRow` and the new `AnimRows`; include/game/ObjectDrivePrivate.h
  is gone (its helpers are in the file once).
- clNormal3D_Load takes `int construct` and tests `(unsigned char)construct == 1`:
  the constructor forwards the whole word and Load masks it.
- Object_DriveAnimAndSkin: MWCC does not inline a helper that calls by name a
  recursive function defined earlier in the file (clNormal3D_CountJObjs;
  with a non-recursive body, `dont_inline` or `auto_inline off` around it, or
  the body moved behind, the helper inlines; the whole file without auto
  inlining breaks five other functions). Writing the block in the function
  itself keeps the save loop only when the save part stays a helper, and then
  the clear loop index gets r28 instead of r29 in every arrangement tried
  (about 25). What matches: PrepareRotations unchanged, the call made through
  a local `int (*count)(...) = clNormal3D_CountJObjs;` (same `bl`). Marked
  fakematch in the source.
- tools/join_units.py `--cpp game/Name.cpp`: the joined file gets a new C++
  name, C units go inside `extern "C" { }`. After it run `ninja
  build/GNLJ82/config.json` and the configure command (new unit name), then
  fix what C++ refuses: one prototype per function.
- tools/own_pool.py refuses a pool with alignment padding inside ("mwld
  would close it"); `OWN_POOL_PADOK=1` lets it through, and here the linked
  dol keeps the 4 bytes in front of the double (clean build checked).

## KartItemRender.c and the pool range scan (2026-12-04, fable thread)

- Scan: per unit, the lowest and highest .sdata2 address its target code
  reads; a unit whose lowest address is below what an earlier unit (in .text
  order) reads shares a file with it, or the file is `-inline deferred`.
  It finds interleaved pools that tools/float_pool_bounds.py --groups misses
  (no shared entry needed).
- game/KartItemRender.c = KartItem_FlushRender.c + twelve KartItem_RenderCb_*
  units, 0x80056388..0x80056CB0, `-inline deferred`. Signs: the eight GXColor
  constants 0x806D28A8..0x806D28C8 sit in REVERSE of the .text order of the
  callbacks that read them, and the dispatcher that passes the callbacks on
  is in front of them in .text (behind them in the source, so no forward
  declarations). The constants are function-local `static const GXColor`:
  under deferred they are emitted in source order while the functions are
  generated last to first. A plain local `GXColor c = {...}` copies through
  the stack (8 bytes more per function) and an all-zero one gets no constant.

## Boot TU, second part (2026-12-04, fable thread)

- game/BootDispatcher.cpp now starts at 0x8002D0B0: ServiceButton_Handler,
  SetActiveCamera (Camera.c) and BackupBuffer_InitAsTexture are its first
  three functions. Proof of one file: the 0.0f that BackupBuffer_InitAsTexture
  loads is 0x806D22A0, in the middle of BootDispatcher's pool (the value
  nobody could place); ServiceButton_Handler reads the "MAIN BD ID" strings
  in the middle of the file's .rodata.
- ServiceButton_Handler holds the bodies of Frame_PostDrawOverlay,
  Frame_UpdatePerFrameState and Game_Shutdown, which are defined behind it:
  they are `static inline` bodies in front, and the three functions call them.
- The pool is still not owned. Target order: "" , 1e6f, tick double, 0.0f,
  1/60, 1.0f, "%02d", 1/1024, signed double. The exception tables say the
  functions are generated in .text order (ServiceButton_Handler,
  BackupBuffer_InitAsTexture, the frame functions, BootDispatcher, the two
  header destructors, the rest), so 1e6f and the tick double are pooled
  BEFORE BackupBuffer_InitAsTexture is generated, by something that leaves
  no code and no exception table in front of it; the first surviving user
  is Frame_PostDraw_BackupBuffer (ScopedTimer), behind it.
- Tried and refuted: the frame functions and BootDispatcher as two included
  files (local branch boot-l1-attempt, not pushed). With `-sym on` the
  functions of an included file get a `.text` section of their own behind
  the including file's code, so the frame functions are generated first and
  placed behind: .text order and the whole pool match the target byte for
  byte, but extab comes out in generation order (frame functions first) and
  the target has ServiceButton_Handler's table first. Worth remembering for
  other `-sym on` units: one `.text` section per run of functions from an
  included file, in include order, behind the main file's.
- With literals: `(float)total / 1024.0f` matches HeapStats_DumpForTag,
  `* (1.0f / 1024.0f)` loads the constants in the other order.
- Next idea, not tried: the frame functions as inline members of a class
  (the strings say clLibrary::backupBuffer) with out-of-line wrappers behind
  BackupBuffer_InitAsTexture, and what makes MWCC pool an inline member's
  literals before its first instance.

## The allocator file: game/MemoryManager_Alloc.cpp (2026-12-04, fable thread)

MemoryManager_Alloc.cpp + MemoryManager_TimedFree.cpp + MemoryManager_New.cpp
are one file, 0x8003ADFC..0x8003B2D8, and its five functions are the real
`operator new(size, char *)`, `operator delete[]`, `operator delete`,
`operator new[]` and `operator new` (the unit's rename entry maps the
mangled names to MemoryManager_AllocTagged, MemoryManager_Free,
MemoryManager_TimedFree, AllocArray, Alloc). Flags: `-Cpp_exceptions on
-rostr -inline deferred`; SCOPEDTIMER_OUTOFLINE_DTOR and the named string
objects are gone.

What was learned:
- A destructor is not expanded inline where the compiler knows it is
  recursive. ~ScopedTimer calls `operator delete`, and this file's
  `operator delete` holds a ScopedTimer. Once the body of `operator delete`
  is known, every later function calls the destructor out of line
  (`li r4, -1; bl __dt__11ScopedTimerFv`); `operator delete` itself still
  gets one level expanded. Without -inline deferred only the functions
  after `operator delete` in the file call it; with it all of them do,
  which is the target (new(tag) and delete[] stand in front of delete).
  A unit that defines the real operator needs no out-of-line switch.
- The weak destructor copy in this object has `operator delete` expanded in
  it (0x1DC); the linker keeps the first copy (0x8002CCD8), so that does
  not show.
- Without string pooling, string literals reach .rodata in the order of
  code generation, not of parsing; a function that is not generated leaves
  no strings. With `-str pool` they are packed without alignment (not what
  the game has).
- Pending inline functions are generated right after the function that
  referred to them, last referred first.
- "memory manager no init\n" stands in front of "operator new\n" although
  the tagged operator new (first in the text) only uses the second: a
  function with the first three messages and a ScopedTimer was generated
  in front of it and dropped by the linker (its destructor copy brings
  operator delete's message). It is in the file as
  MemoryManager_AllocMessage, marked ASSUMED.
- .rodata 0x802E9E08..0x802E9EB8 holds six messages of a checking heap that
  no code refers to (dropped functions of this file; with -inline deferred
  they stand at its top). Not reconstructed.
- The messages of the plain operators are swapped in the original: the
  function all `new` expressions call says "operator new[]".
- The rename entry of a unit is only applied when its Object has an
  `extab_padding` argument (that routes it through the rule with the
  postprocess step); without it the link fails with undefined Alloc etc.
- tools/postprocess_extab_user.py no longer patches the extab word of
  MemoryManager_TimedFree: GC/2.6 writes 0x101A0000 by itself (bit 0x0002
  is set for about half of the game's functions, the ones that use floats).

## texPalette.cpp (2026-12-04, fable thread)

TEXBindPaletteEntry.c + TEXPaletteAccessors.c + TEXLoadPalette.cpp are the
game's copy of the SDK's texture palette file, 0x8008E3E0..0x8008E9A0; the
OSPanic of the version check names it "texPalette.cpp". One C++ unit with
`-Cpp_exceptions on -use_lmw_stmw on -rostr` matched at the first compile
(the per-function pragmas were only there because of the split), and its
three strings are literals again (.rodata 0x80312FE8..0x80313044, formerly
autodata). Types are the SDK's: TEXPalette (versionNumber, numDescriptors,
descriptorArray), TEXDescriptor, TEXHeader (0x23 = unpacked), CLUTHeader
(new header). The TPL* views in include/game/types (TPLPalette,
TPLDescriptor; used by the clEnemyFace headers) are the same types and
could be replaced by them. Sign of the join: three neighbouring units whose
strings sit in one autodata block.

## Pool order: what a failed own_pool run means (2026-12-04, fable thread)

`tools/own_pool.py` fails with "pool bytes differ (order of literals)" when
the literals compile to the same code but reach .sdata2 in another order.
`OWN_POOL_KEEP=1` leaves the rewritten source to look at. Findings:
- Float literals are pooled in the order code generation meets them, not
  in source order, and a `?:` is generated before the expression around it
  only when it is a statement of its own. LUT_Trig.c: `bias = (angle > 0)
  ? B : -B; (int)(scale * angle + bias)` pools B, -B, 0, scale; the
  one-expression form `(int)(scale * angle + ((angle > 0.0f) ? B : -B))`
  pools scale, B, -B, 0 (the target) with the same code. A product computed
  in a statement of its own also pools first, but then the multiply-add is
  not contracted.
- `static const float` and `const float` are folded to literals where they
  are read (a non-static one is emitted in addition).
- Under -inline deferred the pool follows generation (reverse source) order
  like the text does; -sym on changes nothing in that.
- ISESlot.c, not solved: the target pool is 0, 8, -1, 1, 10. 0/8/-1 are
  ISESlot_FrameUpdate's and 1/10 ItemSpawner_TimedRemapAndSpawn's, which
  also reads FrameUpdate's 0; so FrameUpdate was generated first, but
  TimedRemapAndSpawn is first in the text and in extab. Reversed source
  with `-inline deferred,noauto -use_lmw_stmw on` matches all 13 functions
  (and is the natural class order: constructor, destructor, Init, ...), but
  pools 1, 10, 0, 8, -1. ISESlot functions in an included file under -sym
  on would give text and pool, not extab.
- A pool that starts with constants the first function of the text only
  meets later (or never): something was generated in front of it and
  dropped by the linker, as in the allocator file. KartEffectFadeTransit.c
  (0.0f first): solved with an ASSUMED dropped function that clears the
  state through the same inline helper Init and Tick use; the helper alone
  does not move the constant (a literal in an inlined body is pooled where
  the inlined statement is generated). Card screens (lane 2, 12-22): five
  units open their pool with 244, 450, 400 in front of the first function's
  constants (clMnCardT01 0x806DA7E4, CardCreditFlow 0x806DBE34,
  ContinueScene 0x806DC00C, BattleContinueScene 0x806DC04C, and
  resultscene_nm1 0x806D87E4 after 1.0/130). Their code reads them only in
  the SpritePairOwner set-up, as BackHandle (244, 450) and FrontHandle
  (400, 450), after FrontPos. resultscene_nm1 also draws the two handle
  sprites 0x1875 at (244, 450) and 0x1874 at (400, 450) with ResCtrl, so
  the dropped code is probably a shared handle-prompt draw that these files
  had and the linker removed. Not reconstructed. CardPrintFlow's 1.0 in
  front of DrawError's 640 is the same kind of case. QuadFrame.cpp has 0.0f and 1.0f in
  front of its first real constant (0.5f) and the square root's doubles
  behind it, so the dropped code used 0 and 1 without a square root; not
  reconstructed. CourseEnvironment.cpp (0.0f first), Camera_Create.cpp,
  EffectSpeedAction_SpeedScale_Dtor.cpp (60 first), PcbListener.c: not
  looked into. The constant of a comparison is pooled after the constants
  of the statement it guards. tools/extab_renumber.py renews a unit's `@N -> @etb_/@eti_`
  keys after its functions were reordered.
- JyugemuFlag.cpp / JyugemuReverseFlag.cpp are two files (each has its own
  "!(jobj->flags & JOBJ_USE_QUATERNION)"; a string twice in a candidate
  range is a file boundary under -str reuse). Both own their strings and
  pools now. In the reverse flag a literal as the second operand of `+`
  comes out as `fadds f0, const, x`; the target's `fadds f0, x, const`
  needs the constant in a local (`float step = 0.012f; phase + step`).
  A local `Vec3 scale = { 0.75f, 0.75f, 0.75f };` declared at the point of
  use replaces the union copy from a named .rodata object.
- tools/own_pool_manual.py UNIT LO HI: the carve step of own_pool.py for a
  unit whose literals were restored by hand (checks the compiled .sdata2
  against the target run first).
- DrawNamCamImage.c: the white GXColor at the head of the pool is a
  function-local `static const GXColor` (emitted where it is defined, in
  front of the function's literals; a local initialiser copies at the
  declaration, too early). `tan(0.7853982f)` folds the argument to a double
  constant; the target keeps the float, which a local variable gives
  (`halfFovy = 0.7853982f; tan(halfFovy)`); an inline tanf() still folds.
- extlib.cpp owns 0x806D2FB8..0x806D2FC8 only. In front of it stand a
  `const unsigned char` 1 (read by texPalette.cpp) and a `const` int 1
  (read by extlib.cpp from memory). Defined in extlib.cpp in front of the
  use, either as plain consts or as static class members, the int is
  folded into the code; so they are another file's data, probably one
  without code (left in autodata).
- ItemEffectBus.c (0x806D34B0..0x806D3578), not done: its pool is not
  literals but named constants. 64-bit masks, several of them 0, are
  `static const unsigned long long` objects (C does not fold those: they
  are loaded from .sdata2; an array of them would be over 8 bytes and land
  in .rodata). The four 32-bit ones (1, 0x80, 0x20, 0x10) are loaded from
  memory too, which a `static const unsigned int` is not (folded to `li`);
  two 2-element arrays would fit. Names and grouping are not known.
  ShadowBillboard.c has the same kind of pool (labels declared unsigned).


### A dol that is 0x20 short after turning labels into literals

`tools/data_order.json` names anonymous objects by their `@N` number. New
literals in the file renumber them (game/extlib.cpp: the two assert strings
went from `@183`/`@184` to `@181`/`@182`), the reorder step then finds no run
and silently leaves the object as compiled. Symptom: every function matches,
`main.dol` FAILED, and a section ends up shorter or longer. Find it by
comparing the section sizes of `build/GNLJ82/src/<unit>.o` and
`build/GNLJ82/obj/<unit>.o`, then fix the numbers from `nm` of the built
object.

## Lane 3 joins in 0x80140000..0x801D0000: what worked and what did not (2026-12-18)

- **A C header struct later completed as a C++ class blocks a mixed join.**
  Sprite.c + SprMgr_global.cpp: in a C unit the `SprMgr` global gets no
  constructor or destructor, so the joined unit lost the `__sinit` and
  `SprMgr_dtor` extab entries. Fix: make the whole file C++
  (`rename_unit.py` to .cpp) and wrap the C part in `extern "C" { }`; the
  same was needed for RainScreen.cpp and DbgMenu.cpp (DbgConsole).
- **Under `-inline deferred`:** `#pragma readonly_strings` inside push/pop
  does not hold (strings went to .sdata; use the unit flag `-rostr`), and
  `#pragma opt_propagation off` lasts to the end of the file unless it is
  reset (RainScreen's ctor grew 0xC). A small unit that sits *before* a
  deferred unit in .text goes at the *end* of the joined source
  (CSParts_PlayTrack into clCSPartsWindowArrow.cpp).
- **Give the small unit the big unit's flags first**, confirm main.dol, then
  join: join_units refuses differing non-pragma flags. Worked for
  CSParts_PlayTrack, clFlowFigure_Unlocks, clCSSceneCardBrowse_Create,
  clCSSceneEnding_Draw and Backup_Region (`-Cpp_exceptions on` only adds no
  extab to a leaf getter).
- **`extab_padding=b"\x00\x00"` breaks `dtk extab clean`** on an object with
  no extab at all (FloatClampWrap): drop the padding.
- **join_units takes units in address order even with `--reverse`;** the first
  unit names the result, so rename afterwards with `tools/rename_unit.py`.
  Until 99e6cd2b4 it wrote `"": ...` json keys for an object at offset 0 of
  its section; after any join still check `grep -n '"": '
  tools/extab_user_renames.json`.
- **Done 12-22 after all:** PtrVector_ConstructFill into resultscene_nm1.cpp,
  as the implicit `__vector_pod<unsigned long>::init` of the unit's real
  std::vector (see "Real std::vector removes the inline size knob"). The
  hand-written copy had failed because its strings landed mid-.rodata. Turning clCSSceneAttract's
  `dtor_80157850` / `dtor_801578C8` (json: `__dt__8SprListCFv`,
  `__dt__10SceneListAFv`) into real `~SprListC` / `~SceneListA`
  definitions gives the right size (0x78, with two nested inline null
  checks) but deferred emission moves a whole block of functions
  (CardBrowseList_ctor, SprScene_Draw, the clTaskInterface inlines) ~0x48B0
  lower; the extern "C" form is what keeps the order.
- **Left as their own TUs** (text-only, no shared data, unrelated
  neighbours): SceneFog.c, zprobe/ZProbe.c, nokonoko/NokoNoko.c,
  HomingTarget_Draw.c (duplicate body), DebugOverlay_KartPhysics.c (owns a
  .rodata pool, so a TU start). Known not joinable (fable thread):
  BBox_HideAll + BBox, clFlowTitle_PollEntry, KartMovement_SetReverse.

### Pool pieces that start on 4 (2026-12-18)

- `tools/own_pool.py` says "tail of ... may be 8-aligned but would start at
  0x...4" when the piece left behind begins with a float and holds a double
  later. Split the tail by hand into a 4-byte file and the rest, and add the
  4-byte file to `src/game/autodata/align4.txt` (game/Scene3D.c:
  sdata2_806D22F4.c + sdata2_806D22F8.c). After editing align4.txt delete the
  object: ninja does not rebuild it for the changed rule.
- "pool alignment 8 but run starts at 0x...4" for a unit usually means the
  unit is the second half of a file: the neighbour in front owns the float
  before it (TaRecord and the backup clear commands, now in Backup.c).
- Scene3D.c's assert strings ("cobj.h", "cobj") are in .sdata2: `-rostr`.

### Boot TU pool, solved (2026-12-18)

game/BootDispatcher.cpp owns .sdata2 0x806D2290..0x806D22C0 (`-rostr`,
literals). The open question of "Boot TU, second part" (1e6f and the tick
double in front of BackupBuffer_InitAsTexture's 0.0f) is the dropped-function
case of the allocator file: a function with a ScopedTimer between
SetActiveCamera and BackupBuffer_InitAsTexture that nothing calls. mwld drops
its code and its exception table; its literals stay in the pool. It is in the
source as `BackupBuffer_Unused`, marked ASSUMED. Check this first whenever a
pool has constants ahead of the first function that could use them.

### QuadFrame.cpp, CourseEnvironment.cpp (2026-12-18)

- Both own their pool now, each with an ASSUMED dropped function in front
  (QuadFrame: 0.0f, 1.0f ahead of the midpoints' 0.5f; CourseEnvironment: 0.0f
  ahead of the "jobj.h" strings its first function reaches first).
- ObjectChain_RenderInZRange was a hand-written copy of the compiler
  expanding the function into itself four levels deep; it is marked as a
  fakematch now. The natural recursive form with `inline` jobj.h helpers
  reproduces size, depth and which helper each level calls, and is 20 lines
  off (r27/r28 of the outer level). The inliner's depth is on a knife's edge
  there: one extra expression node (`!= 0`, a `const`) drops a level.
  Variants tried are in the function's comment.
- Camera_Create.cpp (clShadow, `-inline deferred`) is NOT this case: the
  target pools Exec's own 100/90000/15/-10/10 first and the timer's 1e6f only
  after the constructor's "shadow" string, although Exec's code loads 1e6f
  first. A dropped function can only add entries in front, so something else
  delays the timer's constant; moving the ScopedTimer include does nothing.

### own_pool in 0x80140000..0x801D0000 (lane 3, 2026-12-18)

Done: clFlowTitle_PollEntry, clPacnflower (its pool starts with an 8-byte
`const float sPacnflowerRot[2]` read through a pointer like sPacnRot),
clMRAirShip (its JObj assert header aliased mapobject's "jobj.h"/"jobj"
labels with #defines; plain literals now) and mapobject.

- **New literals renumber `@N` keys that own_pool refuses to carry over**
  ("rename key @N names a pool object"). Commit the source change on a
  scratch commit, compile the unit before and after into scratch dirs, map
  each data `@N` key by (section, offset), apply the map to the unit's json
  block (text edit, all keys at once), run `extab_renumber.py --write`, then
  own_pool again. own_pool only runs on a clean tree.
- **Shift-JIS labels** (`const unsigned char lbl_x[8] = {0x83, 0x79, ...}`)
  are plain literals in UTF-8 source (`"ページ"`, `"%03d勝"`); sjiswrap
  converts them. own_pool only handles ASCII, so replace them by hand first.
  `tools/words_to_strings.py FILE...` rewrites `TEXT_WORD` word arrays and
  `0x..` byte arrays that hold one padded string as literals (UTF-8 for
  Shift-JIS, checked by a cp932 round trip); build and check the DOL after.
  `tools/sjis_literals.py FILE...` does the same for escaped literals
  (`"\x83\x41..."`, `"\202\240"`); wide `L"..."` literals stay escaped.
- **Open: strings and floats of one call pool in the other order.** In every
  test here (GC/1.3 to 2.7, with or without `-inline deferred`, variadic or
  not, float operand in an earlier statement or not) MWCC pools a
  statement's string literals before its float constants:
  `Draw(l, "5/5", 388.0f + x, ...)` gives `"5/5", 388.0`. The target pools of
  clCSSceneCardBrowse and clCSSceneNextRace have the floats first (`388.0,
  "5/5"`, `436.0, 114.0, "page"`), with identical code. Not solved; most of
  the remaining "order of literals" failures in this range are this.
- clCSSceneNextRace: "%s　%s" and "%d00円"; clCSSceneCardBrowse: "ページ",
  "勝", "敗", "%03d戦", "%03d勝" (also blocked by the order above).
  RaceVoice.c's `lbl_806D97E8` is a `VoiceList3` local initialiser
  (`VoiceList3 backList = {{0x26E, 0x26F, 0x270}};` in the `default:` block
  matches the text), but the target pool has it first and 8.0f right after
  1000.0f, so the file's function order differs from the original.
- clItemboxCheck_FindWithinRadiusXZ with literals swaps the registers of the
  hoisted 0.0f and pos->z (f29/f30); no declaration or assignment order of
  the four locals fixes it.
- CourseMarker.cpp: the target pool begins 1.0f, 0.0f (the constructor's
  clNormal3D_SetScale arguments, reversed) although the constructor is after
  Draw and Update in the text; not explained.
- **"text differs" after own_pool, two loads swapped:** `t = frame + 1.0f;
  frame = t;` with a literal loads the constant first; the target (field
  first) comes back with the compound form `t = (frame += 1.0f);`
  (clRBBubble, clKPChara: all four frame steps).
- **`1.0f * r + 0.0f` folds away** once the labels become literals; inside an
  inline helper with the constants as arguments it does not (clWCBlossom:
  VelocityRandom/SpinRandom/PhaseRandom next to the existing PositionRandom).
- **Probe results for the string/float order** (GC/2.6, -rostr): a string is
  pooled when its statement is built, a float constant when its load is
  generated. A float computed in an earlier statement into a local that is
  used more than once pools before a later statement's string (`z = x * 4.0f;
  Draw(l, "D", z, z, a)` gives 4.0, "D"); used once, the computation is
  folded into the call and pools after the string. An inline wrapper around
  the call changes nothing. So the target's `388.0, "5/5"` points at a value
  the original computed ahead of the call and used again; not found yet.

- **Later the same day: clFlowClass, RaceHudResultTA, ResultFxScene and
  clFlowChara landed.** What the pool order needed:
  - The order is not the load order. ResultFxScene loaded 30.0 before 1.0
    in `(1.0f - t / 30.0f)` but pooled 1.0 first. RaceHudResultTA needed
    `t = 1.0f - Saturate_Double((x - 10.0f) / 25.0f, 0.0f, 1.0f)` (1.0 before
    25.0) where the old source had `320.0f * (1.0f - t)` later.
  - The arguments of an inline call pool right to left, those of a real call
    left to right: `SetScreenPos(m, Lerp(320.0f, ..), Lerp(300.0f, ..))`
    gives 300, 320 with an inline Lerp, 320, 300 written out.
  - A local used in several statements pools its constant in its own
    statement (ResultFxScene: `r = t / 30.0f;` shared by the scale and both
    Lerps; CSE had already merged the division in the target code). In the
    inline, `d = b - a; return d * r + a;` keeps the target fmadds operand
    order where `(b - a) * r + a` swaps it.
  - A constant that sits between two functions' constants and is first used
    in a third one is a function the linker dropped. clFlowChara's 0.36
    (between CharaSelect_SetupCharacterDisplay and FrameSet_SetSprite, which
    the deferred compile emits last-defined first) came back as an ASSUMED
    `CharaSelect_SetupModelMatrix` defined between them and inlined into
    Update; Update matched after declaring its three matrices
    `scale, rotation, translation`.
  - Named pool entries (FLOAT_ARROW_SCALE and the like in symbols.txt) are
    literals too; replace them before own_pool, which refuses a named label.
    Exception: `(int)FLOAT_NAMCAM_LEFT` in clFlowNamcam converts at run time
    (fctiwz), which a literal folds away, so those four stay data defined in
    the unit, defined at the end of the file (lane 3, 12-18): a constant
    whose initializer the compiler has read before the conversion is folded,
    `volatile` too; the deferred compile still pools them first. The 240,
    0.0, 1.0 right after Draw's double are an ASSUMED dropped function
    (`clFlowNamcam_ResetSprite`) defined between Update and Draw.
  - Not solved: clCSSceneTest (`Draw2D_TextF1(text, ">", 70.0f, 24.0f * (cursor
    + 1) + 50.0f)` pools 70, 50, 24 before ">"), clCSPartsTARanking (the
    inline `new Cursor` in both constructors' initialiser lists pools 394
    after the bodies' 9.0 and 16.0), clFlowEntry (target pool order follows
    no function order).
  - Second pass, lane 3 (2026-12-18 evening):
    - The RTTI type name can open a unit's .sdata2 (`"clFlow"` at 0x806D9880
      before clFlow's floats). Only the class's typeinfo in .sdata points at
      it. `own_pool.py UNIT --lo 0x806D9880` starts the pool there, and the
      read check now counts relocations from data sections too.
    - Japanese texts in a table: decode the byte arrays as cp932 and write
      UTF-8 literals (sjiswrap converts back). resultscene_nm1's popup texts
      and clCSSceneNextRace's `"%s　%s"` / `"%d00円"` came out byte-identical.
    - Same unsolved shape as clCSSceneTest: clCSSceneNextRace pools
      `Draw2D_TextF1Alpha(0, "%s　%s", 185.0f, 93.0f, ...)` as 185, 93 and
      then the string; every source form tried (inline wrapper with the
      string inside or as a later parameter, a `fmt` local, float locals
      hoisted, double literals) pools the string first.
    - resultscene_nm1 (`-inline deferred`): moving ChoicePanel_Draw to the
      end of the file moved its constants to the front of the pool, and
      moving it up moved them back. No order of the whole file is known yet.
    - A zero-initialised local aggregate (`TextBuffer buf = {0};` in an
      inline helper, one template however often it is expanded) is emitted
      before the unit's string literals in .rodata. DbgMenu's target has the
      console's file name and message in front of the template, so those two
      stay in autodata (0x80376E10..0x80376E38): the console part was
      probably its own TU, miyazakiconsole.cpp.
    - `__sinit_<file>` needs a place in the unit's tools/extab_order.json
      entry when a static initialiser unit is joined back (resultscene: last).

### "padding inside the pool" is not a dead end (2026-12-18)

`tools/own_pool.py` stops with "padding inside the pool at +0x.." when a float
is followed by a double (4 bytes of alignment between them) and the target
has that gap too. The gap only closes at link because the rename step
rewrites the symbol table and drops the double's alignment record. Run with
`OWN_POOL_PADOK=1`, then add `"#preserve_comment": "1"` as the first key of
the unit's entry in tools/extab_user_renames.json (PCBCheck.c, KartItem.c).

KartItem.c with literals: `obj->turnTransition + 0.1f` loads the constant
before the member; the target loads the member first. A local
`float step = 0.1f;` (next to the `float limit` that was already there)
gives the target order. Same for `obj->turnBlend + 0.045f`. PCBCheck.c had
leftover `#define lbl_X lbl_X` aliases from old merges; they only blocked the
tool.

### ItemEffectBus.c, ShadowBillboard.c (2026-12-18)

- ItemEffectBus.c owns 0x806D34B0..0x806D3578. The pool is Init's 0.0f and
  then named constants, so they are defined in the file right after
  ItemEffectBus_Init: `const ItemEffectMask` (unsigned long long, always
  read from memory) and four 32-bit event bits. Those four are the open
  point: a visible `const unsigned int` is folded into `li`, a constant
  defined after its use goes to .sdata, and the target reads them from
  .sdata2. A one-member struct does that (ASSUMED, in the source). The
  objects still carry their `lbl_` names; `lbl_806D34B0` was never an
  `unsigned int`, it is the 0.0f literal.
- ShadowBillboard.c: 25 `extern unsigned int lbl_...` lines named pool
  entries nothing in the file uses (the code already has literals); removed.
  With every label a literal the pool is still out of order. Target:
  0.5f, 1, -1, 0, 0.1, deg-to-rad double, then 70, 0.6, the square root's
  doubles, then 180, pi double, 15, 90, and only then 0.05 ... Ours starts
  with 70, 0.6 (the first function) and has 180/pi/15/90 and the first group
  spread further back. So one function that uses all of the first three
  groups is generated first in the original, or a dropped one stands in
  front (it would need 0.5f, 1, -1, 0, 0.1, deg-to-rad AND explain why
  180/pi/15/90 come early). Not solved.

### EffectSpeedAction_SpeedScale_Dtor.cpp, PcbListener.c (2026-12-18)

- The effect-speed file (`-inline deferred`, generated last function first)
  owns 0x806D2C40..0x806D2C50. Its pool starts with Start()'s 60.0f although
  the two Reset() functions are generated before the surviving starters: an
  ASSUMED dropped third starter at the END of the file (first generated).
- PcbListener.c, not solved: with `-rostr` and literals the five error names
  come out in use order (close, open, bind, listen, accept); the target has
  accept, listen, bind, close, open. The order of the helper definitions
  does not matter (expansion order decides). Neither plain reversal nor
  "last referred first" gives close before open.

### KartAudioChannel.c: eight units, one class (12-18)

`tools/join_units.py` output does not compile when the pieces declared the
same thing differently (`SoundMgr_PlaySE` returning int and void, a table as
`int[26]` and as `SurfaceSE[13]`, `Vec` and `Vec3`). Recipe that worked: move
the .rodata tables to the top of the file with their best type, delete every
later `extern`/`#include`, keep one prototype block (the first declaration
seen is the one that was in effect, so keep that one), then fold the per-unit
struct views (`AudioChannel`, `SoundObj`, `KartItemAudio`) into the header
type. `#pragma exceptions on/off` between the functions stay where they were.

### Static initializer units end their file (12-18)

A unit that is only `__sinit_*` plus an inline destructor is the END of the
file before it, not a file of its own: Profiler.c + Cleanup_DtorMinimal.cpp
became Profiler.cpp and the `#pragma force_active` hack went away (the
file's other functions keep the object alive). After such a join rename the
`__sinit_<file>_cpp` symbol in symbols.txt, and fix the non-extab `@N` keys
in extab_user_renames.json by hand (`"@3": "..._bss_..."` was `@21` after the
join; extab_renumber only redoes the `@etb_/@eti_` ones). A unit built by the
plain rule (no `extab_padding=`) gets NO renames at all: keep
`extab_padding=b""` on a joined unit that has rename keys.

Done the same day for StrPcbDevice.c + Clamp.c + StrPcb_RegisterAtExitCleanup.cpp
(hand join, the flags differ so join_units.py refuses):
- The two tick stamps are `Stopwatch` globals defined in the file (declared
  in StrPcb.h inside `#pragma cplusplus on`; C regions use `.m_start`).
- Saturate_Double / Saturate_Int / Clamp_Int stand after the file's inline
  destructor: header functions of a `-sym on` file (game/Clamp.h, included
  after StrPcbLifetimePrivate.h). `-inline deferred` emits a header's
  functions last to first, so the header lists them in reverse.
- With the definitions visible MWCC auto-inlined them into StrPcb_Init,
  OutputTick and SetIntensityMode. The file was built WITHOUT automatic
  inlining: `-inline noauto` before `-inline deferred` restores the calls and
  nothing else changed (the file's own helpers are all `inline`).

### Header-defined members of a `-sym on` file (12-18)

PCMtxBuf_Dtor.c was a one-function unit right after ShadowBillboard.c. With
`-sym on` a function defined in a header goes to that header's own .text
after the file's functions, one section per header in include order. Writing
the destructor inline in the class inside ShadowBillboard.c put it BEFORE
Mtx34_Orthonormalize (which comes from Mtx34Orthonormalize.h); moving the
class to its own header included later (game/types/PCMtxBuf.h) put it after,
as in the target. So a small weak function after a `-sym on` file is a hint
for "inline member of a class from a later header".

Joined later the same day: PlayCamera_ShakeSpinDtors.c and
FinalLapCoinJump_SetEnable.c are the first functions of the play camera file
(ShadowBillboard.c, playcamera.cpp in the original). The setter's object is
CarObject +0x38, the camera (CarObject_ToggleCoinJump passes it), and it writes
the camera's flag18/flag19. The two destructors are real out-of-line C++
destructors now (`PCShake::~PCShake() {}`), with the member classes defined
at the top of the file.

### A one-function file holding an empty destructor is the end of the file before it (12-27)

TerrainStepperDtor.c and Vec3cDtor.c are gone. With `-inline deferred` and the
functions in reverse order, a destructor defined first in the source is
generated last (Terrain.cpp: `TerrainStepper::~TerrainStepper() {}`), text and
exception entry both; a weak one comes last when the function that needs it is
generated last (QuadFrame.cpp). Without `deferred` the text can be put there
with `-sym on`, but the exception entry stays in the middle.
Also from Terrain.cpp:
- `TerrainSegment seg = { 0.0f, 0.0f, 0.0f, 0.0f };` copies its constant as
  words. A copy from a static struct of floats does so in C only; C++ uses
  float registers.
- A `static const float` goes into the pool where it is first used, a literal
  too; an `extern const` one goes to the front.
- A pool whose first constants belong to no surviving function can be given to
  the unit with one stand-in function for the dropped one (marked ASSUMED).

A lone static initialiser behind header functions belongs to the unit before
it as well: under `-sym on` it joins the section of the last generated
function (MnCardRenew.cpp). clMnCardT02.cpp and DbgMenu.cpp have the same
shape, but there the last generated function is one of the .cpp's own.
Tried 12-27 for clMnCardT02: without `deferred` (functions in address order)
the initialiser does follow the inline Finish, but the class table then comes
behind Update's jump table; the target has it in front. So the file is
deferred, and an inline function from a header, first needed by the
constructor and dropped by the linker, is what is missing. Where the variable
is defined in the source makes no difference.

### Which class writes its names first (clCSScenePlayDemo.cpp, 12-27)

In a file built `-inline deferred` with RTTI on, the class whose virtual
functions are generated first writes its RTTI names (own name, then base) ahead
of the string literals of the code; the classes after it write theirs (base,
then own name) behind all of them. Two classes with one early and one late
in the same .rodata are therefore one deferred file, not two files and not
two settings. Judge it only on the whole file: either half alone puts its own
names early.

The rule behind it, measured on cLNormal3DWrap.cpp: a class whose table is
already needed when its destructor is parsed has table and names written there
(own first, then base). If the destructor comes first, they wait for the end of
the file (base first). So in a file that is not deferred, a constructor
defined above the destructor does the same. A `dynamic_cast` or `typeid`
before the destructor moves the names only, not the table.

A file that seems to need `-inline noauto` for some calls and automatic
inlining for others: try the default settings with the functions in address
order first. A function defined below its caller is never expanded there.

### Three more shapes of "the last function is a file of its own" (12-27)

- A small helper that every function of the file before inlines, standing
  alone behind them (csAnim_Reset.cpp): the file is `-inline deferred,auto` and
  the helper is its first definition. It is inlined everywhere and its own
  copy is generated last.
- Empty virtual functions behind the weak destructor of their class
  (FlowCardCheck_hooks.cpp): bodies in the class, `virtual void SlideIn() {}`.
  They are generated behind the destructor, in an order the source does not
  choose.
- One-line forwarders and an empty class (Scene_Draw, Scene_Update,
  ObjectBase, WrapInRange): one file, clJobRunner.cpp, because the caller next
  door would have inlined them had they been in its file.

### join_units.py follow-ups (12-18)

Two things the tool did not carry over, both now handled by it:
`extab_padding=` (it took the last unit's; a joined unit without it is built
by the plain rule and gets no renames at all, so the link fails on the
renamed constructors) and the stem lists in configure.py (`DATA_ALIGN4_TUS`:
ItemBox_ProcessPickup's entry had to name ItemSelect, otherwise .data moves
by 4 bytes). If you rename the joined file afterwards, rename the list entry
too. A base class with its own vtable, name string and RTTI copy is its own
file even between two units with the same flags (JvsInputStubs.c is now
clInputInterface.cpp, not part of clInputJAMMA.cpp).

### nsEffectSpeed.cpp (was EffectSpeedAction_SpeedScale_Dtor.cpp) (12-18)

C7SpeedOwners_Dtor.cpp, the unit before it, was SpeedInitOwner's destructor
(same layout: 0x20 bytes of state and two owning pointers). The file is
`-inline deferred`, so the function at the lowest address is the LAST one in
the source: `SpeedInitOwner::~SpeedInitOwner() {}` after the two action
destructors matched at once. When a small unit sits right before a deferred
file, try it as that file's last definition.

### EffectState.cpp was the head of EffectSteering.c (12-18)

Its three functions read inputMode (0x1C), the input listener (0x20) and the
output value (0x44) of the nsEffectSteering owner, i.e. ESDtor's layout, and
stand right before EffectSteering_InitForDelay. They are now the first
functions of EffectSteering.c, written on ESDtor; EffectState.h and
EffectResource.h are gone (KartDriver.h keeps the opaque `struct EffectState`
tag for its pointer).

### Original file names from strings; tools/rename_unit.py (12-18)

`python3 -I tools/rename_unit.py game/Old.cpp game/New.cpp` renames a unit
everywhere it is keyed (configure.py line and stem lists, splits.txt,
extab_user_renames.json key, data_order.json, the `__sinit_` symbol).
Renamed from names the binary itself holds (assert, debug print and
placement-new strings): Camera_Create.cpp -> shadow.cpp, InputCmd.cpp ->
cmd.cpp, nsEffectSpeed.cpp -> ef_speed.cpp; SceneRender.cpp -> callback.cpp
by analogy (ASSUMED). Still to rename: ShadowBillboard.c is playcamera.cpp
(needs its C parts wrapped first), car.cpp is car.cpp,
clFlowCourse.cpp is flow_course.cpp and csAnim.c is csAnim.cpp (other lanes).

### An autodata string right before a unit's .rodata is usually that unit's

`rodata_802EDD30.c` held three things that each belonged to a neighbour:
the second zero vector of KartAudioChannel.c plus two format strings no code
uses (a dropped debug print, written back as ASSUMED; the file needs `-rostr`
for them), the two error strings of cmd.cpp, and the one error string of
EffectSteering.c. Signs to look for: the autodata range touches the unit's
own `.rodata` range, and the code reaches the string through an
`extern ... lbl_XXXX[]`. A `"#align4": ".rodata"` key in
`tools/extab_user_renames.json` is the same thing seen from the other side:
it was only there because the unit's first string had been cut off, and it
must go when the string comes back. Removing a declaration shifts every
`@N`; stale non-extab `@N` keys (jump tables, RTTI strings) then rename the
wrong objects, so delete them (they are cosmetic) before `extab_renumber`.

### More autodata blocks handed back (12-18)

clItemBox.cpp: its eight strings are plain literals (`-rostr`); the
`strings + 0x64` base arithmetic was only the compiler's pooled addressing
written out by hand. PathCursor.c: the 16-byte zero block is the local
`Vec3 pos = { 0.0f, 0.0f, 0.0f }` initializer. cmd.cpp: `g_inputJumpMode[2]`
was one `static int s_jumpMode` plus padding.

clDrawManager.cpp (`sdata2_806D2F20.c`: 1000, 0, 10, 1, 1e6), done later
the same day: with literals the pool came out 0, 1000, ... because deferred
mode compiles the file from its end and the DrawNode constructor (0 first)
is reached before the clDrawManager constructor. In-class inline
constructors give the right pool but land after the manager's constructor
in .text. What fits both is a function of its own for the four range
assignments, defined after the two constructors (so compiled before them):
the constructor inlines it and the linker drops the copy. It is marked
ASSUMED (`clDrawManager::SetDefaultRange`).

### Network units and model.c strings (12-18)

TCPConn.c owns the state-name table (`g_pcbConnStateNames`, .data
0x803FE400), its eleven 8-byte names in .sdata2 and "PROCESS_ERROR", which
had been parked at the end of PCBCheck.c's .rodata. model.c owns its five
class-info and assert strings. All three files need `-rostr`; strings of up
to 8 bytes land in .sdata2 with it.

String order in PcbListener.c and PcbConn.c (solved). Target .sdata2:
listener `accept, listen, bind, close, open`; connection `select, connect,
close, open, send`. With `static inline` step helpers the compiler numbers
the strings when it expands them, in the order the poll function's switch
reaches them (`close, open, bind, listen, accept`), whatever the order of
the definitions. **A string (and a float constant) gets its place when the
function holding it is compiled.** So the steps are ordinary `static`
functions, defined in the order of the strings and before the first later
user (in PcbConn.c before the function that says "send"): `-inline auto`
still puts each into the poll function, the out-of-line copies come out in
the object, and the linker drops them because nothing refers to them. Code
bytes of the poll function do not change. When a pool or string order
cannot be had with inline helpers, look for helpers that were plain
functions.

Terrain.c pool (0x806D2380: 2, 0, 1, 1e6, 2^52, -1e5, 1e12, 0.5, 3): with
literals ours starts 1e6, -1e5, 1e12, 0, 1, 2^52, 0.5, 3, 2. The target
numbers 2.0 (only Terrain_StepAndResolve uses it) first and the timer's
1e6 with its int-to-float constant before the ground-height sentinel, so
some inline helpers (stepper move, segment test, ScopedTimer) were seen by
the compiler before the first function of the file; likely a header with
inline members. Same family as the TerrainStepper destructor unit.

### .rodata 0x802E9800..0x802E9898 (12-18)

clRom.cpp owns its two strings (`-rostr`), StrPcbDevice.c its effect table,
intensity scales and the two "result code" strings. The 16 bytes between
them (0x802E9828) stay in an autodata unit: they are Terrain_WallEdgeTest's
zero segment, which Terrain.c reaches through a non-const `static` renamed
to the extern (a local `TerrainSegment seg = { 0 }` copies the four words
before loading the index; the target loads the index in between, with
`lwzu`).

### Metrics.c owns the profiler slot names (12-18)

The 48 slot names (.rodata 0x802E9968, six short ones in .sdata2
0x806D2448) and their pointer table are one file-scope
`static const char *const s_metricNames[]` at the top of Metrics.c
(`-rostr`). Inside Profiler_DrawBar the table's short strings come after the
file's float constants; at file scope they come first, as in the target.

Not solved, shadow.cpp pool (0x806D24A8: 100, 9e4, 15, -10, 10, "shadow",
1e6, 2^52, "0", 0): with literals ours starts with 1e6, because Exec's early
`return` expands the timer's destructor before the first own literal, and
"shadow" (only the constructor's inline accessors say it) comes after 2^52.
The target numbers Exec's own five floats, then "shadow", then the timer's
1e6. Scratch tests (deferred or not, divisor in the destructor or in a
nested inline) always number the early expansion first.

### LakituStart.cpp and KartItem.c small data (12-18)

LakituStart.cpp defines its seven tuning floats (.sdata 0x806CEDB8;
`lbl_806CEDBC` is `g_lakituStartEndFrame`, `g_lakituStartInitScale` is one
float plus padding) and the six lamp joint names as a pointer table with
literal strings. KartItem.c defines the five `g_jointName*` pointers
(0x806CEDD8) right after the strings they point at. Three autodata units
gone.

### Shared speed table, `game/speed_curves.h` (12-18)

Lane 3 defined the 255-float table once (c900f1428). Converted here: the
plain copies (clGameBattle, clEzTop, KartItem, clCGameDemoKP,
clFlowKart_Init) and the copies with three zero floats before or after
(clCGameMR, clDNFlash, clDNStartDino, EnemyFace: after; clCGameDN,
CoinMilage, clDNStartCamera: before), where the zeros became a separate
`static const float sUnusedZero[3]` (ASSUMED). `/tmp`-style finder: pack the
255 floats big-endian and search every built object's .rodata; the symbol
covering the hit and its size tell which kind of copy it is. Still to do:
copies that are the base of a string pool or part of a bigger object
(GabyouItemHeld/Update, CoinSystem, clCGameDK, DrawEffectSpriteFx,
TaMode_FrameUpdate, EnmyFaceEffect, clCSSceneAccoladeTA) and
PlayerData_GrantItem, whose copy other units name.

GabyouItemUpdate.cpp and GabyouItemHeld.cpp (12-18): the table was also the
base of `names + 0x428` style string offsets. With the header included at
the top, `-rostr` and the strings as literals (in Held also the 132-byte
radii table as the local initializer it is) the compiler lays out the same
.rodata and addresses it the same way; the autodata units after them start
later now (rodata_8032FA10.c, rodata_8032EFF0.c). Both old units were in
`src/game/autodata/align4.txt` because they began at a 4-byte boundary; the
shrunk ones begin at an 8-byte one, so their lines are removed. Renaming the
lines instead made the clean build 8 bytes short in .rodata while the
incremental build still matched: an autodata object is only re-aligned when
it is recompiled, so after touching align4.txt delete the object (or build
clean) before trusting cmp.

Speed table, second round (12-18): CoinSystem.c (table, three zeros, three
model names as literals), clCGameDK.cpp (table, three zeros, ten unread
ids), EnmyFaceEffect.cpp (three zeros, table, an unread size and four
corners; the corner value is 7.2000003f, one step above 7.2f). Left for
their owners because the table there is the anchor of a whole pool that
several functions or units reach by offset: DrawEffectSpriteFx.c
(RibbonRodata / CarrotRodata views), TaMode_FrameUpdate.cpp (namespace
views), PlayerData_GrantItem.c (card_pack, card_unpack, PlayerData.c and
PlayerData_LoadFromCard.cpp name its copy: one original file split in
five), clCSSceneAccoladeTA (0x660-byte object in an .inc).

PlayerData pool, lane 2 (12-18): card_unpack, PlayerData_LoadFromCard,
card_pack and PlayerData_CupRank are game/PlayerDataCard.cpp now (two
copies of the cup rank test stay: RankReached with a u8 result for
card_unpack, RankReachedInt for PlayerData_HasReachedRound). The speed
table can only move to game/speed_curves.h once that file, GrantItem and
PlayerData.c are one file, and PlayerData_AllCupsCleared3rd (GC/1.2.5n)
sits between them. Its target walks a pointer (`lbz 443(r3); addi r3,1`)
where GC/2.6 unrolls to constant offsets; tried under GC/2.6 with no luck:
pointer walks (`*r++`, `r++`, shifted base, `r[1]`), unsigned/while/goto
loops, and the pragmas opt_strength_reduction, opt_loop_invariants,
opt_propagation, opt_common_subs, opt_lifetimes, opt_unroll_loops,
opt_unroll_count, ppc_unroll_factor_limit (with opt_unroll_count 16 as in
ReadCardVersion: 19 lines), ppc_unroll_instructions_limit,
optimization_level 2/3, peephole.

## Small .sdata objects moved to their owners (12-18)

`g_coinVoiceOffsets` (CarObject_Head.c), `g_itemBoxBoundChannel`
(clItemBox.cpp), `g_multiItemByCount` (ItemSelect.c, .data),
`g_pcCourseCamCount` (ShadowBillboard.c), `g_autoDriveLookahead` /
`g_autoDriveLastSegment` (CalcSoundDirection.c),
`DMAChannelManager_Init_data_806CEF20` (SceneDrawList.cpp) and
`g_sineLutIndexMask` (LUT_Trig.c) are now defined in the unit that uses them.
The recipe: definition in the source, a `.sdata` (or `.data`) range for the
unit in splits.txt (keep the section lines in address order), the symbol's
size in symbols.txt cut to the real object size (the autodata size included
the padding), autodata file removed. Only the card names are left in
`autodata/sdata_806CEF28.c`.

## Local initializer templates are made when the function is read (12-18)

`Vec eye = { 0.0f, 0.0f, -300.0f };` in a function makes a constant template
in .rodata that the function copies. The template is created when the
compiler reads the function's definition, not when an inline copy is
expanded: an inline helper used five times has one set of templates, and the
templates of several helpers stand in the order of their definitions.
TransitionEffect.cpp's camera table (18 vectors, read through
`camera[index]` before) is six helpers with three initializers each:
IrisCamera, FadeCamera, ShakeCamera, FlashCamera (used by two passes),
RouletteQuadCamera, RouletteOverlayCamera. The null-checking
`TransformToView` helper that kept the table base in a saved register is
gone with the table.

TornadoEffect.c: the zero templates of SpawnHitEffect and of the scale step
stand in front of InitDetails's template and "tornado.dat" although
InitDetails is the first function, so they are file-scope `static const`
objects (ASSUMED); as local initializers they follow the string. In C code
`T x = { a, b, c }` with non-constant members does not compile, in a C++
region it gives the zero template plus stores (`Vec pos = { x, y, z };`).

Explicit `= 0` on a scalar goes to .sbss, not .sdata; an aggregate
`= { 0, 0 }` goes to .sdata (g_frameHooks). `g_collisionData` (8 bytes of
zeros in .sdata, read as one pointer) is such an aggregate: since 12-18
Terrain.c defines it as `CollisionGlobals { grid, arg }`, the two words
Collision_SetGlobalData stores (sdata_806CED58.c is gone).

An object nothing references is dropped by the linker with its unit: list it
under `force_active` in config/GNLJ82/config.yml (a `force_active` word in
symbols.txt is erased by the next build).

More small .sdata owners (12-18): JyugemuFlag.cpp (two floats),
JyugemuReverseFlag.cpp and PCBCheck.c (one flag byte each; the eight-byte
size in symbols.txt was the unit padding), Backup.c (schedule gate bytes),
PlayStats.c, OSAlloc_Game.c (`volatile int __OSCurrHeap = -1`).
`g_texPaletteHeap` (-1, 0 at 0x806CEFA0) and the constants
lbl_806D2FB0/lbl_806D2FB4 sit in extlib.cpp's link position, not
texPalette.cpp's: left in autodata as the data of a file without code.

Two more header tables sit beside it (12-18, lane 2):
`game/shared_param_table.h` (42 ints, 96, 255, 0, 200, 64, ...) and
`game/shared_unused_vecs.h` (0, 0, -300 and six zeros). Converted:
clCSSceneAccolade (params, curves, zero3), clCSSceneAttract (vecs, curves,
params, zero3), FaceEffect (curves, vecs, zero3), RaceHudResultTA (curves,
eight row heights), clDKOstrich and clWater (curves). CardCreate_Page.cpp's
copy stays a force_active global: as a static, mwld dropped its 0x420 bytes
(why there and not in the units above is not known yet). Item_KartPart.c also starts with the curves and now
owns its .rodata (base scale, burst tables as local initializers, -rostr
strings).

Local table copies and pool order (12-18, lane 2): a table the code copies
to the stack (`tbl = *(T *)(pool + N)`) becomes a local initializer in a
block opened right where the copy was (NazoNoTamago pick table, Unibo yaws).
A file-scope static or a global const defined in the unit gives the same
bytes but schedules the copy differently. Block locals are given the lowest
stack slots, so the other locals declared after it in the target (the end of
tick transform vectors, the sound positions) have to become block locals too.
Pool order against text order: GabyouTriple (Parent's triples before
Child's although Child comes first in .text) was `-inline deferred`: write
the functions in reverse address order and build with the flag (text and
extab come out in target order, initializer objects in parse order). Solved
12-22 that way, with the parent's tables as block initializers and the
child's trail end as a file static defined between the two. Still open:
PumpShot (jnt26 before jnt25 inside one function; named statics used
instead) and Tachometer (RenderDigits' floats before UpdateDisplaySpeed's).
KartAlertPanel was solved by the static helper rule below.

Static helpers place their literals where they are defined (12-22):
a plain `static` function (no `inline` keyword) that MWCC inlines into its
only caller and then drops is still compiled at its definition, so its
literals enter the pool there, ahead of every later function, even ahead of
the caller's earlier literals. `static inline` does not do this (its literals
come at the call). Sign: a run of one function's constants sits in the pool
ahead of an earlier function's. Item_Bagubaguti: the Tick's fade case
(2.4, 0.0, 0.1) came before Dropped's constants; moving that case into
`static void Item_Bagubaguti_Fade(ItemObject *self)` above Dropped matched.
Under `-inline deferred` generation runs in reverse, so the helper goes
*after* its caller (a prototype before it): KartAlertPanel's StarRestart().
MWCC still emits the helper's out-of-line copy; mwld strips it as unused.
That stripping needs the object's .comment section: a unit in
configure.py's DATA_ALIGN4_TUS (which drops .comment) keeps the copies and
grows .text, so move it to DATA_ALIGN4_WEAK_TUS (Item_KannsyakuDama, 12-22).
A pool that ends, skips to the next 8-byte boundary and starts again with
constants it already holds (0.0, 1.0) is two original units: one unit's
pool never repeats a constant. Item_Tick_Bero (from Item_BikuuriBall.c) and
Item_Tick_EiyoDrink (from Item_GunyaGummi.c) were split back out on this
(12-22); the earlier joins only looked at .text/.data adjacency.
When a label becomes a literal, MWCC folds or reorders around it where it
could not with an extern: `0.0f * t + ...` loses the multiply, and
`(1.0f / d) * 25.0f` loads 25 before the division. Passing the constant
through a small `static inline` parameter keeps the target's code
(OnchiSpeaker_Blend, BananaTrain_SetLength, 12-22).
Tachometer (tried 12-22): the dial positions as a static helper above
UpdateDisplaySpeed put 612/443/559/427 right, but the speed calculation
(0.5, 1.6) either keeps 1.6 first (`if (unit != 1) v /= 1.6f; v * 0.5f`,
text exact) or changes the else branch's schedule (if/else forms), so the
unit still reads its pool from autodata.
TaruItem (12-22): Dispatch's reason-3 and reason-0 cases as two static
helpers above the first function put 0.0/0.087 and 5.0/0.26 first. Locals of
an inlined helper are laid out after the caller's own blocks, later-declared
higher: the rebound helper needed `Vec3 sound; Vec3 base; Vec3 velocity;` at
its top, and the two identical "shatter" cases one shared static helper.
`x = x + (-0.2f)` loaded the constant first where `x += -0.2f` matches.
More from the item units (12-22, lane 2):
- Item dispatchers' reason-6 (orbit back, 0.26) and reason-3 (tether,
  0.087) cases are almost always static helpers defined before the first
  function, orbit first (BananaTriple, Gabyou*, Hanakuso, PetitMonster,
  Pow, Shell, Star, Mukade). Repeated fade-out cases are one shared helper.
- `x = x * 0.2f` puts the constant in the wrong fmuls operand; `x *= 0.2f`
  matches. For `x = x + (-0.1f)`, `+=` matched in some units, in others
  only `static inline void Fall(float *v, float g) { *v = *v + g; }` did.
- A float literal passed to an unprototyped call (`extern void f();`) or
  compared with a double (`FAbs_FloatAsDouble(x) < 1.57f`) or given to
  `atan` becomes an 8-byte double in the pool. The target loads a float:
  give the callee its full prototype under MWCC, or go through a float
  local (`float limit = 1.570796f;`). An inline parameter does not help.
- `0.0f + x` and `a * (1.0f - t) + 0.0f * t` fold once literal; pass the
  0.0f through an inline parameter (StarItem_Add, StarItem_Blend).
- Under `-inline deferred` (GabyouTriple) functions compile in reverse
  source order, so pool-first helpers go at the END of the file.
- A big helper called four times is not auto-inlined as a plain static
  (TornadoItem's launch fade-out: inline_max_size, always_inline and
  -inline deferred did not change that), so that unit is still open.
- Item_Tick_BikuuriBallBurst was the first function of Item_Explosion, not
  the last of Item_RarryX: Explosion's pool starts at 0x806D66E0 with its
  40.0 after RarryX's pool pads to 8.

### Draw2D text functions: position before the format (12-18, lane 3)

The `Draw2D_Text*` / `Draw2D_WText*` family is
`(dst, x, y, [sx, sy,] [r, g, b,] [alpha,] fmt, ...)`, not
`(dst, fmt, x, y, ...)`. The register assignment is the same either way, so
code never told them apart; the pools do. A string literal and a float
literal of the same call are pooled in argument order, and in
clCSSceneNextRace, clCSSceneTest and clCSSceneCourceAdj (which already
declared it that way) the target has the position floats first. Draw2D.cpp
compiles to the same bytes with `va_start(args, fmt)`. After a change like
this every touched unit's `@N` keys move; `tools/extab_renumber.py` only
follows the extab ones, the data keys (`global:lbl_...`, `optionText...`)
follow with own_pool's `remap_keys` on a raw object of the old and the new
source.

### Loop-invariant sums and pool order (12-18, lane 3)

A float sum whose operands are invariant (`300.0f + colX` with `colX`
computed before the loop) is moved out of the loop and its constant is
pooled at that moment, ahead of the loop's other literals. The target of
CardBrowse_DrawGrandPrixData keeps those sums in the loop and pools them in
source order; computing `colX = 217.0f + x` inside the loop gives that: the
compiler still moves `217.0f + x` out, but not the sums that use it in the
same pass. `#pragma opt_loop_invariants off` also gives the pool order, but
drops the hoisted address computations the target has.

PCBCheck.c (12-18): speed table from game/speed_curves.h, twelve strings as
literals, the zero `CardPointers` as a file-scope `static const sNoCards`
(ASSUMED: as a local initializer in the block that uses it the template is
the same but `cards` moves from stack 0x24 to 0x14; an inline helper around
it changes register use).

## Backup.c + GameBoot_Init.cpp are one file (12-18)

GameBoot_Init printed its acModifyMyIPaddr messages through the same pool
base as PcbIdToIpAndModify, so it is part of Backup.c
(0x80073F6C..0x80076370). After the merge the pool is plain source: the
speed table header, `g_pcbIpTable` with its eight address strings,
`g_defaultHiScoreNames` with wide literals (`L"\x826C..."`, full-width
Shift-JIS codes; the two short ones land in .sdata2), the kart table as a
`static const int[9]`, then the message literals (`-rostr`). In a hex escape
followed by a letter A-F, close the literal first (`"\x83" "C"`).

GameBoot_Init itself: its copy of the IP code is `PcbIdToIpAndModify(0)`
inlined, the first stats clear is `Backup_ClearBookkeeping()` inlined. The
second one is not `Backup_ClearAll()` (register use changes), so one inline
helper stays; the record copies still go through the Boot* view types, in a
`#pragma cplusplus on` region (the real fix is one C++ record type whose
implicit assignment gives all three copy shapes of this file).
"20:29:25" and "Feb  6 2007" are the build's `__TIME__` and `__DATE__`
(lbl_806D1118 / lbl_806D111C, shown by CardCreate_Page.cpp).

LObjList.cpp owns the default light descriptors and "scene_data";
KartTireFX.cpp owns `g_kartTireFxScaleByKind[13]`.

## Templates in front of every string: the file was built -inline deferred (12-18)

A local initializer's template (`Vec v = { ... }`, `char s[] = "..."`) is
made when the function is read; a string literal is pooled when the function
that uses it is generated. In a normal build the two alternate function by
function. With `-inline deferred` the whole file is read first and the
functions are generated last to first, so ALL templates come first (in
source order) and the strings follow in address order. So a unit whose
.rodata opens with the templates of late functions, or whose templates
stand in the reverse order of the functions that use them (TornadoEffect),
was most likely written in reverse address order and built deferred. This
replaces the "file-scope static const (ASSUMED)" stand-ins used in
TornadoEffect.c, PCBCheck.c and LapBanner.c the day before: try the
reversal there before adding another stand-in.

NamCam.c, tried and not landed (the unit still reads its pool through
`NamCam_rodata_802EB4E0 + offset`): functions reversed, `-rostr`,
`-inline deferred,noauto` (plain `deferred` inlines
Asset_LoadAndDecompressByType into NamCam_LoadImage, 0x10C bytes more),
`char request[] = "GET /img.jpg HTTP/1.0\r\n\r\n";` in
NamCam_PollImage plus a second, unused array with the same text (the
target has the 26-byte template twice, at +0 and +0x1C). That gives the
target code and the target pool except one thing: in NamCam_PollImage
the four "ERROR Socket/Connect/Send/ReceiveErr" messages are pooled before
the function's five other messages, although they are used in between.
Did not move them: an inline helper per message (before or after the
function), one helper with a switch or an if chain (constant or through a
local), the message as an inline helper's argument, top-of-function
`const char *` locals (changes the frame), a local static table (read from
memory), `(void)"..."` statements, an unused static function (emitted, and
the linker keeps it).

LapBanner.c: speed table from the header, three string literals. The scale
vector was first a file-scope `static const Vec3 sBannerScale` (ASSUMED);
see "Reversed source + deferred replaces the stand-in constants" below for
the form without it.

## Reversed source + deferred replaces the stand-in constants (thread B, 12-18)

- LapBanner.c: written last function first with `-inline deferred`; the
  constructor's scale is the local `Vec3 pos = { 0.8f, 0.8f, 0.8f };` and
  the file-scope `sBannerScale` (ASSUMED) is gone. Same code, same .rodata.
- TornadoEffect.c: the 21 `tornado_fragments/auto_*.inc` and KartBody.inc
  are dissolved into the file, functions last to first, `-inline deferred`.
  That removed the three ASSUMED zero constants and the destructor
  fakematch:
  - `Vec pos = { x, y, z };` in TornadoEffect_SpawnHitEffect and
    `float *tgt[3] = { &e->targetScale.x, ... }` / `cur[3]` in
    TornadoEffect_Tick give the zero templates in front of InitDetails's and
    of "tornado.dat". Metrowerks C refuses a non-constant aggregate
    initializer; `#pragma gcc_extensions on` allows it and the code is the
    one a C++ region gives (both were tried, both match). The whole file as
    C++ is not possible while TE_ReapplyCompact calls Primary with two
    arguments.
  - `inline TEVec3::~TEVec3() {}` now stands right behind the header include
    (in the class itself main.dol grows: other readers of the header emit
    their own copy; open).
    Under deferred the weak copy is emitted behind the constructor; its
    exception record is dropped at link time and the rest of the unit's
    table is still the target's. Before, the copy had to be defined last.
  - A wrapper that relies on raised inline limits (`inline_max_size`,
    `always_inline`) must not `pop` them: deferred inlines at the end of the
    file with the pragma state found there. With push/pop TE_Body stayed
    out of line.
  - Recipe for dissolving fragments into a reversed file: every prototype
    and inline helper in front (callers now precede callees; an implicit
    declaration followed by the definition is an error), then the functions
    in exact reverse address order. Fragments holding several functions in
    address order must be reversed inside too: compare the symbol order of
    the object (`nm -n`) with the target, not only the per-function code.
- PCBCheck.c: `sNoCards` (ASSUMED) is gone too. The stack slot of a
  block-local aggregate depends on its block neighbours: with
  `CardPointers cards = { 0, 0, 0, 0 };` followed by `u8 usedCharacters[13];`
  both declared in the block that uses them, `cards` lands on its target
  slot (0x24); alone, or behind the byte array, it lands on 0x14. When a
  local initializer gives the right template but the wrong slot, move the
  other locals that are used only in that block into it before reaching for
  a file-scope constant.

## Member-function-pointer constants and __ptmf_null (thread B, 12-18)

- game/ItemEffectState.cpp = KartItem_FindRearTarget.cpp + ItemEffectState.c,
  one class (RearTargetPicker) at .text 0x8007ADC0..0x8007B798. The table
  `g_itemEffectTickTable` (three {0, -1, function} records at .data
  0x803FE078) was the compiler's storage for the three
  `&RearTargetPicker::FindRearTarget_vN` constants of the init function;
  written as real constants the code is the same (the function still reads
  them through one base register). The members keep their C symbol names
  through tools/extab_user_renames.json.
- Signs that two neighbouring units are one class file: a C unit copies
  12-byte records out of a {0, -1, fn} table whose functions are the unit in
  front of it, and a second "view" struct in the same file has the same
  offsets under other names (here ItemEffectState, ItemEffectMgr,
  RearTargetOwner and ItemPickEntry / RearTargetResult were two types).
- `lbl_803F1C68` was the runtime's `__ptmf_null` (src/Runtime.PPCEABI.H/
  ptmf.c, .rodata 0x803F1C68, 12 bytes): assigning 0 to a pointer to member
  function copies it. ptmf.c owns the range now and the symbol has its real
  name. The remaining users (CardTaskPrintJob_InitStateVector.c and the
  nsWakeup checker headers) still name the object and copy a 12-byte struct;
  with a PMF_TYPE member they become `step(0)` / `step = 0`.
- TransitionEffect.cpp: the two identical 16-vertex tables in front of its
  .data (0x803FE0F0, 0x803FE230) are a `static` local table in each of the
  two functions that draw the quad (the inline ScreenTableQuad and the
  roulette overlay). Two adjacent copies of one table in front of a unit's
  own .data = the same local static written in two functions.

## Dropped helpers that fix pool order (lane 3, 12-18)

Three more pools owned by assuming functions the linker dropped (see
"Pool order: what a failed own_pool run means"). How to read the pool:
group the target constants by the function that first loads each one
(map the `lbl_` references per `.fn` in build/GNLJ82/asm); a group that
sits in front of the first function's own constants is a dropped function.

- CourseMarker.cpp (-inline deferred): 1.0, 0.0 ahead of Draw's 30. A
  global `clDKBirdB_RestartMarker` written after Draw (so generated first)
  that stores 1.0f then 0.0f. No other order of the real functions does it:
  the constructor moved behind Draw gives 0, 1, and every argument form of
  the clNormal3D_SetScale call pools 0 first.
- NokoNoko.c (C): 15, 1, 60 (the per-shell part of NokoNoko_Render) ahead
  of NokoNoko_Update's 0. `static void NokoNoko_Draw(NokoNoko *n)` before
  Update: -inline auto expands it into Render (same size, same code) and
  still emits the copy. The 10 of TryHit ahead of InitEntity's 3 needed a
  separate unreferenced global: moving the effect spawn into a static
  helper of TryHit pooled right but swapped two stack slots of
  CheckHitAndKill. Also `f = (self->frame += 1.0f);`: with literals the
  `f = self->frame + 1.0f; self->frame = f;` form loads the constant first.
- Item_MameBlock.c (C): 2 7 1 0.1 0, 0.2618, 0.785 -0.1 ahead of HitKart's
  11. Tick's phase 5, phase 6 and the fade are plain `static` functions
  (Drop, Orbit, Fade) before HitKart, all expanded into the tick.
- Plain `static` (not `static inline`) is what keeps the stand-alone copy;
  `inline` expands without one. A big body is not expanded automatically:
  keep the helper small or it becomes a call.
- clFlowTaPlease.cpp (-inline deferred): 30 and the int-to-float double
  ahead of Draw's 640. `static float FadeRatio(self) { return state / 30.0f; }`
  written after Draw, expanded into it. With literals, `timer * 0.125f`
  multiplies in the other operand order; `timer / 8.0f` (compiled to the
  same multiply by 0.125) gives the target's. own_pool rewrites labels
  mechanically, so when the literal form needs such an edit, keep its
  rewrite (OWN_POOL_KEEP=1), fix the code, and cut the pool with
  tools/own_pool_manual.py UNIT LO HI.
- ClSound.c (C, no deferred): 128 0 1 (SetVolumeScale) ahead of 127 64 63
  (Update3DVoice, earlier in the file). A plain `static` VolumeFromScale
  defined before Update3DVoice pools them at its definition; `static inline`
  pools them where it is expanded. The pool opens with the
  `SND_HOOKS { SoundHeap_Alloc, SoundHeap_Free }` initializer: a local
  initializer holding addresses is pooled when its function is generated
  (after Fog's 50), so it is a file-scope `static const` at the top
  (ASSUMED). own_pool_manual now takes the relocated words of such an
  initializer from the target. With literals, `volume * (b2F * 0.0078125f)`
  converts volume first; `float gain = 0.0078125f;` and `b2F * gain` keeps
  the target's order.
- WeatherSystem.c: the cup BGM lists are `static const int [2]` arrays at
  file scope; own_pool refuses non-float objects, own_pool_manual takes them.
- RaceVoice.c (C): the three "behind you" phrase ids (6 bytes) open the pool,
  so they are a file-scope `static const VoiceList3` (ASSUMED), and the
  per-frame tick's 8-second item-call timeout (1000, 8) stands before
  TickItemAttackCall's 2.5: a plain `static int BgmStateTimedOut(void)`
  defined just before TickItemAttackCall, expanded at both call sites.
- clFlowRoulette.cpp: own_pool's mechanical rewrite differed only in
  Update's intro slide: `(float)intro / 8.0f` instead of `* 0.125f` (the
  same operand-order effect as clFlowTaPlease). PodiumPose.c (its
  constructor's zero store is a volatile-load fakematch), MnPromptPair.cpp
  (its .sdata2 sits among the clMn units: cutting it makes a link-order
  cycle), clFlowRound.c and clCSResultChallenge.cpp (Update's constants are
  split in three groups around the HUD functions) are still open.
- mapeffect.cpp: own_pool's "pool entry at +0x54 is read by no code" was
  wrong: the reader is YIState::Update, a weak header function in a .text
  section of its own, and the check reads only the first .text section's
  relocations. own_pool_manual cut it after the rewrite.
- clCSSceneAttract.cpp (.sdata2 0x806D7F00..0x806D8390, -inline deferred):
  own_pool skips it because clCSScenePlayDemo reads lbl_806D8060 (30.0, the
  fade length) too, so that one is a real global. A custom run that leaves
  it out gets close: the kart ids {6, 0}, the logo size {269, 16}, the two
  logo colours {255, 255, 255, 0}, {320, -50} and the clear colours are
  file-scope constants defined before g_salesPages; lbl_806D8060 is defined
  at the end of the file (defined earlier, the scenes fold it into a
  literal); it is now named g_attractFadeFrames. The group 320 100 1000 640
  480 90 16 between Namcam2::Draw's and Update's constants is a function the
  linker dropped (nothing in .text sits between the two): a marked fakematch
  stub there places them. Sales2::Update's `s * 0.02f` swapped its fmuls
  operands as a literal; a local `float k = 0.02f;` keeps the order.
- clMiyazaki.cpp owns its .sdata2 (0x806D9080..0x806D9248, -inline
  deferred). own_pool's rewrite leaves `create_view::"Exit"` (a
  namespace-qualified name turned literal): strip the qualifier. Three
  string groups sit early in the target pool; each is a plain `static`
  helper defined next to the handler it installs (compiled there first,
  then inlined into the menu callback): the Console menu before
  MiyazakiConsole_OnCharacterMenu, CreateNumberMenu before
  MiyazakiConsole_OnNumberMenu, and the "ID:%03d" item before
  MiyazakiConsole_FxPlayerMenu. Registers: the item helper holds only the
  sprintf and AddItem (the loop with the caller's `id` and `menu` stays in
  the callback), and the Console helper takes the caller's `Menu *&`, as
  ListStreamFiles does; with its own Menu* local it got r30, not r29. A
  global copy of the code left for the linker to drop takes "ID:%03d" out
  of the pool entirely. After a change that shifts the @N numbering, the
  unit's "@N": "lbl_8037...." string names in tools/extab_user_renames.json
  point at the wrong strings (an extern use of lbl_80376B78 then links to
  the wrong one): rename each from its offset in the .o (objdump -t) plus
  the section base.

## Tables back in their units (thread B, 12-18)

- clGameBattle.cpp defines VS_MODE as `static VSRaceRow VS_MODE[8][3][2]`
  ([cup][class][round]: laps, time limit, bonus).
- model.c = MJObj_ColorFloat.c + model.c and defines its three class
  records (`MJObjClassInfo g_mjobjClassInfo = { model_jobj_ClassInit };`
  and the two MObj ones, .data 0x803F57E0). The records lie in the reverse
  order of their init functions, as a sysdolphin file written last function
  first would give them (each record behind its init function); not tried,
  nothing else in the unit depends on it. MObjClassView was 4 bytes too
  long (0x58, the class records are 0x54).
- Merging a caller whose private prototype had `unsigned char` parameters
  into the unit whose definition takes `int`: the masks at the call site
  (`clrlwi`) come back with `x & 0xFF` arguments. `(unsigned char)x` casts
  give the same instructions but load the first argument before them.
- ISESlot.c pool (.sdata2 0x806D26C8: 0.0, 8.0, -1.0, 1.0, 10.0), not
  solved: the exception table says the functions were generated in text
  order (ItemSpawner_TimedRemapAndSpawn first, it uses 1.0, 10.0, 0.0), yet
  the pool opens with the three constants of ISESlot_FrameUpdate (0.0, 8.0,
  -1.0, in its order). Literals give 1, 10, 0, 8, -1; reversed source with
  `-inline deferred,noauto` gives the same. Something generated before the
  first function used 0.0, 8.0 and -1.0 and left no code: most likely a
  weak copy of an inline function holding that part of FrameUpdate, dropped
  by the linker as a duplicate. tools-free helper for such tests:
  the reversal recipe above (declarations and inline helpers first,
  prototypes, functions last to first).
- ShadowBillboard.c defines g_pcCourseCams (66 entries, .data 0x803F9F30);
  the 4 zero bytes in front of it were alignment, not an object.
- GetKartParamBlock.c defines its tables (.rodata 0x80317680..0x80317948):
  one `[3][3]` pointer table per character, the table of those, and the
  `[16][3]` cc-variant table of which only 8 rows are set. The parameter
  sets themselves are the data-only unit src/game/KartParamSets.c (ex
  autodata rodata_80383CF8.c; between RaceVoice and clLiveTest in link
  order, so it was its own file in the original).
- `extern:` renames (tools/postprocess_extab_user.py) undefine the compiler's
  object under its own @N name before renaming it, so the same TU may define
  the target name explicitly: CardSetupFlowDraw and CardCreate_Page define
  their RTTI type names (g_rttiName_clRsCard, lbl_803100EC, ...) among their
  other .rodata and keep `extern:` for the compiler copies. make_undefined
  cuts a section back to its last defined object when only undefined objects
  follow it, which drops those compiler copies from the link. A unit whose
  .data now starts on an 8-byte boundary must leave DATA_ALIGN4(_WEAK)_TUS
  in configure.py.
- Code that reaches a table as `base + 0x630` from the first object of its
  unit's section is often the compiler's own addressing of `static` data:
  ShellPile.c defines its blocks as `static ShellPilePieceDef` /
  `static ShellPileConfig` and writes `cfg = &sPile38`, which compiles to
  the same base-plus-offset code. It does not always hold: making
  ClSound's BGM table static and naming it added an instruction.
  It worked for clCGameKP, BananaTriple, Item_Kumo and Item_SealMissile
  (pool = sSpeedCurves from game/speed_curves.h, then the statics). It
  failed for Item_KartPart's burst tables: a struct copy out of a `const`
  object (static or global) is scheduled above the preceding byte store
  `self->sprite.animated = 0`, while the target keeps the store first, as
  the copy from the non-const `extern unsigned char` pool does. The same
  happened for GabyouTriple, Item_NazoNoTamago and Item_Unibo (copies of
  small vectors and tables); those stay in autodata, declared non-const.
- When an autodata file loses its last object that another unit names, the
  linker drops the whole file. An object nothing references (the card pack
  messages, `kCardPackMessages` in CardSaveData_Parser.cpp) needs a config.yml
  `force_active` line. Sign: one section of main.dol is shorter by exactly the
  object's size. In a .cpp the definition also needs `extern const`, since a
  namespace-scope const has internal linkage there.
- PlayerData.cpp is C++ again (12-22, lane 2; "game/card2.cpp"): the whole
  file inside `extern "C"`, file-scope consts `extern const` (C++ gives a
  namespace-scope const internal linkage), and RollRareItem returns
  `(rand() % 20 == 0) ? 1 : 0` (a bare `==` result is a bool, masked with
  rlwinm 24,31 where the target has srwi). The unit is built with
  `-inline deferred,noauto` and its functions written in reverse address order
  (data first, in parse order: pool tables, default names, then the
  functions, then the card field tables). That is what put
  PlayerData_Construct's `int modes[3] = { count, b, c }` template right
  after the names and its two debug literals at the end of the pool, both
  off the unit's .rodata base: the ConstructPool view is gone. Under
  deferred the Reset epilogue fakematch is still needed (the void version
  swaps lwz r0 / lwz r30).
- PlayerDataCard.cpp + PlayerData.cpp (12-22): PlayerData_LoadFromCard and
  two more PlayerDataCard functions print their messages off
  PlayerData's first .rodata object (0x8039C718 + offset), the same sign that
  joined CardSaveData_Parser and CardUnpackLegacy, so card2.cpp most likely
  starts at PlayerDataCard. The one obstacle is PlayerData_AllCupsCleared3rd
  between them, which matches only under GC/1.2.5n: the target checks the
  eight cupRank bytes as `lbz 442(r3)`, then six times `lbz 443(r3); addi
  r3,r3,1`, then `lbz 443(r3)`. GC/2.6 (also C++ with -inline deferred)
  unrolls the plain loop to `lbz 442..449(r3)` (32 of 56 lines off). A 2.6
  form of that loop would let the three units merge.
  Tried again 12-23 (lane 2, harness under the unit's flags): only GC/1.2.5n
  gives the `lbz 443(r3); addi r3,r3,1` steps; 1.3 through 2.7 all give
  the folded 50-line form. Under 2.6: a signed char or short index keeps
  the pointer step but never unrolls (opt_unroll_loops, opt_unroll_count,
  ppc_unroll_factor_limit/instructions_limit change nothing); int loops in
  every shape (do/while, counting down, `*r++`, `p` stepped by one byte,
  `cupRank[0][0]` off a row base, inline Cleared/Rank/Row helpers, goto,
  break then test) fold to constant offsets; optimization_level 1/2 and
  optimize_for_size give a rolled loop. PlayerData.cpp built whole under
  1.2.5n is far off (1843 lines differ), so card2.cpp is not a 1.2.5n file.
  The .sdata2 pool 0x806DA080..0x806DA120 says the same: PlayerData's
  table names (VERSION, COUNTRY, ... MISS-GP) come first and
  PlayerDataCard's code literals ("MKA", "%c", "\n") after them, which is
  one file's parse-then-generate order; as separate units PlayerDataCard's
  literals would come first (own_pool: "order of literals").
- CardCreate_Page.cpp code strings (12-22, lane 2): the 22 functions that
  addressed `lbl_8030E598 + off` run from CardRW_ErrorDisplay to
  SystemInfo_UI, so the order problem was not a TU boundary. All 219 offsets
  are literals now (-rostr keeps the pool order, since the data section
  stands before every function). Two things needed a name: the card R/W
  status line "   %02d   %02d   %02d" (its slot follows ErrorDisplay's
  messages, ahead of every page that prints it, so its first user was
  probably a routine that is not linked; `sCardRwStatusFormat`), and the
  local-initialiser templates of the day and variant names (three objects,
  copied with `*(const DayNames *)kSystemDayNames`; one 17-word array gave
  an extra `addi` base). After the change every `@N` of the unit moved:
  remap the json block by (section, offset) before the build. The menu
  tables' 159 labels are literals too; the templates and the RTTI names
  then go behind the tables. Still named: the ten strings ahead of the
  shared float table ("50cc URA" .. "Take All", users s_cardCreateCc*Names
  and the four .sdata option lists), because FlashFadeOverlay_Draw reads
  its eye/up/target vectors as `lbl_8030E598 + 0x80` (the table's first
  nine floats); that anchor has to go first. Tried 12-22: the strings as
  literals in their tables moved ahead of `#include "game/shared_unused_vecs.h"`
  and speed_curves.h keep the pool, but FlashFadeOverlay then reads
  sSharedUnusedVecs off its own symbol (+0, +4, ...) instead of the pool
  base (+0x80, ...): 18 lines.
- CardCreate_Page.cpp is a `-inline deferred,noauto` file (lane 2, 12-22
  evening). Its .sdata2 pool (0x806D2C70..0x806D2EA0) opens with the data
  tables' strings, then MIRROR/PHOTO and the {5, 0} pair (CameraTest and
  SpeakerTest locals), then the day and model names (ClockSetting and
  SystemInfo locals), and only then the code literals from ErrorDisplay on.
  Local initialiser templates are made at parse time in deferred mode and
  the code literals at generation, so this is the parse order of a source
  written last function first. With the functions moved to the end in
  reverse order (prototypes left in place, each C function in its own
  `#pragma cplusplus off` + C_REGION), the four templates are plain local
  initialisers again, the pool is the unit's own and all 90 labels are
  literals; the .rodata day/variant templates come before the RTTI names
  as in the target, the clTestMode base list before the jump tables
  (tools/data_order.json no longer lists the unit), and the named RTTI
  copies are gone. As named file-scope copies the templates had kept the
  pool order but SpeakerTest's copy was scheduled above `stmw`. The status
  line "   %02d ..." still needs a FAKEMATCH: under deferred a static is
  placed at parse time, ahead of every code literal, so a never-called
  routine right after ErrorDisplay prints it (the linker drops it, its
  extab entry too). Remapping the json: extab keys by owning function
  (extabindex relocations), .data objects by size and order.
- csSceneCoinMilage.cpp owns its .sdata2 (12-22, lane 2): the pool opens
  with 0.0, 1.0, 1/30 ahead of every literal of the scene, which no
  function here makes first; a FAKEMATCH never-called fade start
  (`track->Set(0.0f, 1.0f, 0.033333335f)`, defined last so -inline
  deferred generates it first) stands in, and OWN_POOL_DROP_WEAK=1 skips
  the weak std::sqrtf statics. clFlowBtPlease's pool (0x806D9F70) has the
  same 0, 1, 1/30, 30, double head (its Update's fade start and timer)
  but its Draw is generated first and our build makes clPlayerPlate's
  1.0/0.0165 there; not landed. When checking by hand who reads a label,
  grep only the .s of live units: build/GNLJ82/asm/game keeps the .s of
  units removed since (anon_801D286C, ranking_display, GpPleaseInit, ...).
  own_pool itself reads build/GNLJ82/obj of the units in splits.txt and is
  not affected.
  clFlowEntryBT (0x806DACA8, not landed): 320, 240, 1.0 sit between Draw's
  6.0 and Update's literals although .text is Step, Draw, Update, dtor,
  ctor and the ctor's Sprite(…, 320, 240, 1, 1, 0, 1) would bring 0.0
  along; another dropped routine, left alone (11 labels are not worth a
  FAKEMATCH).
  clFlowGpPlease (0x806D9E20, not landed): with the weak sqrtf statics
  dropped the whole pool matches except the tail, where the target has
  255 before 640/480, all three only in clFilterNode::Draw
  (FlowGpPleaseNodes.h). Computing the alpha before SetSize gives the
  pool but changes the code; SetSize(640, 480) as ints changes nothing.
  NamCamFlow (0x806DA570..0x806DA600, not landed; the rest of that
  autodata file is clEzTop's): the two float pairs at the head are
  `static const float[2]` positions and come out right, but 100.75, 38,
  243.25 and 202 are read as floats and converted at run time
  (`(int)lbl - width`), so as literals they fold away; they sit mid-pool,
  where a named object cannot go under -inline deferred.
- Sci2Card.cpp owns its .sdata2 (0x806D2EB8..F8): the singleton pointer
  first, then the two doubles Sci2Port's inline constructor turns into
  bytes at run time (lfd + fctiwz), then "NONE".."Disable" as literals.
  As literals, or as const objects whose value the constructor can see,
  the doubles are folded into byte stores; declared `extern const double`
  with no value ahead of the header and defined after the pointer, they
  stay loads and land in place. After moving the split, delete the stale
  build/GNLJ82/src/game/Sci2Card.o: postprocess_sdata2 had renamed its
  literals to the old autodata labels (undefined at link).
- CardSaveData_Parser.c and CardUnpackLegacy.cpp were one TU (now
  CardSaveData_Parser.cpp, -rostr): card_unpack_legacy_dispatch reached its
  debug strings off the unit's first .rodata object (+0x2228), and the
  v0/v1 field schemas in its .data name 34 strings that only it uses, in
  the Parser's .rodata. Compiled as C++ inside `extern "C"`, the Parser
  functions keep their code. With -rostr the dispatcher's four messages are
  plain literals; the card pack routine's four messages follow as a named
  object (that routine is not in main.dol). Items.cpp (next) stays split:
  it names g_cardSlotItems / g_ownedItemAliasRows with lis/addi, has no
  data of its own, and nothing ties it to the unit.
- clGame.c owns the nine short strings of its .sdata2 (0x806D4750..90:
  "%s\n", the name-check patterns "\202\162" and "\202\162\202\162" (the
  full-width S, once and twice, searched with strstr), "SS: %s\n",
  "no1:%s\n" .. "no5:%s\n"). The three floats behind them (0.0, 65535.0,
  1000.0, autodata sdata2_806D4790.c) also come out in place from literals,
  but SetCourseParams and SetDefaultCourseParameters read 0.0 and 1000.0
  through `*(volatile const float *)&lbl_...` to pin the two loads between
  the first stores; with literals both loads move to the top (266 and 14
  instructions differ). Tried: literals in the statements, one loop from 0,
  with and without the volatile array pointer. The floats stay extern until
  that fakematch has a natural form.

## Pools still not owned in the 0x80140000 range: leads (lane 3, 12-18)

- clFlowCup.c: the pool starts with pi/180 (double), 0.7, 320, 370 ahead
  of FigureSlot_Tick's 0.0165. The double and 0.7 are UpdateSides' (the
  arrow rotation and scale), 320/370 the music sprite position of the
  constructor: a dropped function generated between FigureUnlocks_Refresh
  and FigureSlot_Tick that rotates/scales the arrows and places the music
  sprite. Not reconstructed.
- resultscene_nm1.cpp: the target pool follows the extab order (Finish,
  GetTitle::Draw, ChoicePanel_Draw, GetTitle::Update, ChoicePanel_Update,
  ...), not the text order, so the original generated the two groups
  interleaved while the text keeps the GetTitle functions first and the
  ChoicePanel ones (and Finish) after them. The -sym on header grouping
  (see CourseMarker.cpp) gives exactly that split if the ChoicePanel
  functions and Finish came from a second file; not tried.
- clFlowGpPlease.cpp: the two "doubles" at the front of our pool are
  std::sqrtf's weak local statics (_half, _three); the linker keeps the
  first unit's copy and drops ours, so the run matches without them:
  `OWN_POOL_DROP_WEAK=1 tools/own_pool_manual.py ...` leaves weak .sdata2
  objects out of the comparison. Still open: clFilterNode::Draw
  (FlowGpPleaseNodes.h) must pool 255 before 640/480 while its code loads
  them and stores the ResCtrl before the multiply. `float full = 255.0f;`
  as the first statement matches the code but pools 255 last; computing
  the colour before SetSize (directly or as an argument of an inline
  fill helper) pools it first but moves the multiply up. Work in progress
  /mnt/project-files/lane3/clFlowGpPlease_pool_wip.diff.
- clCSPartsTARanking.cpp: the constructors' column spacing (9.0, 16.0) as
  a plain static helper defined after both constructors pools 9 and 16
  before the cursor's 394, and the pool then matches (own_pool_manual cuts
  it); the cursor blink needs `float step = 0.125f;` for its fmuls order.
  Left: in the inlined helper the unrolled loop's remainder count and index
  swap r3/r4 (helper taking xs, this, an int declared first, an index from
  7: all the same). Work in progress
  /mnt/project-files/lane3/clCSPartsTARanking_pool_wip.diff.
- clItemboxCheck.cpp (2 constants): with literals FindWithinRadiusXZ
  loads pos->z before 0.0f into the callee-saved registers (f29/f30
  swapped); local declaration order and a Vec local do not change it.
  Tried again 12-23 evening (lane 3): `d.y = 0.0f` in the loop, the
  assignment of py first, four declaration orders: the same 10-line diff.
- PodiumPose.cpp "mspacman" (12-23 evening, lane 3, landed): a long string
  that sits after strings defined later in the file comes from a table
  defined there. g_podiumCharacterNames moved after sPoseJointFmt puts its
  only .rodata literal (the other names are .sdata2 strings) in place; the
  unit's keys from @121 shift by one.

## clGame.c owns its short strings (thread B, 12-18)

- .sdata2 0x806D3600..0x806D4790 is clGame.c's: 561 strings of up to
  8 bytes that its data tables point at (course names, banned name words,
  labels) used to be `lbl_806D....` objects in autodata sdata2_806D3578.c
  and are literals in the tables now. Short strings of file-level
  initializers are pooled where the table is DEFINED, so the order of the
  definitions had to be the target's:
  - the constant data (.rodata 0x80318270.., with the banned-word table)
    stands in front of the RaceData tables (its strings come before
    "DAYTIME");
  - `g_debugLongRoundLabels = { "SHORT", "LONG" }` and the other ten small
    objects of .sdata 0x806CF100..0x806CF130 (g_cupId .. g_syncCupId) are
    defined right in front of g_debugDaytimeLabels;
  - the three marks the name check counts are a file-level
    `static const NameCode sNameMarks[4]` (8 constant bytes go to .sdata2 at
    the definition), not a literal inside the function.
- Method (reusable): replace every label by the text read from main.dol at
  its address (octal escapes for the SJIS bytes), compile, dump the
  object's .sdata2 and diff it word by word against the target range
  (difflib over 4-byte words). Each "insert here / delete there" pair names
  one table or object that is defined too early or too late.
- Left in autodata sdata2_806D3578.c: Sci2Card_BuildRetryReceiptLine.c's
  part (0x806D3578..0x806D3600, lane 2).

## Constants in an order no function explains: look for functions the linker dropped (ShadowBillboard.c)

The constants of playcamera.cpp (.sdata2 0x806D2B68..0x806D2C18) start with
0.5, 1.0, -1.0, 0.0, 0.1 and the degree-to-radian double, although the first
function of the unit uses 70.0f and 0.6f, and 180.0f, pi, 15.0f, 90.0f sit
between the constants of two neighbouring functions. Cause: the small helpers
are ordinary functions, not `inline` ones. `-inline auto` expands them into
their callers and still generates the function itself where it is defined;
its constants enter the pool at that moment. Nobody calls the copy, so the
linker removes it from .text and only the constants remain.

- To test: write the helper without `static inline` at the place its
  constants ask for, compile, and compare the object's `.sdata2` word by word
  with the target range. The callers' code did not change in any of the cases
  here (the copy is expanded the same way).
- A constant that is folded away in the callers (`RotY(m, 180.0f)` becomes
  pi) still shows which helper was generated where.
- Where the constant is known but no helper reproduces the caller's code
  (here 180.0f and 15.0f), the function is marked ASSUMED and left unused.
- Short strings of such a unit that lie among the floats mean `-rostr`.
- `tools/extab_renumber.py` prints "@N is now a .sdata2 object but is renamed"
  once on the first run after the change; the second run is clean.
- Worth trying on the other pools noted as unsolved above (ISESlot.c,
  Terrain.c, shadow.cpp).

## ISESlot.c owns its constants (2026-12-18), with an ASSUMED dropped function

- .sdata2 0x806D26C8..0x806D26DC (0.0, 8.0, -1.0, 1.0, 10.0; the 4 bytes
  behind it are the next unit's alignment). This replaces the two "not
  solved" notes above.
- An ordinary function `ISESlot_Launch` holding the launch step of
  ISESlot_FrameUpdate is defined first in the file. It is generated (its
  constants open the pool), nobody calls it, the linker drops it.
  FrameUpdate keeps the same statements written out.
- Why not one definition: under `-inline noauto` a function is either
  expanded (`inline`, `extern inline`, `__inline`, with or without a
  prototype in front: not generated, pool 1, 10, 0, 8, -1) or generated
  (plain, `static`, `always_inline` pragma: not expanded, FrameUpdate calls
  it). Without `noauto` the plain function is expanded and generated, which
  is the pool AND the code of the launch step, but FrameUpdate then expands
  ItemSpawner_TimedRemapAndSpawn as well (10 calls instead of 9), also when
  remap_item is an ordinary function. Whoever finds what keeps
  TimedRemapAndSpawn out of FrameUpdate without `noauto` can delete the
  ASSUMED copy and call the function from FrameUpdate.

## Terrain.c pool: order explained, ownership blocked by one fakematch (2026-12-18)

- Target .sdata2 0x806D2380..0x806D23B0: 2.0, 0.0, 1.0, 1e6, 2^52, -1e5,
  1e12, 0.5, 3.0. With every label a literal and ONE ordinary function in
  front of the file that has a `ScopedTimer` and uses 2.0f, 1.0f and 0.0f,
  the object's pool is 2, 1, 0, 1e6, 2^52, -1e5, 1e12, 0.5, 3: everything
  but the order inside the invented function. So the original had a
  function in front of Terrain_GetGroundHeightWithPenetration that the
  linker dropped (a ground-height query with a fixed 2.0 offset would fit:
  `pos[1] + 2.0f`, the edge test's 0.0f, `1.0f / b`).
- Float literals are numbered when a function's expressions are built, the
  int-to-float constant 2^52 only when its code is generated. That is why
  1e6 and 2^52 are neighbours only if the timer's destructor was expanded in
  a function generated earlier.
- Blocker: Terrain_InitHeight reads the sentinel through
  `const volatile float &sentinel = lbl_806D2398`, which needs the constant
  as a named extern object. With the plain literal the first function is 2
  lines off (target: load K, load pos[0], store K, load pos[2]; ours loads
  pos[0] first). Retried with the pool in the right order: x/store/z,
  store/x/z, store/grid/x/z and direct `pos[0]` uses, none matches. The
  pool can be owned the moment that read order has a natural form.

## shadow.cpp owns its constants (2026-12-18)

- .sdata2 0x806D24A8..0x806D24D8, autodata sdata2_806D24A8.c gone. This
  replaces the "Not solved, shadow.cpp pool" note above.
- The body of `clShadow::Exec` is an ordinary member `Render()` defined
  behind Exec. Under `-inline deferred` the file is generated last function
  first, so Render's five floats are numbered before Exec's timer constant;
  Exec expands Render (same code as before, `pos` declared before `up`) and
  the linker drops the copy. An early `return` in front of the expansion no
  longer puts 1e6 first.
- "shadow" sits between Render's floats and 1e6: an ASSUMED member
  `SetLight` using a shadow.h accessor is defined between Exec and Render.
- Rule of thumb for deferred units: a dropped function has to be generated
  BEFORE the function whose constants it precedes, i.e. defined BEHIND it.

## A unit in front of extlib.cpp: texconfig.cpp (2026-12-18)

- Two autodata units gone (sdata2_806D2FB0.c, sdata_806CEFA0.c). New unit
  `src/game/texconfig.cpp`, 0x8007D0D4..0x8007D11C (name ours, the original
  one is not known): the weak clSceneInterface table, record, name and
  destructor with their ASSUMED dead-stripped user (all moved out of
  extlib.cpp), and `g_texPaletteCompressed` / `g_lightingSetupFlags`
  (were lbl_806D2FB0 / lbl_806D2FB4).
- How the pieces were told apart, reusable:
  - a constant that a file reads from memory is not defined in that file
    (defined there, `flags = g_lightingSetupFlags` folds to `li`), also not
    with `extern const ... = 1;` in front of the use;
  - small-data order is link order. g_texPaletteHeap (.sdata 0x806CEFA0)
    lies in front of TransitionEffect.cpp's .sdata, so texPalette.cpp, its
    only user and far behind in the link order, cannot define it; extlib.cpp
    does;
  - the compiler emits a class record (`__RTTI__`) at the END of a file. A
    record that lies in front of a variable of the "same" file therefore
    belongs to the file before (here: record 0x806CEF98, variable
    0x806CEFA0).
- The destructor has an exception-table entry (the first of the old
  extlib.cpp range); dtk reports "Mismatched splits for extabindex" until
  the new unit gets that pair.
- tools/data_order.json and docs/notes/rtti_classes.* name the unit of a
  table: update them when a table moves.

## Small things from 2026-12-18

- `tools/extab_renumber.py --write` puts the entry of a NEW unit at the end
  of tools/extab_user_renames.json. Every lane that adds a unit does the
  same, so the next rebase conflicts there. Move the new entry next to a
  neighbour unit's entry before committing (text edit, then `json.loads`).
- land.sh stopping with "rebase conflict" leaves the rebase open: resolve,
  `git add`, `GIT_EDITOR=true git rebase --continue`, reconfigure, rerun the
  chain. Do not chain the landing behind `&&` after a rebase that can fail:
  a failed step skips the log reset and the old LANDED line is still there.
- clGame.c takes the 255-float speed table from `game/speed_curves.h` (was
  an inline copy named NameCheck_CardName_rodata_80318270). Inline copies
  that are still written out in other lanes' files (same 0x3FC bytes, first
  floats 1.0, 0.7, 0.9; replace by the include and mark the symbol
  `scope:local`): RaceScene_RenderPass.cpp, DrawEffectKartFx.c,
  TornadoFlight.c, BoomerangItem.c, BiribiriLand.c, clCSPartsWindowArrow.cpp,
  clCSScenePlayDemo.cpp, clCSSceneTest.cpp, MapEffectFA.cpp,
  clFlowBtPlease.cpp, PlayerData_GrantItem.c, clEnemyThink.cpp,
  Sci2Card_BuildRetryReceiptLine.c, RankLog_rodata.inc,
  car.cpp, and the autodata units rodata_802E89A0.c,
  rodata_8032D098.c (their first object). rodata_803C2840.c went into
  clYokome.cpp on 12-22: an autodata file that starts with this table is
  the head of the .rodata of the unit behind it.

## KartJointData.c: the kart joint names and animation tuning (2026-12-18)

- New data-only unit `src/game/KartJointData.c` (`-rostr`): .rodata
  0x80313648..0x80315378 (258 joint names, written as literals in the
  tables), .data 0x803FE918..0x803FED28 (20 tables of 13), .sdata
  0x806CF018..0x806CF0D0 (g_kartSteerStep and the 44 g_kartAnim* floats).
  rodata_80313648.c is gone; data_803FE8D8.c keeps the printer state
  records in front (lane 2's), data_803FED28.c and sdata_806CF0D0.c hold
  what follows (CardSaveData_Parser.c's side, lane 2's).
- Why a unit of its own: its users (KartItem.c, KartPreviewObj.c) are far
  away in link order, and in all three sections the block ends where
  CardSaveData_Parser.c's objects begin. It may well be a header that file
  included first; whoever joins the card units can turn KartJointData.c into
  that header.
- Splitting an autodata file by hand: every part needs the `#include`s and
  the `extern` block of the original; the range in the first comment line is
  only text.

## NamCam.c owns its messages (2026-12-18)

- .rodata 0x802EB4E0..0x802EBA14, autodata rodata_802EB4E0.c gone. This
  finishes the "NamCam.c, tried and not landed" note above: functions last
  to first, `-rostr -inline deferred,noauto`, every `strings + offset` a
  literal, `char request[] = "GET /img.jpg HTTP/1.0\r\n\r\n";` in
  NamCam_PollImage.
- The missing piece was a dropped function: an ASSUMED blocking fetch
  defined behind NamCam_PollImage (so generated just before it) with a
  second request array and the four "ERROR ..." messages in the order
  Socket, Connect, Send, Receive. It explains both the second copy of the
  request text and the four messages standing in front of GetImageHandle's
  other ones.
- A unit in `DATA_ALIGN4_TUS` (configure.py) loses its `.comment` section,
  and mwld then keeps every function of that object, also the ones nobody
  calls: main.dol grows by the dropped function. A unit that needs a dropped
  function goes into `DATA_ALIGN4_WEAK_TUS` instead (alignment pinned,
  `.comment` kept). That is why the old attempt saw "the linker keeps it".
- Exception tables do not keep a function alive: shadow.cpp's and this
  unit's dropped functions have an extab pair of their own.

## CourseEnvironment.cpp, ObjectChain_RenderInZRange: more forms that do not help (2026-12-18)

Starting point is the natural form in the function's comment (20 lines off:
`node` r28 / matrix r27 in the outermost level, target r27 / r28). Tried on
top of it, all worse or equal:
- the `hi >= 0.0f` test as an ordinary function in front (it would also
  explain the 0.0f at the head of the pool without the ASSUMED function):
  28 lines;
- the function as a wrapper around a `static inline` step that recurses
  into the wrapper: 156 instructions instead of 266;
- a local copy of `node` for the matrix part: 205 instructions;
- the drawing part as an ordinary function taking the matrix: 224.
To compare one function of a `-sym on` object (one .text section per
function, objdump mixes the labels up): `powerpc-eabi-ld -r -o merged.o x.o`
first, then disassemble merged.o.

## Mangled names for vtables, RTTI and template destructors (2026-12-18)

symbols.txt takes mangled names with `<`, `,` and `@` as they are, so a
symbol whose mangled name is known needs no entry in
`tools/extab_user_renames.json`: rename it in symbols.txt and delete the
entry. `python3 -I tools/name_mangled_symbols.py <unit.ext>` does this for the
`__vt__` / `__RTTI__` entries of a unit that map one-to-one; a destructor
only referenced from C++ goes the same way by hand. Names that C sources
spell (`ItemEffectBus_Dtor`, `TerrainStepper_Dtor`) keep a readable name and
their entry. Weak RTTI copies (`__RTTI__11clJobRunner` in every user) cannot
be named this way: one mangled name, many symbols.

## clGame.c course reset: natural form, last pool floats owned (2026-12-18)

- SetCourseParams matches with no `volatile`, no pragma and literal floats.
  What it took:
  - the two best-five tables are filled through a walking pointer
    (`for (i = 0; i < 5; ++i, ++p)`), not by index. A walked pointer is
    opaque to the scheduler, so the stores stay in source order and the
    literal loads land between the first stores exactly as in the target.
    Indexing a known global lets the scheduler hoist every load first, which
    is what the `volatile` casts had been papering over;
  - `volatile` on g_raceResultLatest / g_courseRanksInitialized /
    g_latestRaceResult was wrong: it made the rank store hop over the four
    stores in front of it;
  - register order of the constants follows the order the locals come into
    being: `i`, `rank`, `p` declared in that order and the second loop
    written `for (i = 1; i <= 5; ...)` so the 1 lives in `i`'s register;
  - the kart-slot loop is written out in the function, not in an inline
    (the inline moved -1 and the two anchors to other saved registers).
- The constructor and RaceFlow_ResetState_FullColdInit inline a second copy
  (SetDefaultCourseParams). Inside an inline the numbering runs the other way
  (`p`, `rank` declared in that order), and the 1 has to be a local declared
  after them (`longRound`). Without `#pragma opt_dead_assignments off` the
  compiler folds that local away and 0 and 1 swap registers, so the pragma
  stays on those two functions as the one remaining fakematch. Tried without
  it: `i` starting at 1 (always takes the highest register in an inline), a
  block-local or separate counter (changes the loop to pointer increments),
  pointer-bounded loops, a parameter reused as the local, a nested 2x5 loop.
- With the labels gone the three floats (0.0, 65535.0, 1000.0) are the
  functions' literals: clGame.c's .sdata2 now runs to 0x806D47A0 and
  autodata/sdata2_806D4790.c is deleted.
- The constructor's "first driver through the pool anchor" fakematch is
  still there: one plain loop over the seven CPU slots is 140 lines off.

## Terrain.c sentinel, second round (2026-12-18)

Target order in Terrain_GetGroundHeightWithPenetration: lfs K(f1); lfs
pos[0](f0); stfs K; lfs pos[2]; lwz grid. Every plain form gives lfs
pos[0](f1); lfs K(f0); stfs; lwz grid; lfs pos[2]: both pairs the other way
round and K/x in each other's register. Tried on top of the 12-04 list, all
with the literal -100000.0f: (x, store, grid, z); row computed before col;
z read before the store; store first; `g_collisionData.grid` spelled in the
expressions instead of a local; pos read through a struct pointer; K held in
a fresh local, in `best` or in `bestHeight` (declaration or statement).
A single-use local such as z is forwarded to its use, so its statement
position does not matter; the grid load always wins over it. What the target
needs is K evaluated before pos[0] is read while the store still comes after
that read, and pos[2] read before the grid: unknown how to write that
without `volatile`.

## Shared destructors named (2026-12-18)

dtor_80036E40 is `Vec3c_Dtor` (the weak empty destructor of the float-triple
classes, 30 units map their own class's `__dt__` onto it) and dtor_800869D0
is `TextManager_Dtor`. Older notes and board messages still use the address
names.

## clGame.c extab_order entry: what was tried (2026-12-18)

Target: text `clGame() / RaceContext_EnsureSingleton / ~teSingleton<clGame> /
__sinit`, exception tables `clGame() / ~teSingleton / EnsureSingleton /
__sinit`. Measured with GC/2.6 `-inline deferred` on a five-line test file
and on the unit:
- destructor as an explicit specialization in the file (what the unit has):
  text is right, the table follows the text (so the entry in
  tools/extab_order.json stays);
- header inline destructor, no `-sym on`: table order is the target's, the
  code lands right behind the constructor;
- header inline destructor with `-sym on`: table order is the target's, the
  destructor gets the header's section, but `__sinit` is always generated
  into the main file's section, so it ends up in front of the destructor
  (117 bytes of the DOL differ). Moving the object's definition into an
  included file, ending the file on an `#include` (empty, with a
  declaration, with an inline function) and defining the object in the same
  header as the template do not move `__sinit`.
RankLog.cpp and clItemBoxManager.cpp have the same shape (their
specializations live in an .inc).

## PCBCheck_ProcessLinks dead definition, retried (2026-12-18)

Without `base = 0;` and the pragma, base and the walked slot pointer swap
r27/r28 (2 lines). All 24 declaration orders of slot/base/candidate/i, with
`candidate = -1` at the declaration or after the check, leave at least
those 2 lines; so do `base` initialised at its declaration, `slot` declared
in the loop, an explicit walking `slot` and no `base` at all (133 lines).

## PCBComm_Process phase-table clear, retried (2026-12-18)

Target order in the unrolled header copy: `lwz word0; li r8,0; lbz byte0;
la r29,phases`. Every plain loop (`phases = g_pcbSyncPhasePerPcb; for (i = 0;
i < 4; ++i) { CopySyncHeader(sync, slots, i); phases[i] = 0; }`) gives
`lwz; la; lbz; li`, 4 lines off, wherever `phases` is assigned (before
`slots`, in the for init, through a reference parameter), with the clear in
an inline function, a zero held in a local, `do`/`while` loops, or the store
written `*(phases + i)`. Assigning `phases` after the loop (stores through
the global) costs 90 lines of register renumbering, a walked pointer 113.
Only the first store through the assignment itself (`*(phases = g) = 0`,
the marked form) creates the zero before the address.

## A unit can own .sbss that splits.txt leaves unsplit (2026-12-18)

19 `.sbss` ranges (and 18 `.bss`) are still linked from dtk's `auto_*`
objects; `grep '"name": "auto_' build/GNLJ82/config.json` lists them. They
do not show up as src/autodata files. PCBCheck.c took 0x806D1188..0x806D11D0:
definitions at the top of the file in address order gave the target layout
at once (`nm -n -S` on the object), then a `.sbss` line in splits.txt and a
clean build. Doing this first also removed the reason for most of the
unit's `_pN` suffixes: with one definition, each part's private `extern`
with its own type has to go.

## Zero data to its owner: tools/own_zero_data.py (2026-12-18)

`python3 -I tools/own_zero_data.py game/<unit> <start> <end> [--write]
[--reverse]` turns the unit's own `extern` declarations of an unsplit
.sbss/.bss range into definitions and checks the object's layout. Measured
on 15 units (0x806D0FE0..0x806D11F8):
- a C++ unit, or a `#pragma cplusplus on` region, lays variables out in
  definition order (clRom, clInputJAMMA, clItemBox, cLNormal3DWrap, the
  top of PCBCheck.c);
- a C unit emits tentative definitions last and reversed: write them
  highest address first (`--reverse`: NamCam, Backup, DVDLoad, TCPConn,
  PlayStats, CalcSoundDirection, the globals of CreditMgr behind its static
  locals);
- a float followed by a one-byte flag, used through an "initialised?" test,
  is a function-local `static float angle = 90.0f;`. TransitionEffect's
  three camera helpers: the statics stand in the order of the inline
  functions' definitions, not of their callers. Their symbols.txt entries
  become scope:local.
A pointer alone in an 8-byte slot is a unit boundary (section alignment 8),
so ranges start on 8 bytes; CreditMgr's 4-byte piece was only half of its
range. Still unsplit below 0x806D11F8: BootDispatcher/VBlank, model,
SceneFlow, the singletons used by many units, and other lanes' units.

Second round (2026-12-18), corrections to the list above:
- C units: a tentative definition written before its users is emitted
  where it is first used, so "reversed at the top" only works by chance.
  The reliable form is `extern` at the top and the definitions behind the
  last user, highest address first (TCPConn.c's two .bss tables).
- A variable that lands on an 8-byte boundary without reason is the hint
  that the object before it is bigger than it looks: Profiler.cpp's global
  object takes 8 bytes of .sbss, not 1.
- If dtk answers `Cyclic dependency encountered while resolving link
  order: A -> B` after you add a .bss line, A and B are one unit: the data
  order contradicts the text order of two units. DebugTextOutput.c went
  into Profiler.cpp this way (.bss: destructor record, g_profilerBuf, the
  format buffer; `-rostr` moved to the merged unit for the "%s" literal).
  After such a merge check the `@N` keys of the unit in
  tools/extab_user_renames.json by hand: an old `@21` data rename silently
  took the number of a new exception table.
- TransparentDraw.c and SceneDrawList.cpp use the same .sbss
  0x806D10F0..0x806D1100, but they are two units: merged, the entry's
  constructor and destructor get inlined into DMAChannelManager_Init and
  SceneDrawList_Reset, and the target calls them. The data is
  SceneDrawList.cpp's; TransparentDraw.c only uses it. Shared data alone is
  no reason to merge: check for calls that a merge would inline.
- The singleton pointers (g_rankLog, g_drawManager, g_screenEffect ...) do
  not follow the text order of their classes' units: 0x806D109C..0x806D10B0
  holds three of them around a TornadoEffect.c counter. Probably template
  static members emitted where first used; left alone.
  12-25 (lane 2): g_rankLog is car.cpp's (first reader in link order),
  g_itemBoxManager and g_specialFaceMesh are their classes' units' (an
  explicit `template <> T *teSingleton<T>::ms_instance;`); g_shadowAreaMgr
  and g_pInputState fit neither rule.
- clGame.c owns .sbss 0x806D1258..0x806D12E8 (46 globals most of the game
  reads; 2026-12-18): defined in the file's first C++ region in address
  order. The singleton pointer in the middle of the range is the template's
  static member: `template <> clGame *teSingleton<clGame>::ms_instance;`
  after the class defines it at its address. clGameBattle.cpp: its 15
  globals in an `extern "C"` block at the end of the file.

## clCab::Update scheduling pragma, retried (2026-12-18)

Without `#pragma scheduling 603` the body is 12 lines off (the jvs table's
address takes r3 and `this` goes through r30 from the start). Unchanged at
12: the table through a pointer or a reference local, `s` read first, a
`self` copy of `this`, `unsigned short s`, and the table declared as its
owner declares it (`unsigned short g_jvsOperatorBits[16]`, indices 4..6).
Worse: one loop over all three axes (`int v[3]`, 38 lines), three named
locals or an inline `Widen(range, v)` per axis (42), `steer` used directly
instead of `s` (13). BootDispatcher/VBlank zero data: .sbss 0x806D0F88
starts with a static local that CardCreate_Page.cpp also uses and
0x806D0FC8 sits behind Profiler's data, so the boot text code is not laid
out like one unit; not moved.

## Raw `__dynamic_cast` calls back to `dynamic_cast<>` (2026-12-18, lane 2)

Units that called `__dynamic_cast(p, 0, lbl_X, lbl_Y, 0)` with label RTTI
records: clMnCardT0, HudManager, clMnSystem and SceneRoleRender now use
`dynamic_cast<>` (main 8b69ac78a, 22e19b1e4, eb1a3a03d). What helps:

- MWCC emits a cast's RTTI record, name and hierarchy when it *parses* the
  cast, not when it generates the function. The target's record order is
  therefore the order the casts first appear in the source. Small inline
  helpers at the top of the file (`static inline clTimDisp *AsTimDisp(void
  *p) { return dynamic_cast<clTimDisp *>((clCDispInterface *)p); }`, one per
  class, in the target's record order) give that order wherever the casts
  are used (HudManager). clMnCardT0 needed state 8 (pedal / handle close)
  as an inline helper defined before Advance, and clMnCard (its ctor casts
  to clMnCardT0) after clMnCardT0's members.
- The cast target has to be a complete class in the unit. HudManager got
  its six display classes from new types/ headers (clTimDisp, clLapDisp,
  clRecDisp, clRnkDisp, clCoinDisp, clMrrDisp2), cut out of their units.
- When the records sit next to the unit's own data in autodata, give the
  unit those ranges and delete the autodata objects; rename the compiler's
  objects to the target names. A unit that does not own them maps each
  emitted object with `extern:` (clMnSystem, SceneRoleRender, as
  ContinueScene already did): the emitted bytes are dropped at link time.
  Names go to .rodata only with `-rostr`; HudManager needed the flag.
- `tools/extab_renumber.py --write` drops non-extab keys whose number an
  old extab key used (it prints `!! @N is now a .data object`). Add those
  keys back by hand after it runs.

Left, with what was found:

- CardSetupFlowDraw (+ CardPrintFlow): the records (sdata 0x806D08F0) and
  hierarchies (data 0x804EED50) are adjacent to the unit and come out in
  the right order with inline helpers (TimeSpr, Pedal, Handle, then T01,
  Renew). But the names (rodata 0x803EFD10..0x803EFE3C) have
  g_printErrorCaptions (CardPrintFlow's table) between Handle and T01, and
  clSceneInterface's name before the clRsCardT1::run debug strings while
  clRsCard's name ends the range. Defining the table there gives
  everything but the clSceneInterface name, which comes out last. The two
  units are probably one TU; what references clSceneInterface's RTTI
  early is unknown.
- SceneRoleRender + ContinueScene*: ContinueScene's hierarchies use
  SceneRoleRender's records, and g_continueCreditFormats (ContinueScene)
  sits just before them in .sdata: one TU. Its .rodata starts before
  0x803F07A4 (0x803F07C4 is not 8-aligned), in the 12-byte table above.
- TaskBuckets: casts to clMapAnim, whose records are JointTracks's
  (deferred area); TaskBuckets + JointTracks look like one TU.

## Strings back to literals, and keeping the @N keys right (lane 2, 12-18)

- A named `const char lbl_X[] = "..."` that only data initializers use, in
  the order they first name it, was a literal in the original: MWCC
  creates an initializer's literals while it parses it and places them
  where the parse is. `tools/inline_table_strings.py` does the easy case
  (the strings sit right before their table). For the rest, move what has
  to stay ahead (the speed table include, a .data neighbour) and let the
  tables come first: clGame, RankLog (g_titleNames moved up behind
  sBattleTargets, RankLog_titles.inc after it), CourseEnvironment (pool
  defined after the tables), TaMode (`#pragma readonly_strings on` moved
  up). Without `-rostr` or that pragma the literals land in .data.
  Literals of 8 bytes or less go to .sdata2 instead.
- Function-body literals come at the end under `-inline deferred` but not
  always before later file-scope ones; when a unit's functions sit
  between, move the tables above them.
- New literals shift the @N numbers: run
  `python3 -I tools/fix_at_keys.py --shift src/...` (keys right at HEAD)
  or `python3 -I tools/fix_at_keys.py src/...` (places data keys by
  offset in the target object, extab keys by extab_renumber), then check
  with `tools/extab_renumber.py`. A data_order.json entry names such a key:
  a wrong key shows up as a .rodata size change.
- An unnamed `enum { ... }` takes an @N number too: one added to a shared
  header shifts every unit that includes it (clMnYesNoWindow lost
  YesNoPool_string_803C26F0 when PlayerData.h got one). Give header enums
  a tag (`enum PlayerDataSize { ... }`) (lane 2, 12-23).
- `tools/unalias_renames.py [--functions] [--globals]` gives symbols.txt
  the unit's own name where the json only aliased it to an address label.
- A pointer table of strings that sits in autodata right before its unit's
  .data can move into the unit as written (`"..."` literals): long strings
  land in .rodata at parse time where explicit `lbl_` strings stood, short
  ones (<= 8 bytes) make up the unit's .sdata2 when it has none of its own
  (clMiyazaki: 67 literals, sdata2_806D8ED0 gone). Name the new @N in the
  json from the raw object (compile once without the post steps) and shift
  the later keys. Blocked for PodiumPose: its ctor reads the pool's 0.0f
  through a volatile extern (fakematch), and a `global:` literal plus that
  extern shrinks .sdata2 by 8 at link.
- When a unit's .data/.sdata start moves onto an 8-byte boundary, drop it
  from DATA_ALIGN4_TUS / DATA_ALIGN4_WEAK_TUS in configure.py.

- A `const` object that a function in the unit already used before the
  definition lands in `.data` / `.sdata`, not `.rodata` / `.sdata2` (MWCC
  picks the section at the first use). Defining it before the code instead
  makes its value visible, which can fold it (Sci2Card's doubles) or change
  how copies out of it are scheduled (GabyouTriple, Item_Unibo). Those blocks
  stay in autodata for now; the autodata file says why.

- String literals and explicit `const` objects share `.rodata` / `.sdata2`
  in the order the compiler meets them: a literal when the function that
  first uses it is compiled (inline bodies at their call sites; an unused
  inline pools nothing), an explicit object at its definition. So a named
  string between literals can still go: define the explicit object (or
  block) right before the first function that uses it, between the
  functions whose literals come before and after it (ClSound.c's
  `clStream_fade_rodata_8037CF74` before `clStream_fade`, `ClSound_rodata_8037D058` before
  `DrawSoundEvents`). The object must not be used before its definition
  (see the `.data` note above).
- 12-24 lane 2 pass (below 0x801D0000 and the card units): try each name with
  `str2lit`, then `at_label_remap.py apply --write`, then a build; without the
  apply step a trial usually fails, because the new literal shifts the `@N` keys. A
  build that matches can still leave `"@N": "lbl_X"` data keys one off: run
  `data_key_check.py --write UNIT` and rebuild until it says fixable 0
  (clMnCardT01 needed two rounds). First check that the name is read by code
  at all (`grep -cw NAME FILE` above 1): a name used only at its definition
  stays an object.

## clNormal3D PrepareRotations pointer call, retried (2026-12-22)

- The direct call `clNormal3D_CountJObjs(self, self->root, 0)` (also as
  `(&f)(...)`, `(*f)(...)`, or through a one-line inline) leaves
  PrepareRotations out of line: 350 instructions in
  Object_DriveAnimAndSkin instead of 463.
- `#pragma auto_inline off` (or `dont_inline on`) around
  clNormal3D_CountJObjs makes the direct call match in
  Object_DriveAnimAndSkin, but the counter itself then loses the four
  levels of its own recursion that the target has expanded (86
  instructions shorter). So the counter is an inline candidate in the
  original, and still PrepareRotations got inlined: not explained.
- The block written straight into Object_DriveAnimAndSkin: 132 to 144
  lines off for all six orders of `joint` / `index` / `clearIndex` at the
  top, block-local declarations, and one shared index.
Check the whole unit after such a change (`diff` of every function against
the HEAD compile), not only the function you are looking at.

## VBlank.c was the head of BootDispatcher.cpp; three zero-data signs (2026-12-22)

- **Two units whose variables alternate in .sbss are one unit.** The bytes
  VBlank.c used (0x806D0F8D, 0xF94..0xF99, 0xFA0) stood between variables
  only BootDispatcher.cpp used (0xF8E, 0xF90, 0xF9C). Two units would each
  have a contiguous block. Other signs agreed: adjacent .text, BootDispatcher
  never called one of the accessors (it reads the bytes itself), and
  g_frameClearColor, written by the first accessor, is BootDispatcher's
  .sdata. The merge matched at once with BootDispatcher's flags; the small
  leaf functions get no exception table.
- **A dtk symbol in the middle of a buffer is not an object.**
  `crc32_bss_8051D7C8` (0x768B8 bytes, no user) directly behind
  g_backupBufferTexture (0x1F748): the two sizes add up to 0x96000 =
  640 * 480 * 2, one RGB565 frame, which is what GXCopyTex writes there.
  Check the sum against the size the code works with before defining two
  arrays.
- **Order of a guarded local static.** A scalar with a non-constant
  initialiser is laid out value first, guard behind (`count$N`, `init$N+1`;
  target: word at 0x806D0FA4, guard byte at 0xFA8). An object with a
  constructor comes out guard first. `static int count = 0;` has no guard at
  all, so BootStateStruct_RefreshIfDue uses an inline function that returns 0
  (ASSUMED). symbols.txt takes the compiler's names with scope:local; the
  numbers move when locals are added above.
- A guarded static used by one unit but standing in another unit's .sbss
  (g_flashUpAngle, head of BootDispatcher's data, only user
  FlashFadeOverlay_Draw in CardCreate_Page.cpp) is defined as a plain global
  in the owning unit and marked ASSUMED: the user is a C region and needs a
  linkable name.

## Class-name string fakematches, lane 3 (2026-12-22)

- PodiumPose.c: `clCSPartsPlatform::PoolNames` is gone. With `-inline
  deferred` and the functions in reverse text order the RTTI names (with
  the base's "clCSPartsInerface") come before the file names the
  constructor and Spawn pool. Renumber the unit's `@N` keys afterwards
  (string keys by .rodata offset, then extab_renumber.py --write).
- RaceHudResultTA.cpp (already deferred): without PrintClassNames the
  clCSPartsAppearGhost / clCSPartsInerface / clCSPartsMsgWindow names land
  at the end of .rodata, after DrawMessage's "Staff ghost" literals; the
  target has them before. Making the destructor the key function (declared
  first) changes nothing.
- clCSScenePlayDemo.cpp (`-inline noauto`): without PrintClassName the two
  names come out derived first ("clCSScenePlayDemo", "clSceneInterface");
  the target has the base first. A deferred, reversed attempt was not
  finished (the DeleteView namespace block needs splitting by hand).

## Zero colour templates in .sbss2/.rodata, lane 3 (2026-12-22)

- A load from a zero 4- or 8-byte object (`lbl_806DCFxx` in .sbss2) followed by
  field stores is the compiler's template for a local aggregate initializer.
  Write `GXColor c = { r, g, b, a };` (C++) or `RGBA8 c = { 0 };` plus stores (C,
  which rejects non-constant initializers), placed where the copy happens (a
  nested `{ }` block after an early return), and add the unit's `.sbss2` split.
  Done: DListUtil (4 DebugDraw fns), SceneFog_SetColor.
- PcbConn.cpp lbl_806DCF10/14 (12-23, lane 3, not done): TCPConn_Readable and
  _Writable copy one 8-byte zero object (two 4-byte symbols, no owner in
  splits) into their select() timeout. `RecvTimeout timeout = { 0, 0 };` in
  both inlines gives two templates (@50, @181, 16 bytes), so the original
  shares one object; left as the two externs.
- clCSSceneAttract DrawColoredQuad: the same rewrite makes `-inline deferred`
  inline the function into seven Draw methods (.text +0xFB8). Left as the
  extern-template copy; a `#pragma dont_inline` would be an invented pragma.

## KartItem.c: 104 table strings back to literals; the function strings stay (2026-12-22)

- The model file tables (`mario_shadow_dat` .. `s_specialCharacterEntries`)
  and the five `g_jointName*` pointers named 104 `lbl_802EAxxx` strings in
  address order, so they are literals now: the tables moved up to where the
  strings stood (with the 120-byte .data block that precedes them), then
  `python3 -I tools/fix_at_keys.py --shift` and extab_renumber. A string
  two tables name twice is still one object (the compiler reuses equal
  literals).
- Not done: the 17 strings the functions use (`item_bazooka*`, the jobj.h
  assert text, the Mametchi/Waluigi/Monster/Peach joints,
  `chara_koopa_fire_null_joint`). As literals at their use sites they come
  out in source order (assert, Mametchi.., koopa fire, bazooka); the target
  has bazooka, assert, Mametchi.., koopa fire. The bazooka and koopa strings
  are both in KartDriver_InitFull, with the Mametchi block between them, so
  the original function order or an inlined helper differs from the
  source. Whoever restores the order of those functions gets the literals
  for free.


## BootDispatcher.cpp strings (2026-12-22)

- The notice table moved to the top with its nine strings as literals, and
  twelve function strings are literals at their use sites. The three unused
  "alloc memory" strings are explicit objects at the end of the file.
- The two `clLibrary::backupBuffer error` messages keep their names. Target
  order: backupBuffer messages, then the overlay's "BD ID" strings; but the
  overlay (Frame_PostDrawOverlay) is compiled before
  Frame_PostDraw_BackupBuffer. Tried: the copy block as a `static inline`
  defined ahead of PostDrawOverlay. No change, which confirms that an
  inline's literals are pooled where it is expanded, not where it is
  defined. So some function compiled before Frame_PostDrawOverlay expands
  the backup copy in code that leaves no instructions; not found.


## Terrain.c pool, 12-22 recheck

Nothing new against "Terrain.c pool: order explained, ownership blocked by
one fakematch (2026-12-18)": own_pool.py still stops at the
`const volatile float &` sentinel, and three plain forms of that read
(initial/x/store, x/store, store/x) all pool in first-use order.


## own_pool.py leftovers on 12-22: what the list still holds

After lane 1's pass the `--list` units all fail, so the list is a list of
puzzles, not of mechanical work. Run on the 22 units with text
0x80140000..0x801E0000: "order of literals" (clCSPartsTARanking,
clCSResultChallenge, resultscene_nm1, clFlowEntry, clFlowCup,
clFlowKart_Init, KartInfoPanel), "compiled pool is longer" (clFlowRound,
clFlowGpPlease, FlowPanel, TextRenderer_DrawEntry, DisplayContext), a label
that is not a float (clFlowCard, clFlowBtPlease, clButtonLamp), a literal
where the source needs an object (KartMovement `*(const volatile float
*)&`, PlayerDataCard, clEnemyHitPosture), text changes (clItemboxCheck),
.ctors changes (clEnemyThink), padding (PodiumPose).
- KartMovement.cpp (lane 3, 12-22), half done, diff in
  /mnt/project-files/lane3/KartMovement_pool_wip.diff:
  - 0.5f (0x806D9704) is pooled by PitchUpAndLift only when it reaches
    sin/cos through a float variable: `float angle = 0.5f;` in the caller,
    passed to SetAxisAngle(q, axis, angle). A `0.5f` written in the call
    folds to the double 0.5 and the float lands much later. Text matches.
  - 0.001f (0x806D9710) needs its object for the `*(const volatile float
    *)&` read: `static const float kHorizontalForceScale = 0.001f;` is
    emitted at the right place in the pool.
  - Still wrong: 10.0f (0x806D973C, first read in UpdateGroundContact)
    sits before UpdateSuspension's 0.1f, and the tail is 0.0 (double),
    -0.5, -1.5, -2.5 (speed curves) before KartMovement_Init's 0.95/35,
    although Init comes first in .text. Maybe the Car_*/SpeedCurve
    functions were inline in the original and only emitted at the end.
  - own_pool then also needs the json @N keys renumbered (@554 collides).
  - Tried for the rest (diff on top of the first one:
    /mnt/project-files/lane3/KartMovement_pool_wip2.diff): `extern const
    float kGroundProbeHeight = 10.0f;` defined just before UpdateSuspension
    puts 10.0 before 0.1 as in the target, but the compiler still folds
    the object to a literal in UpdateGroundContact (a second 10.0 in the
    pool). Init's 0.95/35 as `const float` objects defined at the end of
    the file land in .sdata, not .sdata2, because Init needs a forward
    declaration. So neither is the original form.
- MnPromptPair.cpp is a false positive: the tool says OK, but its four
  constants are the named prompt positions in the shared block at
  0x806DA848, which sits between the clMn units' pools; dtk then reports a
  link-order cycle. Leave them extern.
- clFlowEntry.cpp (-inline deferred,noauto): target 0, 1, 0.0165, 6, 320,
  240, 1.5, 3, -1; compiled 0, 6, 0.0165, 1.5, 3, -1, 320, 240, 1
  (Poll, Draw, Update, destructor, constructor, the reverse of the source).
  The target has the constructor's 320/240 between Update's 6 and its
  1.5/3, which no order of the five functions gives.
- Lane 1, 12-22, the result-screen half:
  - PodiumPose.c: besides the padding (needs `"#preserve_comment": "1"`),
    lbl_806D7A88 is read through a `const volatile float` in the
    PoseChar ctor's fakematch; as a literal the ctor schedules differently.
    Its ctor now has the rename `__ct__8PoseCharFiiPC4Vec3P4Vec3Pf` ->
    PoseChar_ctor (own_pool compares functions by target name).
  - KartInfoPanel.cpp (not deferred): target 255, -1, 1, 0; the ctor uses 0
    (x, y) before 1 (alpha) in every form that keeps its code. The ctor's
    position and alpha block is exactly `KartInfoPanel_SetPos(this, 0, 0);
    KartInfoPanel_SetAlpha(this, 1)` inlined (text identical), but that
    still pools 0 first; any order that pools 1 first changes the code.
  - clCSPartsTARanking.cpp (deferred,auto, -sym on): target 9, 16, 394;
    394 is the inlined Cursor() in the init list, 9/16 the ctor body.
    Defining Cursor() after the ctors, or the body as a helper, does not
    move it.
  - clCSResultChallenge.cpp (47 of 47 entries) and resultscene_nm1.cpp
    are pooled in another function order altogether, i.e. the same
    generation-order problem as their extab_order entries.
- Lane 2, 12-22:
  - clFlowRound.c: target pi/180 (double), 320, 388, then the slot-tile
    tick (0.0165 640 12 15 1, int-to-float magic), then RoundTiles_SetState
    (0 0.7 10), the decide block (1/60, -1), Draw, Update, ctor. Plain
    static helpers between SetState and `#pragma defer_codegen off` are
    generated in reverse order before SetState, so PlaceArrows,
    CreateTitle (the ctor's title block), a slot-tick helper and a Decide
    helper (before SetState) give exactly the target pool. But the
    slot-tick code (the switch over the slot state, case 5 creates the
    sprite) is too big to be auto-inlined into Update: no pragma of this
    compiler changes that, and splitting case 5 out (nested helper) still
    leaves a call. Unsolved; the fakematch pragma and comment in
    RoundTiles_SetState can only go once the pool is owned.
  - clFlowGpPlease.cpp: own_pool now skips MSL's weak sqrtf
    `$localstatic` doubles at the front of .sdata2 and reads relocations
    from every `.rela.text` (-sym on). With that, `"#preserve_comment"` and
    the extab @N keys renumbered, everything matches but one: the target
    pools 255 before 640/480 in clFilterNode::Draw, while the code keeps
    SetSize/Show before the colour. Computing the alpha first pools 255
    first but schedules the multiply earlier; a `float k = 255.0f` local is
    folded and pooled late. Unsolved.
  - clFlowCup.c and clFlowKart_Init.c own their pools (12-22): small plain
    static helpers (TurnArrow, CreateMusic, CountDown, StopTimer;
    SetupDrivers) placed so that the reverse generation order of
    -inline deferred pools their constants first. Keep each helper small:
    a big one (the whole UpdateSides, the whole decide block) is not
    auto-inlined. Moving a block with local arrays into a helper can swap
    their stack slots; reorder the declarations.
  - PlayerDataCard.cpp: its "doubles" are the card field names (VERSION,
    COUNTRY, ...) at 0x806DA0C0..0x806DA11C, read by PlayerDataCard.cpp and
    PlayerData.c, and PlayerData.c alone reads 0x806DA080..0x806DA0BF in
    front of them although its .text comes after PlayerDataCard's. So the
    run 0x806DA080..0x806DA120 is one unit's: the PlayerData* units between
    0x801D4118 and 0x801D7920 look like one original file (but
    PlayerData_AllCupsCleared3rd.c builds with GC/1.2.5n). Not merged.
  - Also landed 12-22: clTimeupDisp, clFlowItem (two `x * 0.125f` take the
    factor from a `float k = 0.125f` local: with the literal the load order
    of 0.125 and the int-to-float constant swaps), clRnkDisp (the screen
    position is `static const float sRankPos[2]`: the target reads y at +4
    from x through one base register), clCSSceneGetRace (`(int)0.0f` is
    folded; `float alpha = 0.0f; (int)alpha` keeps the fctiwz), FaceEffect
    (define kGlowOffset in the unit). own_pool refuses to run while a file
    that names a run label is modified; for FaceEffect the definition went
    in through a temporary local commit.
  - When the extab @N keys of a unit shift (any new local or helper),
    renumber them from the own_pool object: match each key's target name
    to the section+offset in the normal build object, then read the
    compiled name at that place in build/own_pool/game__X.o (values may
    carry a `global:` prefix). In a unit without `-inline deferred` a
    plain static helper keeps its own extab entry in the object, so the
    entries of every function after it move: match by function instead
    (`python3 -I tools/extab_remap_by_function.py build/GNLJ82/src/game/X.o
    build/own_pool/game__X.o src/game/X.cpp` prints old key, new key).
  - clMnLabel.cpp (landed 12-22): the pool opens with 1.0/0.0 from
    `Tween_Set(c, 1, 1.0f, 1.0f)` / `(c, 1, 0.0f, 0.0f)` that the code
    reaches only later, and 0.6 sits just before 320. Plain static
    HoldOne/HoldZero before the first function and DimBackground before
    Finish put them there; all three are inlined and stripped.
  - clCpop.cpp: two 0.0 and two 1.0 entries; 0x806DAEC0..0x806DAED8 (0, 16,
    24, 0.5, 1, padded to 8) is read only by the TextRow functions, and
    clCpop's own pool starts at 0x806DAED8, so TextRow looks like its own
    unit again despite the earlier join.
  - ThinkBoxCreate.cpp: the target pools 2.4, the int-to-float constant,
    4.2, then GPCatchup's 60/0.25, i.e. FollowBonus(mode 2) before
    FollowBonus(mode 1) and before GPCatchup, against the source order of
    CalcTargetSpeed. Splitting the ternary into branches does not change it.
  - CardCreditFlow, ContinueScene, BattleContinueScene, clMnCardT01 all
    pool the selection mark's 244, 450, 400 first and 193, 346, 454 later;
    likely one shared inline/helper of the original. Not found yet.
  - ItemBanner.cpp (landed 12-22): own_pool said OK but main.dol differed
    (bss size and 12 lhz/addi words): clRubMark::Update's `unsigned char
    alpha[2] = {0, 0}` copies a compiler-made 2-byte zero object in .sbss2
    (lbl_806DCF70 in the target). The normal build redirects it to the
    extern; with the unit's literals owned it was linked as an extra
    object. Fix: give the unit `.sbss2 start:0x806DCF70 end:0x806DCF78`.
    Check for such `{0, 0}` initializers when a landing moves bss.
  - EnmyFaceEffect.cpp (landed 12-22): Update's case 13/14 constants
    (10, -30, -0.25, 0.75, 0.025) open the pool and its case 9/10 fades
    (0.04, then 0.0333) sit after UpdSlide: plain static FadeOutSlow/
    FadeOutFast before UpdSlide and FadeIn/RiseStep/RiseStart after it
    (deferred: defined last = pooled first).
  - clDNStartDino.cpp: target pools Hinoko::Update's step constants (0.5,
    0.7, -0.5, 0.02, 0.008, 0.01, 0.975, 0) before Spawn's 3/2.5 and before
    the Hinoko ctor's 0, then Draw's 800, then Update's -4400/0.98 before
    SpawnFire's 0.6... A StepEmber helper at the file end plus
    PastGateZ/ShrinkPuff between SpawnFire and Draw give the exact pool,
    but Spawn's FPR numbers change (f2/f3 for 0.5/0.7 instead of f5/f4)
    whenever 0.5/0.7 already exist when Spawn is generated (also with
    Hinoko::Update simply moved last). So the original seems to create
    0.5/0.7 inside Spawn with the step constants right after; not found.
  - clFlowEntryBT.cpp (-inline noauto): target 1000 0.5 (Step) 6 (Draw)
    320 240 1 0.0165 (Update)... with the constructor's fade-sprite
    320/240/1 between Draw and Update, and the ctor's other 0 later (from
    Update). `extern const float` objects there land right but the uses
    still fold to new literals; `static const float[2]` arrays put the
    values right but load through a base register. Same pattern as
    clFlowEntry above (6 then 320/240): probably one shared idiom.
  - TornadoItem.c (landed 12-22): the pool opens with the launch tick's
    tether (0, 0.0873) and fade-out (0.05, -0.2, 0.1047, 1.5) constants
    although TickActive comes first in .text. Plain static Tether and tiny
    FadeAlpha/Fall/TipForward/Slow helpers defined ahead of TickActive
    (tornado_fragments/ti_launch_fade.inc) pool them first; `v + (-0.2f)`
    and `x * 0.2f` needed a float local (`gravity`, `damp`) to keep the
    target load order.
  - CardPrinterChecker_States.c (landed 12-22): the int-to-float double
    sits right after the title's 28.0: the title call is a plain static
    DrawTitle() defined first, which also put "CLEANING START" first in the
    string pool and replaced the never-emitted PoolTitle stub.
  - CarBodyDamage.cpp (landed 12-22): `(float)sin(0.08975979f)` folds to a
    double constant; `float half = 0.08975979f; sin(half)` pools the float.
    Its normal build object is reordered after compiling, so json keys are
    renumbered from two raw compiles: tools/rename_keys_by_place.py.
  - CardPrinterChecker_Draw.c: the target creates each call's float
    arguments before its format string ("200" before "%s", "156 76" before
    "RPS:", "284" before "%02x"); the compiler here makes the string first.
    Float locals, `-str reuse`, C mode: no change. Not landed.
  - clCGameMR.cpp (deferred; pool starts at 0x806D7278 with "clCGame",
    run own_pool with --lo 0x806D7278): target order is Draw's -180/-200,
    then clCGameMRCoin::Draw's constants, Update's, clCGameMRCoin::Update's,
    then the ctor's, i.e. each Coin member right after the clCGameMR member
    that calls it through m60, although .text keeps Draw, Update, dtor,
    ctor, ..., Coin::Draw, Coin::Update. clDNStartDino shows the same
    shape (Hinoko::Spawn after its caller Hinoko::Update, SpawnFire after
    Update, the Hinoko ctor after the clDNStartDino ctor). A callee seems
    to get its constants only after its last caller is compiled; not
    reproduced yet. The ctor also builds the goal line from two MkVec
    calls whose constants the target pools in source order (ours: second
    call first).
  - Tachometer.c: once lbl_806D4E68/70 are typed as the float 0 and the
    int-to-float double (the uint externs in Tachometer_UpdateDisplaySpeed.inc
    are unused, Init's TACH_ZERO is 0.0f) the pool differs only in order:
    the target has RenderDigits' 0.5/1.6/612/443/559/427 before
    UpdateDisplaySpeed's 1.08/15/0/double although UpdateDisplaySpeed comes
    first in .text (with or without its `#pragma auto_inline off`).
  - CardTaskManager_RenderOverlay.cpp and Sci2Card.cpp: solved 12-22
    (lane 2). The spinner "|\-/" is a function-local static (placed at
    parse time under -inline deferred) and the run really opens at
    0x806D3290 with the .data tables' names; Sci2Card defines its pointer
    and two doubles by name, see the Sci2Card note further up.
  - CardSaveData_Parser.c: 0x806D3440..0x806D34A4 are field-name strings
    that CardUnpackLegacy.cpp's tables take the address of (the same shape
    as PlayerDataCard), plus an 8-byte 4byte object at 0x806D349C.
  - clYokome.cpp: the only difference is an unreferenced 4-byte zero at
    0x806DABD4 (no label, so nothing in the target reads it; probably an
    empty string "" from a function the linker dropped) between Draw's
    ">"/"%2d. %s" and Tween::Set's 8.0.
  - clMnCardT01.cpp: the prompt positions set in the constructor are pooled
    in reverse statement order and split in two: 244/450/400 (back handle,
    front handle) open the pool, then Update's constants and the
    int-to-float double, then 193 (back) and 346/454 (front), then
    Select's 60, then the rest of the ctor. Moving the four calls into
    static inline helpers defined elsewhere changes nothing (their
    constants stay at the call site). Same shape in CardCreditFlow,
    ContinueScene and BattleContinueScene.
  - clCpop.cpp: the target has two pools, 0x806DAEC0..0x806DAED8 (TextRow:
    0, 16, 24, 0.5, 1, padded to 8) and 0x806DAED8.. (clCpop, again with 1
    and 0), so TextRow probably was a unit of its own; not split again.

Unit joins found from shared pool labels (12-22). A literal can't be shared
between two files, so a .sdata2 label read by two units (not a named global)
means one file:
- TextRenderer_Draw.cpp now holds CardChar, TextRenderer_GetInstance and
  TexMgr (the glyph cell size tables, then 0.5 / 0.0 / 1.0 / 2.0).
- Scene3D.c now holds clCamera (0.017453292f read by both; clCamera's pool
  follows at 0x806D22F4 without padding). Scene3D matched under clCamera's
  GC/1.3.2 and flags first. What came up:
  - MWCC puts a `const` object into .data instead of .rodata when a
    file-scope declaration is used before the definition (C and C++ both).
    A block-scope `extern` inside the function that uses it keeps .rodata.
  - A literal can change the FPR allocation against the old extern load:
    `float behind = 195.0f;` locals gave back clCamera's registers.
- CardCreate_Page.cpp now starts with CardRW_ErrorDisplay (its 1.0f at
  0x806D2D44 and its strings in the file's .rodata block). It matched under
  the file's flags. Its block goes after the pool (data2c) definitions, so
  that its use of lbl_8030E598 does not come before the definition (the
  .data rule above; not tried the other way). The @N keys moved by place with extab +8 and
  extabindex +12 (the new entry in front).
- csSceneCoinMilage.cpp (own_pool, not landed): own_pool.py now writes
  SJIS bytes in a pool string as octal escapes (its "%s\201\225%s"). The
  compiled pool then starts with doubles 0.5 and 3.0 (MSL math.h's sqrt
  helpers, from cflags_msl_cpp) that the target pool lacks, and 0, 1 and
  0.0333 come first in the target but late in ours (-inline deferred,noauto).
- The other way round, a split: clEnemyFace.cpp's pool held 0.0 and 1.0
  twice, and the first run (0x806DB590..0x806DB5B0, the tire resource ids
  then 0, 0.5, 0.25, 255, 1, padded to 8) is read only by the TireSprite_*
  functions. They are game/TireSprite.cpp now (same flags, its own .text,
  extab, .rodata and .sdata head), and both files own their pools. The
  resource id table is a static const int[2] in TireSprite.cpp: a named
  object is the first thing of a -inline deferred unit's pool.
- clMnYesNoWindow.cpp owns 0x806DAAF8..0x806DABA8. Its pool starts with
  three named objects (the default YesNoPos and two {10, 0} pairs), now
  defined at the top of the file; own_pool.py accepts a run that starts with
  objects the unit defines itself. The target pools YesNo_SetPromptActive's
  2.5 / 2.65 / 2.6 / 0.5 just before the window constructor's constants:
  that block is a plain static helper defined between the constructor and
  the destructor (-inline deferred generates it there; it is inlined and its
  copy is dropped). An inline member called with a constant 0 from the
  constructor does not pool the dead branch's constants, and passing the
  member instead changes the constructor. The pool needs
  "#preserve_comment". own_pool.py's own key renumbering went wrong with the
  extra helper; the keys were mapped again by function (extab) and by place.
- CardPrintFlow.cpp (not landed): the pool starts with the eight key page
  pointers (g_nameKeys*Ptr); defined in the file above DrawError they land
  first and the __sinit still loads them. Then the target has 1.0 before
  DrawError's 640 / 480 / 320 / 240 although Show(320, 240, 1.0) comes after
  SetSize(640, 480); no source reason found.
- clFlowCard.cpp (not landed, lane 2 12-22): with the eight row pointers
  defined above the first function and the three caption tables as
  function-local statics of the CardEntry constructor, the pool head
  (pointers, 0.8/0.65, 340/392, -4/-2.5) comes out right, and so does the
  error-panel block (640 .. "E%d") but the rest follows another function
  order: the target goes on 450, 128, 176, the int-to-float double, 0.05,
  0.025, pi, 255, 0.25, 0.0165, ..., while this source generates 1.0, -2,
  0.0165, 193, 450, 346, 454 and the double first. The pool is a record of
  the original generation order, which differs from this file's. The
  kNameCheck pointers and std::sqrtf's weak statics also sit in the
  compiled .sdata2 (the linker drops them).
  Lead (12-22, lane 2, not tried): tools/extab_order.json's list
  for the unit is the generation order, and it groups by method across
  the classes (every *_Draw first, then the Update and Tick functions,
  the ctors near the end), while .text groups by class (clFlowCard's own
  six, then CardEntry, CardBuy, NameEntry, CoinWait, CardRead, the
  helpers). That is the `-sym on` picture (each file's functions in a
  cloned .text section, see the extab vs .text note): one header per
  class with in-class (inline) members, compiled -inline deferred, would
  give both orders, and the pool would follow the extab list.
  Checked the same day: that does not hold with plain functions. Every
  function in the unit is global (none weak), so none is an out-of-line
  inline copy, and -inline deferred generates plain functions last-defined
  first; a per-class header would keep each class's functions together in
  the extab list, while the list interleaves them (CardEntry_Draw,
  CardBuy_Draw, ..., then the Updates). It reads like a call-graph walk
  from clFlowCard's own Draw/Update/dtor/ctor. Parked: no source form
  known that generates in that order.
- clMnBackTask (its header is read by 83 units) and clEnemyRunInterface
  (a #define alias in a shared header) were not tried.
- The rest of the shared labels are named globals (g_hudPartMask*,
  g_faceIconScale*, g_pedalPrompt*, g_attractFadeFrames): no join from
  those.


## own_pool.py and the ChoicePanel inline header (lane 2, 12-23)

Units that include game/ChoicePanelInline.h (clFlowCard, clFlowEntry,
clFlowEntryBT, BattleContinueScene; later ContinueScene, clMnCardT01,
CardCreditFlow) compile weak copies of ChoicePanel_PlaceTexts,
ChoicePanel_RefreshLayout and ChoicePanel_Update. The kept copies are the
ChoicePanel unit's (0x80160A90..), so the link drops these, and with them
their literals (12.0f, 0.8f, the 0x43300000_80000000 int-to-float double):
the target pools do not hold them. own_pool.py now leaves out a literal that
only such weak copies read (function weak in the compiled object, absent from
the target object), and shifts the literal addresses after it. Not yet
confirmed by a landed unit: none of the four passes the next check.
- With that, all four fail on "order of literals". The compiled pool follows
  the generation order, which for these `-inline deferred` units is the reverse
  of the definition order, each function adding its literals in code order.
  clFlowEntry target 0x806D9960: 0.0, 1.0, 1/60, 6.0, 320, 240, 1.5, 3.0, -1.0.
  Built today: 0.0, 1.0, 6.0, 1/60, 1.5, 3.0, -1.0, 320, 240, which matches
  Poll, Draw, Update, dtor, ctor. The target needs a function reading 1/60
  before Draw's 6.0, and the ctor's 320/240 between Draw and Update, while the
  text order of the target is still Draw, Update, dtor, ctor. Inline
  helpers in the class header (the clFlowCard approach) are the likely
  answer. Not found yet.
- clFlowCard (target 0x806D99EC..0x806D9AF0, 60 objects): the eight keyboard
  pointers open the pool. Defining them in the unit
  (`const unsigned short *const g_flowCardKeysHiraganaPtr = (const unsigned
  short *)g_flowCardKeysHiragana;`) and the three caption arrays as function
  statics of CardEntry's constructor puts them in the right places. What is
  left: 450.0f (0x806D9A48) has to come before NameEntry::Draw's 128.0f (the
  build has it inside NameEntry's constructor), `""` (0x806D9AB4, read by
  CardBuy's constructor) has to come before 20.0f, and CardEntry's
  constructor reads 213, 426, 193, 346, 290, 0.5, 100, 126, `"'"`, 160, 152 in
  the target against 213, 290, 426, 0.5, 100, 126, `"'"`, 193, 160, 152 built.
  SpritePair's constructor (expanded into clFlowCard's) holds 193/450 and
  346/454, but the target pools them apart: 450 alone at 0x806D9A48, 454
  inside NameEntry's constructor group, 193 and 346 inside CardEntry's
  constructor group. No real function generates only 450 that early; left
  as is (no helpers added just for the order).
- clMnCardT01 and CardCreditFlow (12-23, after fable's ChoicePanel move;
  CardCreditFlow with `--lo 0x806DBE08` for the six popup_tables.h strings)
  fail the same way. Both constructors place the coin mark with the same
  numbers: SetFrontPos(346, 454), SetFrontHandlePos(400, 450),
  SetBackPos(193, 450), SetBackHandlePos(244, 450). Only the constructor
  reads them in the target, yet the pool holds 244, 450, 400 at its very
  front and 193, 346, 454 after Select's int-to-float double. That needs two
  generated-and-dropped bodies with those calls; no shared header or other
  unit has such a function (the other mark users, FlowCardCheck,
  clCSSceneNextRaceBT, use other positions), so both stay in autodata.

## Class names left in a string pool: three real causes (12-22)

The "uncalled diagnostic member that prints class names" marks hide an
ordinary class fact. Read where the name sits in the target pool:

- **A base name alone at the very end of the pool** (clCSSceneCardBrowse,
  "clCSPartsInerface"): the unit saw the base with inline slots and an inline
  destructor, so it emitted the weak base table (and its name) that the
  linker later dropped. Give the unit the same view of the header (here: do
  not define `CLCSPARTS_EXTERN_DTOR`).
- **`clSceneInterface` before the scene's own name** (clCSScenePlayDemo):
  `#define CLSCENEINTERFACE_WEAK_TABLE` before the header, as
  docs/matching_rules.md already says.
- **A class's names after another class's but before the literals of its
  own member** (RaceHudResultTA, clCSPartsAppearGhost): in a deferred unit
  the order at the end is [class action of the last queued key-function
  class] [all normal functions, reverse order] [remaining class actions,
  each followed by that class's inline members]. A member whose literals
  follow its class's names and whose code is the last function of the unit
  is an inline member (defined in the class body); it comes out weak at the
  same address.

Probe that shows the order quickly: add `Print_("QQ_long_enough")` calls
(over 8 bytes, or the literal goes to .sdata) to each function and run
`strings` on the object.

## data_order.json units, 12-22 (fakematch thread)

- **extlib.cpp: entry removed.** The compiled .rodata already has id2 and the
  two assert strings in target order, and the 8-byte padding comes from the
  next unit's alignment. Every other entry is still needed, section by
  section (clFloatCntSchedule, clEzMenu, clTimeupDisp: .data, .rodata and
  .sdata each fail alone; clYokome, clMnPopup, CardCreate_Page fail whole).
- **Class data order is a stack (measured again).** A class with a key
  function is pushed when that definition is parsed (before its body is
  generated); a keyless class is pushed when generated code first names its
  table; the stack is emitted last in, first out. A constructor names the
  base table first, a destructor the derived one first. Names follow the
  type-info construction: a derived class built first pulls its ancestors'
  names after its own.
- clEzMenu (not deferred; target tables: clEzMenu, clIntCounter, weak
  clCounterInterface; target names: clEzMenu, clSceneInterface,
  clCounterInterface, clIntCounter). Including types/clIntCounter801F.h at
  the top instead of the end gives the target's names and .sdata order with
  no reordering, and tables clEzMenu, clCounterInterface, clIntCounter: only
  the last two are exchanged. The target order needs the base table named
  before clIntCounter is pushed, i.e. a constructor expansion before the
  clEzMenu destructor is parsed; no kept function of the unit has one (only
  `__dt__12clIntCounterFv` names the two tables). In-class counter
  destructors emit nothing (no reference); NamCamCounters.h's fully inline
  classes give clCounterInterface, clIntCounter, clEzMenu (the reverse).
  The FlowFader rename at the top of the unit is only there because
  header is included at the end.
- clEzMenu, second round (12-22). What the target's tail says: text is
  [.cpp functions][Destroy][~clIntCounter][~VHolder<clIntCounter>][sinit];
  .data is [clEzMenu base list, table][clIntCounter base list, table][0xC
  zero bytes = the dropped weak clCounterInterface table]; .sdata records
  are Scene, EzMenu, Counter (dropped), IntCounter; names are EzMenu, Scene,
  Counter, IntCounter. Measured under -sym on:
  - the .text sections follow the order the files are first included (the
    .cpp first), not where their functions are parsed; `__sinit` goes into
    the section of the unit's last generated function. Hence the counter
    header at the end today: included at the top, sinit lands right after
    the .cpp's functions (1338 bytes differ).
  - an out-of-class `clIntCounter::clIntCounter() {}` before the destructor
    (dead code, the linker strips it) names the base table first and gives
    the target's .data and .sdata with no reordering (pop order clEzMenu,
    clIntCounter, clCounterInterface), but the names then come out
    IntCounter before Counter, and the text order above is lost. The same
    happens with the base destructor defined out of class with `inline`,
    and with an out-of-class base constructor. A non-inline out-of-class
    base destructor gives the same tables with a strong base table (wrong:
    the target's copy is dropped).
  - so no arrangement tried gives tables IntCounter-then-Counter together
    with names Counter-then-IntCounter; in every measurement the names
    follow the pop order. The entry stays whole.
  The binary has a real out-of-line `clIntCounter::clIntCounter()` at
  0x80218B28 (FlowFaderI_ctor in symbols.txt), so the counter constructors
  were not inlined everywhere; a restoration of the counter classes should
  start from that.
- **clTimeupDisp: entry removed (12-22).** The inline base destructor
  `virtual ~clTimeupInterface() {}` was the cause. Defined out of class and
  not inline, in front of the clTimeupTime constructor (where the target's
  text and extab order already had it), it is the class's key function and
  queues clTimeupInterface before clTimeupTime; with `-inline deferred`
  instead of `deferred,noauto` the default inliner still expands it in
  ~clTimeupTime. Tables, records and names all come out in target order.
  What to take from it for the other entries and for `noauto` units:
  - a small destructor that the target shows both out of line (in the
    middle of the unit's own functions, not after them) and expanded in a
    derived destructor can be an ordinary non-inline function that the
    default inliner picked up. `noauto` hid that here: with it the
    function had to be written `inline` to be expanded, and an inline
    destructor leaves the class without a key function.
  - under `-sym on` a per-function diff of two objects is noisy (every
    file's functions start at 0 in a section of their own); compare the
    function sizes first.
  - no compiler version gives this order with the inline destructor (1.3
    to 2.7 all the same; 3.0a3 differs from both).
- **clFloatCntSchedule and clYokome: entries removed (12-22).** Two causes.
  - clFloatCntSchedule.cpp: the interface destructors are inline (new
    header clCntScheduleInterface.h) and the unit is not deferred. Signs
    that were there to read: the target's tables are in the exact reverse
    of what the deferred form gave; the derived destructors contain the
    base destructor's body although it lies behind them; and the unit
    "owned" tables whose destructors no other unit needed to call. A weak
    table or destructor that the linker keeps looks exactly like a strong
    one in the image: the first unit in the link that uses an inline class
    gets them.
  - clYokome.cpp was two units plus an autodata file (see
    docs/notes/rtti_classes.md). What gave it away: `Draw` read its format
    strings from a base 0x568 bytes in front of them (the start of the
    real unit's .rodata), there were 4 bytes of padding to an 8-byte
    boundary in the middle of "its" .rodata, and class names stood in front
    of string literals.
  - under `-sym on` the per-file .text sections come in the order in which
    each file's first function BODY is read (a template's when it is first
    instantiated), not in include order and not in generation order: with
    the two interfaces in separate headers, VHolder.h's section came
    between them (clFloatCntSchedule's inline constructor instantiates
    VHolder before the second interface is read).
  - a new unit needs its renames moved by hand: extab_renumber.py only
    writes the @etb/@eti keys of the new block; the function renames of the
    old block stay behind and the link fails with undefined symbols. Move
    the lines (text edit), then `tools/fix_at_keys.py` for both units.
- **CarBodyDamage: entry removed (12-22).** The unit is not deferred: its
  functions are written in address order (the extab order is the address
  order, which both forms give). clDamageAction's destructor is inline: its
  out-of-line copy sits right behind the C7ItemOwners constructor because
  that constructor's exception table is its first user, and the base class
  is queued when ~clDamage (the first derived destructor) is generated,
  between clDamage and clTornadoDamage. The straight form then had one
  thing wrong: three pairs of 12-byte initialiser images in .rodata came
  out in address order of their functions, the target has them reversed.
  Images are allocated when a body is READ, so the two `Work` members and
  `Snap` are inline functions read early (Tornado, Fly, TractorBeam); a big
  inline member is not expanded and its copy lands behind its first caller,
  which is where the target has both.
  Signs to look for elsewhere: a function that directly follows its only
  caller may be an inline member; a base destructor directly behind a
  constructor whose members can throw is an inline one.
- clEzMenu, third round (12-22, after the three solved units): still open.
  - a dropped weak table leaves its bytes as zeros IN PLACE here (measured:
    with the weak clCounterInterface table between the two others the
    linked image has 12 zero bytes there), so the target's zeros behind
    clIntCounter's table do say the base table is emitted last. (In
    clTimeupDisp the weak clYTaskInterface / clCTaskInterface copies vanish
    without a trace; why the two cases differ is not known.)
  - the constructor variant (tables right, names clIntCounter before
    clCounterInterface) gives the same order under 1.2.5n to 2.7.
  - nothing in the target unit names the counter records except the two
    tables (no dynamic_cast), so what allocates the base name first is not
    found. Everywhere else a derived name comes before its base's.
- clMnPopup (deferred,noauto; only the names clMnTaskManager and
  clYTaskManager<clMnTaskInterface> are exchanged). The target order means
  clMnTaskManager's type info was built before the template's own. Did not
  change it: destructor declared first (the table then leaves the unit), no
  explicit constructor, the template destructor defined out of class or
  only declared (the weak table is emitted all the same), Update/Draw in
  the class body, the whole class inline with an inline destructor (the
  table then lands after the template's, before clMnPopup's).

  Second look (12-22, with the stack model): the target needs the weak
  template table BELOW clMnTaskManager in the queue (written after it), but
  a weak table is queued when code first names it, on top. An explicit
  `template class clYTaskManager<clMnTaskInterface>;` in front of the first
  function changes nothing. The straight, non-deferred form (the answer for
  CarBodyDamage) is out: it would write the tables as clMnTaskManager,
  clMnPopup, clMnPopupCoin, the reverse of the target. Note for whoever
  continues: here the dropped weak table sits between two kept tables and
  leaves no bytes, while in clEzMenu the same situation left 12 zero bytes.

  Third look (12-24 15:15Z, lane 1, with fable's "an unread object was
  dropped by the linker" lead): without the data_order entry the unit
  writes the two names right after clMnTaskInterface's (object .rodata
  0x216C, before clMnPopupCoin and the free()/load() strings); the target
  has them after load()'s string, at 0x21B8, behind 4 more zero bytes than
  alignment needs (load()'s string ends at 0x21B1). So the names are
  written after the functions' strings, and a 4-byte object nobody reads
  may sit in front of them. Tried, none moves the names behind the strings
  (all keep Manager before the template, so the pair's own order is
  never the question): `const std::type_info *p = &typeid(clMnTaskManager);`
  after the class (the names go to the very start of .rodata), and an
  unused global function doing `dynamic_cast<clMnTaskManager *>` on a
  `clYTaskManager<clMnTaskInterface> *`, defined right before
  clMnPopupManager_Load or at the end of the file (no change: 0x216C).
  Fable's key-function lead, same day: with Draw declared before Update in
  clMnTaskManager (so Draw is the key function; the vtable slots come from
  the base and do not move, and with the data_order entry the DOL is still
  identical) the names do move behind the free()/load() strings, as in the
  target, but come out template first, then clMnTaskManager, and without
  the extra 4 zero bytes. Reading: under deferred, load() (defined after
  Draw) is generated first and its inlined `new clMnTaskManager` writes the
  weak template table (and its name) before Draw writes clMnTaskManager's.
  The target's order (clMnTaskManager, then the template as its base) wants
  the key function generated before load(), i.e. defined after it, which
  none of the unit's clMnTaskManager members is. Header left as it was.

- Lead for the `auto_inline off` pragmas, not followed up yet (12-22):
  in a unit that is not deferred, a callee can only be expanded when it is
  defined in front of its caller, so first compare the address order with
  the source order. clCSResultChallenge.cpp: clCSResultChallenge_TickHud
  (0xF4) lies in front of its only caller Update (0x9B0) and still is a
  call, and it calls ChallengeResultHud_Update, which lies behind it.
  Either the unit boundary is wrong (Load and TickHud, or TickHud up to
  ChallengeResultHud_AnimExtra, as a unit of their own) or the function
  has compiled-out assertions. Check the section boundaries (padding in
  .rodata / .sdata2, extab order) before trying forms.

## clCSResultChallenge: a whole deferred unit, one pragma left (12-22)

The unit had `#pragma defer_codegen on`, two `.inc` files, an invented
CheckType, three static string arrays and six `use_lmw_stmw` pragmas. All of
that was one thing: the unit is `-inline deferred -use_lmw_stmw on -sym on`
with the functions written highest address first.

- The class names stand in front of the string literals in .rodata and
  `Finish` (the inline virtual) is the first function generated: the class
  is written when its key function is read, before any function.
- Generation is a stack. Functions defined in the source are pushed when
  read; an inline function is pushed when a generated function first names
  it, so it comes out right behind that function (the HudResSet holder's
  destructor behind the constructor, ResTrio's destructor and TextManager's
  constructor behind the HudResSet constructor).
- PtrHolder's destructor is the last function generated and is expanded in
  the class destructor: it is a plain (not inline) function read before
  every other function, in a file of its own (its .text is the unit's
  last), and the unit inlines automatically. clCSSceneAccolade.cpp calls
  the same copy.
- A function whose .text lies at the end of the main file's (ResTrio's
  destructor) is an inline function defined in the main file.
- `use_lmw_stmw` pragmas around single functions can be the unit's flag:
  with the flag on for the whole unit the other functions did not change.
  Measured for all 84 units that carried the pragma (compile with
  `-use_lmw_stmw on` added, pragmas left in, compare with the target
  object): only AssocTree.c, CardSave_Tick_CaptureAndStart.c,
  PlayerData.c, card_save_trigger.c and util/bitpack.c are unchanged, and
  they now have the flag instead of the pragmas. In the other 79 units
  functions outside the pragma regions change, so there the regions are
  real differences between functions (list: `grep -rl "pragma
  use_lmw_stmw" src`); a region that covers exactly the functions of one
  former file is probably a unit boundary.
- Left: `#pragma auto_inline off` around clCSResultChallenge_TickHud.
  Update calls it and automatic inlining expands it (1280 bytes instead of
  1244). Tried without effect: a local, two inline helpers, an early
  return, a switch (changes the code), a destructor declared `inline` in
  the class and defined without the keyword (generated lazily like any
  inline function). Compiled-out assertions (`((void)0);`) stop the
  inlining only from somewhere between 21 and 32 statements, far too
  many to be believed, so the pragma stays. With `-inline deferred,noauto`
  everything else is right but PtrHolder's destructor is not expanded
  (class destructor 368 instead of 456); declared `inline` it is expanded
  but generated behind the constructor instead of last, also when an
  inline function uses it before its definition. Explicit instantiation of
  a template holder does not move its destructor either.

## Coin classes of the challenge games live in CGameCoin.hpp (12-22)

clCGameDK and clCGameMR needed `tools/extab_order.json`: their text has the
unit's own functions first and the coin class's Draw, Update and destructor
behind them, but the exception tables go game Draw, coin Draw, game Update,
coin Update, game destructor, coin destructor, constructor. That is a
deferred unit with `-sym on` whose coin class is an inline class in a header:

- Generation in a deferred unit is a stack (clCSResultChallenge section
  above). An inline member comes out right behind the first generated
  function that names it, also through a virtual call (`shots->Draw()`
  names clCGameDKCoin::Draw when `shots` has the derived type).
- `-sym on` gives the header's functions a .text section of their own
  behind the main file's, so the text is not interleaved while the tables
  are.
- The header is the original's: DK's shot code prints
  `"Start to DKCoin.  %s - %d\n"` with `"CGameCoin.hpp"` and line 902.
  include/game/CGameCoin.hpp now holds the base class with its inline
  constructor and destructor and the DK and MR coin classes. The base
  destructor's copy (was the one-function unit clCGameCoinBase_Dtor.c)
  is the last function of DK's header section: DK is the first unit in
  the link that uses the class, so its weak copies are the ones kept.
- The class names then come out where the target has them (game class and
  clJobRunner in front of the literals, coin base and coin class at the
  end) without the invented CheckType / PrintTypeNames functions, once the
  named string arrays are literals again.
- Signs to look for elsewhere: an extab_order entry that pairs each
  function with a member of a helper class; helper members that sit in a
  block at the end of the text in declaration-use order; a one-function
  unit holding a base destructor right behind the block.
- In a non-deferred unit the same inline members are generated right
  behind the next C++-linkage function that ends after the first naming;
  an `extern "C"` function does not trigger it (measured on clCGameKP).
- MR's (and KP's) coin members name float objects of the unit's pool, so
  the header compiles those classes only for their unit (`CGAMECOIN_MR`)
  until the float pools are settled.
- clCGameKP (was text_order and extab_order; the text_order entry is gone).
  It is the same family with more inline functions. Measured rules of a
  deferred unit:
  - A plain function is put on the stack when read; an inline function when
    a generated function first names it. Several inline functions named by
    one function come out behind it in reverse order of naming, each
    followed by what it names itself. Update names ProcessInput,
    Shell_UpdateState, the coins' Update, BossKoopa_UpdateAnim and
    DefeatDemo_Update in that order and the tables go Update,
    DefeatDemo_Update, coins' Update, BossKoopa_UpdateAnim,
    KoopaFireball_Update, Shell_UpdateState, ProcessInput. So the helper
    classes' functions are inline, and ProcessInput is an inline function of
    another header (its .text is a section behind the coin header's).
  - A virtual call through a base-class pointer names nothing; the inline
    virtual is then generated last of all, for the table (dtor, Update,
    Draw in declaration order).
  - An inline virtual named by the table of the class written first (the
    class action) is generated first.
  - With the real clMenuInput (`new clMenuInput`) instead of a hand-built
    object, the names "clMenuInput", "teSingleton<clMenuInput>",
    "clCGameCoinBase", "clCGameKPCoin", "clACamera", "clCamera" end the
    .rodata as in the target and both invented CheckType functions and the
    two name arrays go.
  - Solved 12-23 (the extab_order entry is gone): the target generates
    coins' Draw, DrawRace, Draw where the plain form gives DrawRace, coins'
    Draw, Draw. The text sections tell why. Under `-sym on` the sections
    come in the order of their first generated function, and the image has
    this file's text in front of the coin header's although a function of
    the header is generated first. So a function of this file was generated
    before the coins' Draw, named it, and is not in the image: one more
    function read after DrawRace that the linker dropped. With such a
    function at the end of the file (clCGameKP_DrawDefeat, marked ASSUMED
    under the 12-02 dead-stripped rule; its body is not known) the order is
    the target's. The check for other units: a header function that leads
    the tables while its section does not lead the text.

## Inlining pragmas that are a unit setting; thunk and __sinit behind a header function (12-22)

- A pragma that only covers part of a file is a unit flag when the whole
  object stays the same with the flag instead. Measured by hashing the
  compiled object (`/tmp`-style variant compile, same source lines blanked):
  `-inline noauto` replaces `#pragma auto_inline off` in AnimState.c,
  ShadowTree.c, PlayerData.c and Tachometer.c, and `#pragma dont_inline on`
  in Sci2Card.cpp. AnimState.c also takes `-Cpp_exceptions on` and
  `-use_lmw_stmw on` as flags (the six functions in front of the old
  `#pragma push` are frameless and get no table either way).
- Compare the whole object, not the per-function diff: a variant that emits
  one more weak function or loses one looks the same function by function.
  BattleContinueScene.cpp without its pragma and clItemBoxManager.cpp with
  `deferred,noauto` passed the per-function check and failed the link.
- Not replaced by `-inline noauto` (object changes): NamCamFlow.cpp,
  clFlowItem.cpp, clMnYesNoWindow.cpp, clInputJAMMA.cpp, clPCGrass.cpp,
  clCSSceneAttract.cpp, ContinueScene.cpp. ShadowTree.c and Tachometer.c
  keep `#pragma exceptions on`: `-Cpp_exceptions on` for the unit changes
  the object.
- HudFlow / HudResultFlow / HudAlternate and clGame.c had one question in
  common, and one answer (their tools/extab_order.json entries are gone).
  With `-sym on`, Destroy written in the class body (Hud) or the generic
  `~teSingleton` of the header (clGame.c) gives the target's extab order and
  the function's place in .text by itself. What was left is the item the
  compiler writes at the end of the unit: the `@8@` destructor thunk (Hud)
  and `__sinit_clGame_c`. In the target they sit behind the header function
  although that function is generated early.
- The rule (toy unit, GC/2.6, `-inline deferred -sym on`): the thunk and
  `__sinit` go into the section of the function generated last. With plain
  `-inline auto` the `__sinit` stays in the main file's section whatever
  was generated last. clEnemyThink.cpp shows the deferred rule in the
  target: its constructor is generated last, the AIOwn destructors it names
  follow, and `__sinit` sits behind them in AIOwn.h's section.
- So the original generated something last, from an included file, that is
  not in the image. Under deferred inlining that is the first function
  read. include/game/types/StrippedHeaderFunction.h stands in for it (marked
  fakematch: which function it was is not known). MWLD strips an
  unreferenced GLOBAL function symbol by symbol and keeps an unreferenced
  STATIC one, and it only strips at all when the object still has its
  .comment section: clGame.c moved from DATA_ALIGN4_TUS to
  DATA_ALIGN4_WEAK_TUS for that. A shared global name is a multiply-defined
  error before stripping, so each unit names its own.
- Ruled out before that: no compiler from 1.0 to 2.7 puts the thunk behind
  Destroy (3.0 does, but compiles Destroy differently); `-sym full`, `-g`
  and the dwarf settings change nothing; clGameOver is a unit of its own in
  front; nothing in the Hud units names `~clSceneInterface` or its weak
  table.
- Trap: a link that passes while the unit's entry is still in
  tools/extab_order.json proves nothing, the reorder step rebuilds the
  object. Remove the entry first.
- Section order under `-sym on` (toy unit, both inlining modes): the main
  file's .text first, then one section per other file in the order in which
  its first function is GENERATED (not read).

- resultscene.cpp (extab_order entry gone, 12-22). The entry moved
  `~SpriteHolder` and `~clTaskInterface` to slots 3 and 4, right behind
  clCSSceneEnding::Update, which names both; their .text is at the end of
  the unit (TI's Draw, Update, IsFinished, destructor, then
  `~SpriteHolder`, then `__sinit`). The last two names of the old entry
  (`~clSceneInterface`, `~ResCtrl`) are weak copies the linker drops.
  What fits everything: `-sym on`; clTaskInterface with the destructor and
  IsFinished in the class body and Update, Draw in the .cpp (defined
  first, so generated last: the end of the main .text, and Update is the
  key function, so the table is written last); `~SpriteHolder` inline in
  resultscene_shared.h; the stripped stand-in for `__sinit`.
  - The inline IsFinished is what creates the class header's section
    before `~SpriteHolder` creates its own; with only the destructor
    inline `~SpriteHolder` comes first.
  - All four members inline: .text and extab fit, but the class is keyless,
    its table is written second and its name before "clStaffrollTask".
  - Out-of-class `inline` definitions: the table is second as well.
  - Only Draw in the .cpp (key function Draw) fits too; nothing in the
    target tells the two apart.
  - A class body changed for one unit needs a macro guard: the other units
    that include the header get new `@N` numbers otherwise, and their hand
    keys in tools/extab_user_renames.json then land on the wrong objects
    (seen as thousands of symbols at wrong addresses, starting in extab).
- MapAnim.cpp (12-22, entry stays): `virtual ~clMapAnimBase() {}` in the
  class with `-sym on` gives the extab order, the .text run and the table
  order, also with the base class in a header of its own, and then stops
  the linker with ELF_gen.c 819 exactly as docs/open_work.md describes
  (the dropped `~ChildVector`, AddAnimated and AddTracks entries in front
  of kept ones). The old source with only `-sym on` added links. Nothing
  new beyond the open_work notes; the question there (why the original
  needed no ChildVector cleanup) is still the one to answer.
- clItemBoxManager.cpp (12-22): solved later the same day, see "std::list in
  clItemBoxManager". What was written before: the entry only moves
  `~teSingleton<clItemBoxManager>` to slot 5, behind the two member
  destructors that clItemBoxManager's destructor names; its .text is the
  last function of the unit and the destructor body is inlined into
  `~clItemBoxManager`. With the header's generic inline destructor and
  `-sym on` the .text is right but the function is generated at the end
  (the inlined base call does not queue it; the only table that names it
  is GetOrCreate's). As an out-of-class template member that is not inline
  it is called instead of inlined and still generated at the end. clGame.c
  differs only in having a constructor that is an ordinary function, whose
  unwind table names the destructor early.
- What the entries that are left have in common: a function whose extab
  table is written early and whose .text is late. Where the late .text is
  a header's section and something names the function early, the class
  layout explains it (resultscene.cpp). Where nothing visible names it
  early (clItemBoxManager.cpp), no layout tried so far does.

## Inline size limit; resultscene_nm1 and KartMovement order (12-22)

- resultscene_nm1.cpp has no extab_order entry any more. Finish and the
  whole ChoicePanel are inline functions of
  `include/game/resultscene_gettitle_panel.h`, the two list destructors are
  inline in the class (RESULTBUF_INLINE_DTORS), the unit has -sym on. That
  alone gives the target tables and text except that ChoicePanel_Draw and
  ~ChoicePanel are inlined into their single callers.
- How to measure why something is or is not inlined: compile the unit with
  `-pragma "inline_max_size(N)"` for a row of N and watch the callers'
  sizes. Each inline function flips at its own N, which is its size before
  optimisation, with everything it inlines itself counted in. A toy with
  one more statement per step shows the default limit is 512 for GC/1.3.2,
  2.0, 2.5, 2.6 and 2.7 (no limit in 1.2.5n and 3.0a3), about 10.6 per
  `g += ext(v + i) * k;`, and that -O, -opt space, -sym and -inline
  smart/level do not move it.
- Measured in resultscene_nm1: the helpers inlined into
  clCSPartsGetTitle::Update need N >= 359, ChoicePanel_Draw flips near 380
  as raw member stores and near 455 written with ResCtrl's SetSize, Show
  and SetColor (same code), ~ChoicePanel near 392. begin()/end() on
  ResultBuf added about 20 to both, an end() built from begin() + size()
  another 20, all with unchanged code. So the original's bodies were
  simply larger than 512 through inline members we do not have; the unit
  carries `inline_max_size(360)` as a marked fakematch instead of invented
  accessor layers.
- Function templates do not behave like this: the same functions as
  `template <class P>` are never inlined (good) but are generated at the
  end of the unit, after every plain function, not behind their first
  user.
- `-inline level=1` / `level=2` (same as `#pragma inline_depth`) also kept
  one or both out of line but cut Update's helpers.
- KartMovement.cpp, not solved (entry stays): after
  KartMovement_PhysicsStep the target tables come in the reverse of the
  order in which PhysicsStep first names the helpers, depth first
  (SpeedCurve_UpdateSpeedCap with LookupFromProgress/CatmullRomInverse and
  LookupFromSpeed/CatmullRom, again reversed inside UpdateSpeedCap, then
  Car_Vec3Length, Car_Mtx44PreRotateY, Car_Vec3Normalize; the frameless
  Car_Vec3CrossInPlace and Car_Mtx44TransformPoint have no table), then
  Dtor, Init and ~CarTrivial, while the text is in source order by group
  (vector, matrix, speed curve, curve). Toys: header inline functions kept
  out of line (-inline off, dont_inline) are generated behind their user in
  the order named, first to last, in every compiler version, deferred or
  not, so that form gives the wrong order; functions declared inline and
  defined after their users come in definition order. What produces a
  last-named-first order is not known.

## `#pragma readonly_strings on` is the unit's -rostr (12-22)

- All 17 units that carried one `#pragma readonly_strings on` now have
  `-rostr` in configure.py instead, with identical objects. Where the
  pragma stood did not matter: first line (RaceVoice.c, ZoneVisibility.cpp),
  inside a push region (ShadowTree.c, Terrain_FlagsToTypeId.c, ClStream.c)
  or as the last line of the file (clCSSceneGetRace.cpp, clMRPukupuku.cpp,
  FlowCardCheck.cpp). The compiler places the literals when it writes the
  object, with the setting in force at the end of the file, so a pragma at
  the bottom was only ever a way of writing the unit setting.
- A new unit that needs its strings in .rodata gets the flag, not the
  pragma.

## Single `use_lmw_stmw on` / `exceptions on` pragmas became unit flags (12-22)

- 49 units had exactly one `#pragma use_lmw_stmw on` (45) or, in C++
  units, one `#pragma exceptions on` (5), often with a push/pop pair
  around it. They now carry `-use_lmw_stmw on` / `-Cpp_exceptions on` in
  configure.py with identical objects, also where the pragma stood in the
  middle of a merged unit: no function ahead of it saves enough registers
  for the setting to show.
- Tried the same way and left as pragmas because the object changes:
  MnPromptPair.cpp (exceptions) and PowItem.c (use_lmw_stmw).
- Not tried: a C unit's `#pragma exceptions on` (the flag is ignored for C,
  see ShadowTree.c and Tachometer.c above) and units with more than one
  pragma of a kind, where sections of a merged unit really differ.
- The test that decides: remove the lines, add the flag, rebuild the one
  object and compare its hash. A compile error leaves the old object in
  place and looks like a pass, so the full clean build has to follow.

## Two marks retried without result: clFlowRound, clMiyoshiCardCreate (12-22)

- clFlowRound.c RoundTiles_SetState (`opt_common_subs off`): the target
  loads the tile offset a second time for `offset = -C`. Without the pragma
  seven forms were compared against the plain one (ternary both ways,
  if/else both ways, a switch on the index, an inline helper taking the
  constant by reference and one by value): all are further from the target
  than the plain form. A literal does not explain it either: a toy with
  `20.0f` / `-20.0f`, a `static const float`, `C * -1`, an inline `neg(C)`
  and a double literal always folds the negation into a second pool
  constant, never `lfs` + `fneg`. So the source negated a constant read
  from memory, and what kept the two reads apart is still unknown.
- clMiyoshiCardCreate.c clMiyoshi::Update (the goto before `return -2`):
  moving the result into an inline function does not stop the peephole
  either. Tried: an inline returning -4/-2, an inline `Done()` used in a
  ternary and in both if orders, the result through a local, and the whole
  body as an inline step function called from Update (if form and ternary).
  All give `li r3,-2` ahead of the compare.

## Out-of-line header functions come last-named-first; KartMovement and clFlowCard (12-22)

- Rule (toys /tmp-only, GC/2.6, with and without -inline deferred): an
  inline function of an included file that is not inlined is generated
  right behind the function that uses it. Several of them come in the
  reverse of the order of the *statements* that name them (last statement
  first), each followed at once by the ones it names itself. Inside one
  expression the order is the expression's own (`a() + b()` gives a, b),
  which is why an earlier toy looked "first to last". With -sym on each
  file's section is created when its first function is generated (include
  order does not matter).
- Function templates are different: without deferred they are generated at
  the end of the unit, after every plain function.
- (KartMovement was solved this way on 12-25, see the end of this file.)
- KartMovement.cpp fits this exactly. With the eleven helpers moved into
  four headers as `inline` (vector, matrix, speed curve, curve) ahead of
  KartMovement_PhysicsStep and -sym on, the tables come in the target
  order: PhysicsStep, SpeedCurve_UpdateSpeedCap, LookupFromProgress,
  Curve_EvalCatmullRomInverse, LookupFromSpeed, Curve_EvalCatmullRom,
  Car_Vec3Length, Car_Mtx44PreRotateY, Car_Vec3Normalize, Dtor, Init,
  ~CarTrivial. Two things are still open, so the entry stays:
  - Inlining. As plain `inline` functions UpdateSpeedCap swallows the two
    lookups (1336 bytes instead of 388) and PhysicsStep stops inlining
    three of its own static helpers (4872 instead of 5240).
    `#pragma dont_inline on` around the definitions changes nothing; left
    on to the end of the file it gives the right helper sizes but also
    keeps Mtx44S_Mul, the curve pieces and the constructors out of line.
    The target never inlines one of the eleven anywhere.
  - Section order. The target has vector, matrix, speed curve, curve, but
    the first helper generated is UpdateSpeedCap. The vector and matrix
    sections must already exist when PhysicsStep is generated, i.e. an
    earlier KartMovement function used an inline function of those headers
    whose copy the linker dropped (the entry's tail of dropped Vec3c / Quat
    destructors points the same way).
- clFlowCard.cpp is the same shape, at five classes. Its text is
  clFlowCard's Draw, Update, destructor, constructor and the two KeyLabel
  functions (the .cpp, written in the reverse order and generated last to
  first under -inline deferred), then one block per class: CardEntry,
  clStringNode, CardBuy, NameEntry, CoinWait, CardRead, the key vectors.
  Its tables are a walk from clFlowCard::Draw (the five Draw functions),
  then Update (each class's Update followed by its Tick functions in
  reverse, e.g. CoinWait_Update, TickFinish, Finish, TickCardSave,
  TickChoice, TickPanelOpen, ShowReceiptTest), then the destructor and
  constructor. So the five state classes are header classes whose functions
  are generated behind their first user; "name_entry.hpp" in
  NameEntry::Commit's debug string names one of the headers. That the
  symbols are global says nothing: the unit is first in the link among the
  users. This replaces the earlier reading "not a per-class header layout".
  Open before it can be built that way: the same inlining question, here
  down to 32-byte functions (CoinWait_TickFinish) called once from a
  switch and still out of line.
- resultscene_nm1 has the question in its mildest form (two functions),
  answered there by the marked size limit. Inlining off for the whole unit
  is not the answer in any of the three: nm1 then loses the list and
  holder destructors the target inlines, KartMovement the pieces above.

## What does not explain "generated behind the user, never inlined" (12-22)

The header functions of resultscene_nm1 (ChoicePanel), clFlowCard (five
state classes) and KartMovement (vector, matrix, curves) are generated
lazily behind their first user, which only inline functions do, and yet the
target never expands one of them, down to `CoinWait_TickFinish` (32 bytes,
`{ CoinWait_Finish(self); }`, called once from a switch). Ruled out by toys
(a class with Tick / Tock / Update in a header, a user in the .cpp; GC/2.6,
`-inline deferred,noauto` and `-inline noauto`, -sym on) and by trials in
the units:

- weak or global: not visible in the image. The binding in symbols.txt is
  ours; only one copy of a weak function survives the link, in the first
  unit that has it, and it looks like any other function there. "Every
  function is global" is therefore no evidence against header functions.
- How the member is written: bodies in the class, `inline` bodies below the
  class (callers first or callees first), declared `inline` in the class,
  static members, free `extern "C" inline` functions: all are expanded.
- The body coming after the first call (the header included at the end of
  resultscene_nm1.cpp, declarations plain): still expanded under deferred.
- virtual: in-class virtual functions do stay out of line and are weak in
  the header's section, but the classes here have no table pointer
  (CardRead starts with `mode` at offset 0).
- Plain or static functions in an included file: never lazy. Deferred
  generates them last-defined first, otherwise in place.
- Function templates: never expanded, but generated at the end of the unit.
- Unit settings: `-inline off` and `dont_inline on` to the end of the file
  also stop the expansions the targets do have (list and holder
  destructors in nm1; Mtx44S_Mul, the curve pieces and constructors in
  KartMovement). `level=1` / `level=2` cut by depth, not by function.
  `inline_bottom_up off` blows Update up. No `-ipa` in this compiler.
  `dont_inline on` around the definitions or around the callers does
  nothing.
- Size: works only where the sizes separate (nm1's two functions at 360).
  It cannot keep a 32-byte wrapper out.
- A caller's total budget is real but not the answer: in the KartMovement
  trial `inline_max_total_size(20000)` makes PhysicsStep swallow all
  eleven helpers (10608 bytes); at the default none is expanded there, but
  three of its own static helpers stop being expanded as well, and
  UpdateSpeedCap (a small caller) still swallows the two lookups. Including
  the four headers behind the static helpers gives the same result.

- Members with `throw()`, with a try block, with a local that has a
  destructor, or with a local static: all expanded.
- Calls through a constant member pointer (`(this->*(&A::Tick))()`): the
  members stay out of line, but they are generated at the end of the unit
  under deferred and ahead of everything otherwise, not behind the user.

Not tried: the real MSL containers in place of our reconstructions.

Answered on 12-23: see "Why a header function is generated behind its user
and not expanded" below (the estimate includes the inline functions the
callee calls, and a big caller lowers the limit).

## Marks below 0x801D0000: classes, and what was tried on 12-22

- 49 marks besides the two decided ones (StrippedHeaderFunction.h and
  resultscene_nm1's size limit): 35 shape a register choice or the order of
  two instructions (hand or permuter forms, most with a section in
  docs/regalloc_patterns.md), 8 are pragmas around one function
  (opt_common_subs, opt_propagation, opt_dead_assignments x3, scheduling
  x2, auto_inline), 5 are about a class or library form (FlowCardCheck's
  SlideIn signature, KeyBoard's vector, clFlowCard's clear / reserve /
  name index), 1 is the goto in clMiyoshiCardCreate.
- None came off. Tried this round, besides clFlowRound and
  clMiyoshiCardCreate above:
  - clFlowCard.cpp CoinWait_TickChoice (`opt_propagation off`): without
    the pragma the direction is loaded after the panel in every form:
    `in->dir` as the argument, a local, the panel in a local declared
    after it, an inline wrapper with the arguments in either order, a
    wrapper taking the screen, an inline accessor for the direction, a
    member call. All 4 lines off.
  - clRipple.cpp MorphNode's constructor (`cur = n | n`): `cur = n`,
    `cur = this`, the assignment in the for-init, ahead of or between the
    two stack addresses: all 2 lines off (the move stays behind the
    addresses); the loop written with an index is 38 off.
- The register marks were not retried one by one: each records its natural
  form and the difference it gives, and the unit-level discoveries of this
  week (generation order, header functions, unit flags) do not bear on a
  register choice inside one function.

## Real std::vector removes the inline size knob; resultscene_nm1 (12-22)

"Generated behind its user, yet never inlined" had no explanation in the
language (see "What does not explain ..." above). In
resultscene_nm1 the explanation is the container: with the hand-written
ResultBuf the functions were smaller than in the original, so two of them
went under the 512 inline limit and needed `inline_max_size(360)`. With the
panel's lists as `std::vector<Sprite *>` and `std::vector<ResultPopupText *>`
(MSL headers, `MslObject` + `*cflags_msl_cpp`) every function has the target
size with the default limit, and the mark is gone.

What it took:

- `#define CHOICEPANEL_SPRITE_LIST std::vector<Sprite *>` (and the text
  list) ahead of `resultscene_shared.h` in the one unit that holds the
  panel; the other units keep the ResultBuf view. Loops use
  `begin()`/`end()`, element access `at(i)`; ResultBuf got `begin()`/`end()`
  so shared inline code compiles in both.
- `~ChoicePanel` deletes the texts with a plain `delete *it;`. An
  `if (*it) delete *it;` is 4 bytes longer.
- The vector's instances are mapped per unit in
  `tools/extab_user_renames.json`: the two `vector<...>` destructors to
  `__dt__10ResultBuf1Fv` / `__dt__10ResultBuf2Fv`, `at` to `PtrVec_At`,
  `init` to `PtrVector_ConstructFill`, `__nwa__FUl` to `AllocArray`,
  `length_error`'s destructor to `ClStrPcb_Dtor`, `_RefCountedPtr`'s
  constructor to `SharedPtr_Init`. The other weak MSL functions are dropped
  by the linker.
- `game/PtrVector_ConstructFill.cpp` was the vector's `init` and is now part
  of the unit (splits, configure.py). A one-function unit that holds an MSL
  template function right behind a unit using that container is that
  unit's own instance.
- `g_resultBufFill` was the `T()` default argument of the fill constructor.
  The compiler makes that object (.sdata, 4 bytes) where it reads the first
  function that is not inline and reaches the constructor call, here
  `clCSPartsGetTitle::Update`. Initialised data defined later in the file
  follows it, data defined earlier precedes it. The three group ids are
  therefore defined behind Update (ASSUMED position).
- After the MSL headers come in, every `@N` changes: rewrite the unit's
  non-extab `@N` keys by section offset (readelf), then run
  `extab_renumber.py`. `fix_at_keys.py` skips units with `extern:` keys.

Check for other units: a function that is called out of line in the target
but inlined by us, in a unit whose class holds a hand-written pointer list
(ResultBuf, PtrVec, PtrVector), is a candidate. Sizes: `vector<T*>`
destructor 100 bytes, `at` 208, `init` 300.

## std::list in clItemBoxManager; a dropped constructor places the destructors (12-22)

Second unit after resultscene_nm1 where the real MSL container replaces a
hand-written one, and its extab_order entry is gone.

- The two members are `std::list<clItemBoxResponder *>` and
  `std::list<clItemBox *>`. Written the ordinary way (`push_back`,
  `remove`, `empty()`, iterators declared in the `for`), every function is
  identical. `Draw_Inner` takes `end()` once into a local before the first
  bind. Name table in `tools/extab_user_renames.json`: `__list_deleter`'s
  constructor, `insert` and `erase` are DoublyLinkedList_Init / PushBefore /
  EraseRange, `__list_imp::remove_if<binder2nd<equal_to>>` (what
  `list::remove` calls) is DoublyLinkedList_RemoveByKey, the two `list<T*>`
  destructors are ItemBoxBoxes / ItemBoxResponders.
- The compiler version and the inline flags were compensating for the
  hand-written list. With the real one the unit matches under the default
  GC/2.6 with plain `-inline deferred` (GC/2.0 and `deferred,auto` before).
  `deferred,noauto` is wrong: `remove_if` then calls `erase` (172 bytes
  instead of 204).
- Where the implicit member destructors are generated: right behind the
  first function generated whose unwind table names them. A destructor
  never does that (it inlines them), a constructor does. The target has
  them behind `~clItemBoxManager`, in the order boxes, responders, base.
  That is a constructor that is NOT inline, defined just ahead of the
  destructor: the compiler inlines it into its one caller
  (clItemBoxManager_GetOrCreate) and still writes the copy, the copy names
  the three destructors, and the linker drops the copy as unreferenced.
  Sign to look for: weak destructors sitting between two functions of the
  unit with nothing visible that uses them there.
- teSingleton's destructor needs no specialization: with `-sym on` its text
  goes to its header's section, which is created after `<list>`'s, so it is
  the last function of the unit although its table is written fifth.
- A function the unit calls although every other small function is inlined
  into its caller is not in that unit. clItemBox_FactoryCreate and
  IsSpawnTableTerminator are `game/ItemBoxSpawn.cpp` (they cannot be the
  head of clItemBox.cpp either: its __sinit is its last function).
- New unit in splits.txt: run `ninja` once before `cerr.py` /
  `extab_renumber.py` know it (build.ninja comes from the split config).

## ELF_gen.c 819 is an unsorted extabindex; MapAnim.cpp on std::vector (12-22)

- `internal linker error: File: 'ELF_gen.c' Line: 819` means the object's
  extabindex is not in address order. It is not about dropped entries
  (the older notes in docs/open_work.md guessed that). Test that settled
  it: an extab_order entry that repeats the compiler's own extab order
  links and matches, because tools/reorder_extab.py sorts the index of a
  declared unit by address; moving any one entry or none makes no
  difference.
- MWCC writes extab and extabindex in generation order. With `-sym on` a
  function of a header's .text section (an in-class virtual destructor,
  for example) is generated between main-file functions, so its index
  entry points to a later section than the entries after it. Units whose
  header functions are all generated last never show the error.
- tools/reorder_extab.py therefore sorts the index of every unit that has
  no declaration and one extab/extabindex pair, and leaves the extab as
  compiled. The target index is in address order everywhere, so nothing
  about the original is declared by this. An order entry whose extab list
  equals the compiler's order was only ever there for this and can go.
- MapAnim.cpp: `std::vector<MatrixChild *>` for the child list and
  `std::vector<clMapAnimBase *> buckets[32]` in clMapAnimManager, flags
  `-inline deferred -RTTI on -sym on` plus the MSL include path. The
  hand-written ChildVector gave a wrong cleanup action in
  MapAnim_AddInstances; the real vector gives the target's. The manager's
  constructor and destructor are the `__construct_array` users;
  TaskBucket_Init is the vector's default constructor and
  TaskBucket_Dtor its destructor.
- A data-only "pool tail" unit behind a unit's .rodata that holds
  "vector::insert length error" and the exception names is the end of that
  unit's own string pool: the unit instantiates the MSL function, the
  linker keeps another unit's copy of the code, but the strings cannot be
  dropped from the pool. It is a sign that the unit uses a real MSL
  container. The one behind CardCreditFlow.cpp (0x803EF4B4, 0xFC bytes) is
  gone since 12-23: the unit includes the yes/no panel's inline header and
  emits the texts itself. game/autodata/rodata_803F08B4.c behind
  ContinueScene.cpp is the same thing and still open (the file needs -rostr
  and its string order first).

## Why a header function is generated behind its user and not expanded (12-23)

Answer to "What does not explain ..." above, read from the compiler source
(build/mweppc/src/compiler/frontend/CInline.c) and checked with a trace.

- A function generated right behind the first function that calls it is an
  inline function (declared `inline` or defined in its class) whose call
  was not expanded: the back end meets the reference
  (`CInline_ObjectAddrRef`) and queues the body next.
- A call is not expanded when (`CInline_InlineFunctionCheck`, GC/2.6,
  `inline_bottom_up` on, the default):
  1. the callee's estimate is above the current limit. The estimate
     (`CInline_EstimateSizeOfFunc`) is its statements plus expression
     nodes, PLUS the estimate of every inline function it calls, down to 8
     levels. So a 32-byte member that only calls a big inline function is
     itself too big. Limit: `inline_max_size`, 512 by default.
  2. the caller is big: before expanding anything in a function the limit
     is halved (512, 256, 128, ...) until the caller's estimated expanded
     size is at most `inline_max_total_size` (7000). A large function
     therefore expands only its smallest callees.
  3. the callee can never be expanded (`CInline_CanInline`): it returns a
     class that has a destructor, takes such a class by value, or is
     variadic.
  4. the body has not been seen (declared only).
  `-inline noauto` only stops functions that are NOT inline from being
  treated as inline; `dont_inline` and the limits are read when the code is
  generated, so under `-inline deferred` only their value at the end of
  the file counts.
- Tool: `python3 -I tools/inltrace.py UNIT [REGEX]` prints the limit used
  in each caller (`INLMAX`) and every check (`INLCHK caller <- callee
  est=.. max=.. yes|no`). Needs the native compiler
  (`sh tools/install_mweppc.sh --build`); the trace is in
  tools/mweppc_trace/trace.patch.
- Seen with it in resultscene_nm1: `ChoicePanel_Draw` est 514 against 512,
  so its callers keep the call; `ChoicePanel_Choose` (five statements) is
  not expanded because it calls `ChoicePanel_Update`.
- clCSSceneAccoladeTA (landed, no extab_order entry): the five
  CoinContinue members are inline functions of game/CoinContinueInline.h
  with `-sym on`, and the unit includes the yes/no panel's real inline
  functions, game/ChoicePanelInline.h (split out of
  resultscene_gettitle_panel.h; `#define CHOICEPANEL_INLINE` plus the
  vector list macros ahead of the includes). Each step was read off
  `tools/inltrace.py`:
  - With the panel functions as plain external functions (one node each)
    Draw, Select and the destructor were expanded. With the real bodies
    `ChoicePanel_Draw` and `ChoicePanel_Choose` are over 512, so their
    callers are too.
  - `~ChoicePanel` was 405 until `~SpriteHolder` (the four sprite slots)
    was the inline `Sprite_Destroy(s, 1)` that resultscene_nm1 has: 513.
    The panel holder's destructor is the inline `delete p`.
  - RecordBanner's Update and constructor sit in the unit's main .text
    between Update and DrawResult: Update is an inline function of the
    .cpp (generated behind the scene's Update), the constructor an
    ordinary one. Update was 479 with the sprite handles tested by hand,
    509 with SpriteBox's inline members (SetActive, SetAlpha, Cull) and 514
    with the sprite holder read through `get()`. Inline calls cost a few
    nodes more than the same code written out, so the original's small
    accessors matter near the limit.
  - The panel functions' weak copies get the names of resultscene_nm1's
    in tools/extab_user_renames.json (`__dt__11ChoicePanelFv`, the two
    vector destructors, `init`, ...); otherwise the unit would keep and
    call its own copies.
  - Three prototypes of the unit (TexMgr_SetTexture, _SetAlign,
    _ApplyAlign) now take `void *` like the panel's declarations, and
    `ChoicePanel_Update` takes the panel pointer everywhere.
- What this means for the open units:
  - clCSSceneAccoladeTA, clFlowCard (state classes, down to
    CoinWait_TickFinish) and the other panel users: the state classes are
    header classes with inline members, and the entries go once the
    classes they call (ChoicePanel, the nsMenuUtil rows, name_entry.hpp)
    are included as real inline code, so that the estimates are the
    original's.
  - KartMovement: as it is (`inline_max_size(100000)`)
    KartMovement_PhysicsStep has total 5507. With the eleven helpers
    inline the target needs a limit of 128 or less inside PhysicsStep
    (Car_Vec3Length is 131, Car_Vec3Normalize 193, Car_Mtx44PreRotateY
    360, SpeedCurve_UpdateSpeedCap 358) while its own small helpers stay
    at or under the limit; the two lookups are 35 and 55 plus the curve
    functions they call (468, 482), i.e. right at 512. The numbers to hit
    are now visible with the tool.

## Where a function lands in a `-sym on` unit, and when tables and template instances come (clFlowCard, 12-23)

Read from the compiler source (build/mweppc: ObjGen_PPC_EABI.c, CParser.c,
CInit.c) and checked on game/clFlowCard.cpp, which now has no extab order, no
data order and no size knob. `python3 -I tools/inltrace.py UNIT 'SRCFN|CLASSACT|DATA'`
prints all of it for a unit.

- Text section: under `-sym on` a function goes to the `.text` of the file its
  definition is in. A member the compiler writes itself (implicit destructor,
  template instance) belongs to the file being read when it is first needed,
  so an implicit `vector` destructor sits with the header of the class that
  holds the vector. Sections come in the order of their first generated
  function, and a weak function dropped at link still opens its file's
  section. A function that stands alone between two headers' code therefore
  names a file of its own (flowcard/string_node.hpp).
- The static initializer takes the file of the function generated just before
  it, not the main file. In clFlowCard that is `<vector>`, so the real
  initializers of the key tables are plain C++ initializers
  (`KeyTable g_kanaMarkTables[4] = { ... }`) and the hand-written init
  function with its `.ctors` line is gone.
- Class tables are queued on a stack: at parse for a class whose key function
  is defined out of line, at first reference for a class whose virtuals are
  all inline. Those on top after parsing come out before the functions; the
  rest come out after every ordinary and inline function, last queued first.
  An inline virtual is generated with its table. Template instances follow
  the tables, MSL ones last, then the static initializer.
- So a virtual destructor found behind all the unit's functions, with its
  class's table behind another class's, is an inline destructor of a class
  with no out-of-line virtual, not a function to place with an order file.
  clStringNode and clSpriteNode are such classes: clFlowCard is only the first
  unit that builds one and keeps the weak copies.
- A function found right behind the tables that takes a pointer and a count is
  probably a template instance (`ShowLabels<KeyLabel>` in clFlowCard).
- Strings: a literal is pooled when the function using it is parsed, so the
  pool order is definition order of the users, headers included. Stand-in
  named arrays that only fixed that order went away once the classes were in
  their headers in the right order.
- After such a change every `@N` key of the unit in
  tools/extab_user_renames.json is stale and tools/fix_at_keys.py refuses the
  unit. Rebuild the non-extab keys by place (same section and offset in the
  compiled object and in build/GNLJ82/obj), then run extab_renumber. A stale
  `extern:` key for a .bss object leaves a second copy in .bss and shifts
  everything behind it (clFlowCard: 7954 differing bytes from one key).

Two estimate and register facts from the same unit:

- An inline function whose estimate is a little under 512 and that the target
  does not expand: look for a call the original made through one more inline
  (`rc.SetColor(PackColor(255, 255, 255, al))` in NameEntry::DrawKeys, 498 to
  514).
- The estimate of an inline function depends on what the including unit
  sees of its callees. `~ChoicePanel` is 502 (expanded) where TextManager's
  destructor is only declared (TEXTMANAGER_EXTERN_DTOR, as game/FlowScene.h
  sets it) and 513 (a call) where it is the inline `{}`. A unit whose target
  calls ChoicePanel_dtor therefore saw the inline destructor: include
  game/types/TextManager.h before game/FlowScene.h (clCSSceneNextRaceBT).
  clCSSceneAccoladeTA is the opposite case (expanded in the holder).
- `bool press = (unsigned char)(in->held == 1);` (an `extrwi` to a byte kept
  in a bool, three flow units) is an inline accessor that returns
  `unsigned char`: `InputState::Decided()`. With it clFlowEntry and
  clFlowEntryBT pass a bool to ChoicePanel_Update as the real declaration
  wants, and clFlowCard's card state lost its cast mark.
- `#pragma auto_inline off` in front of a task's own functions (Create
  must call the constructor, not take it in) went away in
  BattleContinueScene, ContinueScene and CardCreditFlow once the units
  included the panel's inline header: the constructor calls
  `new ChoicePanel(...)`, whose estimate (514) is counted into the
  constructor's own, so the automatic inliner leaves it alone. A pragma of
  that kind is a sign of a missing inline callee, not of a setting.
- A value read through an inline getter that has its own local
  (`static inline int InputDir() { int d = GetInput()->dir; return d; }`)
  gets an early temporary, numbered above the caller's named locals, and so a
  different saved register than a named local of the caller. This replaced
  the MoveKeys helper of regalloc_patterns 98.

## `#pragma auto_inline off` around one function: the 30 statement rule (12-23)

From the compiler source (CInline.c, CInline_GenFunc / CInline_IsSmallFunction)
and `python3 -I tools/inltrace.py UNIT AUTOINL`:

- With automatic inlining an ordinary function becomes an inline candidate
  when it has at most 30 statements and at most 1024 bytes of locals. The
  count is taken before anything is expanded (see tools/inltrace.py for what
  counts). A candidate is expanded into a caller under the usual estimate
  rule (512), and its estimate is added to the estimate of whatever calls it.
- So a small function that the target calls (and that we keep out of line
  with a pragma) has one of two natural explanations: it, or a function it
  calls, is over the estimate because of a real inline callee we do not
  have; or the function it calls is itself a candidate (30 statements or
  fewer) and big, which puts the caller over 512.
- Solved this way on 12-25 (clCSResultChallenge::TickHud, 5 statements, kept
  out of Update by `#pragma auto_inline off`): it calls HudResSet::Update,
  which calls AnimExtra and AnimResult. With all three `inline` and their
  repeated loops as members of the panel (`SetScale(5, 9, s)`,
  `SetColor(5, 11, color)`), the two Anim steps are over 512, so Update and
  TickHud are as well: four functions stay, no pragma. Before the members the
  steps were 485 and 496 and went into Update: a near miss like that asks
  for one more small inline inside them, not for another idea.
- Order to try: `inltrace.py UNIT 'INLCHK.*NAME'` without the pragma; is the
  callee's own callee an ordinary function of more than 30 statements? Then
  make that one inline (its text position does not change) and look again.
- Solved this way on 12-23: the three continue and card tasks. Their
  constructors call `new ChoicePanel(...)`, an inline function of 514.
- clMnYesNoWindow_Create (`return new clMnYesNoWindow(...)`, estimate 22):
  the constructor has 40 statements as written, so it is no candidate and
  Create goes into YesNo_Open. With the constructor at 30 or fewer, Create is
  estimated at 514 and stays a call, without the pragma (checked with a
  helper; the constructor then differed). What matched and what did not:
  an inline `SetPos(x, y)` in both branches and an inline `Place(x, kind)`
  on the button keep the constructor equal (34 statements); writing the
  cursor's `visible = choice == 0` without the local is 33 but 9 words off;
  every form of the three `Add` calls without the `l = list.p` local (direct,
  inline member, through an arrow operator) loads the list after the `new`
  and is 12 bytes short. Four statements are still to find. (The earlier
  finding that 28 empty statements in Create stop the inlining is the same
  rule seen from the other side.)
- Numbers for the other marks of this kind (pragma lifted for the measure):
  RefillChoice_MoveCursor (clFlowItem) 23 statements, estimate 399;
  NamCam_DrawPrompt (NamCamFlow) 25 statements, estimate 236;
  clCSResultChallenge_TickHud 5 statements; clCSPartsSales_Create
  (clCSSceneAttract) 5 statements, estimate 21, its constructor 97
  statements. Each needs either more than 30 statements or inline callees
  worth the difference to 512.
- Two of them solved the first way (12-23, pragmas gone, same bytes): the
  count is taken before expansion, so a helper of ours that stands for
  several statements of the original hides them. NamCam_DrawPrompt with the
  two sprite requests written out member by member (`rc.flag = 1; rc.x = ..`
  for our `rc.Show(x, y, z)`) has 31; RefillChoice_MoveCursor with the
  occupied test written out in the loop (for our ChoiceOccupied helper) has
  31. When a small function must stay a call, count it with
  `tools/inltrace.py UNIT AUTOINL` and look for a helper call that the
  original had as plain statements.
- clCSResultChallenge_TickHud (5 statements) is the second case and is not
  solved: it calls ChallengeResultHud_Update, 41 statements. Folded to 29
  with inline helpers (the four colour stores, state-and-timer pairs, the
  text loop, the input poll; the function itself stays equal) it becomes a
  candidate, but its estimate is only 354, so it and TickHud are then both
  expanded into Update. It would need the two Anim functions it calls (46
  and 49 statements) to be candidates as well.
- What can never be a candidate, whatever its size (CInline_CanInline): a
  function with `...`, one that takes a class with a destructor by value,
  and one that returns a class with a destructor or a value in memory other
  than a plain struct.

## KartMovement without the size knob: three near misses (12-23)

Solved 12-25, see "Header inline functions: the caller sets the limit" at the
end of this file; what follows is the way there.

Newer state (12-23 evening, lane 1): `docs/wip/kartmovement_header_trial/README.md`.
Text and extab order now come out right with no declaration and only
PhysicsStep is off (8 words, two float registers). The "five points"
figures below were wrong: a refused check prints the count where it passed
the limit, not the size (Turn is about 760).

Trial kept in `docs/wip/kartmovement_header_trial/` (four headers for the
vector, matrix, speed curve and curve functions, a patch that moves the
bodies out of KartMovement.cpp and builds the unit with `-inline noauto
-sym on` and no `inline_max_size`). It compiles and gives the target's
function order, but three sizes are off, each by a few estimate points:

- PhysicsStep: the limit falls to 128 by itself (total 5128 against 7000),
  which keeps the seven header functions the target calls out of line (130
  to 145 each). But `Car_Vec3CrossInPlace` is 107 and is expanded where the
  target calls it, and our own helpers ProjectOntoGround (133) and ApplyLift
  (130) stop being expanded. Writing the helpers into the body adds 263,
  far from the 1900 a limit of 64 would need. So Cross has to be above 128
  in the original (more inline calls inside, a temporary with a
  constructor), and the helpers are part of the body or below 128.
- ApplyYaw: `Turn` is 517 against 512 and is not expanded. Written into the
  body it is expanded code of 1384 bytes against 1400 (the comment at Turn
  already says it must be one inline). Five points less are needed: Turn's
  callees are Multiply 225, IdentityUnrolled 127, QSet 35, four accessors
  5 to 7 each.
- Curves: Curve_EvalCatmullRom is 471, the lookups 491 and 513, so
  UpdateSpeedCap swallows one lookup and that lookup the curve. The target
  expands none: the curve functions must be above 512. Accessors on the key
  type (`Key()`, `Value()`) give 514 and the right calls, but 64 words of
  the curve function change; weight functions (`HeadW0(u, u2)`), a blend
  function taking the values, `Sq`/`Cube` and a parameter helper each move
  the estimate (496 to 519) and each changes the float register order.

What to try next: the real `sqrtf` inline in Length and Normalize (they are
written out with `__frsqrte` now), a cross product through a temporary
vector, and a quaternion-to-matrix inline that leaves Turn smaller. A weak
function in its own `.text` section cannot be read from `objdump -d` by
its label: every such section starts at 0, and objdump prints the first
symbol at that address, which is another function. Cut the bytes out by
symbol and section index and disassemble them as a raw binary
(`objdump -D -b binary -m powerpc -EB`).

## clCSSceneAttract order: what is solved, what the compiler source says (12-23)

State: the text_order and extab_order entries stay. Landed: the page classes
declare their virtuals as Release, destructor, Update, IsDone, Draw, which is
the order a class action generates them in (the exception table diff against
the target went from 64 lines to 30). Steps of the trial that worked (not
landed, they need the rest to be of use):

- `-sym on` with clTaskInterface's bodies in its header: the five functions
  leave the main text and sit behind it, as in the target.
- SceneListA_dtor, SprListC_dtor, CardBrowseList_ctor in a file of their own
  included in front of LayerList_dtor: right place in the tables and in the
  text (a section behind clTaskInterface's).
- Left: `~clTaskInterface` is generated right behind the two-argument
  constructor here (its unwind table names it, through the expanded
  clCSPartsNamcam constructor) and behind SceneListA_dtor in the target,
  with Draw, IsDone, Update in front of it in its section; the Sales helpers
  (ObjListSetFull_Destroy, SprScene::Draw, ~SprInst) must come out behind
  the Sales members that name them; the ten list functions are template
  instances and belong behind the class tables (real `std::list`).
- Tried for the destructor: all five as plain functions in a file included
  behind clCSPartsSales_Create (right tables and right order inside the
  section, but the page destructors call it); the same under
  `#pragma auto_inline on` (page destructors match, but the class becomes
  keyed, its table is first in .data and six functions change); out-of-class
  `inline` definitions in that file (not pushed at parse, same as in-class).

Read from build/mweppc (CInline.c, CParser.c, CClass.c, CExpr2.c), and
checked against the traces of this unit:

- Functions to emit are a LIFO list (`cinline_exportlist`). At its definition
  a function is pushed when it is not inline, when it is small enough for
  automatic inlining (such a function is pushed AND can be expanded), or when
  it is inline and already marked referenced. Otherwise an inline function is
  only stored, and pushed later by the first generated function that
  references it (code or unwind table: CException.c calls
  CInline_ObjectAddrRef for every destructor in the actions).
- "Referenced" at parse is set by an explicit non-virtual call in the source
  (CExpr_GenericFuncCall) and by taking the address. The implicit base and
  member destructor calls of a destructor do not set it (CABI_DestroyObject
  builds the call node itself). So an inline function defined below a
  qualified call of it (`Base::Update();` in an override) is pushed where its
  definition stands, like a plain function.
- A compiler-written member (implicit constructor, destructor) referenced by
  a plain function is put on a second list when that function is parsed
  (CInline_CheckDependencies walks the function's statements, its unwind
  actions and the stored inline functions it calls) and is built at the next
  cleanup, that is right behind that top-level declaration.
- After each top-level declaration the compiler runs
  CParser_GlobalCleanup(FALSE): pending member instantiations and implicit
  members, no class actions, and the export list only when codegen is not
  deferred. At the end of the file: one class action (the last one queued),
  then every function until the list is empty, then the next class action,
  and so on. That is why exactly one table precedes the functions.
- A class action is queued at parse when the key function's definition is
  read; for a key function defined `inline` out of class the class becomes a
  keyless one at that moment (table weak, queued at its first reference).
  A table's emission references its virtuals in the order the class body
  declares them, and the references push the inline ones.
- A file's record under `-sym on` is created by the first thing emitted for
  it, data included (CPrep_SetSourceFile in CInit.c's declaredata), not only
  by its first function. A header that defines data therefore gets its text
  section early even if its functions are generated late.
- Built after that reading: with clCSPartsSales's and clCSPartsExplain's
  constructors `inline` the code and the order are unchanged (each already
  follows its Create function), so that part is free. The
  `#pragma auto_inline off` in front of clCSPartsSales_Create is still
  needed: without it the three SceneCache_Acquire wrappers, LayerList_dtor
  and the list helpers are taken into their callers (Sales and Explain
  Update and Draw grow by 44 to 52 bytes). Making SceneCache_Acquire inline
  does not protect the wrappers; it is expanded as well (its estimate is
  under 512).
  (Later the same day: the pragma is gone; the unit is built with
  `-inline deferred,noauto`, see "Marks re-read with the inlining rules".)
- Reading of the target's order with these rules:
  clCSPartsSales's constructor is an inline function (it follows
  clCSPartsSales_Create in the tables, which is where a stored inline
  function named by Create comes out, and it would explain the
  `#pragma auto_inline off` in front of Create), and the three list
  helpers are implicit members built behind the plain function that first
  needs them.

## auto_ONKARTHIT (car.cpp) order: where the difference comes from (12-23)

Not solved; the two order entries stay. The unit is not deferred, and the
natural build differs in one way: about twenty functions
(CarObject_HandleItemEffect, the ItemEffect_* dispatchers, KartItem_Tick,
CarObject_MainUpdate, CarObject_FrameUpdate, CarObjectManager_Dtor) come out
late here and in place in the target, or the reverse for the small helper
destructors (Bitset_Dtor, Quat_Dtor). The compiler source gives the
mechanism (CInline_GenFunc): in a unit that is not deferred a function is
still held back when CInline_CheckDependencies finds that it uses a
compiler-written member that is not built yet, an inline template function
not yet instantiated, or a function waiting on the action list; it is then
generated at the next cleanup, behind the members it waited for. So each
out-of-place function says which of its callees was implicit or a template
in the original and is hand-written here (AIOwn<T> destructors, the list
helpers, Bitset, Quat), or the reverse. Start there: make the helper classes
real ones and watch which functions stop moving.

## StrippedHeaderFunction stand-ins reviewed with the generation rules (12-23)

The five stand-ins stay (clGame, resultscene, HudFlow, HudResultFlow,
HudAlternate). What the rules above say about them, tested on clGame.c:

- The static initializer (and a destructor thunk) takes the file of the last
  function generated. Emitting data does not move it: neither the class
  action's table nor a template's static member (`template <class T> T
  *teSingleton<T>::ms_instance;` in the header is instantiated after the
  initializer is written).
- `template <class T> teSingleton<T>::~teSingleton() {}` out of class, not
  inline, is instantiated after the class actions, so it is the last function
  and the initializer follows it in the header's section with no stand-in,
  text order equal to the target. But then `~clGame` calls it (8 bytes
  shorter than the target, which has the base destructor expanded), and the
  target's tables have the destructor behind the constructor that names it,
  not last. With `inline` it behaves like the in-class body again.
- So the target generated `~teSingleton<clGame>` early and something else
  last, from a file whose section comes behind the template header's, and
  that something is not in the image: a weak copy the linker dropped or an
  unused global function. A non-inline out-of-class member of a class
  template is one natural candidate (instantiated at the very end when used),
  but it would be in the image. Nothing in the unit names the function, so
  the stand-in keeps its mark.
- resultscene.cpp has the same shape as clCSSceneAttract: the scene's
  clTaskInterface has Draw and Update at the end of the main text and
  IsFinished and the destructor in the header's section.

## `#pragma inline_max_size` reviewed unit by unit (12-23)

Each pragma was deleted alone and the object compared; `tools/inltrace.py
UNIT 'INLCHK'` shows which expansion the limit of 512 then refuses.

- Not needed, removed: clGame.c (before extract_one) and TornadoEffect.c
  (inline_max_size and inline_max_total_size before TE_Body; `always_inline
  on` alone is enough and is still needed).
- Needed: clEnemyThink.cpp (UpdateTerrainColors into KartController_Update),
  Sci2Card_BuildRetryReceiptLine.c (CardReadPlayer's operator= into
  CardSM_Snapshot, and that into card_read_state_machine), BootDispatcher.cpp
  (ServiceFrame into ServiceButton_Handler), KartMovement.cpp (see above).
- The trace prints est=513 to 517 for these. That is not a near miss: the
  count stops as soon as it passes the limit, so the figure only says "more
  than 512". Do not spend time shaving a few nodes off such a function.

## Automatic inlining: which units depend on it (12-23)

`python3 -I tools/inline_auto_sweep.py` compiles every game unit with the
opposite `-inline auto` / `noauto` setting and compares. Result on 12-23:

- 466 of 589 units built with automatic inlining are identical without it.
- 123 need it. In 27 of them the target expands a function into a caller and
  also keeps its out-of-line copy (BootDispatcher: Frame_Begin and four more;
  WeatherSystem: six SoundMgr functions; DListUtil; clRom's constructor).
  That is what automatic inlining leaves behind, and these units are spread
  over the whole address range, so the game was built with it. Do not make
  noauto the default.
- 24 units needed `-inline noauto` (22 after the two solved below): the target calls a small function that
  automatic inlining would expand (StrPcbDevice: Clamp_Int, Saturate_Int;
  cLNormal3DWrap: six ModelHandle functions; csSceneCoinMilage: ItemWnd_*).
  The callee lies after its caller about as often as before it, so
  "defined later, no deferred inlining" does not explain them as a group.
  Each is an open question; the 30-statement rule and CInline_CanInline's
  exclusions (see above) are the first things to check per function.
- Solved with the 30-statement rule, noauto removed: NamCam.c
  (Asset_LoadAndDecompressByType had exactly 30; a `default: break;` in its
  switch is the 31st) and clMrrDisp2.cpp (clMrrItemEffect::Draw had 30;
  ResCtrl::Show written out gives 33). Same idea did not work for
  clCSSceneCourceAdj_LoadViewer (30): splitting its `||` test changes the
  code and a trailing `return;` does not count. Others near the limit:
  BBox_EnsureChild 30, Caster_InsertDObjs 29, DateTitle_GetMonthSeasonIndex
  29; their units also keep much smaller functions out of line, so the rule
  alone does not free them.
- Plain automatic inlining without `deferred` gives identical functions in
  clFlowRoulette, clMnPopup and clCTaskManager, but the functions then come
  out in source order (the reverse of the target), so main.dol differs.
- Without `deferred`, automatic inlining only expands a function that is
  already defined when its caller is compiled. So a unit whose kept callees
  all lie AFTER their callers in the target can be built with plain auto and
  its functions in target order instead of `deferred,noauto` (lane 1,
  12-23): SceneRoleRender (the constructor after clRsContinue00_Create) and
  StrPcbDevice (game/Clamp.h included at the end, after a prototype; its
  ASSUMED compiled-out assertion is still needed, because InputTick comes
  before OutputTick). Tried and not taken: RacePopups (the weak
  ~PopupRoot / ~clIntCounter are then generated and kept, the Finish
  functions move), cLNormal3DWrap (the class-name strings and the template
  destructor's place change), WarpZoneVector_Insert (the destructor is
  generated first). It cannot help when a kept callee lies before its
  caller (ISESlot, Tachometer, AnimState, clCTaskManager, most of
  csSceneCoinMilage): in target order it is defined first and gets
  expanded.
- For the units that lane 1's form above cannot explain (a kept callee
  lies before its caller), both settings look real (12-23):
  - BootDispatcher cannot be built without automatic inlining. With
    `inline` on Frame_Begin and the four others and `-inline noauto`, the
    main loop is identical but the five out-of-line copies are not emitted
    (nothing in the unit refers to them), and other units call them.
  - The other way, a small function defined before its caller cannot stay
    out of line under automatic inlining: CInline_CanExpand only asks for an
    ordinary function or a non-virtual call, and a toy test shows that even
    a virtual function called on an object is expanded.
  - Units of both kinds alternate through the whole address range (ISESlot
    needs noauto; BootDispatcher before it and Backup, CreditMgr after it
    need auto), so it is not one setting per library either. Per-file
    settings or pragmas in the original are the simplest reading for
    ShadowTree, BBox, Sci2Card, clFlowNamcam, clFlowRoulette, clMnPopup and
    KartMovement (all callees before their callers). Spend time on such a
    unit only when a function sits at 29 to 31 statements.
- Ten units carried a noauto setting they did not need; it was removed
  (ReverseChallenge, clCSSceneCardBrowse, resultscene_nm1, clCSScenePlayDemo,
  clFlow, clFlowEntry, clFlowCard, clMnCardT01, clFlowEntryBT,
  clCSSceneAccoladeTA).
- The dont_inline pragmas in clPCGrass (Float_Abs), clInputJAMMA
  (ClearBuffers) and clFlowCourseBanner.h (CourseBanner_Update, 26
  statements) can each be traded for a unit-wide noauto with the same object.
  That only moves the setting, so they were left as they are.

## Marks re-read with the inlining rules (12-23)

- clNormal3D.cpp, PrepareRotations (call of clNormal3D_CountJObjs through a
  local pointer): the reason is the 512 limit. Called by name, the recursive
  counter is an automatic-inline candidate and its estimate is added to
  PrepareRotations' own 462, so PrepareRotations is refused in
  Object_DriveAnimAndSkin (trace: est=514). The pointer hides the callee.
  Natural forms tried, all 4 instructions off (the clear loop's index in r28,
  target r29): the test and the by-name call in the function with
  AllocRotations / ResetRotations inlines around them (either order), one
  inline with a `bool first` parameter called in both arms, the count passed
  as an inline parameter. Everything written in the function: 53 to 73 off.
  So the target has one more temporary in front of the clear index than
  these forms give; the pointer local supplies it today.
- clMnYesNoWindow_Create (`auto_inline off`): the unit is one unit (its float
  pool is shared and deduplicated across the class and the YesNo_* service
  functions), Create lies before YesNo_Open, so neither a split nor "no
  deferred, target order" explains it. Other `X_Create` functions of three
  statements stay out of line the same way (clMnSystem01Single_Create,
  clCSPartsSales_Create in clCSSceneAttract); a common cause is likely and
  not found.
- clCSSceneAttract.cpp: its `#pragma auto_inline off` had no `reset`, so it
  covered everything from clCSPartsSales_Create to the end of the file, and
  nothing in front of it is expanded automatically either. The unit is now
  built with `-inline deferred,noauto` and has no pragma (object identical).
  A statement-form inline called inside `?:`, `&&`, `||` or the right side
  of a comma is NOT a way to keep a call: CInline_ExpandStatement serializes
  such a statement into ifs and expands it anyway (tried on the Sales call
  site: both callers still expand Create).
- clCSResultChallenge_TickHud: without `deferred` and without the pragma all
  functions are identical, but the order is then the source order (reverse
  of the target), and in target order TickHud is defined before Update and
  gets expanded.

## Register-allocation marks retried against the types of 12-23

79 marks in src and include on 12-23 (28 hand, 24 permuter, 8 register
allocation / regalloc, 5 pragma, 4 scheduling, 10 single kinds; 11 of them in
car.cpp, 9 in src/triforce). The stated `natural:` form of
each of these was compiled against today's headers; none matches. Lines are
differing instructions in the one function that changes:

| mark | natural form tried | off by |
| --- | --- | --- |
| NamCamFlow NamCam_TickCountdown | `UiSE_TimeVoice(self->timer)` | 45 |
| ItemAliasSprite::Draw | `DrawPrimarySprite(this)` | 46 |
| clCSSceneCourceAdj Update | `&g_adjCourseModels[g_adjCourse]` | same size, registers |
| TaPassword_Build | `swap = g_taPasswordSwaps[schedule]` | 5 |
| clGetCoinLine::Layout | `f` and `v` as two statements | 8 |
| PhysicsState_KartCollisionCheck | `if (HasCollisionFlag(...)) return 1;` | 24 bytes shorter |
| PhysicsState_WallCollisionCheck | set, then `*= scale` per component | same size, FPRs |
| MorphNode constructor (clRipple) | `cur = n;` | same size |
| clNoDisp::Update | `g_nameDispPlatePos[index].x` | 2 |
| clMrrDisp2_CalcCenter | `x *= scale` in the constructor body | 7 |
| FlowPanel_Open / SetPos | `icon->Show(p.x, p.y, 1.0f)` / `icon->y = p.y` | 4 / 23 |
| Hinoko::Spawn (clDNStartDino) | `ember->vel` read directly, four shapes | 16 to 156 |

- clNoDisp::Update, further: an `(unsigned)index` cast alone and the slide
  value in a local are the same 2 (the `scale.p` load comes one instruction
  early); `y` declared first 9; a `const HudPosition &` 182.
- FlowPanel_Open: the odd site is the fourth icon (x in f0, y in f1; the
  three FKShowIcon sites have them the other way). A named FKPosition local
  66, a reference 36, FKShowIconAt 4, the sums written out 199.
- Do not test a float-literal idea by mixing a literal into a unit that still
  names its constants: the literal becomes a second pool entry and the load
  count changes (clDNStartDino: +4 bytes). Convert the unit first.
- tools/own_pool.py refuses every marked unit that still qualifies, and the
  reason is information: clFlowRound, clDNStartDino and ThinkBoxCreate fail
  with "order of literals". The pool order of the target is the order in
  which the original created its literals, so for these units our source
  order or inline structure is not the original's. clFlowRound's target pool
  starts with Update's and the constructor's constants, RoundTiles_SetState's
  come later, although SetState is first in .text; our source has it first
  (with `defer_codegen off` behind it). With `offset = K; if (...) offset =
  -offset;` and no pragma the pool has the right length (the `-K` form adds
  8 bytes) but a `-15` literal appears that the target does not have.
  PodiumPose fails on padding inside the pool, clEnemyRunInterface on a
  shared header alias.

## Reading the source structure from the float pool: clFlowRound (12-23)

clFlowRound.c lost its fakematch mark (`opt_common_subs off`), both
`defer_codegen` pragmas and 170 lines, and owns its pool
(0x806D9D08..0x806D9DB0). How the pool was read, as a recipe:

- When a literal gets its slot (compiler source, backend/TOC.c
  `createfloatconstant`): all literals of a function in statement order when
  the function is compiled, inline bodies where they are expanded; the
  int-to-float conversion double only afterwards, while instructions are
  selected, so it follows every literal of the first function that converts.
  A loop-invariant literal is hoisted before that (a helper holding a loop
  pooled `15` in front of the loop's own `0.0165`; the per-item helper does
  not). `x = K; if (c) x = -x;` makes no `-K` literal and, with literals,
  gives the target's second `lfs K; fneg` with no pragma; a named extern
  constant is CSE'd instead, which is what the pragma was hiding.
- With `-inline deferred` and no pragma the unit is compiled strictly last
  definition first. .text order RoundTiles_SetState, Draw, Update, dtor, ctor
  is simply the file written ctor, dtor, Update, Draw, RoundTiles_SetState.
- Literals in front of the first function of .text, or between two
  functions, belong to ordinary (not `inline`) helpers defined at that place:
  they are compiled there, expanded by automatic inlining, and the linker
  drops their copies. Each group of the target pool named one helper:
  pi/180 = PlaceArrows (last in the file), 320 388 = the constructor's title
  block, 0.0165 640 12 15 1 + conversion = the per-tile tick, 1/60 -1 between
  SetState and Draw = the decide block. The register differences that the
  old hand-written forms worked around (f30/f31 of the hoisted `-15`, r24/r26
  of the round index) disappeared with the helpers.
- A helper must fit automatic inlining to be expanded: at most 30 statements
  (the decide block needed the input reset as the inline the destructor uses
  too) and an estimate of at most 512 (the tile tick needed
  `RoundSlot *slot` instead of `self->slots[j]` at every use: 516 against
  455). `python3 -I tools/inltrace.py game/clFlowRound 'AUTOINL|INLCHK'`.
- `x * 0.125f` that will not schedule as a literal was `x / 8.0f`.
- Working order that was fast: `tools/pool_literals.py FILE LO HI` first
  (the unit does not link, but its object shows the pool: objdump -s -j
  .sdata2), restructure until the object's .sdata2 equals the target bytes
  and the functions compare equal, commit, then
  `OWN_POOL_PADOK=1 tools/own_pool.py` for splits and autodata.

- clDNStartDino.cpp, same reading (12-23): target pool `0.5 0.7 -0.5 0.02
  0.008 0.01 0.975 0 | 3 2.5 0.1 1 -0.01 0.005 | 800 | -4400 0.98 | 0.6 4 ...`
  against .text Hinoko::Spawn, Hinoko::Update, Draw, SpawnFire, Update. The
  caller's literals come before the callee's twice, so the ember movement
  (Hinoko::MoveEmber, last in the file), the puff movement (MovePuff) and the
  camera test (UpdateVisible, both between SpawnFire and Draw) are ordinary
  members again; with literals the float part of the pool is then exactly
  the target's. Landed with the named constants still in place, because
  Hinoko::Spawn does not match with literals yet (18 words, registers only:
  the target gives 0.5 and 0.7 the highest FPRs f5/f4 and the three scale
  components f3..f1, i.e. the constants were created before the scale was
  read; with literals ours come out the other way round). Tried on the
  literal version, all 18 to 22 words off: the volatile form as it is, the
  plain form, sums written out in Spawn, scale locals first, `half` as a
  local or as a parameter, the scale as three float parameters or a
  reference, the z velocity as a local before the call. Two bounds found on
  the way: a helper for the whole ember set-up, or an inline taking six
  parameters, brings Spawn under 31 statements and Hinoko::Update then
  swallows it (1076 bytes), so the original body was written out in Spawn.
  The pool also holds "jobj.h" and "jobj" behind the floats (own_pool.py
  writes those).

- ThinkBoxCreate.cpp, same reading (12-23), owns 0x806DA3E0..0x806DA428 now:
  target `... 0 | 2.4 conv | 4.2 | 60 0.25 | ...` where our one inline
  FollowBonus(mode) gave `60 0.25 4.2 2.4 conv`. Two ordinary functions
  behind CalcTargetSpeed (FollowBonusFar, then FollowBonusNear) give the
  target order; the `mode == 2 ? 2.4f : 4.2000003f` went away, and
  4.2000003f is `2.4f * 1.75f` folded (4.2f has other bits).
- A float register swap that appears only with literals (a literal in f30
  where the target has f31, next to a variable): the literal was an inline
  function's parameter. clEnemyThinkBoxVSsvr::Update: nine forms with the 0
  as a local, hoisted or written in place stayed 4 words off; the record
  loop as an inline `UpdateRecords(int &i, base, &position, 0.0f,
  position.z)` (the shape FrameUpdatePairs already has on the Grand Prix
  side) matches. With its own `int i` the same inline is 39 words off
  (integer registers), so the counter is the caller's.

- clCSResultChallenge.cpp, same reading (12-23), owns 0x806D7C18..0x806D7CD8:
  target `90 conv | 180 0 | 160 | (HUD functions) | 60 200 550 30 70 108
  0.75 138 | (Draw) | 360 4 ...`. The steps of Update are ordinary functions
  again: Record_SpawnSpark last in the file, Record_WaitExit and
  Record_WaitIntro in front of it (behind clCSResultChallenge_Load), the
  rise (Record_Rise) between Draw and ChallengeResultHud_AnimExtra. Matched
  at the first compile. The `auto_inline off` mark on
  clCSResultChallenge_TickHud stays: it is the one step function of Update
  that the target did not expand, and nothing found explains why. Ruled out
  this time: the 512 estimate (ChallengeResultHud_Update as an inline
  candidate, written with its inlines down to 29 statements, estimates 335,
  TickHud 368, and then both are expanded), a destructor-carrying parameter
  or result, more than 1024 bytes of locals (CInline_CanInline,
  CInline_IsSmallFunction in the compiler source).
- Units from `tools/own_pool.py --all` whose only obstacle is the literal
  order, 12-23, none of them marked: Tachometer, clCSPartsTARanking,
  PlayerDataCard, KartInfoPanel (the tool's own rewrite is needed first,
  pool_literals.py misses their labels); clFlowEntry, clFlowEntryBT,
  clMnCardT01, resultscene_nm1, BattleContinueScene, CardCreditFlow (their
  compiled pool also holds the ChoicePanel inlines' literals 1.75 2.125 0.8
  12, which the target keeps elsewhere: the ChoicePanel question, not an
  order question); clFlowGpPlease (FADETRACK_ONE alias in a shared header),
  clFlowBtPlease (two literals too many, 0.454102 0.494792, and 0.0165
  pooled before the conversion constant), DisplayContext.
  `OWN_POOL_KEEP=1 tools/own_pool.py UNIT` leaves the rewritten sources to
  work on. MnPromptPair converts cleanly but its two literals lie in front
  of pools of units that come before it in .text, and dtk refuses the link
  order (cyclic dependency): not a candidate.

- clFlowBtPlease.cpp, same reading (12-23), owns 0x806D9FA8..0x806DA020: the
  code both arms of Update end in is one ordinary function behind Update
  (WaitSync), which puts 0 1 1/30 30 and the conversion constant in front of
  Update's 0.0165. Its two "literals too many" were g_faceIconScaleX/Y
  written as numbers: when a compiled pool is longer than the run, look for
  a literal that is another unit's named constant.
- Leads left from the same list, not done:
  - KartInfoPanel.cpp: only `1 0` against our `0 1`, in the constructor,
    which stores x and y (0) before the alphas (1). `alpha(1.0f)` in the
    initializer list gives the pool order but stores it early (143 words
    off). Something pooled 1.0f first without storing it first.
  - Tachometer.c: target `0.5 1.6 612 443 559 427 | 1.08 15 0 conv | 200 1
    -1`: RenderDigits' speed conversion and frame positions were compiled
    before UpdateDisplaySpeed although RenderDigits comes after it. The unit
    is still a C file built `-inline noauto` out of .inc parts with
    `*(float *)&` globals; its .text order (Set..., Update, Render, Destroy,
    Init) is a deferred C++ file written Init first, with the two pieces as
    ordinary functions between UpdateDisplaySpeed and SetCoinCount. Restoring
    that is a rewrite of the unit, not a reordering.
  - clFlowGpPlease.cpp: without the FADETRACK_ZERO/ONE aliases of
    include/game/FlowGpPleaseNodes.h the only disagreement is `255` pooled
    in front of `640 480` (clFilterNode::Draw). Computing the colour first
    changes the code (29 to 46 words), and clSpriteNode::Draw, whose only
    new literal is 255, is not emitted in that unit. Left as it was.
- **A dropped function that nothing calls** (clCSPartsTARanking.cpp, owns
  0x806D7AE0..0x806D7B50). The pool ends `9 16 394 255`, but both
  constructors load 394 (the cursor sprite in the initializer list) before
  the column code that uses 9 and 16. So 9 and 16 were pooled by a function
  compiled in front of the constructors. As a helper the constructors call
  (static or member, whole body or only the loop, eight loop spellings) the
  pool is right and the loop counter and offset swap r3/r4 (6 words); with
  the code left in the constructors and an uncalled member holding the same
  lines (`AdjustColumns`, marked ASSUMED) everything matches. Check this
  form when a helper explains the pool but costs a register swap. Also
  there: the cursor fade in Update was `/ 8.0f`, not `* 0.125f`.

## WarpAutoRun constructor: the scheduling mark is not a unit setting (12-23)

- `WarpAutoRun_Init` and `Free_IfOwnedShort` in WarpDashMgr.cpp were the
  constructor `WarpAutoRun(bool)` and the destructor of the header's class
  (car.cpp already called them through the renames); they are written so now.
- The mark stays. Target `li r0,0; lfs f0; stw r0,0; li r0,-1; stw r0,4;
  stfs f0,8`; the default model gives `li r5,0; li r0,-1; stw r5; lfs`.
  As a free function `#pragma scheduling 601` gives the target, as the
  constructor 601 gives `li r0,0; stw; li r0,-1; lfs` and 603 (also 602,
  401, 403, 505, 555) gives the target; 604, 740, 750, 7400 give the
  default and 801..860 a third form. So the model a function needs changes
  with its form: retry the neighbouring models after restructuring.
- 603 on the whole file breaks six other functions (GetOrCreate 6 words,
  ProcessAutoRun 5, GetParam 72, CheckEntry 11, WarpZone's constructor 47
  and destructor 3), so it is not the unit's `-proc`.
- Tried without a pragma, all giving the default form: initializer list
  (whole or partial), the zero as a local, as `register`, as an inline's
  parameter (with and without the integer zero), a nested inline for the
  first three stores, the vector set through an inline, a chained
  assignment, and the 120 statement orders that start with `state` (each
  order just moves the stores; `state, timer, zone` gives the target's
  loads but stores timer before zone).

## Constructors and destructors still written as plain functions (12-23)

Users of a class call `new T(...)` / `delete p` and reach the old C name
through `tools/extab_user_renames.json` (`"__ct__...": "Old_Name"`), while
the unit that defines the function still writes `T *Old_Name(T *self, short
flag)` with the `if (self) { ...; if (flag > 0) free }` frame by hand.
Writing the real member in the defining unit is a pure restoration:

1. `extern "C++" T::~T() { body without the frame }` (or the constructor,
   members without `self->`), inside the unit's `extern "C" {` if it has one.
2. Add the same rename keys to the defining unit's own entry in the json.
3. The unit must go through the rename step: its `Object(...)` in
   configure.py needs an `extab_padding=` argument (`b""` if it had none),
   otherwise the link fails with `undefined: 'Old_Name'`.
4. `extab_renumber.py --write`, `fix_at_keys.py`, reconfigure, clean build.

Not every such name is a constructor: TexMgr_Init calls memset and does
not hand `self` back in r3 (as `TextManager::TextManager()` it is one
instruction longer, 9 words off), so it is a plain Init function and the
header's inline `TextManager() { TexMgr_Init(this); }` is the right form;
the `TEXTMANAGER_EXTERN_CTOR` users with the `__ct__11TextManagerFv` rename
are the stand-in. A leaf that never touches r3 cannot tell the two apart.

Done: WarpDashMgr.cpp (WarpAutoRun), TransparentDraw.cpp (TDrawEntry),
LObjList.cpp (LObjList), Sprite.cpp (Sprite, 3 + 1), MnPromptPair.cpp (its
two users now `delete` it), CollisionFile.cpp (destructor, with an inline
`Free()` that the constructor's failure path shares). Users that call the
old name directly (`X_Destroy(p, 1)`) can become `delete p` once the class
declares the destructor and the user's json entry has the `__dt__` key. Found by matching rename values against plain
definitions in another unit (43 hits); still open, by address:
Object_DtorWithGXSync (clNormal3D.cpp), TerrainStepper_Dtor (StrPcb_988.c),
Vec3c_Dtor (StrPcb.c), PathParticipantArray_Dtor (PathManager.cpp),
PathCursor_Free / _InitFromPath (PathCursor.c), CourseEnvironment_Ctor /
_Dtor, Quat_Dtor (car.cpp), KartEffectFadeTransit_Init /
_Dtor, KartAudioChannel_Dtor / KartAudioChannel_Init, ItemSelect_Init
(takes the vtable as a parameter now), PlayCamera_Dtor (ShadowBillboard.c),
GXChannel_Init / _Dtor (extlib.cpp uses the C struct of GXChannelPrivate.h
inside a C region: with the class of types/GXChannel.h in its place
GXChannel_PushTransform, an `int` function that falls off its end, stops
compiling with "return value expected"; the unit has to leave the C region
first),
PcbConn_MarkDisabled (the class is a stand-in `TCPConnObject` in
PCBCheck.c), LapBannerScene_Dtor, MemoryManager_TimedFreeIfActive and
CardTaskPrintJob_InitStateVector (PrintState), ItemEffectBus_Init / _Dtor,
RaceContextArray_Dtor (with RaceContextSlot's pair), clCSAnim_ctor,
WeatherSystem_Init / _Dtor, DistanceSwitchList_Destroy,
RainScreen_Dtor, ZProbe_Register, DisplayContext_Init / _Dtor,
NamCamTexture_ctor, TexMgr_Init. The .c units need
the C++ conversion first.

- 12-23, clCSScenePlayDemo.cpp: DemoRace_Init / DemoRace_Destroy are now
  `DemoRace::DemoRace(void *, int)` and `~DemoRace()`. The scene destructor
  keeps its own test (`if (loader) delete loader;`, 136 bytes; without it
  128). The view header no longer needs its `DeleteView` namespace. The
  numbered data keys of the unit (`@N` for the jump table and strings) are
  not moved by extab_renumber.py and fix_at_keys.py skipped the unit: find
  the new numbers with `objdump -t` on the raw object (section and offset
  against the target object) and edit the four keys by hand.

- 12-23, ItemSelect.cpp: the struct starts with the kart's start slot and
  the ten slots are `{ itemId, uses }` pairs from 0x04 (the old view had the
  pairs from 0x00 as `{ uses, itemId }`, so a slot's count was written
  `slots[i + 1].uses`). With that layout ItemSelect_AddSlotItem and the
  constructor are plain `for` loops over `self->slots[i]`; the cursor and
  `arr` locals went away. Sign to look for elsewhere: a store to
  `x[i + 1].field` next to `x[i].other`, or a constructor argument stored
  through a cast into the first array element.

- 12-23, more done: SpriteAnimHandle destructor (SpriteAnimParamBlock.cpp;
  its users still call SpriteAnimHandle_Destroy(x, 1) and can become
  `delete x` with the `__dt__16SpriteAnimHandleFv` key), TextRow constructor
  (clCpop.cpp; the vector member constructs itself, no stores for it),
  RaceContextArray (RaceContext.cpp): an empty destructor and a constructor
  that only resets give the `__destroy_arr` / `__construct_array` calls once
  the slot type declares its own constructor and destructor. The array class
  is in its own header because clGame.c first includes the slot header in
  its C region, where the `#ifdef __cplusplus` part is skipped and the
  include guard then hides it for the C++ part.
- Not done, with reasons: ResCtrl_Init (SpriteHandle.cpp is built `-lang=c`),
  DigitListBase_ctor and the other RaceDigitList functions (MSL list code
  written against stand-in node types), KartPreview_ctor and
  clModelMgr_Delete (stand-in class names that differ from the key's class).

- 12-23, by shape instead of by key: a plain function `T *f(T *self, short
  flag)` that ends in `if (flag > 0) MemoryManager_TimedFree(self); return
  self;` is a destructor even when no user has a `__dt__` key for it (the
  users then call it by its C name). Done that way: FlowDispatcher
  (FlowDispatcher.cpp), KartPreview (KartPreviewObj.cpp, both members; the
  users' key names the class `KPRival`, which does not matter because
  link name is the old C name), FlowPanel and CardTaskManager (lane 2;
  BootDispatcher's `card`/`other` locals are unsigned char, which is why the
  call passes them without clrlwi), AISystem and KartDriver (lane 2;
  KartDriver_Dtor keeps its C name because clFlowKart_Init.c calls it, and
  each C++ unit that writes `delete` maps __dt__10KartDriverFv to it in the
  rename json: clCGameKP and the demo scenes (their `driver` was typed as
  the derived helper `DemoDriver *`, whose implicit destructor made
  `delete` emit __dt(p,0) + operator delete, 28 bytes longer; it is
  `KartDriver *` now and DemoDriver is only used for `new`). In
  clCSSceneAttract `delete drivers[i]` is 4 bytes shorter than the call, as
  in clFlowItem). Left: the clCSSceneAttract lists (lane 2's
  units), CourseEnvironment_Dtor (view type), LGuard_dtor, clModelMgr_Delete.
- Users: `X_Dtor(p, 1)` became `delete p` in RaceScene_RenderPass.cpp,
  clGameBattle.cpp, clCSScenePlayDemo.cpp (ItemSelect) and clFlowItem.cpp
  (SpriteAnimHandle, three of four sites: `bgSpr[i]` in the scene destructor
  needs the call form, `delete` there is 4 bytes shorter).

- 12-23, clCSSceneAccolade.cpp: ItemTrio_Init and PumpPair_Init are the
  constructors of TripleHolder and PairHolder (include/game/types/
  ItemHolders.h; ItemShowcase.cpp's stand-ins ShowShellA / ShowShellB are
  gone, and with them the json keys that renamed one destructor to the
  other's mangled name: a key whose value is itself a mangled name marks a
  class that exists twice). The
  trio keeps its moving `c` cursor: with `parts[i]` and indexed tables the
  body is 21 to 42 words off (four forms).

## A hand copy of a function inside its caller: count the statements (12-23)

- extlib.cpp: GXChannel's constructor carried a 60-line `BindInline` copy of
  GXChannel_Bind and the destructor a copy of Unbind, because a plain call
  to Bind stayed a call. `tools/inltrace.py game/extlib 'AUTOINL|INLCHK'`
  showed why: `GXChannel_Bind statements=33 can=3 no` (the limit is 30).
  The two loops in Bind are sysdolphin's `setupArrayDesc` and
  `setupVtxDesc`; as `static` functions in front of Bind (either one is
  enough) Bind drops under the limit, the compiler inlines it into the
  constructor, and all six functions match with no copy.
- So when a unit has `X_Inline` beside the real `X`, look for helpers that
  the real `X` lost, before anything else. `explicit inline` on Bind also
  matched the constructor but then Bind itself is not emitted.

## MathLib: a deferred file written leaves first; hand copies gone (12-23)

- Sign: the unit had no `-inline deferred`, its .text order is users first
  (Mtx44_FromEulerXYZTrans, Matrix4_PreMultiply*) and leaf operations last
  (Matrix4_Multiply, Matrix4_Identity, Matrix4_Copy, Vec3_*, Rand_*), and
  every user carried a hand copy of a leaf (`Matrix4_IdentityInline`,
  `Matrix4_MultiplyInline_Translation / _RotZ / _RotXY`, `Mtx44_Identity`,
  `Mtx44_Mul`, `Mtx44IdentityLocal`, `Matrix4_CopyInline` ...).
- Test, three steps, each compared: (1) add `-inline deferred` in
  configure.py: all 55 bodies still match, only the order is reversed;
  (2) `tools/reverse_unit.py` puts the emitted functions in reverse order:
  main.dol identical; (3) replace a copy by a call to the real function.
  The four PreMultiply functions became `Matrix4 m; Matrix4_Identity(m);
  set four cells; Matrix4_Multiply(destination, source, m);` and match: the
  `product` matrix and the copy loop they carried are Matrix4_Multiply's
  own `result` and tail.
- Matrix4_Identity is written on `Matrix4` (2-D) now; same code.
- Still copies, the real function does not match in their place:
  `Mtx44MulLocal` in Mtx44_FromEulerXYZTrans (unrolled copy-out, 568 words
  off with Matrix4_Multiply), `Mtx44_CopyInline` in Mtx44_GetZAxisScale
  (208 off with Matrix4_Copy), `Mtx44_Xform` (7 users, by-value vector;
  Mtx44_TransformVec3 gives shorter code), Vec3_NormalizeInline (the real
  one is in another unit).
- Where to look next: units without `deferred` that have `*_Inline`,
  `*Local` or `*_inl` copies beside the real function (Backup.cpp,
  car.cpp's `_inl`), and any unit whose leaf functions sit
  at the end of its .text.

## Inline helpers that repeat a real function of the same unit (12-23)

Survey: every `static inline` in src/game whose body, with the parameter
names normalised, equals the body of a non-static function (27 hits, 16 in
the same unit). Each same-unit hit was tried as a call to the real function.

- Match, copy removed: ItemEffectBus_ClearBits (ItemEffectBus_ClearByTable8),
  MathLib's three AngleOf_* (the `_Padded` functions are "transpose to 4x4,
  then Mtx44_GetPitchOfPosZ / GetYawOfPosZ / GetPitchOfNegX_Lean"),
  Scene3D's LinePath_ApplyViewport / LinePath_LoadIntoGX (CObj_*), VfxSlot's
  SetAnimFrame, miyazakiconsole's Clear (DbgConsole_Clear), and
  RaceContextArray's constructor (RankingTable_Init).
- Matches but left for lane 2 (card units): CardSM_WritePoll =
  Sci2Card_WriteTrackData_PollState in Sci2Card_BuildRetryReceiptLine.c.
- Do not match as a call (the copy is inlined where the real one is defined
  later or is too large): CoinMilage FindMilestone / GetMilestone (98, 107
  words), PCBCheck PcbSync_CountJoined (100), card CardEject_Begin /
  CardPing_Begin (186, 197), RaceVoice SpriteVoice_Push (538+).
- Sprite.cpp LoadAnim was 1 word off in three functions (`cmpwi` against
  the copy's `clrlwi.`): the copy returned `unsigned char`, the real
  SpriteAnim_Load `int`. With the real one returning `unsigned char` its
  own code is the same and the copy is gone. A one-word difference after
  such a replacement is the return or a parameter type of the real one.
- Other units' functions repeated as a local inline (need a shared header):
  JObj_GetChild / JObj_GetNext / DObj_GetNext of clRom.cpp in clKPTrap,
  clNormal3D, clPCFruit, LensFlare; Mtx_TransposeToMtx44 in MathLib;
  Sci2Card_PrintReceipt_StartFlow and card_force_backup_now in the card
  units.

## Is a unit without `-inline deferred` really not deferred? (12-23)

- Count over src/game C++ units (mangled names of a trial compile, classes
  that have both a constructor and a destructor in the unit's .text):
  units built `-inline deferred`: destructor first 147, constructor first 5;
  units built without it: destructor first 53, constructor first 1.
  Deferred generates last definition first, so the first line is a file
  written constructor first. The second line is the same ratio, which makes
  one wonder whether those units are deferred files too.
- It is not proof. 143 of the 328 plain units (4 functions or more) give
  identical bodies with `-inline deferred` added, so for them the flag
  cannot be read from the code. And some plain units are certainly not
  deferred: with the flag Sprite.cpp inlines SpriteAnimData_Free into the
  destructor (8 functions change), clNormal3D.cpp 2, HomingMarker.cpp 2,
  STLContainer.cpp 2, CardSetupFlowDraw.cpp 2, StrPcbDevice.cpp 3,
  SceneRoleRender.cpp 1, clObjCollChecker.cpp 1. Those were written
  destructor first, or their callee came from another file.
- What does prove it for one unit: the target inlines a function that is
  defined later in .text (MathLib, above). Without deferred that cannot
  happen; in the source it shows as a hand copy or `_Inline` twin of a
  function further down. Deferred inlines a function wherever it is defined
  (Matrix4_Identity moved to the end of MathLib.c still expands).
- So: reverse a unit and add the flag only with that proof. The scan
  scripts were throwaway (`ninja -t commands` for the unit's compile line,
  ` -inline deferred` added, bodies compared by name).

## A call to a large inline candidate makes its caller too large (12-23)

- clNormal3D.cpp, Object_DriveAnimAndSkin: clNormal3D_CountJObjs is small
  (9 statements) and recursive; the compiler expands it into itself eight
  levels deep, which brings its estimate to 521. It is then refused
  everywhere, but every inline helper that calls it by name carries those
  521 and is refused too. So in the original the count call stood in a
  function that is not inlined, here Object_DriveAnimAndSkin itself.
  Defining the helper before clNormal3D_CountJObjs changes nothing.
- Forms tried for the block without the function-pointer call (words off):
  whole block written in the function 73; save half in the function, reset
  half in a helper 53; count and allocation in the function, save half and
  reset half in one helper each 4; allocation inside the save helper 4; one
  helper with a bool 4; count passed as an argument 8; clear and restore as
  separate helpers 70. The 4 is always the clear loop index in r28 where the
  target has r29. The loop helpers (reference parameters, byte offsets) are
  themselves shaped for the allocator, so the next attempt should rewrite
  those first.
- Use: when a helper is not inlined and inltrace shows `est` just above
  512 with the same number as one of its callees, the callee is the cause.

## Classes that exist twice: json keys whose value is a mangled name (12-23)

- In tools/extab_user_renames.json a key such as
  `"__dt__8ShowAnimFv": "__dt__8clCSAnimFv"` says that a user unit declares
  a stand-in class (ShowAnim, a padded struct with the right size) for a
  class that has a real definition elsewhere (clCSAnim). 107 such
  constructor/destructor keys on 12-23; about 39 of them name a stand-in
  that still exists in the source (the others are template instances, or
  keys left behind after the stand-in went away).
- List them: for every `"__ct__..."`/`"__dt__..."` key whose value also
  starts with `__ct__`/`__dt__`, take the class name from both (the digits
  give its length) and `grep -rlw` the key's class in src and include.
- Fix for one: include the real class's header in the user, replace the
  stand-in's name, delete the stand-in header and the keys, `trynat`, clean
  build. Done: ShowShellA/ShowShellB (TripleHolder/PairHolder), ShowAnim
  (clCSAnim) in ItemShowcase.cpp; TweenI (clIntCounter), SpriteAnimParamBlock
  (SpriteAnimHandle), BootCardManager (CardTaskManager), RankingDriver and
  RankingDriverSlot (KartDriver, AIOwn<KartDriver>), ResultDriver
  (KartDriver), DemoDriver pointers (KartDriver), clEnemyRunInterface
  EnemyRunPath (PathFollower, whose destructor was PathUser801DC29C),
  clEnemyThink AIRun1/2 (clEnemyRunType1/2, now in
  game/types/clEnemyRunInterface.h) by lane 2.
- Open on 12-23 (unit: stand-in -> real): clEnemyThink AISteering ->
  SteerMgr, AIAux -> DriveBehavior; KartMovement CarElem ->
  SpecialFaceVec, MovementState -> CarTrivial; clFlowTaPlease
  C8PromptHolder, ContinueScene / BattleContinueScene / clMnCardT01
  CoinPromptHolder -> FlowChildOwner; StrPcbDevice /
  Sci2Card_BuildRetryReceiptLine Stopwatch, CardTaskManager_RenderOverlay
  CardFrameTimer -> BootWait; HudManager HUDInitView -> HudManager;
  clCSSceneAttract KartDrv -> KartDriver, SprRes -> TPLHolder, RaceCamera
  -> clShadow, DemoCam -> HomingMarker; clFlowBtPlease RankingSpriteSlot,
  KartInfoPanel SpritePtr -> SpriteHolder; clEnemyFace Vec3c ->
  SpecialFaceVec (FaceIcon / FaceRing / clEFaceModel done:
  include/game/types/clEName3D.h, clEFacePoly.h); DbgMenu MenuJointView -> clCSSceneAttract; NamCamFlow NamCamText ->
  TextManager; ThinkBoxCreate AIKart -> clEnemyThink; WarpDashMgr
  WarpCorner -> SpecialFaceVec; KartItem HUD28 -> clFAllDisp. (Done 12-23:
  ServiceMenu -> clTestMode, LifecycleListener -> PcbListener, HomingMarker
  EffectObj -> TPLHolder.)
- Tried: HudManager.cpp's constructor is written on the stand-in
  HUDInitView. On the real class with `list(new FlowSceneList)` it is 264
  bytes against 276: the 12 bytes are the base class's vtable store. The
  list is a clCTaskManager (the key `__dt__12HUDListOwnerFv ->
  __dt__25VHolder<14clCTaskManager>Fv` says so), not a FlowSceneList;
  HudManager.h would have to hold `VHolder<clCTaskManager>`, which pulls
  `<list>` into its 21 includers, and HudManager.cpp has no MSL include
  path. Not done.
- The Sprite owners (SpritePtr, SpriteHolder, OwnPtr<Sprite>, Own<Sprite>)
  are all `std::auto_ptr<Sprite>` (one key maps that template's destructor
  to SpriteHolder's); the Vec3-with-constructor stand-ins (WarpCorner,
  CarElem, Vec3c) share one class whose only name so far is the symbol
  SpecialFaceVec. Both families need one shared header each before the
  single units can be done.

## A local copy of a class with a copy constructor: assignment and construction differ (12-23)

- clEFacePoly::DrawPoly copies the effect's offset into a local before adding
  it to a matrix. The target copies three words through the stack and reloads
  them as floats. With `Vec3c : Vec3` (user copy constructor
  `Vec3c(const Vec3c &v) : Vec3(v) {}`), `Vec3c local(src);` gives exactly
  that (the base is copied as a block); `Vec3c local; local = src;` and
  `Vec3c local = src;` copy float by float (12 bytes shorter), and a plain
  `Vec3 local` loses the destructor's frame slot (24 bytes shorter). The old
  source needed a union view (FaceVecView) to get the block copy.
- The three views of this class (clEFacePoly in the unit, clEFaceModel for
  clEnemyFace, FaceDrawModel / FaceDrawSub for the draw code) are one class
  now. When a draw function is written on a `...Model` / `...Sub` view with
  `self->`, look for the class with the same offsets in the same unit first.

## Dropped weak copies that are not the linked function: tools/weak_audit.py (12-23)

- A unit that sees an inline function or an implicit destructor emits a weak
  copy; the linker keeps one definition and drops the rest. objdiff never
  looks at a dropped copy (the target object has no such function) and
  main.dol does not contain it, so a wrong one costs nothing in the numbers.
  But it is the unit's own statement of what that function is.
  `python3 -I tools/weak_audit.py` (after a build) compares every weak
  function of every built game object with the function of that name in
  main.elf, by size and then word by word with relocated fields masked.
- What it found first: clEnemyFace's private `Vec3c() : x(0), y(0), z(0) {}`
  was renamed in extab_user_renames.json onto the shared empty constructor
  at 0x8007C5DC (`__ct__5Vec3cFv -> __ct__14SpecialFaceVecFv`). The source
  said the `screen[8]` / `world[8]` arrays are zeroed; the game constructs
  them with an empty function. The unit now uses types/Vec3c.h (empty
  constructor) and clEFace3D zeroes its position in its initializer list,
  which is what the 16 bytes in the constructor really were. A rename whose
  value is another function's name deserves this check every time.
- csSceneCoinMilage's copy of nsMenuUtil::clFilterNode::Draw packed its
  colour through an int helper with `& 0xFF` (one `rlwinm` where the linked
  function has `slwi`); it is the same expression as clFlowGpPlease's now.
- Explained, left as they are: `__dt__12clIntCounterFv` and
  TweenInterp_Dtor in 39 units (96 bytes against 92: types/clCounters.h
  declares the base destructor out of line on purpose, see its comment, so
  the copy calls it where the linked one stores the base table itself);
  `__dt__11ScopedTimerFv` in MemoryManager_Alloc (the recursive inlining
  described in that unit); `__dt__19OwnX<11ChoicePanel>Fv` in
  clCSSceneAccoladeTA (the unit that waits for naari3).
- Open (same size or a few bytes off, cause not looked for):
  PtrVector_ConstructFill in CardCreditFlow (332 against 300) and
  clFlowEntry (308); DoublyLinkedList_EraseRange in NamCamFlow and
  clTimeupDisp (five instructions in another order);
  DoublyLinkedList_PushBefore in clFlowGpPlease (176 against 168); the
  std::list destructor in clFlowBtPlease (two stack slots swapped). A unit
  built with other options can honestly give another copy, so check the
  flags before the source.
- The shared empty constructor at 0x8007C5DC is called by clPlaneHitManager
  (SpecialFaceVec), WarpDashMgr (WarpCorner), KartMovement (CarElem) and
  clEnemyFace (Vec3c): one vector class with an empty constructor and the
  shared destructor Vec3c_Dtor. Writing it inline in clPlaneHitManager.cpp
  moves it (it is emitted after SpecialFace_BuildPlaneAndEdges instead of
  after clPlaneHitManager_Create, main.dol differs), so the out-of-line
  definition there stays (see "One Vec3c" above for the folding).

## One Vec3c: the game's vector class and its many stand-ins (12-23)

- About 22 class names had their destructor renamed onto Vec3c_Dtor
  (0x80036E40) in tools/extab_user_renames.json: every unit had its own
  copy of the same class. The shared one is include/game/types/Vec3c.h:
  `struct Vec3c : Vec3` with an empty constructor, a three-float
  constructor that assigns in its body, `Vec3c(const Vec3 &)` and a copy
  constructor that both copy the base (`: Vec3(v)`, three words), `Set` and
  an empty destructor.
- Why this form and not a member-by-member copy: EnmyFaceEffect's static
  `Vec3c sPosA = Vec3c(0.0f, 0.0f, 0.0f)` builds a temporary with three float
  stores and copies it into the global by words (172 bytes); with a
  float-by-float copy constructor the stores are forwarded and the
  temporary disappears (148). WarpZone's `edge[4]` and the block copies of
  EnmyFaceEffect's UpdBanana say the same. Where the target copies floats,
  the source copies components: clEnemyThink::ApplyIncomingItem
  `Vec3c direction(velocity.x, velocity.y, velocity.z)`, and
  ItemEffectImpact_TryArmInit assigns `v.x = self->vel.x` and so on (the
  three-float constructor loads in another order there, 8 words).
  The other form (component copy between Vec3c, block copy from a Vec3)
  also fits everything except that static initializer, which then needs a
  `(const Vec3 &)` cast; both were built and compared.
- Folded so far: ENo3DPos, EnmyFaceEffect's local Vec3c (its RotationMatrix
  method was a local invention and is a helper function now), BoxVec3,
  SpawnVec, ItemBoxVec, KartPos, NkVelVec, FxVec, TEVec3, PCVec3, C7Vec /
  C7VecData, WarpCorner / WarpPlainVector; then CollisionVec, InitVec,
  MovementVector, the local `Vec` and CarElem of kartmove, and
  SpecialFaceVec. Left: GroundHeight (one float, not a vector),
  PhysicsCollisionVec (types/PhysicsVec.h, another lane's fresh header),
  AIPosition / AIFramePosition (ThinkBoxCreate, clEnemyThink).
- The empty constructor at 0x8007C5DC is `__ct__5Vec3cFv` in symbols.txt
  now. clPlaneHitManager.cpp defines it out of line (`#define
  VEC3C_CTOR_OUT_OF_LINE` before the include; written inline there it is
  emitted after SpecialFace_BuildPlaneAndEdges). Every other unit keeps
  the inline `Vec3c() {}`; where it is not inlined (array construction)
  the unit's weak copy has the same name and the linker takes the strong
  one, so the `"__ct__5Vec3cFv": "__ct__14SpecialFaceVecFv"` keys are gone.
- tools/extab_order.json lists a unit's functions in extab order and the
  list is matched by name: when several stand-ins whose destructors were
  all renamed to one name (KartMovement.cpp had `Vec3c_Dtor` four times,
  one per stand-in class) become one class, the entry must lose the
  duplicates. Otherwise every function matches and only extab /
  extabindex of that unit come out in another order (cmp 302 here).
- Recipe per stand-in: replace the definition by the include and the name
  by Vec3c; `"__dt__<n><Name>Fv": "Vec3c_Dtor"` becomes `"__dt__5Vec3cFv"`
  in the unit's entry (a declared-only constructor: `"__ct__5Vec3cFv":
  "__ct__14SpecialFaceVecFv"`); then, for EVERY unit that includes the
  changed header, `tools/extab_renumber.py <unit> --write` and
  `tools/fix_at_keys.py <unit>`. The inline destructor changes the
  compiler's numbering of the unit's `@N` literals and tables, the old keys
  then name the wrong objects and main.dol grows in .sdata2: that, not the
  destructor, is why TornadoEffect.c said the header "does not build to the
  target" with the destructor inline.
- A unit that took Vec3.h inside a C region (car.cpp, ShadowBillboard.c) has
  Vec3 as a C struct, and MWCC refuses it as a base class ("illegal
  struct/union/enum/class definition"). Those define VEC3C_PLAIN before the
  include and get the plain three-float form.

## Unit settings the dropped weak copies give away (12-23)

- tools/weak_audit.py compares the template instances and inline
  destructors a unit emits but the linker dropped. They cost nothing in
  main.dol, so a wrong unit setting shows there and nowhere else:
  - clFlowEntry.cpp and clFlowGpPlease.cpp had no `-use_lmw_stmw on`; their
    copies of `std::__vector_pod<Ul>::init` and of the list node insert
    called `_savegpr_27` where the linked copies use `stmw`. No target
    game object calls `_savegpr_*`, so the flag is on for the whole game.
    Both units have it now (their own functions save too few registers to
    tell).
  - CardCreditFlow.cpp, NamCamFlow.cpp, clTimeupDisp.cpp and
    GameMode_TitleSelect.cpp were built with `mw_version="GC/1.3.2"`, a
    leftover of the time their functions were matched one by one. Their
    copies of `__vector_pod::init` / the list erase differed from the
    linked ones (1.3.2 reloads `*value` in the fill loop, 2.6 hoists it).
    All four match with the game's compiler GC/2.6; the override is gone.
- Eight game units still carried their own compiler version on 12-23.
  Six of them were on the wrong compiler only because of `const`: GC/2.6
  gives data reached through a pointer to const its own alias set, so it
  hoists `entry->defs` out of a loop, defers the stores to `out` behind
  the loads from the const inputs, and so on; the older compilers do not,
  which is how those functions had been matched. Without the `const` the
  GC/2.6 code is the target's:
  - miyazakishare/DListUtil.c: Curve_QuadBezier's three inputs.
  - MathLib.c: every `const Matrix4` parameter (Matrix4_Multiply and the
    PreMultiply functions; MathLib.h never had the const).
  - Cull_SphereInFrustum.cpp: the `const Vec3f *` / `const Occluder *`
    parameters; symbol `Init__8OccluderFP4Vec3P4Vec3P4Vec3P4Vec3`.
  - mapobject/mapobject.cpp: `clModelGroup(ModelEntry *)`; the tables are
    const (.rodata), the creation loop walks them with a plain
    `ModelEntry *p = (ModelEntry *)e;`. Symbol
    `__ct__12clModelGroupFP10ModelEntry`.
  - objview/clWater.cpp: `WaterGroup(WaterModelParams *)`, cast at the
    one call (same author, same table pattern as mapobject).
  - Scene3D.c: CObj_LinePath_Step's matrix; the `const volatile float
    *translation` alias and the `volatile` on its vector were devices for
    the same thing and are gone. (`volatile float y` in the local sqrtf is
    MSL's own; the `(float)(double)` casts are still needed.)
  When a function reloads a field every time round a loop, or stores
  between loads, under a `const T *` parameter: drop the const before
  anything else.
- CarBodyDamage.cpp (was GC/2.0) is the mirror image: its six
  `__restrict` stood in for const. ExplosionTumble_Init and
  ItemEffectImpact_TryArmInit copy the pose matrix twice and keep
  pose[8..15] in registers for the second copy, which GC/2.6 does when
  the pose is `const FxMatrix *`; the registers of those eight values
  (f10..f2, not f13..f6) only come out when the vector parameters are
  const too. ItemEffect_BossGrab needs neither. What counts is the
  constness of the function's own parameter: a helper inline that takes
  `const T *` changes nothing when the caller's pointer is not const.
- The other `__restrict` in game code were the same device and are const
  parameters now: `clPlaneHitManager(const FaceSourceGroup *, int)`
  (symbol `__ct__17clPlaneHitManagerFPC15FaceSourceGroupi`) and
  `SpriteGroup_CreateOrInit(.., const int *resource, ..)` with
  `SpriteAnimHandle(const int *source)` (the id is read before the
  `sprite = 0` store). STLContainer.cpp's `STLNode *__restrict node` in
  DisposeBranch also matches as `const STLNode *` plus a cast at the
  free; left as it is, the four hand-unrolled levels there are a stand-in
  for the library's recursive tree erase anyway. car.cpp's one is lane
  1's.
- One unit still needs another compiler (unmarked settings fakematch):
  - PlayerData_AllCupsCleared3rd.c (GC/1.2.5n): the target's unrolled loop
    steps the pointer (`lbz 443(r3); addi r3,r3,1` eight times), GC/2.6
    folds the offsets (200 bytes for 224). Tried: `*r++`, `r++` in the
    for header (204 bytes both), the CupRank inline (132).
- Not a finding: local functions that a built object has and the target
  object lacks (198 in game units). The target objects are cut from the
  linked DOL, where the linker had already removed every unreferenced
  function, so their absence says nothing about the original source.

## clFlowBtPlease: the hand-written list was std::list (12-23)

- weak_audit showed `RankingFlowList::~RankingFlowList` (renamed onto the
  std::list destructor) four words off the linked copy. The unit now
  includes <list> and uses `std::list<nsMenuUtil::clMenuNode *>` like
  clFlowGpPlease.cpp: `push_back` for every row (the "insert before end"
  of the fade row was a push_back too), and the two loops are the same
  `TickNodes(it, end)` / `DrawNodes(begin, end)` inline helpers taking the
  iterators by value. Tried first and wrong: a helper returning the end
  iterator (not inlined, Update 988 bytes for 1292), and loops written in
  the member functions (registers of node / end / entry swapped in Draw).
- clFlow.cpp keeps a size-only declaration of the class, as for
  clFlowGpPlease (reason in the comment there: with <list> it would emit
  the weak sqrtf statics first). Built as an MSL unit it also fails to
  link (`multiply-defined: std::_half$localstatic3$sqrtf` against car.o):
  clFlow.o has no .comment section after post-processing, and mwld takes
  the weak flag from there.
- Two shared headers had to tolerate the MSL prefix header coming first:
  include/libc/stdarg.h defers to <cstdarg> when `_MSL_VA_LIST_TYPE` is
  defined, dolphin/types.h defines INT_MAX only if it is not defined yet.

## A float advanced with `++` (12-23)

- TripleBladeRing_SetWorldYaw (DrawEffectSpriteFx.c) had `#pragma
  opt_common_subs off` and a pragma mark: with `self->masterPhase += 1.0f;`
  the 1.0 and the 90.0 of the following wrap test come out in each
  other's registers (f1 / f0, 7 words). `self->masterPhase++;` gives the
  target's code without the pragma (`x = x + 1.0f` and `1.0f + x` are 8
  words off, `x > 90.0f` for `90.0f < x` changes nothing). Mark removed.
  Worth trying wherever a float counter is stepped by one and two float
  constants swap registers.

## Pragma marks retried with plain source forms (12-23)

- clEzMenu::TickLevelFadeOut needed `opt_strength_reduction off` only because
  the packed grey sat in a local (`unsigned int c = MenuRGBA(v, v, v, 255)`):
  the local takes a saved register and the loop offset gets another one.
  With `MenuRGBA(v, v, v, 255)` written in each `SetColor` call the function
  matches without a pragma. A range helper (`SetColorRange`) gives the right
  size with the counter and the offset swapped.
- clFlowCourse's constructor needed `opt_common_subs off` because the sprite
  arguments were named `extern const float` objects: a named object read
  twice is merged before the arguments are ordered, a float literal is not
  (the backend turns the second load into `fmr` afterwards). With literals,
  and the input singleton written the usual way (`if (SINGLETON_INSTANCE(g))
  { T *p = SINGLETON_INSTANCE(g); ... }`), it matches without a pragma. The
  nine named constants were also what put 640, 1, 0, 255, 265, 388, 0.0165,
  1/60, -1 at the head of the unit's pool, ahead of the literals of the
  function generated first; `static const float` does not do that (it folds
  into a literal). A marked never-called routine after the last function
  now makes them (generated first under -inline deferred, dropped by the
  linker), as in csSceneCoinMilage. No other unit under src/game defines
  scalar `extern const float` objects of its own any more.
- Checking only the functions is not enough for either change: both moved
  `@N` numbers. In clEzMenu the two RTTI base lists and four RTTI names are
  keyed by `@N` in tools/extab_user_renames.json; tools/fix_at_keys.py
  skipped the unit ("has no @N in the raw object") and the keys had to be
  shifted by hand (+8), otherwise the vtables come out in another order
  (154 bytes differ, far from the unit). New pool literals need keys too.
- Optimisation pragmas around single functions that carry no fakematch mark
  (found with `grep -rn "^#pragma opt_\|^#pragma scheduling" src/game`):
  Backup.cpp FrameUpdate (opt_common_subs off: the target takes the record's
  address twice, before and after the calibration words; the hand-expanded
  record copy follows), ItemSelectAllowed.c, clMnPopup.cpp
  clMnPopupManager_Update, CardSaveData_Parser.cpp, Sci2Card.cpp
  Sci2Card_Tick, and CollisionFile.cpp (opt_strength_reduction off for the
  whole file). They are not counted on the pages; whether they get a mark is
  not decided.
- Also tried 12-23 and recorded at the marks: clPlaneHitManager's destructor
  (9 lines of register choice in every plain form), clCSSceneCardBrowse's
  DrawTimeAttackData (without the pragma the row offsets move out of the
  loop into f20..f31), Terrain_GetGroundHeightWithPenetration (plain reads
  give the right order with the sentinel and x in each other's registers).
  CarBodyDamage's ArmCrossCopy: `Vec3c axis = up; Cross(&axis, &v)` with a
  const second parameter, a three-pointer cross and a temporary Vec3c give
  1656, 1632 and 1680 bytes for 1644.
- Not matched, forms recorded at the marks: RainScreen::Draw (target compares
  two zeros held in registers), CourseEnvironment::Load (the reverse flag is
  made 0/1 twice), ItemWnd::ShowItem (the white constant is copied between
  registers and the alpha inserted twice: `li r4,-256 ... mr r5,r4`, then
  `rlwimi` into both; without the pragmas the label colour becomes
  `li r5,-256` plus `or`, 27 lines differ at the same size, and with both
  colours written as the same mask-and-insert they merge, 1864 bytes for
  1880; the note is here because the unit does not pass tools/host_check.py
  at the moment, '_' file not found, so it was left untouched), clFlowCourse's destructor
  (8 lines of register choice left with plain loops and
  `int offset = 4; ... if (!reverse) offset = 0;`), clFlowCourse::Update
  (over a thousand lines move without its pragma).

## SteerPtr was MSL's auto_ptr (12-23)

The stand-in template in game/SteerPtr.h (`p`, a destructor that deletes,
`get`, `reset`) is `std::auto_ptr` from `<memory>`: with the real template
clEnemyHitPosture.cpp gives the same eleven 0x90-byte destructors in the
same place of .text (under -sym on they belong to `<memory>`'s section,
between this file's and `<deque>`'s functions, as the stand-in header's
did). Every unit that parses SteerMgr.h has to be an MSL unit;
ThinkBoxCreate.cpp became one with no other change.

The time attack ranking panel was the same case: MenuNodeVector.h's
PtrVector, ScopedPtr and exception classes are `std::vector<T *>` (the
`__vector_pod<unsigned long>` specialisation: `at` 0xD0 bytes, `insert` 0x478),
`std::auto_ptr` and `<stdexcept>`. With the real headers
clCSPartsTARanking.cpp emits the same four out-of-line functions after its
own (~auto_ptr 0x98, ~vector 0x64, at, ~out_of_range 0x90); the other weak
copies (insert, ~length_error, the string's reference count) are dropped at
link time as in clCSSceneAccoladeTA.cpp, whose key list was the model for
the renames. A unit that declared `memcpy` itself has to include
`<string.h>` instead once it is an MSL unit (the port has no `<cstring>` or
`<stdexcept>` shim, and `<vector>` brings the exception classes anyway).

clPlaneHitManager.cpp holds the linked copies of the vector's `insert`
(0x478 bytes) and `reserve` (0x198), until now hand-written in
game/FacePtrVec.h as PtrVec_InsertFill and PtrVec_Reserve. With
`std::vector<SpecialFaceNative *>` the real templates give both, and two
devices fall away: the destructor's `opt_strength_reduction off` (the loop
is `for (int i = 0; i < faces.size(); i++) delete faces[i];`, an int counter
against size(); with `unsigned int` two registers swap) and Vec3c's
out-of-line constructor. Under -sym on the unit's own section is followed by
one that holds the inline Vec3c() and the vector's implicit destructor, then
`<vector>`'s section (insert, reserve), then teSingleton.h's: the target's
order 0x8007C5DC, C5E0, C644, CABC, CC54. When a hand-written container
helper has the size of an MSL member (0x478, 0x198, 0xD0 for `at`), try the
real header first.

clObjCollChecker.cpp (0x80207E3C, tried 12-23, not landed): with
`std::vector<CollisionObject *> lists[2]` every function matches, the
vector's destructor (0x64) follows the class destructor as in the target and
`erase` (0xCC, `__vector_pod<unsigned long>::erase`) closes the unit. One
thing is off: the out-of-line `vector()` that `__construct_array` needs
(0x14) is emitted right after the class constructor, and the target has it
after CollisionObject's constructor, just before `erase`. `-inline noauto`,
`smart`, `on` and `deferred` do not move it; a list class derived from the
vector with its own constructor defined last puts it there but makes the
destructor 0x68. msl_cw25 defines `vector() {}` in the class; a header that
defined it out of class would explain the target (it would be instantiated
with `erase` at the end). The class header is included by seven other units,
which would all have to become MSL units.

clCGameDemoDN.cpp took the real vector with no other change (two renamed
destructors). clCpop.cpp (TextRow's `PtrVec<TextManager *>`) also matches
function for function with `std::vector`, but as an MSL unit it emits 0x10
more bytes of .sdata and 0x10C more of .sdata2 than the target and
tools/fix_at_keys.py cannot follow its `@N` labels (they move by 400 and
459); it was left on types/PtrVec.h, which TextRow.h and
clCSSceneAccoladeTA_types.h (clCSSceneAccoladeTA.cpp) still use.

## VHolder is std::auto_ptr (12-23)

`VHolder<T>` was a stand-in for `std::auto_ptr<T>`: the destructor is the
same 0x90 bytes, and every unit matches with the real `<memory>`. What the
change needed, for the next stand-in that turns out to be an MSL class:

- Every unit that sees the header becomes an `MslObject` with
  `*cflags_msl_cpp` (104 units here). The MSL directories come first on the
  include path, so `<stdarg.h>`, `<stddef.h>` and `<math.h>` now resolve to
  MSL's. A unit that includes `"libc/stdarg.h"`, `"libc/stddef.h"` or
  `game/types/va_list.h` *before* the first MSL header fails (`__va_list`
  redeclared, `offsetof` redefined): include `<stdarg.h>` / `<stddef.h>`
  there instead. The libc headers and va_list.h step aside when MSL came
  first. A header's own placement `operator new` clashes with `<new>`:
  include `<new>`.
- A source file may include such a header inside `extern "C" { }`, so the
  headers wrap the include: `extern "C++" {` / `#include <memory>` / `}`.
- Every MSL unit carries two weak constants of `<cmath>`'s inline `sqrtf` at
  the start of .sdata2 (`_half$localstatic3$sqrtf__3stdFf`, `_three...`).
  The linker drops them, but only when the object still has its `.comment`
  section: a unit in `DATA_ALIGN4_TUS` (configure.py) loses it and the link
  fails with "multiply-defined ... sqrtf". Move such a unit to
  `DATA_ALIGN4_WEAK_TUS` (done for clFlow, ItemSelect, ContinueSceneTick).
- The new header renumbers every `@N` of the unit. `python3 -I
  tools/fix_at_keys.py --place HEAD src/...` compiles the HEAD version and
  today's and moves each key to the object at the same section, offset and
  size; it placed 112 of 118 units in one go. For the rest:
  `extab_renumber.py --write`, `fix_at_keys.py`, then
  `data_key_check.py --write` and a build, until nothing is fixable. Until
  the keys are right the image can be the wrong size (a data object renamed
  to an `@etb_` name is ordered into extab), which looks like a code
  difference and is not.
- A weak destructor that keeps the old name in one unit needs a key there
  (`"__dt__24VHolder<13FlowSceneList>Fv": "__dt__Q23std25auto_ptr<...>Fv"`),
  or the image grows by one copy.
- Rewrite only the lines the compiler rejects. Other holders (AIOwn, Own,
  the unit-local ones) also have a member `p`, and AIOwn has `get()` too, so
  a blind `.p` to `.get()` compiles there and can change code: in a function
  under `#pragma exceptions off` (clCarObject::Tick), an inline `get()` that
  was parsed with exceptions on gives the function an 8-byte extab entry.

Left as VHolder, with what was tried:

- `VHolder<clCamera>` and `VHolder<LObjList>` (clMnPedalTasks.h): explicit
  specialisations whose destructors clMnBackTask_holders.inc writes out of
  line. Tried as plain std::auto_ptr members: every function matches and
  the two destructors land at their addresses (0x8020203C, 0x802020B8) by
  themselves, so the .text side needs no device. Only the unit's extab
  order differs: the target has the two destructors' entries first, before
  clMnBackTask::Draw's; as template instances their entries come last,
  after the constructor's. What makes them be generated that early is the
  open question.
- `clCSResultChallenge::step`: with auto_ptr, Draw swaps r28/r29 in the
  spark loop. Tried `HudResSet_Draw(step.get())`, `(&*step)`, a local
  pointer first, and the helper as a member `step->Draw()`.
- `clMnSystem01Battle::list`: with auto_ptr the constructor keeps the list
  in r28 instead of r30 around `AddInitialTask`. Tried the call written out
  (`MnTaskManager_Add(list.get(), ...)`) and a helper taking the auto_ptr by
  reference. clMnSystem01Single's constructor matches with the same line.

Other holders checked the same day (each was a struct with `T *p` and
`~X() throw() { delete p; }`):

- std::auto_ptr and matching: DigitOwner, FollowerCursorOwner,
  GpPayloadHolder, C8PromptHolder, C8BoxHolder, PrintKartHolder,
  CoinWindowHolder (the last two hold a FlowPanel; its destructor's home is
  still named `__dt__15Own<9FlowPanel>Fv` in clFlowCard, reached through a
  key in each unit's block).
- The `Own<T>` of clCSSceneAccoladeTA_types.h (clCSSceneAccoladeTA): with auto_ptr
  the constructor differs by 24 bytes at 0x8021C4FC. Left as it is.
- NamCamFlow's three (NamCamSessionHolder, NamCamScaleHolder,
  NamCamListHolder) compile to the same code as auto_ptr but the unit's
  weak destructors change order. Target: ~SessionHolder, ~BufferOwner,
  ~ImageOwner, ~ByteHolder, ~auto_ptr<clFloatCounter>,
  ~auto_ptr<FlowSceneList>. With auto_ptr for Scale and List only, the two
  auto_ptr destructors come first; with Session as auto_ptr too, all three
  come first. So either the session holder is not auto_ptr, or BufferOwner,
  ImageOwner and ByteHolder are templates of the same header as well. Left
  as they are.
- AIOwn (clCarObject, clEnemyThink) has auto_ptr's interface, but see the
  clCarObject::Tick note above before converting it.
- C7Owner (CarBodyDamage.cpp, `-sym on`): with auto_ptr the four destructors
  land where the target has them and everything matches except one swap:
  `clSlipDamage::Init` (0x80053E68) is emitted before ItemEffectDamp_TryArm
  (0x80053D80), which is defined just before it and calls it after
  `owners->damp.get()`. The other four TryArm functions use `get()` too and
  stay in place. Left as it is.
- clFlowCard's Own and OwnX (flowcard/own.hpp): as std::auto_ptr all 68
  functions match, but the four destructors land in front of ~KeyBoard and
  ~KeyboardGroups where the target has them behind (0x801C1D40..). Reason:
  under `-sym on` the per-file .text sections of a unit are ordered by the
  first function each file emits, not by inclusion. `OwnedSprite` is
  already std::auto_ptr<Sprite>, its destructor is the first thing emitted
  from `<memory>` (ahead of ~KeyBoard, which needs it), so everything else
  from `<memory>` follows it there. With OwnedSprite as a class of another
  file the four auto_ptr destructors do land behind the keyboard and the
  whole image matches (tried, cmp 0). So the target only says that the
  sprite holder and the four panel holders come from two different files;
  which of the two is `<memory>` cannot be read from it. Kept as it is
  (sprite holder = auto_ptr, panels = Own in own.hpp), which also keeps
  the host build's unique_ptr branch working.
  The same rule explains NamCamFlow's holders and C7Owner above: moving a
  destructor into `<memory>` moves it to where `<memory>`'s first function
  was emitted.
- Not tried yet: OwnPtr, PrintOwn (no
  constructor, so not auto_ptr as written), and the ones without `throw()`
  (ImageOwner, TransitionOwner, DetailHolder).
- A header change needs `rm -rf build/GNLJ82/src` before judging: a stale
  object of another unit made this batch look 36,000 bytes off.

## WarpDashMgr: a hand-written std::vector<WarpZone> unit turned real (12-23)

`game/WarpZoneVector_Insert.cpp` (insert, reserve, clear, fill and copy
helpers written by hand, with stand-ins for std::length_error) plus
`autodata/rodata_803284F8.c` were not units of their own: they are what
`std::vector<WarpZone>` instantiates in `game/WarpDashMgr.cpp`. The unit now
uses `<vector>`, `reserve` and `push_back`, and both files are gone. What it
took, in the order found:

- An unreferenced weak function in the object (`~WarpVec`, the unused
  `__vector_imp` destructor, the std exception destructors already present
  in an earlier unit) is no difference: the linker drops it.
- A helper that the target keeps out of line although it is declared
  `inline` (here fill_n, copy_backward, `__copy_backward::copy_backward`)
  can mean that the function it calls cannot be expanded. The image's
  `WarpZone::operator=` is 0x20 bytes and calls itself; a recursive
  function is never expanded, and its callers' estimates stay small enough
  to remain calls. With `WarpZone &operator=(const WarpZone &rhs) { return
  *this = rhs; }` all three helpers come out as in the target.
- Which header a member is defined in can be read from the `-sym on` layout:
  operator= follows `<algorithm>`'s functions while ~WarpZone precedes
  `<vector>`'s, so the two are not defined in the same file.
- `-rostr` literals are laid out in the order the functions are generated,
  not in source order. A literal that sits "too early" in .rodata belongs to
  a function generated earlier, possibly one the linker dropped afterwards
  (here the dash speed getter, which only ProcessAutoRun uses and expands).
- Generation order with templates: a function that is the first to use a
  template member (or a not yet generated implicit function) is put on a
  list (`CInline_GenFunc`, `CInline_CheckDependencies`) and generated when
  the pending instantiations are done; the list is last-in first-out
  (`CInline_GenerateDeferredFuncs`). Several consecutive functions that
  each wait come out in REVERSE source order, while a function that waits
  for nothing is generated at once and so overtakes them. Before reaching
  for text_order, try the reverse of the target order for such a run.
- The one thing left was 4 bytes in insert: a line of MSL itself. See
  docs/notes/msl_cpp.md "Revision differences" and `REVISION_FIXES` in
  tools/fetch_msl.py.
- The unit needs `-RTTI on` (the RTTI names of std::exception,
  logic_error and length_error are its last .rodata) and `-rostr`.

Other hand-written copies of MSL instantiations probably hide the same way:
look for a unit that follows its only user, throws length_error, and has
functions named after a container operation.

## STLContainer: a global std::map and nothing else (12-23)

`game/STLContainer.cpp` had a hand-written tree, stand-ins for
std::exception / logic_error / length_error and a reference-counted string,
an invented first function that built a length_error, and a `text_order`
entry; three more units (`NoOpStubs_38f54.c`, `Allocator_Deallocate.cpp`,
`Stub_NoOp_38f80.c`) held the allocator members. The whole range
0x80038824..0x80038F84 is what this gives under `-sym on`:

    #include <map>
    std::map<int, int> g_stlMap;
    void STLContainer_Insert(int key, int value)
    {
        g_stlMap.insert(std::make_pair(key, value));
    }

How it was read from the image:

- The groups of functions follow MSL's files (tree; exception; stdexcept;
  RefCountedPtrArray.h; msl_utility; memory), so the unit is `-sym on`.
- A global `std::set<int>` already gives every size, but its tree
  constructor stores the header pointer at +8; the image stores a
  comparator byte at +8 and the header at +0xC. A map's comparator
  (`value_compare`, which holds the user's comparator) is not an empty
  class, so the tree keeps it: it is a map (or a set with a comparator that
  has state). The .bss size says the same (0xC for the registration record
  plus 0x10, rounded to 8).
- ~length_error and ~logic_error stand between nothing and the static
  initializer, ahead of the tree's own functions, and the other exception
  members come after the tree. A function of the unit that throws puts all
  of them first (class tables are emitted at the end of the unit, before
  the static initializer, and bring `what` and ~exception with them). What
  gives the image's order is tree::insert, which throws length_error
  itself: the implicit destructors are generated while insert is, into the
  tree's .text, the static initializer joins the .text of the function
  generated before it, and the class tables come out after it.
- The inserting function, insert, the rebalancing code, their strings and
  ~_MSLstring are in the object and not in the image: nothing calls them
  and the linker drops them. An exception class, a string or a container
  member that "should not be there" is usually the trace of such a dropped
  function; look in the MSL headers for who throws it.
- Tools used: a scratch compile with a unit's MSL flags and
  `python3 -I tools/inltrace.py UNIT 'SRCFN|CLASSACT|SRCNEW'` (generation
  order, class tables).

Not known: the key and mapped types (both trivially destructible; int
stands in). The object needs `extab_padding` in configure.py even though
the value does not matter here: that option is what attaches
tools/postprocess_extab_user.py (the renames) to a unit.

## cLNormal3DWrap: the node manager holds a real std::map (12-23)

`clNodeManager<K, V>` (include/game/types/clNodeManager.h) is now

    template <class K, class V> class clNodeManager {
    public:
        virtual ~clNodeManager() {}
        std::map<K, V> m_map;
    };

and `src/game/AssocTree.c` (a hand-expanded C copy of the tree's functions)
and the stand-ins clNodeTree / clNodeMap / raw storage are gone. The eight
functions 0x80089834..0x80089C58 are the unit's own template instances:
`__tree::destroy` (0x3C8), `node_alloc`, `alloc`, the tree constructor, two
`compressed_pair_imp::first`, the node allocator's `deallocate` and the
value allocator's `destroy`, in MSL's file order (tree, msl_utility,
memory), exactly as in STLContainer. Nothing inserts into the map; only
its constructor and destructor are in the image. DrawEffectPool.cpp
includes the header, so it is an MslObject too.

One thing is not explained and is marked in the source: the unit is
`-inline noauto,deferred` (no getter of ModelHandle is expanded into its
callers), but the tree's destroy is expanded into itself three levels deep,
which only automatic inlining does (destroy is not declared inline;
`FUNC_AUTO_INLINE` is decided when a function is defined, for a template
member at the end of the unit, with the setting in force there). A
`#pragma auto_inline on` as the last line of the file gives that. What was
tried instead:

- `-inline deferred` (automatic inlining everywhere): ReleaseSlot 80 bytes
  instead of 132, AcquireSlot 928 instead of 916, the constructor 512
  instead of 492 (the getters are expanded).
- `-inline deferred` with `#pragma auto_inline off` after the includes:
  the setting still holds at the end of the unit, destroy is 96 bytes.
- No `-inline` option (not deferred, automatic) with the file's functions
  written in address order: every function has its size and place, since a
  caller that precedes its callee does not expand it. But the two class
  tables come out base first (image: clNormal3DNodeManager first). That
  cannot be repaired in this mode: a class with a key function is queued
  when the key function's definition starts (`CClass_MemberDef`), a class
  without one when generated code first refers to its table
  (`CInline_ObjectAddrRef`), and the queue is emitted last-in first-out at
  the end. The destructor (key function) is generated before the
  constructor (extab order, below), and it is the first generated code
  that refers to the base table. With the constructor first in the source
  the tables are right and the two functions are swapped.
  Under `-inline deferred` the tables of key-function classes are emitted
  before any deferred function is generated, so the derived table is first
  whatever the order: the unit is deferred.

Things worth reusing:

- extab entries are in generation order (extabindex is sorted by address).
  Decode the image's extabindex (function, size, extab pointer) and sort by
  the extab pointer to read the order in which the original compiler
  generated the functions that have a table; here Release, Acquire,
  ~clNormal3DNodeManager, the constructor, ~clNodeManager, the slot's
  functions, then the tree. The unit needs no declared extab order.
- Without `-inline deferred` a function that waits for an instantiation is
  generated as soon as its own definition is complete (the pending list is
  emptied after each top-level definition), so it does not fall behind the
  next function.
- The trace compiler can be given more lines locally
  (build/mweppc/src/compiler/frontend/CInline.c, `ci_trace()`; rebuild with
  `ninja build/GC_2_6/native/mwcceppc` in build/mweppc): a line where a
  function is put on the export list, one where it is taken off, and one
  where it is generated at once showed all of the above in a minute.

## ChoicePanelInline.h with literals: ChoicePanel_Draw falls under the inline limit (12-23)

**Done 12-24 (lane 1).** The header's constants are literals (the "" too).
ChoicePanel_Draw stays at 514 with three changes, all natural C++: typed
`std::vector` iterators in its two loops (-6), the four part sprites read
through `SpriteHolder::get()` (+12), and the four `SpriteHandle_DrawOnce(&r,
4)` calls written `r.Draw(4)` through an inline `ResCtrl::Draw` (+14). No
caller expands it, every function of the nine users keeps its size, and
tools/own_pool.py gave resultscene_nm1 (from 0x806D8798, the popup strings
written as literals in resultscene_gettitle_rodata.inc), clFlowEntry,
clFlowEntryBT, BattleContinueScene, clMnCardT01 (its " " written as a
literal) and CardCreditFlow (from 0x806DBE08) their pools. resultscene_nm1
and clMnCardT01 need `"#preserve_comment": "1"` (the int-to-float double).
Left: ContinueScene (with `-rostr` and game/popup_tables.h its strings come
first, but 244 450 400 land behind the double, "", 60 346 454 where the
target has them in front) and clFlowCard (its pool holds the four
g_flowCardKeys*Ptr pointers, which own_pool cannot rewrite).

Lane 1 saw that the units above 0x801D0000 that include the panel open
their .sdata2 with 640 480 320 240 1.0 / 244 450 400, the order in which
ChoicePanel_Draw reads lbl_806D87CC.. today, so the header's constants were
literals. Writing them as literals (26 labels, values from the image:
12, 0, 640, 480, 320, 240, 1, 130, 244, 450, 400, 15, 255, 346, 454, 193,
10, 213, 426, 0.0165, 128, 3.141592, 0.8, "", 250, -3) is mechanical, but:

- The estimate of ChoicePanel_Draw drops from 515 to 494
  (`python3 -I tools/inltrace.py game/resultscene/resultscene_nm1
  'INLCHK.*<- ChoicePanel_Draw'`): a literal is one node, a named object two.
  At 512 or less clCSPartsGetTitle::Draw expands it (708 bytes instead of
  276) and every other unit's caller would too. The constructor (514) and
  the destructor (513) stay calls. tools/own_pool.py reports this as "rename
  key @1172 (extab) has no function to follow".
- What moves the estimate, measured: reading the four part sprites through
  an inline accessor of the holder (`void *get() const { return s; }`, what
  std::auto_ptr's get or operator-> would cost) is +4 each, 510 in all;
  typed vector iterators in place of the `void **` casts are -6 (a pointer
  cast is a node). So the natural form (literals, auto_ptr access, typed
  iterators) is at 504, nine short, and the form in the tree only passes
  because of its casts and named constants. The missing nodes are in
  inline members we do not have (ResCtrl's SetSize / Show / SetColor are
  themselves guesses that were sized to pass the limit, see "Inline size
  limit" above). Nothing in the image says which.
- Not done: inventing setters to reach 513. If a later finding fixes
  ResCtrl's real inline members (another unit where the same members decide
  an inlining), redo this: the rewrite is /tmp-free, 26 replacements in
  include/game/ChoicePanelInline.h, then own_pool.py for resultscene_nm1
  (pool 0x806D87C4..0x806D8858 in src/game/autodata/sdata2_806D8798.c) and
  the pools of the eight other users in one landing, because the weak
  copies put the literals into every user's pool.

## clObjCollChecker and TextRow: two more PtrVec stand-ins are std::vector (12-23)

- `clObjCollChecker::lists` is `std::vector<CollisionObject *> lists[2]`
  and `TextRow::sprites` (clCpop.cpp) is `std::vector<TextManager *>`; the
  hand-written PtrVecData / PtrVecBase / PtrVec of clObjCollChecker.h, its
  `PtrVec::PtrVec()` and `PtrVec::erase` (a hand copy of
  `__vector_pod<unsigned long>::erase`) are gone. Every function kept its
  size. `push_back` is the old `PtrVec_InsertFill(v, end(), 1, &x)`.
- clObjCollChecker.cpp needs `-sym on`, and the reason is worth knowing:
  std::vector has no destructor of its own, so `~vector` is implicit and an
  implicit function joins the .text of the function generated before it
  (here ~clObjCollChecker, in the middle of the file), while `vector() {}`
  is written in `<vector>` and goes to that file's .text behind all of the
  unit's functions, followed by erase. An image with the vector destructor
  among the unit's functions and the vector constructor at the end is a
  `-sym on` unit; without the flag the constructor follows its first user.
- Units that include a header which starts to include `<vector>` get other
  `@N` numbers: `python3 -I tools/fix_at_keys.py --place HEAD <src>` for
  each (it compares with the committed build; run it BEFORE
  extab_renumber touches the block, or restore the block from HEAD first),
  then `extab_renumber.py --write`. Here: TaMode_FrameUpdate,
  RaceScene_RenderPass, RivalRun, ThinkBoxCreate, clGameBattle,
  clCSScenePlayDemo (now an MslObject).
- Again: never run sed on configure.py with a pattern that does not name
  the unit. One such line took `-inline deferred` away from clYokome and
  clFloatCntScheduler and showed up as shifted pools two units further on.
- Left: `include/game/types/PtrVec.h` is still used by
  include/game/clCSSceneAccoladeTA_types.h (the AccoladeTA side, which waits for
  the user).

## SpriteHandle.cpp: C++ throughout; its lists are two global std::list arrays (12-23)

- The unit has no `-lang=c` and no `#pragma cplusplus on` regions any more;
  the former C parts are `extern "C" { }` blocks. It was the last
  `-lang=c` unit.
- The hand-written static initializer (SpriteHandle_sinit.inc), the LList /
  LListImp stand-ins and nine helper functions were what these give:

      struct SpriteListHolder { std::list<void *> lists[16]; ~SpriteListHolder() {} };
      std::list<int> g_spriteLists[8];      /* element types not known */
      SpriteListHolder g_spriteListHolder;
      ResourceSlot g_spriteResSlots[600];   /* ResourceSlot_Clear is its constructor */

  LListImpArray16_Destroy is ~SpriteListHolder, LListArray8_Destroy the
  `__arraydtor` of the first array, LListImp_Init / LList_Init the two list
  constructors, LListImp_Delete / LList_Delete the two list destructors,
  LListImp_Reset `__list_deleter<int>::__list_deleter()`, LListImp_Erase
  `__list_deleter<const void *>::erase(iterator)`.
- The element type of the 8 lists is not a pointer: LList_Init calls its own
  deleter constructor (kept in this unit), LListImp_Init calls
  DoublyLinkedList_Init, the `__list_deleter<const void *>` constructor an
  earlier unit already has.
- Four functions at the end of the file are assumed (the linker dropped the
  real users of the lists). What main.dol shows of them, and how to read the
  same signs elsewhere:
  1. List destructors of 0xB4 with the range erase expanded in place: a
     template member is instantiated only at the end of the file, but once
     some function has used it, it is an inline candidate for the implicit
     destructors generated after it. Without a user of `clear()` the
     destructors are 120 bytes and call the range erase.
  2. An out-of-line `erase(iterator)` on a pointer list (LListImp_Erase;
     clMnPopup and clCTaskManager call this copy): a function erased one
     element.
  3. The static initializer is the LAST function of the unit, behind
     `<list>`'s functions, although its extab entry comes before theirs.
     Under `-sym on` it is filed under the file of the last function
     generated before it. That was a template function of another header:
     `push_back` instantiates `insert`, whose `Metrowerks::alloc_ptr`
     destructor (another MSL header) is generated last. It has to be an
     insert into the non-pointer list; with only a pointer-list insert the
     initializer stays in `<list>`'s section. The insert copies and the
     alloc_ptr destructors are stripped with the dropped functions.
  4. ~SpriteListHolder and ~list<void *> are in the main file's section
     although they are generated after the initializer: the holder's
     destructor is written in the class (`~SpriteListHolder() {}`), so it
     carries the main file's position, and the implicit ~list<void *> that
     follows inherits it. An implicit ~SpriteListHolder is filed where the
     initializer is.
- General rule behind 3 and 4 (CInline.c, ObjGen_PPC_EABI.c): a function's
  .text section under `-sym on` is the file current when it is assembled. A
  written function switches to its own file; an implicit function and the
  static initializer switch to nothing and take what is current.
- A small file is enough to study such a layout: a scratch .cpp with the
  globals and the candidate functions, compiled with the unit's flags, then
  `readelf -s` sorted by section and address against the image's order.

## ThinkBoxCreate.cpp: the box is std::auto_ptr; its static initializer stays written (12-23)

- AISystemBox (pointer, destructor that frees it, `reset`) was
  `std::auto_ptr<clEnemyThinkBoxInterface>`: same destructor (AISystemBox_Dtor),
  same constructor and ~AISystem code, and the `if (p) { free; p = 0; }` in
  the constructor's other branch is `box.reset()`. The second, hand-written
  copy of the destructor (ThinkBoxStorageDtor.h) was not needed.
- Not done: `__sinit_ThinkBoxCreate_cpp` is still a written function in
  ThinkBoxSinit.h. The real thing is
  `int g_aiStartPhaseFrames = EnemyParam_GetStartPhaseSeconds() * 60;` and it
  compiles to the same 0x28 bytes, generated last as in the image, but it is
  filed in the main file's .text behind ThinkBox_Create; the image has it
  behind AISystemBox_Dtor, that is in a header's section. After the last
  function the class tables are emitted, and each data object switches the
  current file to that of the function unpacked last (declaredata in
  CInit.c). So in the original the function unpacked last was a header's,
  not ThinkBox_Create: a function this unit generated behind ThinkBox_Create
  and the linker dropped (a weak copy an earlier unit already had). Not
  found which; candidates are inline members of a shared header used by
  ThinkBox_Create or the think box constructors.

## clRecDisp.cpp: std::list<float>, the digit tables' own initializer, RaceDigitList.cpp merged in (12-23)

- RaceDigitList.cpp was the tail of clRecDisp.cpp: the `std::list<float>`
  members the lap list instantiates (range erase, insert, the deleter's
  constructor, `init(n, value)`) and the unit's static initializer, written
  by hand as RaceDigits_BuildPositions with its own `.ctors` entry. One unit
  now; `clRecDisp::list` is `std::list<float>`, built with `list(5)`
  (the `float()` it passes is the 4-byte object RaceDigits_data_806D0860).
- RaceDigits_BuildPositions is the compiler's `__sinit_clRecDisp_cpp`: in
  g_recDigitOffsets and g_recDigitPanelPositions each element after the
  first is written as a step plus the element before it
  (`{ 11.0f + g_recDigitOffsets[0][0][0], 0.0f }`), which cannot be folded
  and is stored at startup. A hand-written function registered in `.ctors`
  that only fills tables from their own earlier elements is this.
- `#pragma optimization_level 3` at the top is reset at the end of the
  file. Template members are instantiated at the end of the file and take the
  level current there: `__list_imp<float>::init` is 4 bytes longer at the
  default level (one register copy is not propagated) and that is the
  image's. The other list members are the same at both levels. A unit-wide
  pragma can be checked this way wherever the unit instantiates templates.

## HudManager.cpp: the real clCTaskManager and constructor (12-23)

- `HudManager::list` is `std::auto_ptr<clCTaskManager>` and the constructor
  is written as one (`list(new clCTaskManager)`); the constructor-only view
  (HUDInitView, HUDList, HUDListOwner) is gone.
- FlowSceneList_Find and FlowSceneList_Contains, the two hand-written
  functions at the end of the unit, are `clYTaskManager<clCTaskInterface>::Find`
  and a second lookup that returns bool (named Contains here). They sit
  behind the constructor because template members are generated at the end
  of the file, and this unit is the first in link order that uses them; its
  copies of Add and KillAll are dropped for clTimeupDisp.cpp's.
- Template members come out in the reverse of their declaration order in
  the class: Contains is declared before Find because Find has the lower
  address.
- Where a task is created in the call (`Add(new clCSResultGP(...), 0)`),
  the image loads the manager before the allocation. `list->Add(new ...)`
  loads it after; a local `clCTaskManager *tasks = list.get();` first gives
  the image's order.
- A header that includes a template header may itself be included inside
  `extern "C" { }` by some unit: wrap the include in `extern "C++" { }`
  (MWCC does not mind either way; the host compiler does).

## ChoicePanel: every unit sees the two lists as std::vector (12-24)

- `ChoicePanel::sprites` / `labels` are `std::vector<Sprite *>` /
  `std::vector<TextManager *>` in include/game/types/ChoicePanel.h itself
  (it includes `<vector>`). Gone: the `CHOICEPANEL_SPRITE_LIST` /
  `CHOICEPANEL_TEXT_LIST` macros, `ChoicePanelList`, and in
  resultscene_shared.h `ResultBuf` / `ResultBufMid` / `ResultBuf1` /
  `ResultBuf2`, `PtrVector_ConstructFill`, `g_resultBufFill` and three
  unused `PtrVec*` structs. `CHOICEPANEL_PART` is still a macro.
- The units that used a view (resultscene.cpp, clMnCardT0.cpp,
  ContinueSceneDraw.cpp, ContinueSceneTick.cpp) never build or destroy a
  panel, so no code changed; resultscene.cpp became an MslObject for the
  include. Only the `@N` keys moved (`fix_at_keys.py --place HEAD`, then
  `extab_renumber.py --write`).
- The two vector destructors are `TextManagerVector_Dtor` and
  `SpriteVector_Dtor` in symbols.txt (before 12-24 `__dt__10ResultBuf1Fv` /
  `__dt__10ResultBuf2Fv`); tools/extab_user_renames.json maps the real
  names to them.
- A quick way to find who still uses a default view: point the default at an
  undeclared name and run `ninja -k 0`; the failing units are the users.

## StrippedHeaderFunction in the three result flows: two readings ruled out (12-24)

HudFlow / HudResultFlow / HudAlternate (clResultType00..02), looked at again
with the generation trace (`tools/inltrace.py game/HudFlow
'DEFERPOP|SRCFN|DATA __vt'`):

- Without the stand-in the order is Destroy (inline, generated first when
  the class table is written, in the class header's .text), then Leave,
  Enter, the destructor and the constructor from the unit's file, and the
  thunk lands behind the constructor: the thunk goes into the .text that is
  current at the end, the constructor's.
- Destroy written as the first ordinary function of the unit (so that it is
  generated last and the thunk follows it) gives the target's code order
  with no stand-in, in one .text, but the wrong extab order: the target's
  tables are Destroy, Leave, Enter, destructor, constructor (sizes 8, 8,
  0x18, 8, 0x1C), so Destroy is generated first there. It is the inline
  member it is now.
- "An inline function the constructor names and does not expand, generated
  behind it and dropped by the linker": the only things all three
  constructors name are clResultInterface's constructor (called) and
  destructor (in the exception table), and both are ordinary functions of
  RaceHudDraw.cpp, the next unit (Draw, Update, destructor, constructor in
  the reverse of their definitions). Nothing else is named by
  clResultType02's constructor.

So what is generated last is not one of the visible functions and not
something the constructor names; a function read first and stripped is
still the only reading, and the stand-in stays. resultscene.cpp and clGame.c
have the same shape (the static initializer behind a header destructor).

## The menus' task list is the real template in every unit (12-24)

- `FlowSceneList` was a hand-written view (count, last, first, three C
  functions) of `clYTaskManager<clMnTaskInterface>`. It is now a typedef of
  the template, `clMnTaskManager` has one header, and the template header
  defines its members for every unit (no `CLYTASKMANAGER_MEMBERS` switch).
- What that does to a unit: it generates weak copies of the destructor and
  of the members it calls (Add/Find/KillAll), the template's table, a local
  RTTI record and the name string. The linker keeps the first copy of each
  function and of the table (game/NamCamFlow.cpp, the first user in link
  order) and drops the others without a trace: no gap in `.text`, `.data`,
  `.rodata` or `.sdata` of the 13 user units, main.dol identical. The same
  holds for `clYTaskManager<clCTaskInterface>`: Add and KillAll stay in
  clTimeupDisp.cpp, Find and Contains in HudManager.cpp, simply because
  those are the first units that call them. (So the earlier "one unit
  generates the members" switch was not needed.)
- Under -sym on the members must be in the same file as the destructor: the
  target has destructor, KillAll, Find, Add in one run. A separate header
  for the member definitions puts them in another `.text` (tried, wrong
  order in NamCamFlow.cpp and clTimeupDisp.cpp).
- Not the reason, but read on the way (compiler source, CDecl_CompleteClass):
  a template class instance never has a key function, its table is written
  in every unit that names it; only an explicit specialization follows the
  key-function rule. `extern template class X<T>;` is accepted by GC/2.6
  with a warning and changes nothing; `template class X<T>;` makes the
  members strong (`T`) symbols. A precompiled header does not keep a table
  out of the unit either (tried).
- Inline wrappers `MnTaskManager_Find(list, id) { return list->Find(id); }`
  are not neutral: the result goes through one more copy (`mr r0,r3`) in
  five functions. The 97 calls are member calls now.
- Keys: a unit that gains named objects (the weak table, the RTTI record)
  and anonymous ones (the name string, new extab entries) cannot be
  re-placed with `fix_at_keys.py --place`. `--rank [REF]` lines the
  anonymous objects of each section up by size between the REF build and
  today's, leaves the `@etb_`/`@eti_` keys to `extab_renumber.py --write`,
  and keeps keys that named nothing at REF. Used on the 97 units that
  include the template header; data_key_check stays at 7/0.
- A unit that now sees the real list also generates
  `std::__list_deleter<const void*>`'s constructor under its own name; it
  needs the `DoublyLinkedList_Init` line in its block of
  tools/extab_user_renames.json like the eight units that had it, or the
  linker keeps a second copy (seen as 0x18 extra bytes of `.text`).

## `cond ? 4 : 0` as a branch, not a mask: the arms are enumerators (12-24)

Symptom: the target has `li r3, 4; cmpwi r0, 0; bne; li r3, 0` where a plain
`reverse ? 4 : 0` compiles to the mask (`neg; or; srawi; and`, one
instruction longer), and the fakematch keeps the branch with
`opt_propagation off` and a variable for the zero (`int zero = 0; ...
(reverse ? 4 : zero)`).

A conditional whose arms have an **enum type** is left as a branch. int,
unsigned, long, char, short and sizeof arms, an inline function returning
the conditional, and an inline function per arm all become the mask;
`long long` too. (Pointer arms also stay a branch.) So

    enum RoundBase { ROUND_BASE_NORMAL = 0, ROUND_BASE_REVERSE = 4 };
    g_roundIndex = selected % 2 + (!reverse ? ROUND_BASE_NORMAL : ROUND_BASE_REVERSE);

matches the destructor and Update of clFlowCourse with no pragma. The
register preloaded before the compare holds the *second* arm, so the order
of the arms (with the condition negated or not) picks `li 4 ... bne; li 0`
against `li 0 ... beq; li 4`.

Why an if statement with a local (`int offset = 4; if (!reverse) offset =
0;`) gives the same instructions with the registers swapped: the value of a
conditional expression is made while the expression is generated, after the
temporaries of the operand on its left, so it is coloured before them and
gets the lower register; a named local is numbered before all of them.
(`python3 tools/mwtrace.py ... --only PCODE` shows the vreg numbers.)

## 0/1 made twice (`neg; or; srwi` two times): an enum between the two tests (12-24)

Same family as the enum conditional above. CourseEnvironment::Load passes
"is the round reversed" to WarpDashMgr_GetOrCreate and the target turns the
flag into 0/1 twice. Every int, bool or unsigned char helper, nested up to
three deep, is folded into one test; the fakematch kept both with
`opt_dead_assignments off`. With an enum in between both stay:

    enum RoundDirection { ROUND_FORWARD, ROUND_REVERSE };
    static inline RoundDirection GetRoundDirection() {
        return g_reverseRoundFlag != 0 ? ROUND_REVERSE : ROUND_FORWARD;
    }
    ... GetRoundDirection() != ROUND_FORWARD ...

The conditional with arms 1 and 0 is the first `neg; or; srwi`, the
comparison of the enum value is the second. A cast `(RoundDirection)(flag
!= 0)` in the helper folds again; it has to be the conditional. Wherever
the optimizer "should" have simplified an int expression and the target did
not, try an enum type for the value before reaching for a pragma.

## An index sum held in its own local is not folded into the displacement (12-24)

`a.c[i + 1]` with an int `i` folds the + 1 into the load's displacement
(`slwi; add; lhz 0x2A`). The target of NameEntry::Draw has `addi; slwi;
addi 0x28; lhzx`. A cast of the index to unsigned long gave that, and so
does plain code: `int cell = i + 1; ch = name.c[cell];` (an unsigned local
does too). An unsigned constant in the expression (`i + 1U`) does not (48
lines). Try this before a cast when the target keeps an index sum apart.

When a guessed parameter makes the compiler load a constant twice
(`li r5, 18` for a store and `li r4, 18` for the argument) and no body reads
the parameter, the parameter is probably not there: the card check pages'
SlideIn(int) was that (docs/notes/function_renames.md).

## A block of named constants several units read has a home by link order (12-24, fable thread)

sdata2_806DA848.c held eleven `const int` / `const float` objects that six
units read and none could own (moving a part to one reader gave a dtk
link-order cycle). They are not anybody's literals: clMnCardFadeLength.cpp
copies one of them in a static initialiser, so the value was not visible
there, which is what an `extern const` defined in another file gives. The
block sits between clCardErrCheck.cpp's pool and clMnBackTask.cpp's, and
three units without a .sdata2 of their own have their .text between those
two (UISeHelpers.c, clMnSetting.cpp, clFloatCntSchedule.cpp). Defined as
`extern const int name = value;` at the top of clMnSetting.cpp
(`tools/own_pool_manual.py game/clMnSetting.cpp 0x806DA848 0x806DA878`),
the block is that unit's .sdata2 and the autodata file is gone. For any
other shared autodata block: find the units whose .text lies between the
.text of the pool's two neighbours; one with no .sdata2, or whose pool is
adjacent, is the home.

## One accessor per singleton (12-25 00:05Z, fable thread)

- The null-checked read of a manager singleton (`SINGLETON_INSTANCE(g)`,
  game/singleton.h) was written as a file-local inline under many names:
  for the menu input `GetInput`, `input_state`, `input`, `C8GetInput`,
  `PopupInput_Get`, `PopupInput_Peek`; for the rank log `GetRankLog`,
  `TitleStats`, `VsTitleStats`, `RankingTitleSource`, `CoinRankLog`,
  `TitleTracker_Get`; for the screen effect `Transition`, `getTransition`,
  `GetTransition`; and so on. The same read was also written out at call
  sites. All of them inline to the same code, so one accessor serves:
  `MenuInput_Get` (game/MenuInput.h, it existed), `RankLog_Get`,
  `ScreenEffect_Get`, `ItemBoxManager_Get`, `DrawManager_Get`
  (include/game/singleton/X.h). 50 source files and 11 headers changed;
  every unit's object is the same.
- Each accessor has its own header (the MenuInput.h note applies: an
  inline in a widely included header renumbers the @N names of every
  includer, so run tools/fix_at_keys.py on the users).
- The headers declare the class with `struct T;`, which C and C++ units
  both take, and the global inside `extern "C"`; a unit's own
  `extern T *g_x;` next to it is accepted.
- The include must come before the first use: when a script adds it,
  "after the last #include" can land below the function that needs it
  (clGameBattle.cpp, includes in the middle of the file).
- Left as they are: clFlowCard's `GetInput` (it copies the pointer to a
  local first, another inline, and the flowcard/*.hpp and
  CoinContinueInline.h bodies call that name, so clCSSceneAccoladeTA
  keeps a `GetInput` too); GameMode_TitleSelect.cpp and clFlowCourse.cpp
  (`input_state` is called from clSeqEnding.h / `CourseInput` is named in
  a using-declaration); clCGameDemoWC/Dtor.cpp (does not compile with the
  header); FlowCardCheckPages_private.h, DemoKartScene.h and the files
  of the other lanes (clCSSceneAttract, car.cpp, RivalRun,
  csSceneCoinMilage, PlayerData*, clMnCardT01, clMnSetting,
  FlowCardCheck, ShadowBillboard, TornadoEffect, clEnemy*): about 60
  written-out reads are still there and can be replaced the same way.
- Scripts used (throwaway, in the thread's scratch area): delete the
  accessor definition, rename its calls, add the include, compile, keep
  on the same section hashes; the same for written-out reads, one
  singleton at a time per unit.

## Item_Finish (12-25 00:40Z, fable thread)

- Sixteen item units ended an object with the same three statements
  (`x->sprite.animated = 0; x->state = ITEM_STATE_DONE; x->step =
  ITEM_STEP_SETUP;`), 57 times; the three Gabyou units had an inline for
  it under three names (`MarkFinished`, `Finish`, `Retire`). One inline,
  `Item_Finish` in game/ItemFinish.h, replaces 53 written-out places and
  the three copies with the same objects.
- TaruItem.c: one place takes it, four differ and stay written out (the
  unit was tried place by place; do not retry the four as they are).
- A written-out run of member stores that repeats across a family of
  units is worth trying as one inline even when no unit has the inline
  yet: here it matched in 53 of 57 places at the first try.

## More written-out runs folded into inlines (12-25 03:00Z, lane 3, after the fable thread)

Found with a plain scan of runs of two to four statements that repeat in
three or more files, with the leading object variable taken as a
placeholder. Each site was tried alone, compiled, and kept only when the
unit's .text bytes stayed the same (objcopy -j .text against the build
before), then tools/fix_at_keys.py on the users and a full link:

- `DrawEffect_UpdateSlotRotScale(e)` (game/DrawEffectSlotInline.h):
  VfxSlot_SetRotationZ + VfxSlot_SetScaleUniform on the effect's slot, 25
  of 33 places. The other 8 (SmokeFx 1, KartFx 1, CoinFx 5, ItemFx 1)
  give a shorter object through the inline: the pointer expression
  (`group->children[i]`) is read once instead of per statement.
- `DrawEffect_FreeAndClear(&p)` (game/DrawEffectFreeInline.h), 25 of 25.
- `Item_StartActive(item)` (game/ItemStateInline.h): hits off, then
  Item_SetState(ITEM_STATE_ACTIVE), 39 of 39.
- `Item_PopUp(item, keep)` (game/ItemMotionInline.h): velocity.y = 2.0f and
  the ground speed scaled, 26 of 26 outside tornado_fragments/*.inc.
- `ItemObject_TickTimers(work->timers)` (game/ItemTimer.h), 31 of 31, and
  1 of the 10 places written with `(unsigned int *)` casts.
- `Item_BeginOrbitHitter(item, &work->anchor)` (game/ItemOrbitInline.h):
  zero velocity, shadow off, offset from hitBy, 29 of 31.
- `Item_PlaceSprite(item)` (game/ItemPlaceSprite.h): rot/pos copies and
  SpriteSlot_SetTransform, 15 of 28; elsewhere the inline's own locals
  move the frame (retried with the header declaring only
  SpriteSlot_SetTransform: the same 13). The caller's pos/rot locals can
  then be deleted.
- Second round (03:30Z): `Item_HitOffKeepTarget(item, &work->target)` and
  `Item_HitOnWithShadow(item)` (game/ItemHitInline.h), 67 of 67 and 41 of
  41; `Item_HideDuringCoinJump(item, kart)` (game/ItemSpriteInline.h), the
  if/else on FinalLapCoinJump_CheckActiveForObject that sets
  sprite.animated, 70 of 82; its slot.visible twin
  `DrawEffect_HideDuringCoinJump` (game/DrawEffectSlotInline.h), 20 of 20;
  `Item_StartSpriteAnim(item, anim)` (game/ItemSpriteAnim.h), 76 of 83; and
  in SmokeFx, KartFx and ItemFx 17 `pos = e->pos;
  VfxSlot_SetPositionFromVec(&e->slot, &pos);` pairs now call the unit's
  own VfxSlot_SetPositionFromVec_ByValue.
- Also 03:30Z: `Mtx_GetTranslation(&v, m)` (game/MtxTranslationInline.h),
  20 places in the demo, cup game and map effect units; `Item_AccelForClass(item, cap50, cap)`
  (game/ItemMotionInline.h), 15 of 15; the effects' four written-out
  `if (t[n]) --t[n];` are ItemObject_TickTimers (13 of 13). Tried and
  not taken: the 15 leftover `step++; subStep = 0;` (Item_NextStep) and
  the 13 `animated = 0; state = DONE; step = 0;` (Item_Finish) in
  HandOverItem, Dossun, SealMissile, PetitMonster, StarItem, BossGaraga,
  HanakusoBakudan, OjamaFrame and UsaMimi: every one changes the object.
- `DemoScene_InitManagers()` / `DemoScene_ReleaseManagers()`
  (game/DemoKartScene.h): the six manager calls a demo constructor starts
  with and the eight statements its destructor ends with, in all eight
  demo units. The race scene destructors (clCGameDK/KP, CoinChallenge and
  nine more) end with a longer run of the same kind, but it differs from
  unit to unit after its first four statements (only DK, KP and
  CoinChallenge share fifteen lines), so it is left written out.
- `DrawManager_FlushFrame()` (game/DrawManagerFrame.h): EndFrame_NoOp and
  Buckets_Dispatch on the draw manager, 22 places in 17 units.
- game/JObjTree.h's JObjChild / JObjNext replace the file-local copies
  in clRBShootingStar, clPCGrass and clRBSatellite; clRBBubble's copies
  stay (its text changes with the header).
- 04:20Z: `Item_BeginReturnToOwner(item, &w->u14.tether, &w->u18.tetherScale)`
  (game/ItemOrbitInline.h), 18 of 18; `DrawEffect_HideAndFree(e)`
  (game/DrawEffectSlotInline.h), 11 of 11; `ItemEffectBus_HasFlag`
  (game/ItemEffectBusInline.h) for the has_flag copies of DrawEffectKartFx
  and ItemObject_Teresa (car.cpp has a third).
- 04:30Z: `Item_FaceVelocityOffTrack(item)` (game/ItemMotionInline.h), 32
  places; one header each for the file-local copies of `IsIdleInput`
  (game/ChallengeInput.h `Input_IsIdle`), `SetPos` on a Sprite
  (game/SpritePosInline.h `Sprite_SetPos`), `PackColor` with int arguments
  (game/ColorPack.h `Color_PackRGBA`), `ItemAlias_FindSource`
  (game/ItemAliasInline.h) and `DegToRad` (game/DegToRad.h);
  ItemEffectBus_HasFlag also took RaceVoice's HasFlag and KartAlertPanel's
  TestFlag; clCSSceneAttract uses game/JObjInline.h.
- The clCGame* scenes share `RaceGame_ReleaseManagers()`
  (game/RaceGameTeardown.h, 8 units) and `RaceGame_StartRace()`
  (game/RaceGameSetup.h, 7 units). The units declare the called functions
  with different types (int or void returns, unsigned char or int
  flags), so these headers declare nothing and are included after the
  unit's declarations, just before the function that uses them. Passing
  the camera to fold `SetActiveCamera(0, shadow); g_raceCamera = shadow;`
  as well changes every unit (the member is read again after the call).
- 05:25Z, item tick idioms: `Item_ReportHitKeepTarget(item, &w->driver,
  &w->target)` (game/ItemHitInline.h, 24; the driver goes by address,
  because the ticks read it after the tracker call), `Item_HitOffAndReact`
  (62), `Item_StopNoShadow` (game/ItemOrbitInline.h, 35),
  `Item_ShowFadingIn` (game/ItemSpriteInline.h, 14), `Item_DetachAndLaunch`
  (game/ItemLaunchInline.h, 25), `Item_Move` (52), `Item_ApplyHitImpulse`
  (28) and `Item_KnockUp` (18) in game/ItemMotionInline.h. A quick way to
  find the next ones: count pairs of consecutive call statements across
  src/game with the usual work-pointer names (self, item, w, sub, work)
  replaced by one placeholder, and keep pairs seen in 6 or more files.
- 06:00Z: `Item_Stop` (84), `Item_StartActiveWithPriority` (39),
  `Item_Discard(item, &w->launch)` (33), `Item_FlyFreeFor(item,
  &w->timers[n], frames)` (32), `Item_BeginOrbitHitterFor` (29),
  `Item_Throw(item, &w->launch, d, bend, origin)` (21) and `Item_FadeOut`
  (7). The fade-outs that `return;` right after Item_Finish (30) do not
  fold: `if (Item_FadeOut(...)) return;` with an int-returning inline
  changes their code.
- 06:25Z, demo scenes (game/DemoKartScene.h): `DemoScene_BeginDraw(&scene)`
  and `DemoScene_FinishSetup(&scene, &normal, &drawHandle)`, 7 units each.
  Members go in by address because the scenes read them after the calls
  (a value argument loads them first). clCSScenePlayDemo gets the header
  through another one: settle its data keys after a change to it. Not
  foldable: the eye / interest / ItemObjectManager_Update /
  VfxSlotMgr_Update(eye, target) run, with locals in the inline or with
  the caller's eye and target by address.
- `Scene_DrawTransparentAndFog(&scene)` (game/SceneDrawInline.h, 11 units)
  is a template over the camera type: the scenes' camera members have
  different types, and a template is the one way to take the member by
  address for all of them. clCGameKP keeps the copy on defeatDemo->scene: folded, its Draw
  changes in main.dol (3 words) while the object's .text compares equal,
  so check the linked dol, not only the object.
- 06:50Z: `RaceGame_StartWithCamera(&shadow)` (template, 7 units),
  `Item_PlaceSpriteVia(item, &pos, &rot)` (the 13 placements
  Item_PlaceSprite could not take: the inline writes through the caller's
  own locals, so the frame layout stays) and `DemoScene_SeekCamera(scene,
  time)` (7 demo units). Two tricks cover most of the "text differs"
  failures: a member the caller reads after a call goes in by address,
  and a local the caller keeps goes in by address instead of living in
  the inline.
- 07:20Z: `Item_HitOffAndStop` (27), `Item_FreeAndClear(&w->child)` (15),
  the file-local `Bus_TestFlag` / `Ise_HasFlag` (ItemEffectBus_HasFlag),
  `ItemBoxMgr` / `Transition` (game/singleton ItemBoxManager_Get /
  ScreenEffect_Get), `RotMtx` (game/FaceRotMtx.h) and the jobj dirty
  copies (game/JObjMtxDirty.h). What is left from the pair count is mostly
  runs whose operands differ per item (ground probes through differently
  named copies, RaceVoice result calls followed by different fields).
- 08:00Z, globals at 0x801D0000 and up: the local extern lines that a
  header already declares mostly go (clGame.h, ThinkBoxCreate.h,
  RoundResult.h, clFlow.h, RankLog.h, ...). Kept on purpose: clFlowItem's
  `long g_characterId` (int changes ItemSelect_FillRemainingSlots' registers;
  long in clGame.h breaks clGame.c and three users), clEzTop's
  `volatile int g_raceCounter` (its text grows without it) and
  KartChoiceFinish's `signed char GetDisplayBufferIndex()` (clGame.c's int
  changes its code, so it cannot take clGame.h). GlyphLookup, clMnCardT00/T02,
  BattleContinueScene and clEnemyRunInterface do not compile with the owning
  header (FlowScene.h, clMnSetting.h, PathCursor.h clash with their own
  declarations). g_totalLaps, g_raceTimeRemaining, g_currentLap and
  g_finalRacePosition sit in .sbss 0x806D1328..0x806D1358, which no unit in
  splits.txt owns, so they have no owner header yet. The `PcbLink` singleton
  was clButtonLamp's (clButtonLamp_GetInstance / g_buttonLamp now).
- Not foldable: the teardown's tail `SetResourceLoadingFlag(0);
  clRom_PurgeAll(); delete g_drawManager; g_drawManager = 0;` as a
  second inline in game/RaceGameTeardown.h. Each unit's .text and section
  sizes stay, but main.dol changes (161 misplaced data keys), even with
  the inline only defined and not called. As a template taking
  &g_drawManager it changes main.dol the same way once called.
- Left: clDNStartDino's jobj inlines assert with the lbl_806DB574 strings
  of an autodata unit (a literal adds a string); mapeffect's
  JObjSetupMatrix has no assert; Draw2D's PackColor takes unsigned char;
  the two `Item_TickFallFade` copies use different fields; WrapAngle,
  Clamp, Lerp, InRect and Dot copies differ in shape.
- The file-local `int GetChara() { return g_characterId; }` (clCGameDK,
  clCGameMR, clCGameDN), `KartVariant_Get` (TaMode_FrameUpdate) and
  `TA_kart` / `TA_chara` (clCSSceneAccoladeTA) are not removable: with
  the global read in place of the call each unit changes (in
  clCSSceneAccoladeTA the .text bytes stay but 34 words of the link
  differ). Compare the linked main.dol, not only the object's .text,
  before keeping a change.
- Not foldable: `SpriteHandle_SetActiveFlag(h, on); SpriteHandle_RecomputeCull(h);`
  (53 places in 16 HUD units). As an inline taking the handle, every
  place changes: the handle (`sprites[i]`) is read once instead of twice.
- Not foldable either: the `#ifdef __MWERKS__` by-value extern blocks of
  Item_ProbeLateralGroundPitch / Item_ProbeForwardGroundPitch /
  Item_RenderHandheldByCharacter in eleven item units. Replaced by the
  game/byvalue/ header (whose helper copies the Vec and passes its
  address), every one of those units changes: under MWCC these units
  pass the struct by value to the extern directly, and that is the code
  the target has.
- A new inline header should declare the few functions it calls rather
  than include their owner header: many item units keep by-value
  declarations of SpriteSlot functions that clash with game/SpriteSlot.h,
  and the first try of ItemSpriteAnim.h failed in 9 units for that alone.
- Not folded: the file-local `VfxSlot_SetPositionFromVec_ByValue` copies
  in DrawEffectHitFx, SmokeFx, KartFx and ItemFx: game/byvalue's header
  `#define`s the plain name to the by-value one, and these units also
  call the pointer form.
- Also repeated, not tried yet: `Item_HitOn(o);
  o->sprite.castShadow = 1;` (37), `o->rotation.y =
  Vec3_ToYaw(&o->velocity); ItemTracker_SetTrackPhase(o, 0);` (27), the
  scene teardown runs (ItemObjectManager_Reset / VfxSlotMgr_Shutdown /
  ClRomTable_PurgeAll ...), and the card command resets (lane 2's units).
  The Item_HitOn one is done in the second round below.

The TripleHolder form (entries named as references at the top of the loop
body) was tried on the marks of TireSprite::DrawTireVertices (the float
registers stay as they were, 10 lines), clEnemyThink's TransformRearPoint
(no loop of arrays: named rows change nothing, 48 or 51 words) and
DrawEffectKartFx's Chain_UpdateChildren (C, so pointer locals: `Vec *right
= &ec[1]` first in the body leaves the same two swapped instructions). It
helps only where the difference is the order of several cursors.
## Smart pointers: `->` or `get()`, not `.p`

Reading an `AIOwn`/`auto_ptr` member as `this->table.p` numbers the pointer
value ahead of the arguments of an inline function called with it, so the
expansion gets other registers and looks as if it needed its own text. In
car.cpp three hand-made copies of "take the running item off the kart"
(each under a fakematch mark) became one member function,
`ItemEffectTable::Clear`, as soon as the callers wrote
`this->effectTable->Clear()`. Things that went with it:

- the smart pointers inside the inline function itself keep `.p` there;
- a value read through one more pointer (`driver->itemBus`,
  `table->run18`) had to come from a small getter when the caller also
  expands other inline functions;
- `id = a < 0 ? obj->kind : a;` instead of the `if`/`else` put the id and the
  next value in the target's registers.

An unmarked file that writes the same block out several times is worth the
same try: the two hit handlers lost about 120 lines.

## A copy that is scheduled like an `addi`

When the target copies a pointer with `mr` but issues it where an address
computation would go, the copy is the start value the compiler makes for a
strength-reduced index, not a copy in the source. Write the loop body with
plain indices (`m[i][0] * right[j]`) instead of a cursor that is advanced by
hand, and call it through a pointer to the matrix. In clEnemyThink.cpp that
replaced two `ptr | ptr` expressions that only imitated the instruction.

The same change took the body of `TornadoEffect_ComposeRenderMatrix` out of an
`always_inline` helper with pointer locals and an extra inline level: with the
three products indexed, the body written in place is right except for two
register swaps, and those went away with an inline getter for the item bus and
the rotation matrix set in one inline (`TE_MtxRotationZ`). So: index first,
then try declaration orders and small getters for what is left.

## Two returns in blocks of their own: a predicate helper stood in between

`return done ? -4 : -2;` and the plain `if` let the compiler hoist one of the
two `li r3` above the compare. When the target keeps each `li` in its own
block, put the test in an inline predicate written with two returns
(`if (state->status != 3) return false; return true;`) and test that:
`if (IsDone(state)) return -4; return -2;`. The helper folds away, but the
returns stay apart (clMiyoshi::Update, a goto before). The same predicate as
one expression (`return state->status == 3;`) or with a result variable does
not do it. The same goes for a mark that keeps an `if/else` apart with gotos.

## Same instructions, other registers: sweep every declaration order

clPlaneHitManager::Raycast needed volatile reads until 12-25. Without them the
instructions were right and only FPR numbers differed, for all of a hill climb
of 5500 forms. What solved it was fixing the load order to the target's and
then compiling all 720 declaration orders of the six locals loaded there: one
of them matched. A climb moves one position at a time and does not reach it.
Six locals are about a minute with four workers.

Reads repeated after a store through a pointer mean a helper took that input
as a non-const pointer, even where the function's own parameter is const.

## A copy and an operation merged into one stand-in: try them as two helpers

CarBodyDamage.cpp had a marked helper that copied a vector and stored a cross
product over the copy, because "copy, then Cross in place" never matched. It
matches with a copy helper that reads the source into locals in the order z,
y, x and stores x, y, z, followed by the ordinary three-argument
`CrossVector(&axis, &v, &axis)`. The two-argument in-place version of the same
cross product does not match, nor do the copy constructor, `Set` or
member-wise copies. So vary the copy and the operation separately, and give
the operation its out, a, b form even when out is one of the inputs.
clMrrDisp2::CalcCenter matches with the same z, y, x copy helper and a plain
in-place scale, inside a helper that takes the direction as a non-const
pointer or reference (`SubtractScaled(&offset, &end, amount)`). With a const
parameter, or with the same statements written in the function on the local
itself, 2 to 12 lines remain. Two files wanting the same copy helper suggests
that the original shared one; try it wherever a vector copy is off by
registers.

## `T *const` parameters keep the stores that `T *` parameters lose

`static inline void Get(const Bus *b, float *x, float *y, float *z)` called
with the addresses of three locals leaves no trace: the locals live in
registers. When the target stores the values to the stack and never reads them
back, declare the parameters `float *const x` (in C) or make them references
(in C++, where a reference is such a pointer): the stores stay, and the locals
lie in descending order (x highest). The same goes for `T *const p = &local;`
in the function itself. TornadoEffect_ComposeRenderMatrix matches this way; it
had a marked z/y/x struct before.

## A local assigned twice is not folded into its use

MWCC puts a single-assignment local back into the expression that uses it, so
`int t = p->timer; f(t);` is the same as `f(p->timer);`. A local with two
assignments keeps its own statement and its own register, even when one of the
two leaves no code. That is what a volatile read was doing in several marks:
the value is loaded where the statement stands, and there is one more merged
copy for the register allocator to count.

- Integers: `int t = 0; t += p->timer; f(t);` (or `|=`). No instruction is
  added. `t = t` and `t += 0` are removed too early to help.
- Floats: `0.0f + y` is not removed, so the sum does not work. `y = y;` does,
  as does `y = c ? y + 1.0f : y` in a helper called with a false constant.

NamCam_TickCountdown and the read of the hold frames in RIRival's constructor
lost their volatile this way (12-25). When a mark says "the volatile read keeps the
load first" or "gives one more edge", try this before anything else, and look
for a natural sum or adjustment behind it.

## A class temporary built by value from a local keeps the local

A local that is assigned once is folded into its use, except when the use is
the by-value argument of a constructor: `Flag(flag)` with
`struct Flag { u32 v; Flag(u32 a) : v(a) {} operator bool() const {...} };`
leaves `flag` a variable of its own, numbered with the other locals. No
instruction is added, only the register order changes. Found 12-26; it
replaced `opt_propagation off` in CardSaveData_Parser and `x = (T *)x;` in
clEnemyRunInterface. It needs all of: a named local, a constructor (not a
`Set()` or a plain struct), and a by-value parameter; `Flag(*p)` and a
`const u32 &` parameter do not do it. The class is a guess in both files, so
say so in its comment. Tried without effect: WarpDashMgr's constructor,
TaPassword, NamCamFlow, KartMovement's CollisionUpdate, clDNStartDino,
clRecDisp.

## What opt_lifetimes off does, and doing without it (EnmyFaceEffect, 12-26)

IRO_SplitLifetimes (build/mweppc, IROUseDef.c) gives each separate live range
of a local its own variable. It leaves a local alone only if its address is
taken, a store writes less than the whole variable, or a definition of the
first range can still reach a use of the second. Turning it off keeps one
variable with the sum of the neighbours, and that sum decides who is coloured
early: a web with 29 or more neighbours is held back and coloured before the
rest (`nb=` in tools/mwtrace.py, merged copies count too). So look for

- the neighbour that is missing: `kind` had 28. One pointer local handed by
  value to a small class inside the live range made it 29;
- a second counter: two loops that share `int &i` want a variable each;
- a second range that must be numbered late: `x = 0; x += p->mode;` leaves a
  backend temporary (seen as `LWZ r195` where the plain form has `r53`).

## An address that must be computed again in every loop pass (Sci2Card::Tick)

The front end hoists and shares `&object.member` when the member is not at
offset 0: it is an addition. It leaves alone a bare `&local` and an addition
to a pointer variable that lives in a register (IRO_IsSubableExpression in
build/mweppc). So `T *p = &object; f(&p->member);` gives `addi r4,r1,12` in
the loop and no variable for `p`. It replaced `opt_loop_invariants off` and
`opt_common_subs off` around Tick on 12-26. A same-type cast or a class
temporary is not needed.

When a store to a local waits for a store through a pointer, the local's
address escapes (optimizer/Alias.c): it is passed to a call, stored, compared
as a register, or shares an object with something that is.

## When a local is folded into its use, from the compiler's source (12-26)

IRO_ExpressionPropagation (build/mweppc, optimizer/IroPropagate.c) runs twice,
at the start of each optimizer pass. It moves `x = expr` into the use of x if
all of these hold at that moment; break one and x keeps its own register:

- the use is the only one in the basic block, and x is not used in another
  block. A second use counts even if it is dead and removed later;
- definition and use are in the same basic block. A branch between them counts
  even if it is removed later;
- nothing between them writes what expr reads (a call, a store through a
  pointer);
- the assignment is not itself part of an expression (`f(x = expr)`);
- the types are identical, and expr is not volatile.

Copies (`x = y`) are folded across blocks (IRO_CopyAndConstantPropagation), but
not into a deeper loop, and not when the types differ.

So a branch on a local that is constant (`int off = 0; if (off) {...}`) between
the two, or an empty test inside a test, keeps x with no code. Both marks of
NamCamFlow.cpp match exactly that way. They stay marked: nothing in the image
shows that such a branch existed. It does not help in WarpDashMgr, TaPassword,
clDNStartDino, RivalRun (4 lines instead of 5) or Terrain. Use the list to
decide which natural form to look for, not as a new way to force a match.

## An inline's parameter that is written gets a copy only if it is set before use

A by-value parameter that the helper changes later (a running minimum) is the
caller's temporary itself. With an assignment to it ahead of the first use it
becomes a variable of the helper, numbered like the helper's locals, for every
call the same way. RRPathFollower::CalcDistance needed two copies of one
search that differed in declaration order; with `bestDist = bestDist;` at the
top one helper gives both. A local set from the parameter is not the same.

## A pointer local to a struct on the stack is read separately from the struct

`{ CoinConfig* cfg = &tmp; if (cfg->coinSetting != 0) { t = &CoinTable[cfg->coinSetting]; ... } }`
reads the member again where `tmp.coinSetting` is taken as the value already
loaded, and the reload is numbered after the other loads. It replaced a
`*(u8 *)&tmp.coinSetting` stand-in in `AmCoin_ApplyConfigBytes`. The same
member access through an inline helper's parameter does not do it (the
parameter is replaced by `&tmp`); through a local copy of that parameter it
does. A pointer declared inside the `if`, after the test, does not either.

## A constant read from memory may be this file's own `static const`

A one-byte or float constant that is loaded from `.sdata2` instead of being
folded does not have to come from another file. `static const unsigned char`
at file scope is not folded either, and the compiler treats it differently from
an `extern const`: it knows nothing else can change it. In
`StatusOutput_Update` the plain `if (out) on |= bit; else off |= bit;` was
compiled as two tests with `extern` constants and as one test with the
constants defined in the file. More than 9000 rewrites of the statement had
not found that, because the declaration was taken as given. So when a mark is
about load order, repeated tests or merged branches around a named constant,
first check who defines it: a small `.sdata2` range given to a neighbour that
does not read it is a sign that it belongs to the file that does.

## Score every caller of a helper at once

`SoundMgr_Play` had a mark for a cursor passed into two helpers, and
ClSound.c had three copies of the same queue removal, each fitted to its own
callers. Searching the helper's form with the sum over all six callers as the
score (12-25) gave one removal helper for five of them in a minute, and
showed that the rest of the mark was in `SoundMgr_Play` itself:

- a scan whose counter had to be a member of a struct passed by address is a
  loop written straight into the function, with the function's own `i`;
- a helper that needs its cursor from the caller may only need the plain
  indexed loop (`for (i = 0; ...) if (g_soundQueue[i].id == ...)`).

So when a helper takes a pointer to a counter or a cursor, first write its
body into the caller and let the loops share one index.

## `!f(x)` against `f(x) == 0`, and `int` against `long`

Two spellings with the same meaning that replaced a function pragma
(12-25):

- In an inline helper, `result = !f(x);` leaves one value fewer alive than
  `result = f(x) == 0;`, so the registers are handed out differently.
  `HSD_CObjSetUpVector` had `optimization_level 3` for this reason alone.
- `int` and `s32` (long) are separate types to copy propagation: a value read
  as `s32` and divided into another local is not copied forward the way an
  `int` is. `SwitchTest_Page` had propagation off for this reason alone; the
  three pedal readings are `s32`.

- The same holds for struct members. With `MsgPopupState`'s two members as
  `s32`, `clMnPopupManager_Update` matches in its plain form (state read by
  name, the open flag inside the helper), where 90 forms with `int` members
  did not. Try the member types in the header, not only the locals.

So before keeping a pragma or a register mark, try both `int` and `s32` for
each local, and both forms of each zero test. `tools/helpers/spell.py` does
that and a dozen similar rewrites over a function and its helpers.
`tools/helpers/typeclimb.py` flips the types of every name the function uses,
members in headers included (the compile gets changed copies of the headers).
Swept 12-25 with no change: clWarpAutoRun, clCab::Update, AmCoin_ApplyConfigBytes,
clCSSceneCourceAdj::Update, both PCBCheck marks, KartController_Update,
clRipple's MorphNode, clEzNamCam2, PowItem_TickActive, Terrain's height
function, DList_GetPObjWorldQuads, clNormal3D_Exec and ~AISystem.

## Test a function pragma as a file setting with the setting really in force (12-25 06:10Z, fable thread)

Five marks were function-local optimiser pragmas that hold for the whole
file, and earlier checks had said they do not:

- acsocket.c, `opt_lifetimes off` around four functions. As a file setting
  it changes one other function, AcSock_WriteTxChunk, and that one matches
  again in a more natural form (`RoundUp32(off + len) - alignedOffset`
  instead of a reused size variable). So a function that objects to a file
  setting is a reason to rewrite that function, not to drop the setting.
- KartMovement.cpp, `ppc_unroll_instructions_limit 88` in front of
  CarMovementInit. Every value from 68 to 90 gives the whole file.

A `#pragma` in line 1 of the file proves nothing: a `pop` in a header, or
the `push`/`pop` pairs around other functions, puts the old value back. Set
it again behind every `#include` and every `#pragma pop` for the test, and
delete the local lines of the same setting. Compare function by function
against the object of the matching tree.

Checked the same way and not file settings: clNormal3D.cpp `opt_lifetimes
off` (ObjectTree_BlendOrCopy, plain code, needs it on), EnmyFaceEffect.cpp
`opt_propagation off` (three functions with plain `models[i]` loops need it
on; `opt_lifetimes off` alone would fit the file), PCBCheck.c
`opt_dead_assignments off` (4 others), ThinkBoxCreate.cpp (9), CardCreate_Page.cpp
(33), cobj.c level 3 (6), THPDec.c, CardSaveData_Parser.cpp (4).

## A dead instruction schedules the function twice (12-25 05:45Z, fable thread)

Two functions carried `#pragma scheduling 603` as their only fakematch:
clWarpAutoRun's constructor and clCab::Update (VolumeCalibration.cpp). Both
match under the default model once the plain body also holds an unused
intrinsic result (`float d = __fabs(0.0f);`, `int d = __cntlzw(0);`). The
frontend keeps an intrinsic whose result is unused, the code generator
removes the instruction, and the removal causes another scheduling pass
over the function. Ordinary dead code (unused locals, folded branches,
empty loops, unused inline results, 90 forms tried) is gone before that and
has no effect.

- When the instructions are right and two or three neighbours are in the
  wrong order, or one register of the first block is off, add such a line
  as a probe. If it matches, stop permuting statement orders: the original
  had something that leaves no code.
- 12-25 10:32Z: a real statement that does it is a local assigned twice whose
  first value is a zero: `int index = 0; index += id; mgrId = index;` matches
  clWarpAutoRun's constructor without the pragma (id is a parameter, the
  addition folds to a move and leaves the `li` dead). A bool or unsigned char
  local does not. It does not help clCab::Update, whose values all come from
  memory or calls (11000 forms).
- It is a probe, not a fix. Both marks stay until the real statement is
  known. Terrain_GetGroundHeightWithPenetration's two pairs do not react.
- `tools/helpers/formbatch.py` compiles thousands of bodies of one function
  in a single file (2000 to 5000 a second for short functions; 100 to 300 a
  second for a 300 line one). Use it before formclimb when the function does
  not depend on what comes before it in the file.

- 12-25 11:45Z: a natural source of such a dead instruction is an array
  cleared by nested loops, see the next section. Two of the four functions
  with this sign (PlayerData::Reset, CardData_InitDefaults) were that.

## `int v[2] = { a, b };` leaves a dead instruction too (12-25 13:50Z, fable thread)

clCab::Update (VolumeCalibration.cpp) is the third of the four functions of
the section above to be solved. The two pedals are
`int pedals[2] = { g_jvsOperatorBits[5], g_jvsOperatorBits[6] };`. With
`pedals[0] = ...; pedals[1] = ...;` the first block has `this` in the wrong
register (9 words), with the brace list it matches under the default model.
The compiler makes an all-zero image for the array (an unreferenced .sbss2
object that the linker strips), writes the values over it and turns the array
into registers; what is left of the copy is the dead instruction.

- Try it wherever a local `int` array is filled right after its declaration,
  or where a loop runs over two or three locals.
- A `float` array or a Vec with such a list went to the stack in
  KartMovement_CollisionUpdate, so it is not the answer there. It does not
  help clWarpAutoRun's constructor (730 forms).

## The step an inline value is created in decides its register (12-25 14:10Z, fable thread)

clCarObject::MainUpdate matched only with `#pragma inline_max_size(2000)`
around one big inline step. It now matches without it: small members, each
under 512, and 0 differences. What was left before (20 lines, one saved
register r27 for r26) was solved by reading the trace instead of trying
forms:

    python3 -I tools/mwtrace.py UNIT FN --only COLOR,TEMPNEW --src candidate.cpp

- Saved registers are given out in COLOR order: named locals of the function
  first, then the `@N` temporaries in the order they were created (lowest N
  first). A variable takes a saved register that is already in use when it
  can, the one handed out last first, and a new one only when it must.
- `TEMPNEW @N ... caller=/outer=` says which step created it, and the steps
  run in this order:
  1. CInline_SetupArgsExpression: parameters and locals of inline functions,
     all of depth 0 in statement order, then depth 1, and so on;
  2. LinearizeExpr1: the value of an inline that is used as an expression
     (a getter, `T *operator->`, a function that ends in `return m->f;`),
     in statement order, after every inline local whatever the depth;
  3. IRO_CommonSubs: a value the optimizer found twice (this is where a
     `const int id = p->id;` ends up).
- So write down the order the target needs (here guard, owner, event item,
  lane, id, matrix cursor) and pick the wording that creates each value in
  the right step: `id` from an inline getter instead of a direct read, the
  cursor as the return value of the copy function, the lane as
  `secondary.p->Clear()` because `secondary->Clear()` would create it in
  step 2 as well.
- Same day, RRPathFollower::CalcDistance (RivalRun): 5000 forms had stopped at
  18 lines. The trace showed that the running minimum of the first search has
  to be created after the position of the second one, that is one inline
  level deeper: `bestDist = RR_KeepNearer(i, dist, best, bestDist)`, 0 lines.
- The pragma itself was a sign of this: with everything in one big inline
  all values are locals of one function and their declaration order can be
  chosen freely.

How to read the levels straight off the target (12-25, clNormal3D.cpp: both
marks of clNormal3D_Exec, one of them `opt_lifetimes off`, and the function
pointer in DriveAnimAndSkin went in one hour this way after 7500 blind forms):
1. Get every instruction right first with plain inlines and no pragma; only
   register numbers are left.
2. List each block's values with the target's registers. A new saved register
   is brought in only when all the ones so far are taken, so the first value
   with r28 has to come after every value that got r29 although r28 was open.
   That sorts the values into levels: here r30 count, table and index, then
   r29 index and joint, r28 joint and offset, r27/r26 cursors.
3. Give each value the inline depth of its level (the outermost inline's own
   locals are level 0; pass them inwards by reference). Levels go in order over
   the whole function, statement order inside a level.
The prediction was right at the first try but for one declaration order
(`int count; HSD_JObj **table;` gives count another register than the reverse).
A named local of the function itself, passed by reference, is coloured after
all of these and takes the register brought in last.
The order also tells whether a body stood in the function or in an inline: a
value the compiler shares by itself (`kart << 2` for two tables, created in
IRO_CommonSubs) is coloured after every inline's locals but before the
function's own. The two CalcTargetSpeed of ThinkBoxCreate.cpp had it in r26
with r25 and r24 following, so what follows are the function's own locals: the
whole body as an `inline Speed(self, kart)` was the mistake, and with the body
in the member function the plain `table[kart]` matches (own locals go in
declaration order, 2000 forms of the inline had not).
Extra temporaries from IRO_FindLoops or IRO_CommonSubs that the target cannot
have (it colours by number, the candidate by cost) can be conversions: a value
of one integer width passed to a parameter of another inside a loop is hoisted
as a new value. SpriteAnim_DrawFrames needed `opt_loop_invariants off` only
because SprSlot_SetColorOffset and the function itself were declared with
`int` colour offsets; with `short` in both it matches as written. Compare
`TEMPNEW` lists with and without the pragma and ask what each extra one holds.
Order of the `addi`s at a loop's end: explicit steps first (in the order
written), then the offsets the compiler made from `[i]`.

## An unrolled run of clears before a wrong epilogue order: nested loops (12-25 11:45Z, fable thread)

PlayerData::Reset and CardData_InitDefaults had every instruction right and
only the restores (`lwz r31` / `lwz r0` / `lwz r30`) in another order. Both
match when the run of `stb` before the end is a nested loop over the
two-dimensional array:

    for (int cc = 0; cc < 3; cc++) {
        for (int cup = 0; cup < 8; cup++) {
            this->cupRank[cc][cup] = 0;
        }
    }

The compiler unrolls both loops completely. The row offset (`cc * 8`) leaves
an instruction that only the code generator removes, and that makes it
schedule the last block a second time. What decides:

- The loop variables have to be new ones (declared in the `for` or in the
  block). With the function's own `i` and `j`, used by earlier loops, it does
  not happen (2 lines off).
- They have to be `int`; `unsigned int` does not do it.
- A single loop over the flat array, or the stores written out, does not.
- With two arrays side by side, two nested loops one after the other
  (gpResult[6][4], then gpRule[6][4]). One loop pair over both arrays gives
  another order of stores.
- A length that is not a multiple of the inner one (0x30 bytes from a
  [6][4] array) says that the run covers two arrays.

So look for runs of equal stores into a two-dimensional array before trying
statement orders. clCab::Update (loads and compares in the first block) and
clWarpAutoRun's constructor do not react to nested loops (270 forms).

## `copy = self->position; F(&copy)` is a by-value vector (12-25 11:45Z, fable thread)

MWCC passes `Vec pos` by value as the address of a copy that the caller
makes. Source that writes this copy by hand has the same instructions, but
the named copies are locals of the caller and change the numbering. In
PowItem_TickActive 6000 forms with named copies kept a mark (an extra `li`,
or 8 lines of register numbers); with every copy written as a by-value
argument, and the two effect bursts as one function `(Vec pos, void *target)`,
the plain `sub->child = 0;` matches at the first attempt.

- Signs: `velX = self->velocity; posX = self->position; F(..., &posX, &velX)`.
  The copies are made last argument first, and each call has its own slots.
- Remove ALL hand-made copies of the function at once. Named locals sit above
  the compiler's temporaries, so a mixture has other stack offsets.
- The helpers of include/game/byvalue/ mostly do. For
  Item_ComputeYawRelativeApproach and Item_ProbeForwardGroundPitch (a call as
  another argument, a result used in an expression) the inline swaps `self`
  and `sub`; there the prototype itself has to take `Vec`. PowItem.c shows
  how (ITEM_VECS_BY_VALUE).
- A mark on a register in a function with such copies: do this first.

## Source order kept in a short run: two blocks of at most two instructions (12-25 11:45Z, fable thread)

The scheduler (Scheduler.c, scheduleinstructions) leaves a block of one or two
instructions alone, before and after register allocation. In a longer block
a register move always goes before `addi` and `li` when nothing depends on
it. A target with `addi; addi; mr; li` therefore had a block border in the
middle that is gone from the final code: a test whose compare and branch were
both removed after the blocks were last merged. That test is a finished
unrolled loop's counter compared with its end: see the next section. It was
the case in CardData_InitDefaults, clRipple's MorphNode constructor and
DrawEffectKartFx's EffectItemChainIndicator_Tick.
`-opt noschedule` on a copy of the unit shows the source order at once.

## Statements repeated for [0] and [1] were a loop (12-25 12:15Z, fable thread)

Three marks that thousands of register and order variants had not moved went
away at the first attempt when a pair of statements became a short loop. MWCC
unrolls the loop completely, so the code looks the same as the pair, but the
loop adds a hoisted address, a counter and a block border that change
numbering and scheduling of the code around it.

- DList_GetPObjWorldQuads: `pos[0] = pos[1]; pos[1] = pos[2];` component by
  component is `for (i = 0; i < 2; ++i) { pos[i].x = pos[i + 1].x; ... }`. One
  load came straight from the stack (`20(r1)`) and its neighbours through a
  register: that is the first pass of an unrolled loop. A struct around the
  index, two address locals and a pointer cast went with the mark.
- EffectItemChainIndicator_Tick: ends[0] into matrix column 2 and ends[1] into
  column 3 is a loop over the two ends. Sign: `addi rA, r1, N` ahead of a
  register move in front of the enclosing loop.
- MorphNode::MorphNode: the last step (`handles[i]->verts = copy[i]; ...` for
  both sides) is a loop. The effect was far away: the main loop, 60
  instructions earlier, then matches with everything indexed by `i`, without
  any cursor. Writing the clears or the null checks as loops changes nothing.

So when a function handles 2 to 4 equal things anywhere, write each such run
as a loop, one run at a time and in combinations (`int` counter, own
variable), before looking at the marked statement itself. Did not help:
clNormal3D (1500 forms of its helpers), clEnemyThink's two rear contacts
(1008), clDNStartDino's ember position (72, component loops), clGame's
constructor (750 forms; solved by setter calls, see the next section).

## A row of stores was a row of setter calls (12-25 12:50Z, fable thread)

clGame's constructor fills the eight kart slots. No loop and no order of
plain stores gave the target's mix of base registers (several notes above:
"slot 0 written out", "4 words off", "72 words off"). The unit already has
the setter: eight calls `RaceSlot_InitSlot(0, 6, CHARA_LUIGI, 1, 0);` ...
match at once, and the mark is gone. `-inline auto` puts the body in line,
the range checks fold away because the arguments are constants, and each
call reads the global again, which is what spread the stores over two bases.
RaceSlot_SetItemSlotByte and RaceSlot_ResetAll fit the same way (the plain
stores and the written-out loop give the same code there).

So: before trying forms for a run of stores into one global table, look in
the same unit for a function that stores the same fields, also one defined
further down (`-inline deferred`), and call it with constants. The calls in
a loop did not match; written out one by one they did.

## A byte test on an inlined yes/no helper (12-25 13:20Z, fable thread)

`if (HasFlag(bus, mask)) return X;` compiles in two ways. Usually MWCC folds
the helper's branch into the caller's. It keeps `li r,0 / li r,1 / clrlwi.`
when the same member (`bus->mask`) is read again further on, so that a shared
temporary spans the test. Seeing the byte test therefore says that the next
test reads the member again too, most likely through the same helper; a local
holding the mask is wrong. PhysicsState_KartCollisionCheck (mark still there,
one register pair left) and RaceVoice_KartDistanceAhead show it.

Which of two temporaries takes the lower register can be tried in a file of
twenty lines with the same statements: hundreds of forms compile in one
second, and the numbering agreed with the real function each time.

## A struct copy in pieces: use the real type, and look for a struct in the struct (12-25 12:40Z, fable thread)

card_read_state_machine and CardSave_Tick_CaptureAndStart copied the player
record through private views with one scalar per word, cut by hand into bases
and halves. Both are a plain assignment once the types are right:

- With the real PlayerData (byte tables `[2][8][4]`, `unsigned short name[6]`,
  `int selected[3]`) the copy costs the right number of raw instructions per
  statement, so the code generator starts its blocks where the target does.
  Test the header's own type first; a view that only has the right size and
  the right loads is not equivalent.
- `addi r31, r28, 0x90` kept as a register of its own, with other stores as
  `0x90+k(r28)`: the member sits in a struct inside the struct. g_backupData
  0x64..0x274 is one struct (CardBackup: captured, savedAt, player, printCount,
  receiptTest). The confirmation came from elsewhere: two test pages copied the
  same five fields one by one through word casts, and `self->keptCard =
  backup->card;` matches there at once.
- So a run of field copies in declaration order between two objects, or casts
  to `struct { unsigned int words[N]; }`, is a struct assignment to look for.

## The whole loop in one inline, indexed on the global (12-25 11:50Z, fable thread)

AISystem's destructor needed `#pragma opt_propagation off` and byte offsets,
because an indexed reset of g_aiPairRecords swapped the registers of 0 and
-1. It matches plainly when the loop AND the body are one inline without
parameters that writes `g_aiPairRecords[i].field = ...`. A per-record helper
taking `&g_aiPairRecords[i]` (400 forms before) does not, nor does the same
loop written in the destructor. The constructor uses the same inline, so the
original very likely had one reset function. When two functions of a class
clear the same table, write the whole clear once and call it from both.

The same fixed PCBCheck_ProcessLinks (it had `opt_dead_assignments off` and a
dead `base = 0;`): no pointer to the array is kept anywhere, the loop takes
`&g_pcbLinkSlots[i]` and PCBCheck_ResetAll takes no argument and indexes the
array with its own counter. A base pointer handed around between inlines is a
decompiler's variable: the compiler makes it itself from the indexed form.

## The remaining marks by cause (12-25 11:45Z, fable thread)

One mark can fit two rows; it is listed where the last difference is.

| Cause | Marks |
|---|---|
| Register allocation (numbering, coalescing, one register too many) | resultscene_shared.h, Sci2Card.h, ItemAliasSprite, NamCamFlow (camera), RivalRun (search helper), Terrain (height), ThinkBoxCreate, TireSprite, TaPassword, clCSSceneCourceAdj, clDNStartDino, clNormal3D (2), clPlaneHitManager, Sprite, THPDec (1), clGame |
| Instruction order inside a block | DrawEffectKartFx, clRipple (both: the cursor copy comes after the stack addresses), NamCamFlow (label), PCBCheck (record copy), RivalRun (rubber band), Terrain (penetration pairs) |
| A statement that leaves no code (second scheduling pass) | WarpDashMgr, VolumeCalibration, KartMovement |
| Block cut inside a long structure copy | CardSave_Tick_CaptureAndStart, Sci2Card_BuildRetryReceiptLine |
| Address or code shape | acsocket_staging.h, DListUtil, clEnemyRunInterface, clEnemyThink (2) |
| What gets inlined, and when | CardCreate_Page, car.cpp, clCSResultChallenge, cLNormal3DWrap, clMnYesNoWindow, clNormal3D (draw), csSceneCoinMilage |
| Function pragma only | EnmyFaceEffect, THPDec (1) |
| Guessed stand-in or data layout | StrippedHeaderFunction.h, LavaSplash, clDNBress, clEzMenu, clEzTop |

## Write the surroundings as functions first (12-25 04:15Z, fable thread)

Five marks on one statement or one helper went away only when the code
around it was written as small inline functions. Trying forms of the marked
line alone had been hopeless (up to 516 forms).

- car.cpp Tick, `VF(s.sqD)`: the length, the divide and the zero case as one
  inline returning the length. The `(float)(double)` casts on the velocity
  were part of the same workaround.
- car.cpp Tick, TickFindSpeed: the whole engine volume block is one inline
  and the search another, both taking the car. With the block in Tick, 12 to
  44 lines were left; with the block an inline and the search inside it, 16.
- car.cpp MainUpdate, CmuVecCross: the up vector is a copy of the axis just
  set (`PfsVecCopy(&up, &axis)`), not a second `Set(0, 1, 0)`. A value stored
  and read back through a second copy keeps its `frsp`: a
  `(float)(double)` in a mark is a sign of a vector copied from a vector.
- KartMovement_AddHorizontalImpulse: set, length, normalize, dot, add-along,
  add and scale. No volatile, no macro; literals instead of the pool's
  extern constants (they change the order of the loads).
- car.cpp ItemStateBlock::Projectile and Trap: "copy the velocity, copy it
  again" was one function that hands out the kart's velocity through a local
  Vec3. The local's stack slot below the caller's vector said so.
- KartMovement PhysicsStep, the ground projection: the dot takes two const
  pointers, and its negation is a local set before the normal is copied.
  With reference parameters, or the dot after the copy, 16 lines are left.
- csSceneCoinMilage ShowItem: both colours start from a const local and
  PackColor takes its alpha as unsigned char; two pragmas gone.

Reading what is left (MainUpdate, 12-25): inside one expansion the last
declared local is coloured first, and the locals of a function expanded one
level deeper are coloured after those of the level above. A saved register
that is one off is therefore fixed by one more or one less level of call,
not by the declaration order in the caller. Main-level locals come last.
A body over the 512 estimate can stay in the caller: its small parts still
expand, and the stack slots then follow the caller's declaration order in
reverse.

`tools/helpers/formclimb.py` does the search: list the choices (parameter
kinds, sum order, helper or in place, early return or not), and it climbs
from a start. The impulse function took 93 builds, 25 seconds.

## Const references, const pointers and value helpers: eight more marks (12-25 03:45Z, fable thread)

What each mark turned into; try these before a pragma or a volatile:

- Two spilled copies of int members (car.cpp PerFrameStep):
  `const unsigned int &x = intMember;`. The type differs, so the reference
  binds to a temporary with its own stack slot, kept across the call.
- Squares in swapped registers (clCGameDN intro camera): the square helper
  takes `const float &a`. By value, 47 other forms fail.
- A vector scaled in place whose loads come out in another order
  (clEnemyRunInterface SetScaledWallVector): the source is
  `const Vec3 *const v`. A reference or a plain `const Vec3 *` fails.
- Steering and distance locals held in the outer scope
  (KartPhysics_GroundedMovement): helpers that return the wrapped angle and
  the root by value, and the saved member read again instead of a local.
- `#pragma opt_strength_reduction off` (CollisionFile): the table entry's
  name comes from `inline const char *Name(const Entry *t, int index)` and
  the loop index is unsigned. The int/unsigned conversion keeps the offset
  from becoming a walking pointer. Either half alone fails.
- Address formed too early, copies by volatile (ray start, apply_push, hit
  normal): `Owner *const o = &object;`, then `&o->member`.

These follow C++ rules: units or regions compiled as C (PCBCheck, DListUtil,
ClSound) gave no change from const locals, also with the function moved into
a `#pragma cplusplus on` region.

Tried without success, so nobody repeats them (forms are combinations of
const pointer / const reference / value for parameters and locals):

| mark | forms | best |
| --- | --- | --- |
| KartMovement ProjectOntoGround | 760 | 16 lines, registers only |
| Terrain_GetGroundHeightWithPenetration | 3700 | 4 lines without any volatile; 2 with only the sentinel volatile (z and the grid reload swapped) |
| clEnemyThink left point query | 425 | 37 lines |
| clEnemyThink row copies | 400 | 4 lines (the `mr r5, r6`) |
| clRipple node copy | 624 | none |
| clButtonLamp masks | 117 | none |
| PCBCheck_ProcessLinks | 72 | 4 lines |
| PCBCheck phase table | 108 | none |
| DListUtil ShiftWindow (C and C++) | 224 | none |
| ClSound SoundQueue_Push | 324 | 84 lines |
| KartMovement_Init without the unroll limit: product as a function, a member, with the source pointer passed in | 4600 | 20 lines: the row pointer is set after the two trig calls (r7), the target has it before them (r30) |
| clDNStartDino Hinoko::Spawn: the step per component as an inline (value, reference and pointer parameters) | 3800 | 12 lines: the product takes the velocity's register, not the scale's |
| car.cpp MainUpdate without inline_max_size | 6000 | 8 lines (order of three adds) or 20 (one register), see the comment on the mark |
| EnmyFaceEffect DrawPoly without its two pragmas, one vertex inline | 160 | same length; 144 lines with the registers masked (the loads of one vertex move ahead of the stores of the one before) |
| clMrrDisp2 CalcCenter projection copy (lane 1) | 1556 | 12 lines (end.y / end.z in f6/f7 swapped) |
| RivalRun RIRival ctor hold/speed volatile reads (lane 1) | 1867 | 6 lines (the speed load leads) |
| TaPassword ShufflePacked row address (lane 1) | 300 | 10 lines (the natural form) |
| PhysicsState HasCollisionFlag switch | 30 | none |
| clDNStartDino SetEmberPosition | 72 | none |
| BootDispatcher.cpp without its file-wide pragma | 226 | 19 lines, all in BootDispatcher(): `BackupData *const calibration` gives the kept config address; the error block's constants (`li r4, 1` before `li r0, 99`) and one `srwi` against `rlwinm` in the camera option stay |
| CardCreate_Page SwitchTest_Page, no pragma | 1800 | 12 lines, registers only: three raw locals (the accelerator one is `phase`), clamped, then `int steer = ds / 64;` and so on in the same block. The divisions stay in place, but raw and divided steer and brake get two registers each where the target has one |

`tools/helpers/rekey.py SRC...` carries a unit's `@N` keys over such an edit
when fix_at_keys.py skips the unit: it compiles HEAD's source and the tree's
and pairs the numbered symbols by section and offset.

## A const pointer local instead of a pragma or an odd cast (12-25 03:20Z, fable thread)

`T *const p = &global;` is not the same to the compiler as `T *p = &global;`:
the const local is not propagated away. Two cases in clMnPopup.cpp:

- MsgPopup_GetCurrent needed `*(int *)&g_popupState.cur` to keep an early
  `li -1; blr` apart. `const MsgPopupState *const state = &g_popupState;
  return state->cur;` gives the same; a plain pointer local, a reference
  and a member getter do not.
- clMnPopupManager_Update needed `#pragma opt_propagation off`. With
  `MsgPopupState *const st` and `const int req` the pragma goes.

So before keeping an opt_propagation / opt_lifetimes pragma, or a cast that
looks like a no-op, try const on each local of the function (pointer
locals first). No luck with it in clEnemyThink's row copies.

## `T *const` on an inline's parameter adds the conversion a cast adds (12-25 03:15Z, fable thread)

clEnemyParam's FindBonus needed `(const AILapRule *)table` on an array that
already has that element type, which looked like nonsense and was a mark.
Declaring the inline's parameter `const AILapRule *const table` gives the
same object with no cast at the call: the argument's type then differs from
the parameter's by the top-level const, so the call converts it. Try this
(and the opposite, dropping a const) wherever a same-type cast on an
argument of an inline is needed.

## A cast on a local decides its register in self-inlined recursion (12-25 03:15Z, fable thread)

ObjectChain_RenderInZRange (CourseEnvironment.cpp) was written out four
times by hand; the natural recursion gave the same instructions with
r27/r28 swapped in the outermost level. Two things fixed it, and the mark
is gone:

- `ChainMtx *mtx = (ChainMtx *)accessor(node);` swaps the registers,
  `float (*mtx)[4] = accessor(node);` with an accessor that returns
  `float (*)[4]` does not. The cast (also an implicit one from `void *`)
  is one more value. When a natural form is off by one register pair, try
  removing every cast around the value, by typing the callee.
- The accessors have to be `inline` in a header included before the user:
  under -sym on their out-of-line copies then land after the file's own
  text. `return joint->mtx;` against `return (char *)joint + 0x44;` moves
  the depth at which the compiler stops inlining by one level, as does
  `if (a || !b) return; f();` against `if (a && b) f();`. The sysdolphin
  spelling of all three (jobj.h) is the one that matches.

Note: secdump.py differs for this unit only through symbol binding
(weak/global) and names; compare .text and main.dol.

Same day, no luck: clEnemyRunInterface.cpp SetScaledWallVector, 16 forms
(push vector by copy constructor, assignment, base-class assignment or
three-argument constructor, scaled in place member by member or through
Set, with and without the same form for the corner offset).

## Joint tree accessors with an early return: game/JObjTree.h (12-25 03:10Z, fable thread)

`JObjNext` / `JObjChild` written as `if (jobj == 0) return 0; return
jobj->next;` were copied under four names in clDNFlash's private header,
clKPThunder, clKPTrap, clNormal3D and objview/clPCFruit. They are now one
pair in `game/JObjTree.h`, same object everywhere. The `?:` spelling of
`game/JObjNav.h` does not match in these units (tried 12-25), so the two
headers stay apart.

## HSD unref copies: game/HsdRefInline.h (12-25 02:45Z, fable thread)

Five units had their own spelling of sysdolphin's ref_DEC and unref
(HsdRef_Dec/HsdRef_Unref, HSDObj_RefDec/Release/Unref, RCLightRefDec/
Delete/Unref; with an `unsigned char` or an `int` flag, with or without a
separate destroy helper). One canonical pair in `game/HsdRefInline.h`
gives the same object in all five (RaceScene_RenderPass, TaMode_FrameUpdate,
clCGameMR, OrthoCam, ReverseChallenge), so the spelling differences were
never needed. Left: RivalRun.cpp's RRLight* copy (lane 2's file), and the
second type for the same head, HsdObj with RefDec/ObjUnref in
game/types/HsdObj.h (clCSSceneAttract, Scene3D, SceneFog, clCGameDK/KP/DN,
CoinChallenge): HsdObj and HsdRefObj should become one type.

## File-local inlines with equal bodies (12-25 02:40Z, fable thread)

`python3 tools/helpers/samebody.py` (per file, inlines whose bodies are
equal once the parameters are renamed) lists 29 groups in src/game.
Folded into one inline each, same object: RaceVoice.cpp (Countdown_Push +
RaceEvent_Push -> VoiceQueue_PushInline; ClipPlayed -> RaceVoice_ClipPlayed,
now a plain index), clEnemyRunInterface.cpp (WrapHitRadians ->
groundedAngle, ScaleGroundCorner -> ScaleTransit), clFlowCup.cpp (SetXY ->
SetPos), clMnYesNoWindow.cpp (LocalX/LocalY -> SpriteX/SpriteY). Not
foldable: different parameter types behind the same text (KartMovement
Curve*KV, Cull_SphereInFrustum, clFlowCourse, clEnemyParam), a different
object (EnmyFaceEffect MakeMtxVec, TransitionEffect cameras, TextRow
PackColorB). clEzMenu.cpp DrawFirstSprites -> DrawSprites6 gives the same
section hashes in the object but main.dol then differs in ~clEzMenu and
.sdata even after fix_at_keys: left as it is (the unit's dropped
constructor mark depends on what is generated where). The card, PlayerData
and Sci2Card groups are lane 2's.

## Lookup variants made per call site often fold into the indexed loop (12-25 02:30Z, fable thread)

RaceVoice.cpp had seven copies of one table lookup (ItemVoice,
EventItemVoice, EventItemVoiceIdx, EventItemVoiceWalk, ItemVoiceAttack801B,
ItemVoiceAttackRef801B, plus two "advance" helpers), each written with a
hand-walked pointer and a counter in a slightly different way to match
one call site. Written the plain way,

    for (i = 0; g_voiceItemMap[i].item != -1; i++)
        if (item == g_voiceItemMap[i].item) ...

one inline `ItemVoice(item, response)` gives the same object at 10 of the
14 call sites; the other 4 (a second lookup right after a successful
test) need the walking form over the caller's cursor (`ItemVoiceWalk`,
one copy, reference parameter). The same indexed `for` replaced the
walked pointer in CourseData_ResolveByKey (clLineManager.cpp). Worth
trying wherever a unit has helpers that differ only by a suffix (801B,
Idx, Ref, Walk): find them with
`grep -n "static inline .*\(801[0-9A-F]\|Idx\|Ref\|Walk\)(" src/game`.

## Cursor registers in a loop over several arrays: name the entries as references first (12-25 02:10Z, fable thread)

A loop that indexes several arrays with one counter (`parts[i]`,
`table[i]`...) is strength-reduced to one cursor per array, and the
cursors get their registers in the order the compiler first meets each
address in the loop body. A hand-walked pointer per table (`pos++`) gets
its register by declaration order instead, which is why such loops ended
up as marks with a cast cursor. The natural form that gives "tables first,
the object's own array last" is the one PairHolder already had: name the
entries at the top of the loop body,

    for (i = 0; i < 3; i++) {
        const float &scale = sPumpTrioScale[i];
        const GtVec &pos = sPumpTrioPos[i];
        const GtVec &rot = sPumpTrioRot[i];
        parts[i] = new clCSModel(...);
        ...
    }

The references cost no instruction; their order is the register order.
This removed the mark on TripleHolder::TripleHolder
(clCSSceneAccolade.cpp) and replaced ObjTrio's three walked pointers with
the same form. Declared after the first statement, or in another order,
the registers are permuted. It did not help clRipple's MorphNode (32
forms): there the difference is a register copy's place, not the order.

## Item_SetStep; adding an inline to a users-only header is fine (12-25 02:05Z, fable thread)

`item->step = n; item->subStep = 0;` is `Item_SetStep(item, n)` in
`game/ItemStateInline.h` at 17 of its 29 places; the other 12
(BananaTriple 3, ItemObject_ChainShellPair 3, Item_PrincessBird 3,
Item_BossGaraga, Item_ItemFuuinMisile, StarItem) give a different object
and stay written out. Adding this fourth inline to ItemStateInline.h
(59 users, none of them a header) moved @N keys in 39 units and
`fix_at_keys.py` on all users brought main.dol back to identical in one
pass. So the MenuInput.h failure below is about a header that other
headers include, not about the number of users.

## Item_BeginFadeIn (12-25 02:00Z, fable thread)

`item->sprite.animated = 1; item->sprite.alpha = 0.0f;` is written the same
way where an item tick starts showing its sprite; it is now
`Item_BeginFadeIn(item)` in `game/ItemSpriteInline.h` (48 places, 44 units,
every site gives the same object). Found with `seqscan2.py 3 40`; the
`subStep++` that follows at 33 of the sites is left written out. Still
written out and repeated: `VfxSlot_SetRotationZ(o->rot.z, &o->slot);
VfxSlot_SetScaleUniform(o->scale, &o->slot);` (26, 9 files),
`o->step = 2; o->subStep = 0;` (19, 12 files), `DrawEffect_Free(o->fx);
o->fx = 0;` (13, 5 files).

## MenuInput_SetEnabled; a new inline in a widely included header (12-25 01:40Z, fable thread)

- `InputState *in = MenuInput_Get(); in->enabled = N; in->held = 0;
  in->edge = 0;` stood in 18 flow and menu units (33 places) and as a
  `SetInput` inline in clCSSceneChangeSingle.cpp. All call
  `MenuInput_SetEnabled(N)` from game/MenuInputEnable.h now, same
  objects. CardSetupFlowDraw.cpp's `SetInput` differs with it and stays.
- The inline was first added to game/MenuInput.h itself. Every raw
  object stayed the same, but FlowScene.h and other headers include
  MenuInput.h, so the @N names of about 80 units moved, and after
  tools/fix_at_keys.py on all of them the image still linked 2 KB short
  (2020 data keys misplaced). Do not add an inline to a header that
  other headers include: give it a header of its own that only the
  users include. With that the usual fix_at_keys / data_key_check /
  extab_renumber round was enough.
- Never run `tools/data_key_check.py --write` when the link before it
  did not give the right main.dol: it reads main.elf and moves keys to
  wherever the wrong image has them. Restore the json and find the cause
  first.
- 12-25: the eight pragma marks of this thread's share
  (clCSResultChallenge, clMnYesNoWindow, EnmyFaceEffect with either
  pragma alone, clNormal3D, CollisionFile, VolumeCalibration,
  WarpDashMgr, cLNormal3DWrap) were compiled again without their
  pragma on today's tree: all still differ.

## Item hit inlines (12-25 01:10Z, fable thread)

- game/ItemHitInline.h: `Item_HitOff(item)` is
  `ItemTracker_ReleaseLock(item); item->hitState = ITEMHIT_OFF;` (257 of
  258 places take it), `Item_HitOn(item)` is
  `ItemTracker_AcquireLock(item); ItemTracker_SetTrackPhase(item, 1);
  item->hitState = ITEMHIT_ACTIVE;` (all 42). The header includes
  game/ItemTracker.h; every unit's own prototypes agreed with it.
- An inline that contains calls is as safe to try as one with only
  stores: the calls stay calls, nothing else moves.
- `Item_Dispose(item)` (game/ItemDispose.h) is
  `ItemObject_DecrementCategoryBudget(item);
  SpriteSlot_Container_Free(item);`, what each item tick does in
  ITEM_STATE_DONE: 66 of 67 places take it (one in BananaTriple.c
  differs). The header declares the two functions itself, with the owner
  headers' prototypes, so that units need not take Item.h for it.
- Not done, from the same scan:
  `x->sprite.animated = 1; x->sprite.alpha = 0.0f;` (47),
  `x->hitState = ITEMHIT_OFF; Item_SetState(x, ITEM_STATE_ACTIVE);`
  (39), the input enable/disable triple `enabled = N; held = 0; edge =
  0;` (33 in about 16 menu units; three files have a `SetInput` inline
  for it).

## Item state inlines (12-25 01:05Z, fable thread)

- game/ItemStateInline.h: `Item_SetState(item, state)` (`state = X;
  step = ITEM_STEP_SETUP;`), `Item_React(item, mode)` (SetState to
  ITEM_STATE_REACT, then `mode = N`), `Item_NextStep(item)` (`step++;
  subStep = 0;`). Tried unit by unit, all places first and one by one
  when the unit differed: 361 of 384 state/step pairs, all 277
  react-plus-mode runs made from them, 76 of 89 step/subStep pairs give
  the same object. The parameters are `int`; the fields are signed
  char.
- Left written out (differ with the inline): state/step pairs in
  Item_HanakusoBakudan.c 3, Item_OjamaFrame.c 12, Item_UsaMimi.c 4,
  TaruItem.c 4; step/subStep pairs in HandOverItem.c 3,
  ItemObject_Dossun.c 3, Item_SealMissile.c 4 and one each in
  Item_BossGaraga.c, Item_PetitMonster.c, StarItem.c. The same units
  kept places out of Item_Finish; whatever those functions have in
  common (a pending load of the object pointer, another base register)
  was not looked into.
- Next candidates from the pair scan (same object in both statements,
  counted after this pass): `ItemTracker_ReleaseLock(x); x->hitState =
  ITEMHIT_OFF;` 251 times in 48 units; `ItemObject_DecrementCategoryBudget(x);
  SpriteSlot_Container_Free(x);` 66; `ItemTracker_AcquireLock(x);
  ItemTracker_SetTrackPhase(x, 1); x->hitState = ITEMHIT_ACTIVE;
  x->sprite.castShadow = 1;` about 42; `x->sprite.animated = 1;
  x->sprite.alpha = 0.0f;` 47.

## Item_Finish, second round (12-25 00:45Z, fable thread)

- The same end of an item with the step written `0` instead of
  `ITEM_STEP_SETUP`: 167 more places in 37 units take `Item_Finish` with
  the same objects (223 in 53 units in all).
- Places that differ and stay written out (tried one by one):
  ItemObject_Tick.c 3, Item_HanakusoBakudan.c 3, Item_OjamaFrame.c 6,
  Item_UsaMimi.c 4, TaruItem.c 4.
- Still written out in the item units and candidates for the same
  treatment (counts from a scan for runs of three member stores on one
  object): `hitState = 0; state = ITEM_STATE_REACT; step = 0;` about 90
  times, `state = ITEM_STATE_REACT; step = 0; mode = N;` about 250
  times, `hitState = 0; state = ITEM_STATE_ACTIVE; step = 0;` about 40.
  `state = X; step = 0;` looks like one setter of the original.

## A third spelling of the singleton read (12-25 00:42Z, fable thread)

- `void *man = g_drawManager; if (man == 0) { man = 0; } return man;`
  (DrawEffectSpriteFx.c, SpriteSlot.c, VfxSlot.c, each under a
  `DrawMan_Get` name) gives the same code as `SINGLETON_INSTANCE`: all
  three call `DrawManager_Get()` from game/singleton/DrawManager.h now,
  same objects. When a unit reads a manager through a local with an
  empty-looking null test, try the accessor first.

## Free inlines that repeat a member function; the shared clock accessor (12-25 00:40Z, fable thread)

- A file-local `static inline void X(Sprite *s, float k) { s->scaleX = k;
  s->scaleY = k; }` next to `Sprite::SetScale(float)` in the class is
  the member function written a second time. Calling the member gives
  the same object everywhere it was tried: clFlowCup.cpp (both
  `SetScale` overloads), clFlowItem.cpp `PresentationScale`,
  clFlowRound.cpp `SetScale`, `PopupSprite_SetScale` (ChoicePanelInline.h,
  resultscene_shared.h), `FKSetSpritePos` with three arguments
  (`Sprite::SetPos`), `RSDetail_Done` (`ChoicePanel::Closed`). The scan:
  normalise the free inline's body with the first parameter's `p->`
  removed and compare it with the one-line member bodies of that
  parameter's class. It finds no more in the tree now
  (ItemSelectChildSprite's `SetItemScale` is on another class and
  differs with Sprite's member).
- `TimerDisp_GetOrCreate` (game/singleton/TimerDisp.h) is the
  get-or-create read of g_flowCardFader. Copies that already stood in a
  header (ContinueScene_private.h, NetJoin_private.h,
  resultscene_shared.h) and clFlowItem.cpp's `GetTimerDisp` use it.
  BattleContinueScene.cpp's own `ItemMsg_Get` does not: with the inline
  coming from the header its three uses get another value in one byte
  of each extab action (8 instead of 16; .text is the same). So an
  inline that contains `new` is not always free to move between the
  unit and a header; compare extab, not only .text. Not tried:
  clFlowCard.cpp, clMnCardT01.h (other lane), the written-out reads in
  CardCreditFlow.cpp and RaceHudDraw.cpp, clCSSceneAccoladeTA_types.h.
- After header changes of this kind tools/fix_at_keys.py can skip a unit
  ("would lose", "has no @N in the raw object"). Then run
  `tools/data_key_check.py --write`, rebuild, repeat until `fixable 0`,
  and `tools/extab_renumber.py --write UNIT` for the units it calls
  RISKY; main.dol stays the same throughout, the checks are what show
  it.

## The two forms of the joint tree accessors (12-25 00:08Z, fable thread)

- game/JObjNav.h has `return jobj == 0 ? 0 : jobj->child;` (next, parent
  the same). ShadowTree.cpp and DListUtil.c had that form under their own
  names and use the header now.
- Seven units (clKPThunder, clKPTrap, clPCFruit, clPCGrass, clRBBubble,
  clRBSatellite, clRBShootingStar) write `if (jobj == 0) return 0;
  return jobj->child;`. That is another inline: with the header's form
  every one of them differs. They keep their copies; do not retry
  JObjNav.h there. A second header with the if form would be the way to
  fold those.

## By-value helpers in one header each (12-24 23:05Z, fable thread)

- The triple `extern void X(..., Vec *, ...); static inline void
  X_ByValue(..., Vec v, ...) { X(..., &v, ...); } #define X X_ByValue`
  stood in every caller (Item_ComputeYawRelativeApproach in 30 files,
  ItemObject_GetGroundTypeAt 26, Item_BounceOffWall 25, ...). Eleven of
  them are now `include/game/byvalue/X.h`: the prototype as the owner
  header has it, the helper, the macro. 60 units include them and give
  the same object; the helper's parameter names and a `void *` first
  parameter do not matter.
- One header per function, not one for all: a unit often calls one of
  the functions through the helper and another one through a true
  by-value prototype (the `#ifdef __MWERKS__` blocks that still differ),
  and a header that redefined all of them would change those calls.
- Never include one in the unit that defines the function (Item.c,
  MathLib.c, SpriteSlot.c, VfxSlot, DrawEffectCallbacks.c): the macro
  would rename the definition.
- Removing the old lines by pattern: the prototype pattern must start at
  column 0 with a type word, or it also deletes call statements (the
  object then differs, which is how it showed).
- Three by-value prototypes under `#ifdef __MWERKS__` turned out to be
  replaceable by the helper after all once the helper came from the
  header (DrawEffectKartFx.c Mtx44_Translate, KuppaShell
  DrawEffect_ItemHitOriented_Spawn, TaruItem Item_BounceOffWall).
- Not done: Vec3_Lerp, VfxSlotMgr_Update, DrawEffect_ItemHitBurst_Spawn
  (their owner headers already switch between two prototypes), the
  helpers with fewer than four users, and the other lane's
  ItemObjectManager.cpp and SoundMgr_SE.c (both give the same object with
  the headers). Blocks that still differ with the helper keep their true
  by-value prototype: SpriteSlot_SetTransform and
  Item_BendVelocityByGroundProbe everywhere, the two ground pitch probes
  in about half of their users.
- Thirteen empty `#ifdef __MWERKS__` / `#endif` pairs were removed
  (FlowPanel.cpp, Item.c, clFlowCup.cpp, clFlowFigure.cpp).

## Scans for written-out inlines and duplicate inlines (12-24 22:35Z, fable thread)

Three mechanical scans, each followed by "replace one thing, compile the
unit alone, keep it when every section hash is the same":

- A static inline whose statements appear, line for line, inside another
  function of the same file (35 hits, 11 units changed). Kept:
  CarBodyDamage `Normalize`, DrawEffectKartFx (ten more timer blocks,
  written `if (t) --t;`, are `DrawEffect_TickTimers`; the local
  `AdvanceTimers` and `Timers` are gone), GabyouItem `MarkFinished`,
  GabyouItemHeld `Finish`, GabyouItemUpdate `Retire`, Enraku
  `Enraku_KillSmoke`, GreenShell `GreenShell_Spin`, TransitionEffect
  `ScreenFlatQuad`. Not the same object: CarBodyDamage `*Mtx_Identity`
  and `SetVector`, EnmyFaceEffect `MakeMtx`, Dossun `Dossun_Kick`,
  ItemSelectChildSprite `SetPartPos`, RaceContext `Slot_Clear`,
  TransitionEffect `*Camera` and `ScreenTexturedMaterial`, RaceVoice
  `StopVoice`.
- Two inlines of one file with the same body (merged units keep one per
  old file). Folded: RaceVoice.cpp `Goal_SelectOther`, `SelectKartVoice`,
  `Goal_Select`, `RaceEvent_Select` into `SpriteVoice_Select`,
  `SelectEvent` into `Goal_SelectFirst`, `StopStream` into
  `StopCurrentVoice`; Item.c `Timer_Tick` into `DrawEffect_TickTimer`;
  KartMovement.cpp `VecSet` into `SetV3`. NOT foldable although the text
  is the same: RaceVoice.cpp `TickCharacter` (declares `voice` first) and
  `RaceVoice_Character` as a forwarder.
  A second pass over pairs with the same text AND the same parameter
  list folded eleven more (list in docs/notes/function_renames.md). Not
  foldable: CarBodyDamage `*Mtx_Identity`, TransitionEffect `*Camera`,
  clFlowCourse `FlowSetSpritePosition` / `FlowCourseCup`. Left for the
  lane that owns them: the pairs in ThinkBoxCreate, clCGameDN, clEzMenu,
  clMnYesNoWindow (0x801D0000 and up; all fold with the same object) and
  the per-function `_ByValue__*` copies of DrawEffectSpriteFx.c.
- The same scan with the inline's parameters as wildcards (each body
  line becomes a pattern, later uses of a parameter must repeat the first
  capture; file-local inlines and those of directly included game/
  headers; 28 hits). Kept: PcbConn.cpp (`TCPConn_AddReadSocket` and
  `TCPConn_AddWriteSocket` were one helper, now `TCPConn_FdSet`, also
  written out in `TCPConn_Readable`), SpriteSlot.c, TransitionEffect.cpp
  `ScreenFlatMaterial`, bbox/BBox.cpp `ClearBounds`, KartMovement.cpp
  `SetV3`, DListUtil.c (`GXPosition3f32__DebugDraw` at four sites, and
  `ExtendBounds__DList_Bounds` is the header's `Extend__Bounds`),
  clPCFruit.cpp `HSD_JObjSetMtxDirty`. Most of the other hits do not
  compile as generated (a value where the helper takes a pointer) and
  were not followed up: CarBodyDamage `SetVector`, ItemSelectChildSprite
  `SetItemPos` / `SetPartPos`, RaceContext `Slot_Clear`, clCSSceneGetRace
  `DeleteSprite`, KartMovement `ScaleCollisionVector` / `SetJumpNormal`,
  RaceVoice `PlayVoice`; CardReward `Shuffle` compiles and differs.
- EnmyFaceEffect.cpp `RotMtxVec(v, rot)` was `RotMtx(rot, v.x, v.y, v.z)`
  written out: the three reads in z, y, x order are the arguments being
  evaluated last to first.

## More written-out blocks, and one that is not an inline (12-24 22:10Z, fable thread)

- Item_BikuuriBall.c: the five burst blocks of the tick are one inline,
  `BikuuriBall_Burst(self, sub)`. The byte store through
  `*(unsigned char *)&o->common.aliased` still has to stay inside it.
- KartPreview.cpp: the four tire blocks that read `src->translate` into
  three floats behind a "jobj.h" 0x3e4 assert are
  `HSD_JObjGetTranslation(src, &v); HSD_JObjSetTranslate(tire, &v);`.
  The file's own `KP_*` and `HSD_JObj*` copies are gone; it includes
  game/JObjInline.h, which gained `HSD_JObjGetMtxPtr` (setup, then
  `jobj->mtx`; the 0x47C assert is the one inside `HSD_JObjSetupMatrix`,
  a second one in the getter makes .text 24 bytes longer).
- SpriteSlot.c: the three JointByName getters wrote the same getter out
  (assert 0x47C, then the 0x25D assert and the dirty test); they call
  `HSD_JObjGetMtxPtr` from game/JObjInline.h and the file's own
  `update_matrix__JointByName` is gone.
- Fifteen more units dropped their own copies of the jobj.h inlines for
  game/JObjInline.h (DebrisBurst, clKPSekizou, clKPCandle, DListUtil,
  MapEffectFA, PodiumPose, clCGameDK, clCGameDemoKP, clCGameKP,
  clDKFallSound, clDKOstrich, clPCFruit, clPCGrass, clRBShootingStar,
  clWCYukinko). Method: remove ONE local helper at a time, rename its
  calls to the HSD name picked by the helper's first assert line (0x25d
  is tried as MtxIsDirty, SetMtxDirty and SetupMatrix; 0x47c as
  SetupMatrix and GetMtxPtr), keep the step when the object is the same.
  Helpers that stayed local have another shape (a second-pointer assert,
  a whole-vector copy, a returned pointer): clKPTrap, LensFlare,
  mapobject, mapeffect, clRBSatellite, KartTireFX, clFlowChara and the
  rest of PodiumPose, clPCFruit, clDKOstrich, MapEffectFA.
  After such a step the unit's @N keys are stale and the build stops in
  postprocess ("symbols not found"): run tools/fix_at_keys.py first.
- An inline that repeats a real function of the same file word for word
  is the real function inlined: sprite/Sprite.cpp `PreloadParams` was
  `SpriteAnimData_Preload` (its result unused), CoinSystem.c
  `CoinCleanup` was `CoinSystem_Shutdown`. It only works when the real
  function is defined BEFORE the caller: CoinMilage.cpp `FindMilestone`,
  PCBCheck.c `PcbSync_CountJoined` and RaceVoice.cpp `SpriteVoice_Push`
  have their real twin later in the file, and with a prototype in front
  the call is not inlined (.text 92, 132 and 16160 bytes shorter). Those
  keep the twin until the definition order is known.
- KartItem.cpp cannot include game/JObjInline.h yet: the header chain
  declares `JObj_IsForwardDotBelowThreshold` returning unsigned char
  (include/game/KartItem.h) while the definition returns int.
- clFlowCourse.cpp `SetRowState` / `AdvanceRow`: the nine row blocks are
  NOT one inline. Every form tried (flag for the alternate y, x and y
  passed in, member pointer, placement left to the caller) grows .text by
  600 bytes or more and adds an extab entry: the helper is too large to
  be inlined at each site and gets emitted. Left written out.
- KartItem.cpp `RenderObj_ItemStateMachine`: the three steering blocks
  (`turnBank` 5, 10, 15) are NOT one inline either: the helper is emitted
  as a function of its own (.text 1176 bytes shorter, one more extab
  entry). Blocks that hold `ScopedTimer` objects were written out, or
  came from a macro.
- The round tile views of include/game/CupTileState_private.h had no
  user and one of them re-declared `g_roundTilePos` with another type;
  the header is removed.

## Written-out copies of an existing inline (12-24 21:40Z, fable thread)

- `DrawEffect_TickTimers(timers)` in include/game/DrawEffectAccess.h is the
  four `DrawEffect_TickTimer` calls every effect update began with (six
  units, 31 sites). It takes `unsigned int *` because one caller ticks a
  view that is not a `DrawEffect`.
- KartItem.cpp: the body of `ClearCurrentItem` was written out four more
  times. All four call the inline now, but only when the WHOLE body is
  replaced: replacing the part up to `showAccessory = 0` and leaving the
  marker and display lines behind grows .text by 136 bytes. The two
  `slot != -1` copies read `currentISESlot` again inside the inline and
  still give the same object, so the `slot` local was not in the original.
- clFlowCup.cpp: the five tile blocks of `SetTileState` and the one in
  `TickSlot` are one inline, `ShowTile(self, slot, index, anim, dy)`. The
  `0.0f + y` that needed an `OffsetY` helper is the inline's `dy`
  parameter (the other callers pass 15.0f). `SetTileState` reads the real
  class now; the `CupTileOwner` / `CupTileSlot` views are gone.
- KartPreviewObj.cpp: the seven `SetAnim` + speed/blend/frameEnd blocks do
  NOT fold into one inline. Four float parameters gives the same size but
  another order of loads; a reference to the four tuning floats as one
  struct grows .text by 28 bytes. Left written out.

## By-value helpers no longer differ per compiler (12-24 21:15Z, fable thread)

- Many item and effect units declared a by-value callee twice: under
  `#ifdef __MWERKS__` a direct prototype with `Vec` parameters, and in
  the `#else` branch (the PC port's) the real pointer prototype plus a
  `Xxx_ByValue` inline and a `#define`. The inline alone gives the same
  object under MWCC in 47 of 128 such blocks, so those blocks now keep
  only the inline, for both compilers. In DrawEffectSpriteFx.c the same
  for 8 of 11 block-scope prototype macros.
- 67 blocks differ (two by-value arguments in one call take their slots
  in the other order through an inline, e.g. SpriteSlot_SetTransform's
  pos and rot) and 14 do not compile without the direct prototype; both
  kinds keep the `#ifdef`.
- Units and block counts: BananaTriple.c (3), BiribiriLand.cpp (1), BombItem.c (2),
  BombItem_Active.c (3), BoomerangItem.c (1), CoinChallenge.cpp (1),
  DrawEffectPool.cpp (1), GabyouItem.cpp (2), GabyouItemHeld.cpp (1),
  GabyouItemUpdate.cpp (3), GabyouTriple.c (1), HandOverItem.c (1),
  ItemObject_Dossun.c (1), ItemObject_Enraku.c (1),
  ItemObject_GreenShell.c (3), ItemObject_KuppaShell.c (2),
  ItemObject_OnchiSpeaker.c (1), Item_FireBall.c (1),
  Item_SealMissile.c (5), KartItem.cpp (1), RaceScene_RenderPass.cpp
  (1), ReverseChallenge.cpp (1), TaruItem.c (2), ThinkBoxCreate.cpp
  (1), clCGameDK.cpp (1), clCGameDN.cpp (1), clCGameMR.cpp (1),
  clGameBattle.cpp (1), nokonoko/NokoNoko.cpp (1),
  objview/Item_MameBlock.c (2).
- After such a batch run tools/fix_at_keys.py twice: clCGameDK.cpp was
  left with five extab keys on .sdata2 objects after the first pass
  (extab_renumber reported RISKY) and was repaired by the second.

## One zero constant copied at many sites is one inline's local (12-24 21:10Z, fable thread)

- KartAudioChannel.c had `const Vec3 kKartAudioZeroPos`, copied into a
  local at eight places (three statement macros and four written-out
  blocks), each followed by the same three member stores and
  `SoundMgr_SetPos`. A local aggregate initialiser has one image per
  function, so eight initialisers would give eight images; one image
  shared by eight sites is one inline function expanded eight times:
  `KartAudio_Play(self, se)` (play, then the positional copy with
  `Vec3 pos = { 0.0f, 0.0f, 0.0f };`). The out-of-line
  KartAudioChannel_PlaySE is that inline's body. The three macros, the
  named constant and the `SoundSource` view of the matrix at those sites
  are gone.
- Arguments are evaluated before the inline's tests: the id has to be
  combined inside (`se | ((self->channel & 0xF) << 27)`), not passed in
  ready-made (the `or` then comes before the muted test).
- Stack slots tell the nesting depth. Locals of first-level inlines come
  first, in call order; a local of an inline inside an inline comes after
  all of them, wherever its call stands in the text. KartAudioChannel_Update:
  three plays (0x38, 0x2C, 0x20), the skid follow block (0x14) and last
  the play inside KAC_PlaySkid, although it is called before the follow
  block. So the follow block is an inline too (`KartAudio_FollowSource`,
  its own image kVolumePanZeroPos), and a block written in the function
  itself would have taken the highest slot.
- A json rename key for such an image (`"@8": "kKartAudioZeroPos"`) is
  counted as misplaced by data_key_check (main.elf keeps the @N name), so
  none was added; the name stays in symbols.txt.

## Statement macros that were inline functions (12-24 21:05Z, fable thread)

- A `do { ... } while (0)` macro that names a member or takes plain
  values compiles to the same object as a static inline taking the
  member's address or the values: PlayStats.c `PLAYSTATS_INC(field)` (69
  uses) is `PlayStats_Count(&g_playStats.field)` /
  `PlayStats_Count6(...)`, DrawEffectKartFx.c `RELEASE(m, v)` is
  `KartFx_Release(&fx->m, v)`, RaceVoice.cpp `PUSH_ONE_OF_3/2` are
  `PushOneOf3/2(a, b, c, channel)`, model.c `CLAMP_U8(dst, v)` is
  `ClampU8(&dst, v)` (returning the value instead differs),
  GabyouItem.cpp `SET_REASON(n)` is `Gabyou_React(item, n)`, and
  KartTireFX.cpp's `HSD_JObjSetMtxDirty` macro plus its one-line inline
  wrapper are the plain inline of that name.
- Not every one: clMnBackTask.cpp `LOOKUP_BANNER_RES()` uses the
  caller's own `i`; as an inline it only matches when `i` is passed in
  by reference, which is no better than the macro, so it stays.
- The section hashes of the object are equal, but main.dol differs until
  the unit's @N keys are refreshed (tools/fix_at_keys.py): an inline
  function shifts the anonymous numbering where a macro does not.

## A pointer local keeps a float in memory where `&x` does not (12-24 20:28Z, fable thread)

- EffectSteering.c, clActionDelay::Step: the target stores 0.0f to the
  stack, lets the inlined `ESRing::Pop(float *out)` store the sample
  there and reads it back at the end. `float out = 0.0f; ring.Pop(&out);`
  keeps `out` in a register (260 bytes for 280), which the mark solved
  with `volatile`. `float *p = &out; ring.Pop(p);` gives the target with
  no volatile; so do `float &r = out; ... Pop(&r)` and a one-float class
  whose constructor body assigns the member. Not enough: `float out[1]`
  or a struct member with an initialiser (12 lines off), a union, a
  constructor initialiser list, `*&out = 0.0f`, a zeroing inline, or the
  whole exchange as an inline returning the value.
- Use it wherever a mark says a value "stays on the stack" through an
  inlined callee that takes its address.

## A by-value struct argument frees the declaration position in a C unit (12-24 19:05Z, fable thread)

- GabyouTriple.c: the named constant `sTrailEnd` plus two locals
  (`Vec trail; Vec pos;`) became `Vec trail = { 0.0f, 4.0f, 0.0f };` at
  the top of the `if (sub->fx != 0)` block once the position copy that
  sat between them was a by-value argument
  (`Mtx44_Translate(m44, m44, self->position)` through a
  `Mtx44_Translate_ByValue` inline, the same pattern as
  `Item_BounceOffWall_ByValue`). The temporary of a by-value argument
  takes its stack slot after the declared locals, so the declared `pos`
  was a stand-in for it. Look for a local that is only assigned from a
  member and passed by address once.
- The same for `Item_BounceOffWall`: a `wallVec = wallResult;` copy passed
  by address once was the by-value temporary in Item_PrincessBird.c,
  Item_UsaMimi.c, Item_ItemFuuinMisile.c, Item_PetitMonster.c,
  Item_BossGaraga.c and MukadeItem.c (the copy was the last declared
  local). Where the copy is declared before other locals the by-value
  form moves its slot and the code differs: EggItem.c, Item_Kamen.c,
  Item_NazoNoTamago.c, ItemObject_ChainShellPair.c, GabyouTriple.c
  (`bounce`), PowItem.c, Item_OjamaFrame.c, Item_KannsyakuDama.c; those
  are real locals or need the other temporaries of the function found
  first. /tmp scan: a Vec local with one assignment and one `&x` use.
- The same test run over every by-value helper the repository already has
  (scratch tool: per unit and function, add the helper, turn each `&copy`
  into the copied expression, compare the object): 21 more cases in 19
  units were temporaries (Item_ComputeYawRelativeApproach x8 units,
  Mtx44_Translate x7, Vec3_AddNormalizedXZ x4, ItemObject_GetGroundTypeAt
  in Item_Explosion.c, VfxSlot_SetPositionFromVec in VfxLaugh.c); 66
  differ and 35 did not compile (a prototype in the file that disagrees
  with the helper, mostly SoundMgr_PlaySE_Positional and
  ItemObject_GetGroundTypeAt). The helper has to cover every call of the
  function in the file, so one call with a real local makes the whole
  function "differs"; those want a per-call try.
- Second pass (19:40Z): the order of conversion matters. A function that
  "differs" alone became identical once the other copies of the same
  file were gone, because the temporaries take their slots together:
  ChainShellPair, Kumo, NazoNoTamago, TibikkoGusuri and Killer2Shot
  matched one function at a time after the first pass, and
  ChainShellPair, Teresa, Kamen and UsaMimi only with two or three
  functions converted in one step (GetGroundTypeAt +
  ComputeYawRelativeApproach + PlaySE_Positional). So try the whole
  file's set before calling a copy a real local. A named local passed by
  value to such an inline costs no extra copy (the compiler forwards
  it); a member read through a pointer does.
- Third pass (20:05Z): every subset of functions per file gave three
  more units (BossGaraga, ShellItem, StarItem). What is left (EggItem,
  PowItem, GabyouTriple `bounce`, KannsyakuDama, Item.c ...) has the copy
  declared between other locals, e.g. EggItem's `wallVec` sits above
  `probePos`, and no subset reproduces that, so those stay locals.
- `SoundMgr_PlaySE_Positional` takes its position by value
  (include/game/SoundMgr_SE.h). The units that declared it themselves
  with a pointer and passed `&copy` needed a host shim
  (`SoundMgr_PlaySE_Positional_ByAddress` under `#ifndef __MWERKS__`).
  Once the copy is gone, the local prototype, the shim and the helper
  all go and the header is enough: done in UsaMimi, ShellItem,
  OjamaFrame, Kamen, StarItem, ChainShellPair, BossGaraga,
  ItemFuuinMisile, PetitMonster, Explosion and MukadeItem (in the last
  four `&local` simply became `local`: a local passed by value straight
  to the real prototype gives the same code as its address). Differs
  with the header: GunyaGummi, PrincessBird, PumpShot, BikuriHako,
  Item.c, Teresa, PowItem. Not compiled yet (another local prototype
  clashes with the header): Kumo, TaruItem, ItemObject_Tick, Unibo.
- How to tell without compiling: by-value temporaries take rising
  addresses in call order (first call lowest, above nothing but the
  outgoing area), declared locals take falling addresses in declaration
  order. In EggItem and TaruItem the copies fall in call order
  (`wallVec` 0x1C then `probePos` 0x10; `sound` 0x1C then 0x10), so they
  were declared, whether the call goes through an inline helper or
  straight to a by-value prototype (both give the same slots).
- Item_WaraiBukuro.c (not landed): the unit compiles as C++ inside
  `extern "C"` after two type fixes (the `(void *)` cast on
  `DrawEffect_SpawnDirect`, and `Vec *` / `KartDriver *` in
  `Item_ComputeYawRelativeApproach_ByValue`), and all functions but
  Item_Tick_WaraiBukuro keep their code; in that one `scale = sScaleInit`
  turns from a float copy (`lfs/stfs`) into a word copy, so it has to be
  `Vec scale = { 1.0f, 1.0f, 1.0f };` at the use. With both `sScaleInit`
  and `sHomeOffset` as local initialisers the code is right, but the two
  images move from .rodata+0x3FC (before the joint name strings) to
  +0x4B8, after every named constant of the file, and .rodata grows by 2
  bytes. The file also carries the data of the item units that follow it,
  so the image order waits for those units to be joined to it.

## Zero constants copied through a cast were local aggregate initialisers (12-24 18:35Z, fable thread)

SuikaBallObj.cpp had four named `const` objects of zeros in .rodata
(g_suikaBallZeroMin/Max, g_suikaBallZeroProbesOld/New) and copied them
with `*(W3 *)&min = *(const W3 *)&g_suikaBallZeroMin;` and struct
assignment. They are the images the compiler writes for
`Vec3 min = { 0.0f, 0.0f, 0.0f };` and `BallProbes old_points = { ... };`
inside the functions. What it took:
- The images go to .rodata in source order, the functions to .text in
  generation order. The image has Render, UpdatePhysics, destructor,
  constructor in .text and the constructor's images first in .rodata, so
  the source is constructor, destructor, UpdatePhysics, Render and the
  unit is compiled with `-inline deferred` (added in configure.py). Extab
  and extabindex came out right without any other change.
- With the initialisers written at the place of the old copies, the
  stack slots of UpdatePhysics were 0x30 off until `Mtx rolling_rotation;`
  was declared after the probe sets: locals take their slots in
  declaration order, so the original declared it further down.
- While only two of the four were local, their images came after the two
  named constants (named objects are written where they are defined);
  convert all of a unit's at once.
Followed the same day:
- ThinkBoxCreate.cpp: `Vec3 position = {0.0f, 0.0f, 0.0f};` declared at
  the place of the cast copy; kThinkBoxZero is gone.
- A sweep (/tmp/w/try/agg.py: every file-scope `const T name = {...};`
  used once as `X = name;` or `T X = name;`, tried as an initialiser at
  the use and at the declaration, sections compared without relocations)
  found five more, and each had a one-member wrapper struct that existed
  only to make the copy: DrawEffectSpriteFx.c `float angles[6] = {...}`
  (was ShardAngles), ItemObject_Tick_Kind2c_Horn.c `float scale[6]` (was
  FloatSix), Item_SealMissile.c `char names[3][0x40] = { "...", ... }`
  (was JointNames), KartAlertPanel.cpp `unsigned short name[6] = {
  0xFFFF, 0, 0, 0, 0, 0 };` (was AlertPanelName with `(int)0xFFFF0000`;
  the header is removed), mapeffect/MapEffectFA.cpp `Vec3f delta = {0, 0,
  0};`.
- 16 differ. In .c files the initialiser can only stand at a block's
  start, and moving it to the top of the function moves the copy. Where
  the at-site form compiles the difference is stack slots
  (GabyouTriple.c: `trail` and `pos` swap; locals take slots in
  declaration order, and a struct passed by value gets its temporary
  after the declared locals). Candidates left: BoomerangItem.c,
  DrawEffectSpriteFx.c twinYaws, HandOverItem.c, ItemObject_Tick.c (2),
  ItemObject_Tick_Kind2c_Horn.c (2), Item_KartPart.c, Item_Kumo.c (4),
  Item_WaraiBukuro.c (2), StarItem.c. Units with a PC port patch were
  skipped by the sweep (Item.c, DrawEffectKartFx.c and others).
- One-member wrapper structs around a local initialised array
  (`typedef struct { Vec v[4]; } DirTable; DirTable dirs = {{...}};`,
  uses `dirs.v[i]`) are plain arrays (`Vec dirs[4] = {...};`): same object
  in DrawEffectItemFx.c (DirTable), DrawEffectSmokeFx.c (RingPair),
  Item_KartPart.c (BurstIdx), Item_NazoNoTamago.c (ItemPickTable),
  Item_Unibo.c (F3), DrawEffectKartFx.c (BoostOffsets, RingAngles),
  GabyouItemHeld.cpp (HeldRadii). Tool: /tmp/w/try/unwrap.py. It leaves a
  wrapper alone when the variable is used whole (passed, assigned,
  `sizeof`) or the struct is used outside local declarations (30 such).
- An image of zeros that is copied and then filled member by member is
  an array with non-constant initialisers: `float dims[4] = { FAbs(a),
  FAbs(b), ... };` makes the compiler copy a zero image first and store
  the values after. DrawEffectSpriteFx.c KartShellRibbonDraw has five
  such copies in a row (`*(RibbonPts *)pts = sRibbonPts;` ...
  sRibbonDims and sRibbonCtr are the zero rows), which reads as `Vec
  pts[8] = {...}; int signs[8][2] = {...}; float dims[4] = {...}; float
  ctr[4] = {...}; int uvIdx[4][2] = {...};` after the first statements of
  the block. Not done: the unit is compiled as C (`-lang=c`), where a
  declaration cannot follow a statement; `#pragma cplusplus on` around the
  function did not change that, and the whole file as C++ fails on its
  linkage declarations (line 455) before it gets there. For whoever makes
  the unit C++. misc3d/Draw2D.cpp's `Digits init = {0}; int *digits =
  init.d;` (eight functions) is not a plain `int digits[7] = {0};`
  (same size, other code).
- clDNBress.cpp `*(Vec3f*)freeSlot->c = *(const Vec3f*)g_dnBressStartColor;`
  is a copy into an existing object, not looked at.
tools/data_key_check.py prints `UNRES src/game/Item_Kamen.c @68
sTargetOffset`: the key is right but main.elf keeps the name `@68` at that
address, as with displayfunc.c's zOne; harmless, not looked into.

## `(float)(double)x` was covering for a temporary (12-24 18:15Z, fable thread)

- clGameBattle::Update: `float t = host ? g_raceTimeRemaining - step :
  head->timeRemaining; g_raceTimeRemaining = t; if ((float)(double)t <=
  0.0f)` had the cast to get the target's `frsp` before the compare. The
  target is `g_raceTimeRemaining -= 0.016666668f;` / `g_raceTimeRemaining
  = RingBuffer_GetEntryHead()->timeRemaining;` and `if
  (g_raceTimeRemaining <= 0.0f)`: a global read back after its store is
  rounded again.
- Scene3D.c (mode 1): `float tx = (float)(double)x; ... vector.x = tx +
  matrix[3];` is `vector.x += matrix[3];` after the `vector.x = x;` above
  it.
So an `frsp` on a value that is already single usually means the source
read a stored float back, not a cast.

## Locals that only hold a literal (12-24 18:10Z, fable thread)

`float zero = 0.0f;`, `float one = 1.0f;`, `float limit = 1.0f;`, `float
minimum = 0.0f;`, `float k = 1000.0f;` and the like, never assigned again,
were left over from matching by hand. Writing the literal at each use
gives the same object in 46 of 60 cases tried (45 applied): CarBodyDamage.cpp (8),
DrawEffectKartFx.c (9), KartItem.cpp (6), GabyouItem.cpp (3),
clMrrDisp2.cpp (2), LapBanner.c (3), ReverseChallenge.cpp (2), and one
each in EffectSteering.c (2 names), G2DLoad.cpp, Scene3D.c,
clCSScenePlayDemo.cpp, clFlow.cpp, GabyouItemUpdate.cpp,
JyugemuReverseFlag.cpp, clCSSceneAccolade.cpp, clCrsDisp.cpp,
clFlowChara.cpp, objview/clWCYukinko.cpp. clTPLLoad.cpp's four
("register order") went the same way.
- The local is needed (object differs) in: CarBodyDamage.cpp `half =
  0.08975979f`, DrawEffectSpriteFx.c `k = 0.04f`, JyugemuReverseFlag.cpp
  the second `step`, KartItem.cpp four `step`, Scene3D.c `step = 0.8f`,
  clFlowItem.cpp two `k = 0.125f`. These are real: a literal used twice
  through a local is loaded once and kept in a register.
- The same with the literal assigned in a statement of its own (`float
  zero; ... zero = 0.0f;`): 11 more in CoinChallenge.cpp,
  DrawEffectHitFx.c (2), DrawEffectKartFx.c, EffectSteering.c, G2DLoad.cpp
  (one, half), GabyouItemHeld.cpp, clFlowKart_Init.c,
  objview/clRBBubble.cpp. DrawEffectSpriteFx.c `zero` at 801 is needed.
  objview/Item_MameBlock.c (limit, zero) followed with MukadeItem.c.
  Tool: /tmp/w/try/lit2.py.
- MukadeItem.c `zero` went too once the sync thread said patches are
  remade at every sync (record such changes in
  docs/notes/function_renames.md; no need to ask first).
- Scratch tool: /tmp/w/try/lit.py (name pattern as argument, `--write`);
  it substitutes inside the enclosing block and compares section hashes.
- Names not swept because they read as real constants: step, scale, angle,
  alpha, width and the like where they are assigned later.

## An initialised all-float struct is copied as words (12-24 18:05Z, fable thread)

GC/2.6 copies `Vec a = *p;` (initialisation of a plain struct of three
floats) with `lwz`/`stw`, and `a = *p;` (assignment) with `lfs`/`stfs`.
DrawEffectPool.cpp had the word copies written by hand: an `operator=` and
a copy constructor that went through `*(int *)&x`, plus a CameraInputs
class whose constructor ordered the two copies. Plain `MgrVec` with
`MgrVec eye = *position; MgrVec lookAt = *target; BuildCamera(eye, lookAt);`
in VfxSlotMgr_Update is the same object. Stack slots follow the order the
objects are created in: the first initialised local has the lowest
address, the copy made for a by-value parameter of an inline comes after
the caller's locals when the locals live in another inline (17 lines of
slot numbers off), and before them when they are the function's own.
Not removable: clTPLLoad.cpp RotData::operator= (a four-float loop, the
compiler's own is 16 bytes longer).

## Unmarked gotos looked at (12-24 18:00Z, fable thread)

60 `goto` lines in the fable lane's units have no mark near them. Read by
kind, none is a matching shape on its face: `goto fail` / `goto close`
clean-up chains (DVDLoad.c 14, objview/clRipple.cpp 13, objview/clSea.cpp
10, CollisionFile.cpp), a jump out of a search loop (csAnim.cpp), and
shared exits of menu state functions (`goto confirmed` in ContinueScene and
BattleContinueScene, `goto finish` in clCSSceneNextRace, `goto purchase` in
clMnCardT01, `goto steer` in Item.c). They stay as they are and get no
mark. The four that were shapes (a null check written as a jump to the
return) went on 12-24 17:31Z.

## `Tuned(float)` was degrees to radians (12-24 17:45Z, fable thread)

clEnemyHitPosture.cpp kept fifteen `extern const float` tuning values that
the unit's `__sinit` stores at run time, written as `Tuned(0.7853982f)`
with `static inline float Tuned(float v) { return v; }`. Every one is a
round number of degrees: 45, 360, 720, 360, 360, 1440, 720, 15, 0.8, 8,
0.8, 20, 40, 0, 5. `static inline float DegToRad(float deg) { return deg *
0.017453292f; }` with those arguments gives the same object: the call is
what forces run-time initialisation, the product is folded after inlining.
`deg * (3.1415927f / 180.0f)` and `(float)(deg * 3.141592653589793 /
180.0)` are the same too; `deg * 3.1415927f / 180.0f`, `deg / 180.0f *
3.1415927f` and the two with pi first round differently (.sdata2 differs).
The same `Tuned` is in clEnemyThink.cpp and clEnemyRunInterface.cpp (lane
1's units now): the recipe is to convert each literal with
`v * 180 / pi`, round to two places, compare the object.

## Local sqrtf copies and a reference-result helper (12-24 17:40Z, fable thread)

- Eight units defined the MSL sqrtf inline (`__frsqrte`, three Newton
  steps, `volatile float y`) under a name of their own. Replacing the
  definition by `#include "game/MathInline.h"` at the same place and the
  calls by `MathInline_sqrtf` gives the same object in Scene3D.c,
  QuadFrame.cpp, clObjCollChecker.cpp, CarBodyDamage.cpp (ArmAxisRoot),
  clMrrDisp2.cpp, Item_Kamen.c, clCGameDN.cpp and KartMovement.cpp.
- CarBodyDamage.cpp had three more shapes of the same root: PositiveRoot
  (no test, a volatile result) under `Root(float &)` and `RowRoot`, and a
  `Root` in ItemEffectImpactArmPrivate.h. All of them as MathInline_sqrtf
  (`length = MathInline_sqrtf(length);`) give the same object; replacing
  only some of them does not (registers differ), so swap them together.
- Header copies left: PathCursor.h (PathCursor's own, many users) and the
  KART_SPEED_ROOT macro of kartmove/speed_private.h (labels for the
  doubles, KartMovement is parked).
- ShadowAreaMgr.cpp and Item.c followed once MathInline.h stopped
  including game/types/Vec3f.h (ShadowAreaMgr has a Vec3f class of its
  own); CarBodyDamage.cpp, RaceContext.cpp, WarpDashMgr.cpp and MathLib.c
  had been getting Vec3f through it and now include it themselves.
- Not done: Terrain.c (its copy names the 0.5 and 3.0 doubles by label,
  the shared one differs). Not tried: MathLib.c (lane 3), car.cpp (lane 1),
  clEnemyThink.cpp and clEnemyRunInterface.cpp (lane 1); in those the
  root is often part of a larger helper with a reference result.
- Reference counters that stay (tried 17:36Z, all same size, registers
  differ): ThinkBoxCreate.cpp FrameUpdatePairs, FrameFindRank and
  UpdateRecords with a counter of their own; UpdateRecords written out
  in clEnemyThinkBoxVSsvr::Update with the function's `i` (with `record`
  or a new local, with `position.z` or a copy of it); EnmyFaceEffect.cpp
  TransformQuads and DrawQuads with local counters.
- `const int &` parameters that stay (17:40Z): FlowCardCheck.cpp
  SetCharaGroupFrame, SetCharaGroup and ClearPage by value change the
  size of .text (each alone and all three). clLineManager.cpp
  LoadFileData(..., unsigned long &size) written out in LoadFileTable has
  the same size but another object.
- HomingMarker.cpp: `PulsePhase(float sample, float &out)` was not needed.
  Pulse computing on its own parameter, and the lock-on case on its own
  local (`float t = WrapFloat(...); if (t >= 5.0f) t = ...`), give the same
  object. Forms that return the value from a second helper differ by 10
  to 19 bytes.

## Shapes with no mark: `self = this`, helper inlines, comments that name registers (12-24 17:05Z, fable thread)

- **`T *self = this;` at the top of a member function** (106 in 29 files,
  left from the time the functions were free functions taking `self`):
  84 functions in 26 units were rewritten to use `this`, one function at
  a time, each kept only when the object did not change. All 84 went; not
  one of them needed the copy. The 22 left are in clCSSceneAttract.cpp,
  NamCamFlow.cpp and DbgMenu.cpp (other lanes).
- **Comparing objects of `-sym on` units:** leave `.line`, `.debug` and
  their relocation sections (`.rela.line`, `.rela.debug`) out. Removing one
  source line changes them and nothing else; my first run reported all 23
  functions of clEzMenu.cpp and 12 of clMnBackTask.cpp as changed for that
  reason alone.
- **clMslDisp::Update** was the one place where a comment said the copy of
  `this` was needed for the registers. It is not: the two coordinates read
  into locals before the call (`float px = x; float py = y;
  c.Show(px, py, 1.0f);`) give the target, the copy adds nothing. Passing
  the members straight to the inline is 4 bytes off.
- **clCGameDN's `JD_mul(a, b)`** had a comment saying it kept two squares
  from fusing into an fmadds. Nothing fuses either way; the helper only
  moves x * x and z * z between f1 and f2. It now carries a fakematch mark
  with the forms tried. A comment that explains a helper by an effect is
  worth one compile without the helper.
- **Once-used one-line helper inlines** (`static inline T f(args) { return
  expr; }` called in one place, 48 in src/game outside other lanes' files):
  each was written out at its call and compiled. 16 give the same object;
  9 were taken (ViewerMul, FlagHeight, BootRefresh_InitialCount,
  RoleRankLog, FKColor, GetRankLog, TitleTracker, indexed_value,
  GetPlayerCharacter), 7 left because their twins in the same file do
  change the object (AngleCos beside AngleSin in clMrrDisp2, QuatW beside
  QuatX/Y/Z and IsSpecialMovementMode in KartMovement, GetChild/GetParent
  beside DNext in DListUtil). The 32 that change the object are mostly
  getters of a global used as a call argument (`GetChara()`, `TA_cup()`),
  the dynamic_cast helpers of HudManager and by-value wrappers; those are
  plausible original inlines.
- **ClRomTable_PurgeAll** was one helper taking `int &count, int &i` with
  a `goto` out of its inner search. A find inline that returns the entry
  (indexing the table, `return &g_clRomTable[j]`), a remove inline that
  calls it and a plain counting loop give the same object. With a walking
  `entry` pointer in the find, or a walking `e` in the outer loop, it is
  one instruction longer: the indexed form was the one.
- **PCBCheck's `for (n < 1) CopyHostSnapshot(g_snaps[0], n + 1)`** is a
  shift of a two-entry history: `for (int n = 0; n < 1; n++)
  memcpy(g_snaps[n], g_snaps[n + 1], sizeof(g_snaps[n]));`. Without the
  loop (`memcpy(g_snaps[0], g_snaps[1], ...)`) the function is two
  instructions shorter, so the one-iteration loop is real.
- **Did not go, now marked:** clButtonLamp's two gotos (a plain if/else
  on a byte, adding a bit to one of two `unsigned char` masks, is compiled
  as two tests).
- **Did not go, not marked** (a helper with a reference result is not a
  trick by itself): ThinkBoxCreate's `Decrement(int timer, int &result)`;
  returning the value instead, in five forms, makes the unit 16 bytes
  shorter.
- **Item.c's `goto null_item`** (two drop functions returning the null
  pointer they were given): the body inside `if (item != 0) { ... }`
  followed by `return (int)item;` is the same object, and so is the body
  with no return at all after the block (what the original probably had).
  `return 0;` in either place is two instructions longer. The explicit
  return was kept so that the host build has a defined value.
- **clRBShootingStar::Update, measured, not changed** (392 lines): plain
  indexed loops (`p = &o->matrices[i]`, `updateParticle(&o->particles[k])`)
  are 13 lines off, all registers: the target sets the matrix loop's
  counter and byte offset with two `li` (ours `li` and `mr`), so the byte
  offset is a variable of its own there, while the particle loop is the
  other way round. The helper as it is but with the counter and offset as
  its own locals instead of reference parameters: 2 lines. The loop
  written into Update: 116. A find-free-particle inline that returns the
  pointer is worse than the one with a reference result (64 against 51).
- **After removing a helper, a local or a literal, the unit's `@N` keys are
  stale even though main.dol still matches.** Three tools, in this order,
  on the changed units: `python3 -I tools/fix_at_keys.py UNIT...`, then
  `python3 -I tools/data_key_check.py --write UNIT...` (rebuild, repeat
  until `fixable 0`; baseline `misplaced 7`), then `python3 -I
  tools/extab_renumber.py --write UNIT...`, and a clean build. This batch
  left 20 units stale (12 of them only in their extab keys, which
  data_key_check does not show); clCSOrgKartModel from the batch before
  was stale on main for one landing.
- **Still to look at with the same lens:** helpers that take scalar
  references used as loop counters or results (`grep -rnE "^static inline
  [A-Za-z_0-9 \*]+\([^)]*(int|float|short|char|long) *&[a-z]" src/game`,
  41 in 18 files): FrameUpdatePairs, FrameFindRank and UpdateRecords in
  ThinkBoxCreate, TransformQuads and DrawQuads in EnmyFaceEffect,
  updateMatrices in clRBShootingStar, TA_makeDigits in
  clCSSceneAccoladeTA, ReadCoinPulse in acLib. The `const T &` ones
  (Interpolate, ClearPage, PickCol) read like template leftovers and were
  left alone.
- To find more: `grep -rnE "keeps? .*(register|r[0-9]+|f[0-9]+)" src/game`
  and the `fakematch:` marks written without a parenthesis (the count of
  `fakematch (` misses them).

## Pragmas with no mark: four that plain code or a unit flag replaces (12-24 16:35Z, fable thread)

A look at every `#pragma` in src/game that has no fakematch mark above it.

- **`optimize_for_size on` around clCSOrgKartModel's constructor.** Only
  the last loop needed it: `const int *id = animIds; for (i...; id++, i++)
  anims[i] = new clNormal3D(cd->anims[*id], 0);` swaps the registers of
  the id pointer and the strength-reduced index. Indexed plainly
  (`cd->anims[animIds[i]]`) the compiler makes both itself and gives the
  target. A hand-walked pointer beside a counter is worth undoing before
  reaching for a pragma.
- **`fp_contract off` before clFlow::Update.** One statement needed it:
  `y = 210.0f + 1.8f * (float)frame;` becomes an fmadds. Written as
  `y = 1.8f * (float)frame; scale = 0.01f * (float)frame;` and the
  constants added at the two stores (`sprite->y = 210.0f + y;`), nothing is
  fused: a product that sits in a local across another statement is not
  contracted with a later add. `y = ...; y += 210.0f;` and adding in a
  second assignment to the same local both still differ (registers).
- **`dont_inline on` around one small function (clInputJAMMA::ClearBuffers,
  clPCGrass.cpp's Float_Abs).** Both units match with the unit flag
  `-inline noauto` and no pragma, which is what docs/matching_rules.md
  already says for a target that calls an earlier-defined function. Check
  the unit flag before keeping a `dont_inline` pair.
- **`exceptions off` around a leaf function with C linkage**
  (EffectState_HasContent): not needed, such a function gets no exception
  table entry. A C++ member leaf does get one (clAdjustment::Select in
  LampTester.cpp, 8 bytes of extab and 12 of extabindex more without the
  pragma), so that one stays.
- **Two whole-file settings, measured per function.** BootDispatcher.cpp's
  `opt_propagation off`: without it only the function BootDispatcher
  changes (1601 lines for 1594), the other 30 are the same. clRecDisp.cpp's
  `optimization_level 3`: without it one pair of instructions in the
  constructor swaps (`lfs f3, 0xc(r3)` before `li r4, 7`, the y of the
  second panel position and the frame count of `slide->Set`), nothing else
  in the 18 functions. Tried without the pragma: the position helper as a
  struct assignment, as member assignments in both orders, through locals
  (8 to 18 bytes off, the first call changes too); at the call a local for
  the panel, the frame count or the counter (the same 4 bytes), a reference
  or a row pointer for the position (the function shrinks). Both settings
  stay.
- **tools/prune_pragmas.py, report mode, over the 76 files with pragmas**
  (about 90 seconds with `--jobs 4`): 38 files have lines that change
  nothing. `--write` is not to be taken as it comes: it removed a
  `#pragma pop` and left its `push` in three files, and in six it moved a
  `pop` up to the first closing brace after the `push`. Kept by hand:
  unmatched pushes (ClStream.cpp four, mapobject.cpp, Sprite.cpp two), a
  `cplusplus reset` / `on` pair, a repeated `exceptions on`, an
  `exceptions reset` and an empty `use_lmw_stmw off` scope. Not touched:
  the card and menu files of lane 2, car.cpp, DbgMenu.cpp,
  CardCreate_Page.cpp (the report lists 1 to 7 removable lines in each),
  and the files where the tool only wanted to move a `pop` (CoinSystem.c,
  ItemAlias.c, LampTester.cpp, Metrics.cpp, clMnYesNoWindow.cpp,
  DListUtil.c): there the scope probably closes nothing that matters and
  the pair can go as a whole, by hand.

## The order of class tables at the end of a unit (clEzMenu, 12-24 15:50Z, fable thread)

SOLVED 12-27 20:10Z: clEzMenu's table is 0x18 long. The three words behind it
that were declared as pure slots are the dropped clCounterInterface table,
which mwld fills with zeros in place, so the order MWCC gives was right all
along and tools/data_order.json is gone. What follows is kept for its
measurements.

UPDATE 12-25 17:30Z: the unit is built with `-inline deferred` and its source
runs the other way round (constructor first, the PMF table's functions
last). With that, extab, .rodata, .sdata, .sdata2 and .data come out in the
target's order by themselves, `virtual void Destroy() { delete this; }` in
the class included. One thing is left in tools/data_order.json: the dropped
clCounterInterface table, which the target has behind clIntCounter's. The
measurements below were made without `deferred`; the rules hold, the "does
not fit yet" part is answered except for that table. Checking the direction
first is the lesson: a destructor in front of its constructor, last states
in front of first ones.

clMnPopup, same day (still 3 names in data_order.json). The unit is already
deferred and reversed. The target pops Coin, clMnPopup, clMnTaskManager and
only then (if at all) the clYTaskManager<> table; MWCC pushes that weak
table while clMnPopupManager_Load is generated, so it is popped before
clMnPopup. Popping writes the class's own name before its bases' names,
which is the target's Manager, template order. No change from: the template
destructor out of class (plain, inline, or only declared), ~clMnTaskManager
implicit or inline in the class (before or after Update), no constructor
written out. In the compiler source (CDecl.c) a template instance always gets
a weak table; an explicit specialization does not (untested). The 4 bytes in
front of the clMnTaskManager name fit a dropped object whose size is 4 mod
8: the linker closes such a gap only in steps of 8.

clEzMenu.cpp lost its stand-ins (types/clIntCounter801F.h with a keyed
`~clIntCounter` and a `Holder801F2724` class renamed to std::auto_ptr's
destructor). It now has the counters' destructors inline like every other
unit, and a constructor the linker dropped, defined after `~clEzMenu`.
The data order (tools/data_order.json) is still moved; this is what was
measured about it (GC/2.6, no `-inline deferred`, `-sym on -RTTI on`).

12-27: with `-inline deferred` the tables come out right when the dropped
constructor builds the counter (`fade = std::auto_ptr<clIntCounter>(new
clIntCounter)`) and is generated before `~clEzMenu`: it refers to the
clSceneInterface, clCounterInterface and clIntCounter tables in that order.
But then `~clEzMenu` is the last function generated and `__sinit` lands behind
it; the image has it in a header's section. Whatever was generated last is a
second dropped function nothing else shows, so the entry stays. An inline
`~clEzMenu` in the header does not help (its table pulls it in first), nor does
an Init method in place of the constructor (clSceneInterface's table comes
first then).

How the compiler orders things, each checked by a scratch compile:

- Tables are written at the end of the unit from a stack: the class whose
  table was referred to last (in generated code) comes first. A probe
  function at the top of the file that constructs a clIntCounter moved the
  counters' tables behind clEzMenu's. The order of the class definitions,
  which virtual is the key function, and whether an inline destructor is
  defined inside or after the class make no difference. An inline
  constructor nobody calls refers to nothing.
- Popping a class writes its name, then for each base that has no record
  yet the base's name and record, then its own record, base list and
  table. So `.rodata` shows the pop order with the derived name first, and
  a base name in front of its derived class means the base was popped
  earlier (docs/notes/rtti_classes.md, "RTTI name order").
- An inline function that is called or named by an exception table is
  generated right after the function that first asks for it, and under
  `-sym on` its .text section is created then; an inline destructor that
  is only ever expanded comes at the end. The extab entries follow the
  same order. This is what places the constructor: the target has
  ~clIntCounter, then std::auto_ptr<clIntCounter>'s destructor, behind
  ~clEzMenu in .text and in extab. ~clEzMenu expands auto_ptr's
  destructor inline (it asks only for ~clIntCounter), nothing else in the
  unit refers to the out-of-line one, and a constructor of the class does
  (it must destroy `fade` if construction fails). Defined before
  ~clEzMenu the constructor pulls both destructors in front of the menu
  methods' extab entries (measured with an empty body, `fade(new
  clIntCounter)` and `fade.reset(new clIntCounter)`); defined after it,
  .text, extab and the section order are the target's.
- The unit's `...data.0` anchor is renamed to `clEzMenu_data_804E4C28` in
  the json, so `readelf -s | grep '\.\.\.data'` on the built object
  does not show it. The anchor rule of 14:31Z stands; the paragraph in
  the next section that doubts it was written before I saw the rename.

What does not fit yet. The target's class data is

| Section | Order |
|---|---|
| .data | clEzMenu's base list and table, clIntCounter's base list and table, 0x30 zero bytes |
| .sdata | records of clSceneInterface, clEzMenu, clCounterInterface, clIntCounter |
| .rodata | names clEzMenu, clSceneInterface, clCounterInterface, clIntCounter |

- With the constructor last, the stack gives clCounterInterface,
  clIntCounter, clSceneInterface, clEzMenu (the reverse groups).
- With a constructor as the unit's first function the stack gives all
  three sections right except one thing: clCounterInterface's dropped
  table stands between clEzMenu's table and clIntCounter's base list
  (popped before clIntCounter, which is what puts its name first), and
  mwld zero-fills it in place, 0xC bytes too early. And the destructors
  are then generated too early (above).
- `fade(new clIntCounter)` with clIntCounter's constructor inline gives
  the target's .data exactly, and the names clIntCounter,
  clCounterInterface (one pair swapped).
- So the target needs clCounterInterface's record before clIntCounter's
  while its table comes after (or is removed by the linker, which it
  does only behind a dead object), and nothing before ~clEzMenu may ask
  for a destructor. A fifth class would leave a name (KartAlertPanel's
  dropped classes do), and there are exactly four.
- Tried after landing (15:58Z): clCounterInterface's destructor declared
  `inline virtual` in the class with the body right after the class, at
  the end of the file, and just before the constructor. The table order
  does not change in any of the three.
- The same shape is open in clFlowGpPlease.cpp (its dynamic_cast probes):
  there the names are clFlowGpPlease, clFlowProcess, clMenuNode,
  clItemInfoNode. In both units the main class and its base come
  derived first, as a pop writes them, and then the base of the helper
  classes stands alone in front of the first helper class (clMenuNode
  before clItemInfoNode, clCounterInterface before clIntCounter) although
  its table is not written at that place. So in both originals something
  makes the helper base's record after the main class is popped and
  before the first helper class is. The only thing found that makes a
  record without a table is a parsed dynamic_cast or typeid, and that
  allocates the name at parse time, in front of everything (which is why
  clFlowGpPlease needs three probes). Whoever finds a construct that does
  it between two pops solves both units.

## Zero words in front of a unit can belong to the unit before it (12-24 15:12Z, fable thread)

NamCamFlow.cpp carried a FAKEMATCH array of nine zero words at 0x804E529C.
They were never its own. The 0x30 zero bytes between clEzMenu's last live
table and g_namCamTexCoords (0x804E5290..0x804E52C0) are three things:

| Address | Size | What |
|---|---|---|
| 0x804E5290 | 0xC | clEzMenu.cpp's weak `__vt__18clCounterInterface`, zero-filled (was already there) |
| 0x804E529C | 0x18 | clEzMenu.cpp's weak `__vt__16clSceneInterface`, zero-filled |
| 0x804E52B4 | 0xC | padding: NamCamFlow's .data is 32-aligned |

- clEzMenu.cpp now defines CLSCENEINTERFACE_WEAK_TABLE (the class has no
  key function, as NamCamFlow_private.h already had it). The hint was in
  .rodata all along: the unit carried the type name "clSceneInterface"
  between "clEzMenu" and "clCounterInterface", so it had the class's RTTI
  but our source gave it no table.
- NamCamFlow's two GX vertex arrays (g_namCamTexCoords, g_namCamQuadPos,
  GXSetArray in NamCamImage::Draw) are `__attribute__((aligned(32)))`,
  like KartItemRender's image. Its .data starts at 0x804E52C0, the zero
  array, its symbol and the unit's `#align4` key are gone.
- Lesson for the counting: 0x24 zero bytes looked like "three 12-byte
  tables" and sent three experiments after NamCamFlow's own weak tables.
  Split a zero run by the neighbour's alignment first (0x804E52C0 is a
  multiple of 32), then read the type names in the *previous* unit's
  .rodata for a class with RTTI and no table.
- CORRECTED 15:50Z: clEzMenu.o does have the anchor (renamed in the
  json), so the rule of 14:31Z below holds for it. The rest of this
  bullet was written without knowing that: clEzMenu.o
  has no `...data.0` symbol and no section-relative .data relocations,
  and both weak duplicates at the end of its .data stay as zero words in
  our link (`"#preserve_comment"` on or off makes no difference, tested on
  KartAlertPanel 14:50Z). What the seven units have in common instead:
  where the tables are removed (KartAlertPanel, clMnYesNoWindow,
  HitMessageOverlay, NamCamFlow) each weak duplicate stands behind an
  object that nothing refers to (the base list of a class whose table
  the link drops); where they stay as zeros, the object before them is
  live. Working model, not proven: the linker zero-fills a weak duplicate
  in place, and removing a dead object takes the weak duplicates that
  follow it along, up to the next live symbol.
- Tried before the answer (15:08Z), for the record: the two arrays as
  function-local statics of NamCamImage::Draw. Draw differs in 13 of 261
  instructions and the arrays still come first in .data.
- After adding a class with RTTI to a unit, the `@N` names behind it
  shift; `fix_at_keys.py --rank` reported "@1271 has 0 objects" and left
  three keys (two type names, one base list) for the hand:
  read `readelf -s` of the new object against the target's order.

## A literal that comes too early in the pool: an unread object the linker dropped (12-24, fable thread)

- clEzTop.cpp: "BATTLE" stands in .sdata2 right behind "REVERSE", far
  ahead of kEzGameModeNames, the only table that uses it. The source had
  a named `static const char kEzBattle[]` placed there and the table
  pointing at it. Literals are pooled, so the plain reading is an object
  between the two tables that used "BATTLE" first and that nothing reads.
- An unreferenced global in .sdata is taken out by the linker and the gap
  closes (.sdata is not reached through an anchor). So
  `const char *kEzBattleName = "BATTLE";` between the tables, with the
  plain literal back in kEzGameModeNames, gives the target image: the
  object file has four bytes more of .sdata and the link drops them.
- The mark stays, as an assumed object (its name and type are guesses),
  but the tables are now written the natural way. Use this before
  rewiring a table to a named string.

## Two never-called stand-ins the new lenses do not remove (12-24, fable thread)

- csSceneCoinMilage.cpp, CoinMilage_FadeInUnlinked (its 0.0, 1.0, 1/30
  open the pool). Update starts a fade with the same three values, so the
  stand-in was tried as an ordinary helper called from there: the unit is
  `-inline deferred,noauto`, the call stays a `bl`, and the text is 32
  bytes short. The ordinary-function lens needs `auto`; check the unit's
  flags first.
- clFlowGpPlease.cpp, the three dynamic_cast probes (they put the name
  "nsMenuUtil::clMenuNode" in front of "nsFlowGpPlease::clItemInfoNode").
  Tried with clMenuNode's weak table in the unit (MENUNODE_WEAK_TABLE, as
  in clFlowBtPlease) and no probes: the first two names come out right
  without their probes, but the weak tables are written in the order
  clItemInfoNode, clFilterNode, clMenuNode, and a class's name is made
  with its own table, the base's name right behind it. Moving
  ~clMenuNode's definition to the end of the file (it is then generated
  second) and giving Update and Draw in-class bodies change neither
  order. The target needs clMenuNode's type data made before
  clItemInfoNode's; what does that without a cast is not found.


- clFlowItem.cpp + ItemSelectChoiceInit.cpp (shared g_itemGridIds): one
  file. The second unit was RefillChoice's constructor alone, with no
  data, right behind clFlowItem's text; clFlowItem.cpp is `-inline
  deferred`, so the constructor is the file's FIRST definition, in front
  of RefillChoice::Update. The join failed the first build by 0x60 bytes:
  the small unit's json block renamed its weak `__dt__11TextManagerFv` to
  TextManager_Dtor, and without that line in the joined unit's block the
  linker kept a second copy of the destructor. Carry the function renames
  of the removed unit's block over before running fix_at_keys.
- clEnemyParam.cpp + EnemyParamAux.c (the getter returns
  kAIKartSpeedScales of clEnemyParam's .rodata): two files. The pool does
  not decide (clEnemyParam's has no 60.0, EnemyParamAux's only that), but
  .sbss does: g_tableVariant at 0x806D18B8 is four bytes, g_enemyParamAux
  stands at 0x806D18C0, and one file would have put it at 0x806D18BC. A
  four-byte hole in .sbss between two units' objects is the end padding
  of the first unit.


- clFlowBtPlease.cpp had 0x78 bytes behind its .data (three base lists,
  each followed by five zero words, then six zero words) and three class
  names behind its .rodata, kept as two force_active autodata files.
- A class whose virtual functions are all declared `inline` has no key
  function, so every unit that builds one writes a weak table, a base
  list, a record and the name. For every copy but the first the linker
  zero-fills the table where it stands, keeps the base list and the name,
  and drops the record when it is among the last objects of .sdata. Our
  mwld does all of that too (it was believed to remove the tables).
- The bodies need not be visible: an `inline virtual` declared and never
  defined in the unit still makes the table weak. Whether the bodies were
  seen shows in the float pool: clFilterNode::Draw's 640, 480 and 255 are
  not in clFlowBtPlease's pool, so that file never saw the body.
- Five zero words with no base list in front are a class with no base:
  here nsMenuUtil::clMenuNode with Update and Draw inline
  (MENUNODE_WEAK_TABLE). A zero word after it is the section's padding.
- Trying it costs one scratch compile: the object's .data and .rodata
  grow by exactly the leftover's size and nothing else moves
  (compare section sizes of the two objects, then run the full build).
- clKPChara.cpp, same hour: the six zero words behind its tables are the
  weak table of its base clMapEffectParts (record, 0, four virtuals, no
  base list), with CLMAPEFFECTPARTS_WEAK_TABLE. Count the words: a table
  is two words plus one per virtual function.
- KartAlertPanel.cpp: two class names behind .rodata and nothing in
  .data. With CLCOUNTERS_INLINE_DTORS the unit writes clCounterInterface's
  and clFloatCounter's weak tables, base list and destructors; here the
  linker removes all of them (they are the last objects of .data, with no
  kept object behind them) and only the names stay. The json keys move:
  run fix_at_keys and extab_renumber.
- data_803F776C (0x14 zero bytes behind CarBodyDamage.cpp's tables) was
  not a table at all: the next unit, KartItemRender.cpp, holds a GX
  texture image, which is 32-byte aligned; that makes the unit's .data
  start on a 32-byte boundary (0x803F7780) and the linker pads. With
  `__attribute__((aligned(32)))` on g_kartItemFlashImage the autodata
  file and the unit's entry in DATA_ALIGN4_TUS (configure.py) both go.
  Before reading zero bytes between two units as an object, look at the
  next unit's start address and at what it holds.
- When the linker zero-fills a dropped weak table and when it removes it
  (12-24 14:31Z): it depends on the object, not on the table. An object
  whose code addresses .data through the section anchor has a local
  symbol `...data.0` (`readelf -s unit.o | grep '\.\.\.data'`); the
  linker then leaves that object's .data as it is, and a dropped weak
  duplicate becomes zero words in place. Without the anchor the linker
  takes unreferenced objects out and closes the gaps. Checked on seven
  units: clFlowBtPlease, clKPChara, clEzTop have the anchor and keep zero
  words; KartAlertPanel, clMnYesNoWindow, HitMessageOverlay and NamCamFlow
  have none and lose the tables. The compiler uses the anchor when a
  table or object is already written at the time the function that
  refers to it is generated (the -inline deferred class action before the
  constructor, TaMode_FrameUpdate.cpp's header comment).
- SOLVED 15:12Z: the nine words are clEzMenu's weak clSceneInterface
  table plus alignment padding, see "Zero words in front of a unit can
  belong to the unit before it" above. The reading below was wrong.
- NamCamFlow.cpp's nine zero words (FAKEMATCH array) read with this: the
  target's .data there is 0x114 bytes, exactly the three zero tables, the
  two arrays, and the tables and base lists the unit keeps, in one run.
  If the nine words are zero-filled tables, the original object had the
  anchor and nothing else in .data: no clEzNamCamDebug table, no
  clSceneInterface copy, no base lists for the counters, and the three
  counter tables written ahead of g_namCamTexCoords. Our object has
  0x190 bytes and no anchor, and the linker removes the difference. The
  other reading is an ordinary zero-initialised object of 36 bytes that
  the original link kept. Tried 12-24 14:12Z: the counters'
  destructors declared inline and never defined; the tables were removed
  all the same. Tried 14:33Z: the nine words as the first member of one
  struct with the two arrays (the linker keeps a whole object): Draw then
  loads the struct's address once and reaches both arrays from it, where
  the target has one `lis` per array, so they are separate objects. Open:
  what the nine words are, and why the original link kept them.


src/game/autodata/sdata_806CF3C0.c held 35 tuning values of eight item
units, each object read by one unit and the objects of a unit contiguous
and in link order. They did not have to wait for those units to be merged
into their files: the definitions went into the eight sources (in place of
the `extern` lines, same order as the addresses), each unit got a
`.sdata start end` line, and the first clean build matched.

- An object of size 8 at the end of a unit's run with a second word of 0
  (`float x[2] = { 2.0f, 0.0f }`) is a 4-byte scalar plus the padding to the
  next unit's 8-aligned .sdata: define the scalar and set `size:0x4` in
  symbols.txt.
- `extern const float` declarations of such values (written to make loads
  hoist) were not needed here; the plain definitions gave the same code.
- sdata_806CF2F8.c went the same way an hour later (DrawEffectSpriteFx,
  DrawEffectCoinFx, DbgMenu).
- sdata_806CF198.c (TaMode_FrameUpdate.cpp) held two scalars and two RTTI
  records. The unit compiled those records all along; the json sent them
  away with `extern:` keys. With the scalars defined in the file, a
  `.sdata` line in splits.txt and the keys turned to `global:`, the
  compiler's own records take the place. An `extern:` key on an
  `__RTTI__` name in tools/extab_user_renames.json is the sign.
- sdata_806D09C8.c (g_pendingEnding, read by PlayerData.cpp and
  KartChoiceFinish.cpp) belonged to neither reader. Its address lies
  between BattleContinueScene.cpp's and ItemBanner.cpp's .sdata, and the
  one unit between them in link order is RoundResult.cpp, which had no
  .sdata: the definition is there. When readers disagree, the address
  names the file. No shared .sdata file is left in autodata.
- sdata_806CFEF0.c showed a join instead: twelve table counts, ten read by
  clEnemyParam.cpp and, between them, one each by PathRule.c and
  AI_GetHitCooldown.c. A file writes its .sdata in definition order, so
  objects of other units inside a unit's run mean one file. The two units
  (text and extab right in front of clEnemyParam's, no data of their own)
  are the head of clEnemyParam.cpp, and each count is
  `int g_xCount = sizeof(table) / sizeof(table[0]);` behind its table.
- Who reads what: grep each symbol of the range in build/GNLJ82/asm (the
  table in docs/notes/autodata_users.md gives the counts only).

## Joining a C file to the one that reads its table: define the const table before its first use (12-24, fable thread)

ItemHitRegistry.c (text right in front of Item.c's, no data of its own,
searches Item.c's `g_itemHitKinds`) is the head of Item.c. Pasted in front
as it was, the table moved from .rodata to .data (576 bytes): a C `const`
object that code reads through an `extern` declaration before the
definition is seen is written as ordinary data. With the constant tables
defined in front of the registry's functions, in their .rodata order
(speed curves, the homing probe initialisers, the three `static const Vec`,
the kind table), every section came out as the target's at the first
build.

Test before joining neighbours: the 34 item units 0x800E8818..0x8010BEE0
all repeat pool values with their neighbour (0.0, 1.0, 0.05, ...), so none
of them shares a file with the next (a file has each literal once).

## Literals out of order inside one function: a helper that is an ordinary function defined later (12-24, fable thread)

A function's float literals (and strings) are numbered when the compiler
generates that function, and under `-inline deferred` that is in reverse
source order. Two cases look the same in the caller's code and differ in
the pool:

- a `static inline` helper has no turn of its own; its literals are
  numbered inside the caller, wherever it is defined (also at the end of
  the file);
- an ordinary function (no `inline`) that `-inline auto` expands has its
  own turn, at its place in the file. Global and unreferenced, its copy is
  dropped by the linker (a static one would be kept).

So when a pool has a group of values in a place that no linked function
explains, look for the piece of a linked function that uses exactly that
group in that order, and make it an ordinary function defined where the
group has to be numbered: after every function whose literals follow it.
clFlowCourse.cpp: the pool opened with 640, 1, 0, 255 (the remote cursor
loop of Update, now `UpdateRemoteIcons`, defined last in the file) and had
1/60, -1 between AdvanceRow's and Update's literals (the decision
countdown, now `TickDecision`, defined right behind Update). Update's code
did not change by one byte, and the guessed stand-in
`FlowCourse_DroppedRoutine` went.

clEzTop.cpp, same reading: `backward = player->GetBrake() >= 0.5f` stood
three times in Update and the 0.5 had to come ahead of Draw's ">>" (Draw is
generated first). A named `const float` defined between the two functions
held the slot; `bool EzBrakePressed(InputPlayer *)` defined at the end of
the file does it without a named object. Code written out several times in
one function is a hint of such a helper.

clFlowGpPlease.cpp, a pool that was blocked on "255 before 640 and 480 in
clFilterNode::Draw" after twenty forms of Draw: the alpha conversion
`(unsigned char)(255.0f * value)` as an ordinary function
(`FilterAlpha`, defined behind Draw in FlowGpPleaseNodes.h) gives the order
with Draw's code unchanged, and tools/own_pool.py then took the whole pool
(OWN_POOL_PADOK=1 plus `"#preserve_comment": "1"`). Before trying forms of
the function itself, try this.

CardPrintFlow.cpp is the same in a unit without `-inline deferred`
(functions are generated in source order there, so the helper stands in
front): the target has 1.0 ahead of DrawError's 640, 480, 320, 240, and
`void ShowFullSize(ResCtrl &, float x, float y)` defined before DrawError
gives it. A `static inline` helper in the same place does not (measured:
640, 480, 320, 240, 1.0).

Fast check: compile the file without the stand-in and print the object's
.sdata2 as floats beside the target's (ten lines of Python over the ELF
section); the values that moved name the helper.

In a unit built with `-inline deferred,noauto` an ordinary helper is not
expanded (its calls stay `bl`). `#pragma push` / `#pragma auto_inline on`
around the helper's definition alone makes its callers expand it, and the
helper keeps its own turn at its place in the file (lane 2, 12-24:
CardCreate_Page's CardRwStatus_Draw, the status line ten card pages print,
and csSceneCoinMilage's CoinMilage_FadeIn replaced two uncalled stand-ins
that only held their literals; `inline` instead numbers the literals in
each caller, and both units fail without noauto). The pragma is marked
fakematch (pragma); it is still better than a function nothing calls.

## A stand-in that prints the whole pool: remove it, compile, read the few strings that move (12-24, fable thread)

clMiyazaki.cpp had an uncalled `PrintPool` that named all 86 strings of the
unit in pool order. Without it the unit's .rodata was already right up to
four strings, and each of the four named its own cause:

- two menu titles ("Stream player", "FX player : %s") came out where the
  menu callback is generated, the target has them between the strings of
  two later handlers. A string is numbered where its function is generated,
  also when every call of that function is inlined: the titles belong to
  static functions defined next to those handlers (CreateNumberMenu takes
  no argument, OpenFxPlayer holds the effect list's code). The callback's
  code did not change, except that locals moved into the helper keep their
  order of declaration (id before menu, or two registers swap).
- two type names at the very end ("clMenuInput", "clSceneInterface") with
  no table in the unit: weak tables the linker dropped (it keeps another
  unit's copy), whose names stay because .rodata is one block. The unit
  uses the headers' inline destructors (no CLMENUINPUT_DTOR_DEFINED /
  TESINGLETON_DTOR_SPECIALIZED) and the scene interface without a key
  function (CLSCENEINTERFACE_WEAK_TABLE).

clMnYesNoWindow.cpp, same day: without `PrintPoolStrings` only three type
names were missing ("clFloatCounter", "clCounterInterface", "clIntCounter");
`#define CLCOUNTERS_INLINE_DTORS` ahead of the includes (the unit
constructs the counters, so with inline destructors it emits their weak
tables) gave the whole .rodata.

clLineManager.cpp, the model of these stand-ins (`PrintLines`, a guessed
body): its two strings are SetupLines's. SetupLines was declared `inline`,
so its strings were numbered inside the constructor. As an ordinary member
defined last it is generated first (strings at the front of the pool), every
call is still inlined by `-inline auto`, and the linker drops the copy
nobody calls. An uncalled function with the same strings as an inline one
in the same file is this case: drop the `inline`.

LavaSplash.cpp: the four trailing strings are two files and two type names
of classes nothing creates. Written as those classes (out-of-line
constructor that loads the file, out-of-line destructor as key function,
defined ahead of clLavaSplash's functions) the pool is the target's, with
no print function; the declaration order of the two classes makes no
difference, the order of their constructors does. The mark stays there
because the members are guesses.

Method, ten minutes: copy the source without the stand-in, compile it
(/tmp scratch), compare the two objects' .rodata string by string. Strings
that only moved point at a helper defined elsewhere in the file; strings
that are missing and stand 4-aligned at the end are type names of weak
tables. `tools/fix_at_keys.py --rank HEAD~1 <src>` afterwards, the
numbering of every literal shifts.

## A type-info name ahead of the unit's strings means -inline deferred, source reversed (12-24, fable thread)

Scene3D.c matched without `-inline deferred`, functions in .text order, and
needed an uncalled `clCamera::PrintTypeName() { DebugPrintf("clCamera"); }`
to put the class name at 0x802E96C4, ahead of the strings of the first
functions (the compiler by itself wrote the name last). The original is the
same file under `-inline deferred` with its functions in the reverse order
(constructor first, CObj_UpdatePerspParam last):

- at the end of a deferred file the table of the class queued last is
  written first, and its type-info name with it, so the name lands right
  behind the parse-time objects (here the zero vector) and ahead of every
  function's strings;
- the functions are then generated last-defined first, which gives the
  .text order and the string order of the target at once.

Checks that cost a minute before reordering anything: compile the file as it
is with `-inline deferred` added and the stand-in removed
(/tmp-style scratch, see tools/own_pool.py's compile helper). If every
function keeps its size, .rodata is [objects][class name][strings in exact
reverse function order] and .text is the mirror image, the reversed source
will match. The unit then needed `"#preserve_comment": "1"` (its pool has
doubles and the block has a `global:` rename).

Other units with an uncalled function that only places strings ("Uncalled
function that only places strings or literals" in docs/open_work.md's mark
table) are the candidates for the same reading.

## C units with joint names in .rodata were built with read-only strings (12-24, fable thread)

Item.c, ItemObject_Tick.c and ItemObject_Teresa.c read joint names and
small tables as `base + offset` off an autodata object (rodata_8032D9C8),
and have no other string literal. They are C units built with `-rostr`:
each owns the part of that .rodata that starts with its copy of
speed_curves.h (Item.c 0x8032D9C8, ItemObject_Tick.c 0x8032E060) or with
its one name (ItemObject_Teresa.c 0x8032E630).

- Not one file: the units' .sdata2 pools repeat values (0.0174533, 1.0, 180
  ... in Item, ShellPile, Tick and Teresa), and one file pools a value once.
  Repeated pool values across neighbours are the quick test against a join;
  all nine units between ItemHitRegistry.c and ItemObject_Teresa.c compile to
  the same code under Item.c's flags, which by itself proves nothing.
- Order inside a C unit's .rodata here: the header table, the file's const
  objects, then the string literals in source order. Named `static const`
  objects defined ahead of their function reproduce it and are loaded
  through the section base when a function has enough references
  (GabyouItem_BuildOrUpdateAttachTransform: two vectors and a name).
- Two objects loaded by their own addresses in one function are not named
  objects of the file (those share one base, also when they are global or
  defined behind the function): they are local initialisers. In
  Item_HomingScanAndSteer they are copied inside a loop into locals whose
  stack order is the reverse of the objects' order; initialised
  declarations inside the loop put the locals at the bottom of the frame
  (locals are laid out downwards in order of appearance, inlined ones
  last). An inline helper that fills both (`ItemHoming_GetProbeTables`,
  ASSUMED) gives the code, the frame and the object order.
- The unit's `.data` is unchanged by `-rostr` when it has no other literal:
  check that before adding the flag.

## A unit that reads its strings off another unit's first object is the tail of that file (12-24, fable thread)

ContinueScene.cpp and ContinueSceneTick.cpp read three texts as
`lbl_803EFEA0 + 0x768 / 0x984 / 0x998`, and 0x803EFEA0 was the start of an
autodata file two units in front of them, with SceneRoleRender.cpp's .rodata
in between. The base of such reads is the start of the file's own .rodata, so
everything from there to the last string is one file: SceneRoleRender.cpp
(the scene clRsContinue00), ContinueSceneDraw.cpp, ContinueSceneTick.cpp and
ContinueScene.cpp are imamura/RsContinue00.cpp, now `game/ContinueScene.cpp`.

- Source order is the reverse of .text (-inline deferred): CoinCounter, the
  task (constructor .. Confirm, Update, Draw), then the scene (constructor,
  destructor, Create, Destroy, Update, Draw). Every function compiled the
  same on the first try; the three pieces had been matched under three
  different flag sets (GC/1.3.2 without deferred for Update and Draw).
- What had blocked the join on 12-04, "the jump table of Update lies in
  front of the task's table, a deferred file puts it behind": true for a
  file with one class. At the end of the file MWCC writes the table of the
  class queued last, then generates every function, then the tables queued
  earlier. With the scene in the file its table (key function read last) is
  the one written first, the jump table comes with Update, and the task's
  table follows. A jump table between two tables in .data is this picture.
- .rodata needs nothing by hand: speed_curves.h, a zero vector,
  shared_param_table.h and popup_tables.h in CardCreditFlow.cpp's order,
  g_continueCreditFormats behind them (its two texts are written when the
  initialiser is read), then the literals. "Please insert" at +0x768 is the
  popup table's text, reused by the literal in CoinCounter::Draw.
- .sdata2: the popup tables' six short texts, then the file's literals in
  generation order. The constants only the weak ChoicePanel functions use
  sit between them in the object and the linker drops them.
- Three post-processing entries went away with the join (data alignment of
  ContinueScene and ContinueSceneTick, .rodata alignment of
  SceneRoleRender): units that need their alignment pinned are a hint that
  the boundary is inside a file.
- tools/postprocess_sdata2.py exported a literal of a discarded weak
  function as `g_continueTimerStart`: the raw offset of its load matched a
  load of that .sbss variable in the target object. Owned names are now
  taken only when symbols.txt places them in .sdata2.
- `extab_padding` holds one fill per gap of the unit's extab, in order: the
  joined unit has three (`b"\xC7\x02" * 3`).
- For the json block of a joined unit: keep the function renames and the
  `__RTTI__` renames, drop every `@N` line (cross-unit `extern:` names are
  not needed inside one unit) and run `tools/extab_renumber.py --write`.

## Strings read as base + offset are the unit's own literals (12-24, fable thread)

DbgMenu.cpp read 28 strings as `STR(0x574)` off `g_tplTestStageNames`,
the first object of an autodata .rodata file. The compiler addresses every
string of a unit from the start of the unit's .rodata, so a base register
loaded with the address of "somebody's" table and used only with large
offsets says that the table is the start of this unit's .rodata and
everything up to the largest offset belongs to the unit. Written as
literals (the text comes from the image at base + offset), with the two
tables in front as what they are (ten strings nothing reads, a local
`JointTable t = { ... }` initialiser), the compiled .rodata was the
target's byte for byte up to the class names. Check with
`objcopy -O binary -j .rodata` against the image before touching splits.
One class name in the image without a class (clHidaka_test99) is what is
left of a class the linker dropped.

## A table at the end of a deferred unit puts its strings ahead of the functions' (12-24, fable thread)

DbgMenu.cpp (`-inline deferred -rostr`): the scene list
`{ constructor, "00:Spr Viewer" }, ...` needs the fourteen constructors, so
it stands behind them at the end of the file, yet its labels sit in front
of every string the unit's functions use (.rodata 0x8032CF94, ahead of
0x8032D04C) and its one short label "10:---" opens the unit's .sdata2. That
is the general rule at work: an initialiser's strings are written when it
is parsed, a function's when it is generated, and a deferred unit generates
nothing until the whole file is parsed. After such a move the `@N` keys
shift: `tools/fix_at_keys.py --rank HEAD <src>`, then
`tools/extab_renumber.py --write <src>` (reorder_extab.py fails with a
KeyError until then).

## Short strings that only a table points at: write them in the table (12-24, fable thread)

`tools/own_pool.py` looks for pool entries that code reads, so a `-rostr`
unit whose table initialisers point at strings of up to 7 characters
("no code reads it") is refused. Write the strings into the initialisers
by hand and run `tools/own_pool_manual.py game/<unit> LO HI`: the short
strings land in .sdata2 in the order the table names them first
(ItemClassTable.c, 34 names; ItemModelTables.c, 3).

## Integer constants read from .sdata2 are another file's objects (12-24, fable thread)

Measured with clButtonLamp.cpp's flags: an integer or char constant the
file itself defines never gives the target's `lbz r0, sym@sda21`. Defined
ahead of the use (plain, `static`, a class member, an array read with a
constant index, also through an inline that takes the index) the value is
folded into the instruction; declared `extern const` and defined behind the
use, the object goes to .sdata, not .sdata2 (floats and doubles do land in
.sdata2 that way, Sci2Card.cpp). `extern const unsigned char name = 4;`
with no earlier declaration is a .sdata2 object. So the reader saw only a
declaration and another file defines the constant: for the lamp bits
clAdjustment.cpp (the lamp test screen), whose .text is the only one linked
between the pool's neighbours besides the reader's. The two bytes are padded
to 8 on both sides, which already said "an object file of its own".
clCGameKP's pool ended with the ints 1 and 2 and a 0.7 that only
CGameCoin_ProcessInput reads, far behind that function's other literals
(1.0 and 3.0 sit near the front): the same case with a float along. No
code is linked between clCGameKP.cpp and clCGameMR.cpp, so the three are a
data-only unit, CoinInputConst.cpp; a unit without .text does not show up
when you look for the units between two pools, think of one when the block
is 8-aligned on both sides. With the three gone
`OWN_POOL_PADOK=1 OWN_POOL_EXTEND=1 tools/own_pool.py game/clCGameKP.cpp`
passed (the rename entry needs `"#preserve_comment": "1"` for the pad in
front of the double).
The same reading for pointers: CardPrintFlow.cpp copies eight `const
char *const` at start-up (a static initialiser, so it did not see their
values); they are defined in CardSetupFlowDraw.cpp, which also defines the
tables they point at. (`tools/own_pool_manual.py` with
`OWN_POOL_DROP_WEAK=1` compared the relocated words at the wrong place
then; fixed the same day.)
In C a function's float literals are numbered before its int to float
conversion constants (per function, in source order of the functions);
DisplayContext.c's pool has the two conversion constants first, so a
function ahead of its first one made them (docs/open_work.md).

## A pool numbered in two passes, and four more measurements (12-24, fable thread)

Measured with NamCamFlow's flags (`-inline deferred,auto -rostr`), small
test files:

- A `float` local initialised with a literal and converted afterwards
  (`float left = 100.75f; ... (int)left - width`) keeps the load and the
  run-time conversion; the literal written in the cast folds. The value is
  numbered where the function is generated, in statement order.
- A string literal under `-rostr`, a file-scope `const float`, a
  function-local `static const float` and the int to float conversion
  constant are numbered when their function is generated, not when it is
  parsed. Only aggregates (arrays, structs, local initialisers) and
  function-local statics of inline functions are written at parse time.
- A literal bound to a `const float &` or `const unsigned int &` parameter
  of an inline function gets a temporary in .sdata, at parse time, and is
  read from there (`lfs f1, @N@sda21`). It never lands in .sdata2.
- Functions defined in a class body that are emitted (virtual ones) are
  generated ahead of the other functions, in source order.
- `tools/own_pool.py` takes `OWN_POOL_RUN=0x...` for a unit whose object
  reads more than one run (NamCamFlow also reads 0x806DA84C..0x806DA85C).

NamCamFlow's pool shows two passes over the functions, both from the last
to the first: first 640, 480, 320, 240, 1.0, 160, 144, 0.0, the conversion
constant, 0.75, the string, 1.25, then the capture rectangle and everything
else. Per function the first pass takes only some of the constants (the
conversion constant belongs to the unit's first function and sits in the
middle), so it is not the functions of the image: code generated ahead of
clEzNamCam2::Update, which under `-inline deferred` means defined behind
it, and removed by the linker. A pool whose head repeats the order of the
functions with the common screen constants, followed by a second run with
the special ones, is this case; the row in docs/open_work.md has the
values. Left alone, like DrawEffectKartFx: it needs functions nobody has.

## Two points whose constants come left to right were built as locals (12-24, fable thread)

clCGameMR's goal line: `new GoalSegment(MkVec(a...), MkVec(b...))` matched
the code but pooled b's constants first, because struct arguments of a
constructor are evaluated right to left. The target has a's first, builds
both points behind the allocation's null check (so inside the constructor)
and copies each once. That is a constructor taking the six coordinates
that fills two local points in order and passes them on by value:

    GoalSegment(float ax, float ay, float az, float bx, float by, float bz) {
        GVec a; GVec b;
        a.x = ax; ... b.z = bz;
        Set(a, b);
    }

Same code, the target's pool order, and the unit owns 0x806D7300..18.
Scalar arguments are evaluated left to right, so when the order of
literals says "left to right" and the code says "inside the callee", look
for a callee that takes the scalars.

## A pool run with its own 0.0 is another unit (12-24, fable thread)

One object file pools each float value once. clCpop.cpp's pool was owned
from 0x806DAED8, and the run in front of it (0, 16, 24, 0.5, 1.0 and four
zero bytes) was read only by the six TextRow functions at the head of the
unit's .text, while the owned part has 1.0 and 0.0 again. Two copies of a
value and a pad to 8 in between are two objects: TextRow.cpp is a unit of
its own, and written with literals its pool is exactly the run (the pad is
the next object's 8-byte alignment). The pieces had been merged on
12-04 because their pool "group" touched clCpop's. Before giving a blocked
pool up as "literal order", check whether a value of the run comes again
in the owned part, and whether the readers of the run are a block of
functions at one end of the unit. A new unit needs its own block in
tools/extab_user_renames.json (the operator new/delete and MSL renames of
the unit it came from, and its extab keys) and `extab_padding=b""` on its
configure.py line, or the renames are not applied and the link fails.

## Reading the source order from where the objects of two sections sit (12-24, fable thread)

BiribiriLand.cpp (not `-inline deferred`: functions are generated as they
are parsed). Its pool has the RTTI name "clCGame" first (8 bytes, so
.sdata2), ahead of the constant Draw reads, while .rodata has
BiribiriLand_UpdateObstacles' two `Vec x = {0, 0, 0}` initialisers ahead of
the longer class names, and the code order is Draw, Update,
UpdateObstacles. Each kind of object is written at a different moment:

- a local aggregate initialiser when its function is parsed;
- the type records and class names when a `dynamic_cast` is parsed (or when
  the first function that needs the table is generated);
- a float literal when the function that reads it is generated;
- the code of an inline function that is too large to expand right behind
  its first user (docs/thread_tips.md, the 512 estimate).

So the source had UpdateObstacles first (parsed, not generated: an inline
function, as the obstacles' other helpers are), then the dynamic_cast, then
Draw and Update, and UpdateObstacles' copy came out behind Update. Written
that way the unit owns its whole pool 0x806D7318..0x806D7378 and
sdata2_806D7320.c is gone. When the order of one section cannot be had by
moving functions, put the objects of every section of the unit on one time
line with the rules above before concluding that a function is missing.

## A pool constant no function order explains (12-24, fable thread)

Measured on small files with a unit's flags (the method: compile a ten-line
file with the unit's command line and dump .sdata2):

- A literal gets its place in .sdata2 when the instruction that loads it is
  selected: function by function in generation order (reverse source order
  under `-inline deferred`), and inside a function in evaluation order.
  Scalar arguments come left to right. Struct arguments (by value, or
  temporaries bound to references) come right to left when the callee is a
  constructor or takes them by value, and left to right for a free inline
  function taking references. A local that holds a literal and is
  propagated is numbered at its use; a `const` local likewise; int to
  float conversion constants come where the conversion is.
- An `inline` function contributes nothing until a user is generated. A
  `static` or global function that nothing references is still generated:
  its literals stay in the pool and the linker removes its code. A weak
  inline virtual that another unit's copy replaces behaves the same, but it
  comes with the class's table and leaves the class name in the unit's
  strings.
- A local aggregate initialiser of 8 bytes or less (`int j[2] = {2, 3}`,
  `float a[2] = {...}`) is an object of its own in .sdata2, written when
  the function is parsed, so ahead of every literal; a literal of the same
  value does not share it.
- With `-sym on` each source file gets a .text section of its own in the
  object: the main file's first, then each included file's in the order of
  inclusion, whatever the order of generation. Literals and exception
  tables still follow the order of generation. So a function defined in a
  file included at the top is generated first and placed behind the main
  file's functions (C units too; checked on Tachometer.c). Check the
  exception table order before using this: it must agree.
- In C a file-scope `const float k = 0.5f;` is an object in .sdata2 at the
  place of its definition (ahead of the literals of the functions behind
  it), but a use that can see the value reads a fresh literal instead, so
  the pool gets the value twice. A const aggregate is not folded, but only
  its first member is read with a direct load; the others go through
  `li rN, sym@sda21`.
- So when a unit's pool has a constant ahead of the place its only user
  would put it (Tachometer: RenderDigits' six constants ahead of
  UpdateDisplaySpeed's; clFlowGpPlease: 255 ahead of 640 and 480 in
  clFilterNode::Draw; DrawEffectKartFx: eight constants ahead of those of
  the last function of the file), and no order of the functions in the
  image gives it,
  a function that is not in the image was generated there. Look first for a
  weak copy that fits (clSpriteNode::Draw multiplies by 255.0f and is
  generated right ahead of clFilterNode::Draw: pool exact, code unchanged,
  but the unit would gain the "nsMenuUtil::clSpriteNode" string it does not
  have). If none fits, the function was dead-stripped and its body would be
  a guess: leave the pool in autodata and write the finding in the
  docs/open_work.md row.

## A pragma or a mark may be standing in for a literal (12-24, fable thread)

- KartPhysics_GroundedMovement (clEnemyRunInterface.cpp) had `#pragma
  opt_common_subs off` and a register allocation mark on its first waypoint
  read. Both were there because one constant, the 45 degree bend limit, was
  read through `extern const float lbl_806DA4FC`. Two reads of an extern
  label are a memory load, which common subexpression elimination merges
  into one register; two uses of a literal are loaded where they are used,
  as the target does. Turning elimination off un-merged the label, and the
  rest of the function then had to be bent to what elimination would have
  done by itself (a hand-computed byte offset to share `path + index * 16`).
  With `45.0f` written in the source the function matches with default
  settings and plain code.
- So before working on a mark or an optimizer pragma in a function, look for
  `lbl_806Dxxxx` float labels in it and try the values as literals first.
  A literal needs no pool ownership: tools/postprocess_sdata2.py renames a
  unit's anonymous `@N` .sdata2 objects to the shared pool's labels by
  value, so `45.0f` links to lbl_806DA4FC as it is. (A value that the pool
  holds twice is the case to check.) The `@N` extab keys of the unit do go
  stale, since each literal takes a number: `python3 -I tools/fix_at_keys.py
  --rank HEAD <src>` and `tools/extab_renumber.py --write <src>`.
- What plain code needed once elimination was on, all found by compiling the
  function without the pragma and looking at each place the target computes
  a value twice:
  - `K * old` multiplied out again after two loops: the operand was read
    from the member again in between (`old = self->angularVelocity;` a
    second time). The load itself is still shared, the product is not,
    because the local was assigned again. An inline function called twice
    does not do it (both expansions are merged), nor does swapping the
    operands.
  - `(max - min) / 45.0f * (45.0f - angle) + min` in an inline gave the
    right instructions with two float registers exchanged; a local for the
    quotient (`float range = (max - min) / 45.0f; return range * (45.0f -
    angle) + min;`) fixes the fmadds operand order.
  - `start.set(path[index].x, path[index].y, path[index].z)` written out at
    the call; through an inline taking `path` and `index`, or through a
    pointer or reference to `path[index]`, the product and one of the
    aggregate's initial words exchange r10 and r12.
- Values that the target loads in front of a loop, in an order no set of
  locals gives: write them inside the loop and let the compiler move them.
  RRPathFollower::Update (RivalRun.cpp) loads `pos->x`, 0.0f, `pos->z`,
  150.0f before its loop, into f28..f31 in that order. Four locals assigned
  in that order needed the two constants read through labels (as literals
  they are numbered first and loaded last). With `pos->x`, `0.0f`,
  `pos->z` and `150.0f` written where the loop uses them, the hoisted
  temporaries come out in the target's order and registers.
- Whether a member read moves out of a loop that calls a function depends
  on the pointer's type: through a pointer to const (`const RRVec3 *pos`)
  it moves, through a plain pointer it is read again on every pass.
  clItemboxCheck::FindWithinRadiusXZ had the same four loads (x, 0.0f, z,
  250000.0f in f28..f31) and locals that could only be ordered with label
  reads; with the parameter declared `const Vec *pos` and everything
  written in the loop it matches, which also says what the original
  signature was. The "x, 0.0f, z, limit" order in front of a loop is the
  sign to look for.
- The whole unit then took its pool (0x806DA428..0x806DA54C, 68 reads, the
  autodata file is gone). Every function's code is the target's with the
  labels as literals, no pragma, and two more plain forms: `if (savedStep)`
  instead of `savedStep != 0.0f` (the literal goes to the left of fcmpu
  otherwise) and `float g = Tuned(x)` for the seven tuned globals.
- The pool's order named a function that the source did not have. The
  target has 1.0f and then the doubles 0.5 and 3.0 between PickRunChance's
  60.0f and PhysicsState_RenewLine's 100000.0f, and neither function reads
  them. Literals are numbered as functions are generated, under `-inline
  deferred` from the end of the file to its start, so a function defined
  between those two reads 60.0f, 1.0f, 0.5, 3.0 in that order: that is the
  step along the heading (`speed / 60 / 60 / 60; if (speed < 1.0f) ...;
  sqrt`), which the source had twice, as an inline of the grounded movement
  and written out in KartPhysics_UpdateSmoothing. One plain `static void
  TravelForward(self)` defined there and called from both gives the pool
  order and the same code in both callers (the deferred inliner expands a
  plain static). So when a pool has constants "too early", look for the
  code that reads them in that order: it is probably one function, defined
  at that place and expanded into its callers.
- Two things the tool run needed: `OWN_POOL_DROP_WEAK=1` (std::sqrtf's weak
  `_half` and `_three` sit at the front of the unit's .sdata2), and
  lbl_806DA548 in symbols.txt was 8 bytes (its second word is the pad in
  front of the next unit's pool), so the split "ended within a symbol"
  until its size was 4.

## Per-function setting pragmas that are really the unit's flag (12-24)

`#pragma push / use_lmw_stmw on / pop` around single functions was a
leftover of merging pieces built with different flags. In all 28 game units
that had it the whole file matches with `-use_lmw_stmw on` on the unit in
configure.py (functions that save few registers do not use stmw either
way), so the pragmas are gone; one function in ItemObject_Tick.c really
needs it off. The same holds for `#pragma exceptions on` where one pragma
covered the file (32 units); it does not where the pragma starts in the
middle of the file and functions ahead of it differ (BananaTriple,
BiribiriLand, CardPrinterChecker_States, MnPromptPair, RivalRun,
ShadowBillboard, ItemAliasSprite).

How to test one unit without a full build: write a copy with the pragma
lines removed and the setting as the first line, compile both with the
unit's command, and compare the two disassemblies with the `.file` line
left out. Equal text means the flag is equivalent; then move it to
configure.py and confirm with a clean build. Before touching a file the PC
port patches (`build/mkgp2-pc/port/patches/<path>.patch`), run
`git apply --check` on the patch: main.c's patch has the pragma line as
context, so that pragma stays.

When comparing functions of a candidate by name, a function whose symbol is
renamed by tools/extab_user_renames.json (NameEntry::Draw is
`NameEntry_Draw` in the target) is not found under its compiled name;
compare it as `Draw__9NameEntryFv` against `NameEntry_Draw`, or a real
difference goes unseen.

## A compare written the way the compiler folds it hides the natural form (12-24)

__OSInitAudioSystem had `if ((u32)(x) + 0x7FAC0000U != 0x4348) {}` with an
empty body in release builds and needed a statement with no effect
(`reg16 != 0x81800;`) to give reg16 its register. The source compare is
`if (((reg16 << 16) | __DSPRegs[3]) != 0x80544348) { assert }`: an int
expression against an unsigned constant, no cast. That matches with nothing
added. When a source line has the shape of the generated code (`x + K != C`
taken from a decompiler), write the constant back as `C - K` first.

## An enum-typed field read into an enum local keeps the load where it is written (12-24)

coin_wait.hpp CoinWait_TickChoice had `#pragma opt_propagation off` so
that `int dir = in->dir;` stayed a local and its load came before the
panel's. With the field typed as an enum (`InputStep dir;` in InputState)
and `InputStep dir = in->dir;` the local stays without any pragma: an
enum-typed local is not propagated, also when it is a plain copy of a
memory read (a `const int` local is folded there, see below). The
`(unsigned char)` cast on the button test went with it: `in->Decided()`
gives the same code once the pragma is gone.
When a change like this renumbers the compiler's `@N` names in the unit,
main.dol differs by a few literals left in .sdata2 although every function
matches: run the key repair (`tools/extab_renumber.py`, top of this file's
"Key repair" notes) before concluding the form is wrong.

## A const local is not replaced by the value it copies (12-24)

`T *p = obj.get();` (an inline accessor's result) leaves no trace of `p`:
the optimizer uses the accessor's temporary, which is numbered after every
local of the function and so is coloured before them (it takes the higher
saved register). `T *const p = obj.get();` keeps `p` as the value, with a
local's low number. clMnCardT0::Start: five `FlowSceneList *const seq =
self->seq.get();` give list r29 / mode r30 as in the image; the plain
local, `self->seq->Add(...)`, a reference and a split declaration all give
r30 / r29. A cast of the accessor's result to its own type did the same
and was the hand form there. Try `const` on the local before any cast,
`volatile` or pragma when a register pair is swapped between a local and a
value fetched through an inline.

Scheduler ranks seen in traces (pre-RA tiebreak, lower first): MR 0, STW 1,
ADDI / OR 2, LWZ 3, LI 4. A plain copy `a = b` between two locals is
therefore issued before address computations and constants of the same
block whatever the statement order.

## Saved registers handed out by cost: count the merged copies (12-24)

This is the rule behind several "only this pragma gives the register order"
marks (texp TExp2TevDesc, the result scene's panel layout, probably the
`optimization_level` and `opt_lifetimes` ones).

docs/mwcc_internals.md, colouring: simplify pushes every node whose
remaining degree is below the number of free registers; if nodes are left
over it computes spill costs and pushes the cheapest (cost / degree) first.
Nodes are coloured in reverse push order. Two facts make this visible:

- A node's remaining degree never drops for a neighbour that is a machine
  register (11 or 12 of them: r0, r3..r12, sometimes r1) or a COALESCED
  node (a copy the allocator merged; such nodes are never pushed). So a
  long-lived value (this, a parameter, a pointer kept across the function)
  is "stuck" as soon as machine neighbours + merged-copy neighbours reach
  the register count: 28 when r31 is not free, else 29. In practice: 17
  merged copies in the function.
- Not stuck: the long-lived values are coloured highest number first, cost
  is never computed (`cost=0` in the trace). Stuck: they are coloured most
  expensive first (most uses), so `this` or the busiest pointer takes r31.

`python3 -I tools/helpers/coalesced_degree.py UNIT FN SRC|- VREG...` prints,
for each long-lived value, its machine neighbours (below 32) plus its
coalesced neighbours (flags bit 4 in `mwtrace.py --only IGNODE`). texp with the pragma: 11 +
17 = 28, cost order; natural: 11 + 0. Result scene Update: hand form 12 +
18 = 30, natural SetRect form 12 + 16 = 28, one merged copy short.

What makes a merged copy without changing one instruction:
- `x = f();` kept in a temporary and passed on later (`mr r3, rX` merged
  away): one per call result that is not consumed at once;
- in an expanded inline, a same-type copy of a parameter: `u32 r = v;`
  with `u32 v` stays a copy for the allocator; with `u8 v` it is a
  conversion and the optimizer folds it. TEUndef with a u32 parameter gives
  TExp2TevDesc 17 copies and the target's registers with no pragma;
- `opt_propagation off` keeps every such copy, which is why that pragma
  "works" in these places.

So for a mark of this kind: get the count for the pragma build and the
natural build, and look for the helper whose parameter type or local would
supply the missing copies.

## A copy the target keeps (`mr rSaved, rVolatile`): both sides are the function's own locals (12-24)

`tools/mwtrace.py UNIT FN --only COALESCE` prints every register copy and
why it was or was not merged: `merge`, `interfere`, `same`, or `named`.
`named` means both sides are locals of the function being compiled (their
numbers are below `first_temp`), and such a copy is never merged. The
parameters and locals of an expanded inline are temporaries, so a copy
between them, or from one of them into a caller's local, disappears.

So when the target has a plain copy that an inline helper form loses
(Sci2Card_Tick case 3: `mr r30, r3` for `p = data`), the two values were
locals of the caller in the original: code written out in the function (or
a macro), not a call to an inline. Helpers that take references to the
caller's locals reproduce it for the same reason. The other direction
works too: a copy we have and the target does not is a sign that one side
was an inline's parameter.

## "Scaled index in the pointer's register, table address in a scratch": first use through the index (12-24)

amnet.c had four copies of one trace helper: two hand-shaped ones
(`i = (n & 7) * sizeof(T); i += (u32)table; t = (T*)i;`), one all-index
body, and one all-index body under `opt_dead_assignments off`. The target
shape in every expansion is `mulli rT, rI, size; add rT, rBase, rT`: the
product and the entry pointer are one node, the index is its own variable
and the table address is a later temporary. `t = &table[i]` alone gives
`addi rT, base; mulli rX; add rT, rT, rX` (the address goes into the
pointer first).

What gives the target without casts or pragmas, in all four places:

    NetTrace* t;
    u32 i = g_amNetTraceSeq & 7;
    g_amNetTrace[i].seq = g_amNetTraceSeq++;   /* first use: through the index */
    t = &g_amNetTrace[i];                       /* then the pointer */
    t->op = op; ...

The indexed store makes `i * size` a value of its own before the pointer
exists; the pointer then starts from it. An all-index body matches some
callers only, an all-pointer body none.

How it was found: tools/mwtrace.py showed that under the pragma the index
`i` kept a low (variable) number and the product one of its own, while the
plain build had turned `i` into a late temporary. Two more forms keep `i` a
variable and match the reset path alone: an enum-typed `i`, and `u32 i = n;
i %= 8;` (assigned twice). The same shape is marked in amcoin.c,
clCSSceneCourceAdj.cpp and TaPassword.cpp.

## An argument set up late, in the middle of straight code: a block ended there (12-24)

AmSrv_ReadMemBlock and AmSrv_WriteMemBlock (amsrv.c) carried
`opt_common_subs off`. In the target the `mr r3, r29` for the last call
sits after the seven byte-swapped stores and before the reply header, and
the pointer lives in r3 until then; our code had the `mr` right after the
previous call and the pointer in r4. `tools/mwtrace.py ... --only
SBLOCK,SSKIP,PCODE` showed why: with the pragma the straight-line code is
TWO blocks (the second starts in the middle of the header, between two
statements), and the scheduler can lift the argument copy only to the top
of its own block. The code generator starts a new block when the one it is
filling gets long; without common subexpressions the byte swap macro
generated enough code for that, with them it did not.

The fix was the macro, not a setting: amnet_priv.h writes BSWAP32 as
mask-then-shift (`((v) & 0xFF00u) << 8`), amsrv_private.h had
shift-then-mask (`((v) << 8) & 0xFF0000`). Same instructions for one use,
but more nodes; with the amnet form both handlers match as plain code
(seven assignments and REPLY), no pragma, and the rest of the unit is
unchanged.

Take away: when a pragma mark only moves an argument copy or a constant
load to a later point of straight-line code, look at the blocks in the
trace. An extra block means the original expression was bigger than ours;
look for the same macro or helper written differently in a sister file.
(acsocket_private.h and amsock.c still have the short form.)

## A constant that must stay a variable: an enum-typed local (12-24)

Third of the enum notes. In the two expanded copies of the default course
reset (clGame.c) the second rank row is written with a register holding 1,
and that register is a variable of the expanded function: it is coloured
with the function's locals, before the row cursor. An `int` local set to 1,
or the literal, is propagated; the constant then lives in a later
temporary, and the cursor and the 1 trade registers (53 lines). The
fakematch kept the local with `opt_dead_assignments off`. An enum-typed
local (`RoundLength longRound; longRound = ROUND_LONG; ... p->b =
longRound;`) is not propagated and matches with no pragma. The same thing
replaces `opt_propagation off` in ItemWnd::ShowItem (csSceneCoinMilage.cpp;
a second pragma is still needed there).

In short, for the optimizer an enum value is opaque where an int is not:
no mask for `c ? A : B`, no folding of a test on it, no propagation of a
local holding it. A pragma mark that switches off propagation, dead
assignments or common subexpressions around one value is worth one try
with an enum type for that value.

Also from clGame's constructor: `lbz; extsb; subi; extsb` (sign extension
twice) is `signed char c = (signed char)field; ... (signed char)(c - 1)`
with the first cast written; without it the first extsb is dropped.

## Every saved register one off: one temporary too many (12-24)

Symptom: all instructions right, the saved registers permuted through the
whole function, and an `opt_common_subs off` pragma "fixes" it. In the
clCrsDisp destructor the target has `this` r30, cursor r29, counter r28,
hidden delete flag r27; without the pragma the flag came first (r30).

Read it from the colouring trace, also for a candidate outside the tree:

    python3 tools/mwtrace.py game/clCrsDisp __dt__9clCrsDispFv --only COLOR,VREG [--src /tmp/cand.cpp]

- A node with **28 or more neighbours** (`nb=` on its COLOR line, machine
  registers included; 28 = the registers that can be handed out when r31 is
  the frame pointer) is coloured before all others, lowest vreg first. The
  rest are coloured from the highest vreg down.
- `this` and the hidden flag live through the whole function, so they
  neighbour every other value. One temporary more or less moves one of them
  across the limit, and the whole order turns over. Here the flag had 27
  neighbours in the target form and 28 in the natural one.
- The extra node was a common-subexpression temporary (`TEMPNEW ...
  outer=` names the pass; `PCODE pre` shows its uses). `int cup = g_cupId;
  if (cup >= 9) cup -= 8;` is first rewritten to use `g_cupId` three times
  and then shares the load in a new temporary next to `cup`: two nodes.
  `int cup; if ((cup = g_cupId) >= 9) cup -= 8;` loads straight into `cup`:
  one node, the same instructions. CupIndex() in types/clCrsDisp.h is now
  written that way; all seven users still match.

So for a register-only difference: compare the `nb=` counts of the long-lived
nodes in the two traces first, find the node that exists in only one of
them, and see which statement makes it.

## A value in "the wrong" saved register: where its local is declared (12-24)

`opt_lifetimes off` marks usually stand for this. Symptom: without the
pragma one value lands in a different saved register and every instruction
is otherwise right; the fakematch source reuses an unrelated variable for it
(`px = ... + y`) so that, with lifetimes off, it keeps that variable's
register.

The register of a value that is born late does not depend on which
registers are free at that point. It depends on where its local is
**declared** among the other locals. Measured in `ItemPanel_Draw`
(clMrrDisp2.cpp), floats `x, y, scale` (f31 f30 f29), `px, py, size`
(f28 f27 f26), and a last pair computed at the very end:

| the y local is declared | it gets |
| --- | --- |
| right after `scale`, or before `px` | f30 (y's, which dies there) |
| between `px` and `py` | f28 (target) |
| between `py` and `size` | f27 |
| after `size`, or at the point of use | f26 |
| not at all (expression as argument) | f30 |

So try the declaration position before anything else: declare the locals
in one list near the top and move the late one through the list. Here
`float itemX, px, itemY, py, size;` matches with no pragma and no reused
variable. An expression temporary and a reassigned earlier variable never
reach the lower registers, which is why the reuse looked necessary.

## A pointer read twice with nothing stored between: two inline accessors (12-24)

clEnemyThink::Collide was held by `#pragma opt_common_subs off`. All the
pragma bought was one instruction: the target reads `driver->itemBus`
again for the store that follows two flag tests, with the driver pointer
itself still shared (`lwz r5, 0x304(r7)`). No store or call lies between
the two reads, so the natural `drv->itemBus` twice (or `driver.p->itemBus`
twice) shares the bus pointer too. What gives the target is the bus reached
through two inline functions, both times:

    static inline KartDriver *ThinkDriver(clEnemyThink *t) { return (KartDriver *)t->driver.p; }
    static inline ItemEffectBus *DriverItemBus(KartDriver *k) { return k->itemBus; }
    ... DriverItemBus(ThinkDriver(self))->mask ...
    DriverItemBus(ThinkDriver(self))->nextTarget = other;

One accessor is not enough (either one alone, or one doing both reads,
shares everything). Same "one round" behaviour as the loop note below: the
inner calls' results are merged, the outer reads were different expressions
when the compiler looked. Sign: a second-level pointer (`a->b->c`) whose
middle link is loaded again while the first link stays in its register, and
no store, call or volatile between. Worth trying on marks that keep a value
"live" or read it "a second time" through a volatile.

## Offsets not moved out of a loop: the base is assigned inside it (12-24)

clCSSceneCardBrowse::DrawTimeAttackData was held by `#pragma
opt_loop_invariants off`: with `bx = 80.0f + x; by = 238.0f + y;` in front
of the column loop the compiler moves every `by - 52.0f`, `15.0f + by` out
into saved float registers, and the target does not. The target does have
the two sums in front of the loop, though. Both are true when the sums are
written inside the loop:

    for (i = 0; i < 4; i++) {
        px = 60.0f + (120.0f * (float)i + (80.0f + x));
        by = 238.0f + y;
        ...                      /* by - 52.0f stays in the loop */

`238.0f + y` is invariant and is moved out; `by` itself is assigned in the
loop, so nothing computed from it is. One round only: what was moved is not
looked at again. Signs in the target: a sum of a parameter and a constant
in front of a loop, its uses plus or minus constants recomputed in every
pass, and the parameter's saved register reused for something else inside
the loop (x and y are dead there). The order of the two statements sets
the registers (px first: 0 lines; by first: 21 lines, x and y move).

## Two constants compared in registers: loops that run once (12-24)

RainScreen::Draw was held by `#pragma opt_propagation off` because
target loads two zeros and compares them (`li r0,0 ... li r4,0; cmpw r4,r0;
bne`). Those are two loop counters. The class has `dobjs[1]`, and the
source loops over the layers twice:

    for (int i = 0; i < 1; i++) {
        if (dobjs[i] != 0) {
            for (int j = 0; j < 1; j++) {
                if (j == i) HSD_DObjClearFlags(dobjs[j], 1);
                else HSD_DObjSetFlags(dobjs[j], 1);
            }
            ... position, scale, render ...
        }
    }

The loops are removed (one pass each), but the counters are not constants
to the propagator, so `j == i` stays a register compare. Signs: an array of
one element (or a count the constructor compares with `i < 1`), a compare
of two freshly loaded equal constants, a null test that skips more than the
statement it seems to guard. The order of the operands matters (`i == j`
swaps the compare), and so does writing the test in place: through an inline
taking `j != i` the function is one instruction longer.

The other "pragma" marks that say "the target does not come out without it"
are worth reading for the same thing before trying statement orders.

## One local reassigned, read through a reference: "all but the last copy differ" (12-24)

FlowPanel::SetPos and ::Open place three texts and three icons from
`base + offset[i]`. With `Helper(obj, FKOffset(x, y, pos[i]))` (a temporary
per call, helper taking the position by value) only the last call of each
run matched; the earlier ones computed and copied Y before X, or swapped the
two float registers, and were held by volatile reads (three marks). The form
that gives the target for every call is the one clFlowKart_SetupTextLayout
already had in its source:

    FKPosition p;                       /* one local for the whole function */
    p = FKOffset(x, y, g_flowKartPositions[1]);
    FKPlaceText(this->texts[0], p);     /* helper takes const FKPosition & */
    p = FKOffset(x, y, g_flowKartPositions[2]);
    ...

What did not work: a block-scoped `FKPosition p = ...` per call (by value or
by reference), the same local with by-value helpers (72 instructions
longer), a two-step loop over the first two texts, a constructor taking the
two sums, Y assigned before X in the offset helper. Sign to look for: a run
of the same inlined call in one block where the copy of a small struct
(lwz/stw pairs) is ordered differently in all but the last.

## A hand-written library function at the head of a unit may belong to the unit before it (12-24)

clCSSceneCardBrowse.cpp began with two C functions nobody in the unit called
(`CardBrowseList_Init`, `LGuard_dtor`), written at the end of the file so
that deferred generation put them first. They are template instances of the
unit in front, clCSSceneAttract.cpp, which uses `std::list<SprInst>` and
emits both itself (its copies were dropped at link time, as duplicates of the
hand-written ones). Moving the split boundary behind them (text, extab,
extabindex), deleting the copies, adding the two names to the attract
unit's entries in tools/text_order.json and tools/extab_order.json and
running `extab_renumber.py --write` on both units matched at once. Signs to
look for: a library-shaped function (list or vector code) at one end of a
unit that the unit never calls, a rename line for the same mangled name in
the neighbouring unit's block of tools/extab_user_renames.json, and the
neighbour's own library instances right next to it.

## The choice panel's vectors use at() (12-24)

`POPUP_SPR` / `POPUP_TXT` in `game/ChoicePanelInline.h` and
`game/resultscene_shared.h` are `(o)->sprites.at(i)` and `(o)->labels.at(i)`
now; the extern `PtrVec_At(void *, int)` stand-in is gone from both except
for one call, `RSDetail_GetLabel` in resultscene_shared.h, which is part of
the hand form already marked in `RSDetail_Layout`: with `labels.at()` there
clCSPartsGetTitle::Update swaps r29 / r30 (the input pointer against the
`new clTimerDisp` temporary; in the trace the two nodes change places in the
colouring order, 33 before 49 in the target). Eleven units include the
headers; the inline `vector<T*>::at` shifts their numbered objects, so their
keys were re-placed (`fix_at_keys.py --rank HEAD`, then
`extab_renumber.py --write`; three data keys of clFlowCard.cpp that `--rank`
left as `@9001xx` placeholders were set by hand from
`tools/data_key_check.py`'s FIX lines, because fix_at_keys skips a unit with
`extern:` keys). `PtrVec_At` stays the linked name of
`std::__vector_pod<unsigned long>::at` while game/types/PtrVec.h
(clCSSceneAccoladeTA_types.h) still calls it.

## After a header change, run host_check over all units (12-24)

`tools/host_check.py` without arguments looks only at the units whose source
changed. A header change reaches other units: the task list template landed
with 50/50 accepted and still broke `src/game/BtMode_RenderFrame.cpp`, which
gets the header through `game/HudManager.h` inside an `extern "C"` block
(clang: templates must have C++ linkage; MWCC accepts it). Run
`MKGP2PC=build/mkgp2-pc python3 -I tools/host_check.py --all` (about ten
seconds) whenever a header changed. The fix for that kind of failure is to
include the template header once before the `extern "C"` block.

## Triforce library: no unit-wide setting explains the scaled-index marks (12-22)

The scaled-index marks cluster in src/triforce (amnet, acsocket, amcoin,
amsrv), so a library-wide compiler or flag was the obvious suspect. Measured
on amnet.c with the natural `t = &g_amNetTrace[n & 7];` (baseline 24 lines of
label noise, natural form 48):

- compilers: GC/1.3.2 (the unit's), 2.0, 2.5, 2.6, 2.7 all 48; 1.3 636;
  1.3.2r 371; 1.0, 1.1, 1.2.5, 1.2.5n about 4170;
- flags on 1.3.2: `-proc 750`, `-fp fmadd`, `-opt speed`, `-opt
  nolifetimes`, `-opt nodeadcode` 48; `-O3`, `-opt level=3`, `-opt nodead`
  84; `-opt nostrength` 120; `-opt noloop` 239; `-opt nopropagation` 387;
  `-O4,s`, `-opt space` 653; `-opt nocse` 875; `-O2` 1429; `-opt
  nopeephole` 1667; `-proc 603/604/generic` 1200 to 2200; no scheduling
  2701.

So the cause is in the source of each function, not in how the library was
built.

## Fakematch retries by shape, 12-22: what did not move

- CardData_InitDefaults (LR loaded before r31/r30): `return;`, a one-pass
  loop, `do {} while (0)`, an empty `if`, a zero-pass loop, chained tail
  stores and a zero local all leave the 2-line difference.
- clFlowCard CoinWait_TickChoice: with `unsigned char press = in->held == 1;`
  the `(unsigned char)` cast is not needed, but the callee then has to take
  `unsigned char` too, and CardEntry_TickChoice / CardBuy_TickChoice /
  CardRead_TickCleaning need the `bool` parameter (they gain a `clrlwi`).
  The dir-before-panel load order stays wrong without `opt_propagation off`
  in six forms (inline wrapper, assignment in the argument, pointer local,
  `operator->()`, inline readers for held and dir).
- clFlowRound RoundTiles_SetState (done 12-23, see "Reading the source
  structure from the float pool"): solved in principle, see the message to
  lane 2: with literals, `offset = <literal>; if (...) offset = -offset;`
  gives the target's `lfs f0,C; fneg f31,f0` without `opt_common_subs off`.
  The named-extern form can not do it (the load is CSE'd), so the mark goes
  when the unit owns its float pool. Other marks on functions that still use
  named float constants may have the same cause; retry them after their pool
  is owned.
- WarpAutoRun_Init (`scheduling 601`): chained zero stores, a zero local and
  an inline three-float setter are all 8 lines off.
- TaPassword ShufflePacked (scaled index, same shape as amnet): an indexed
  `g_taPasswordSwaps[schedule][n][0]` loop, the plain row pointer and a
  `for` with the pointer in its init are all the same 10 lines off.
- KartMovement CarMovementInit ctor (`ppc_unroll_instructions_limit 88`):
  the constructor is `KartMovement_Init` in the target object, so compare
  under that name (a per-function diff by the mangled name silently skips
  it). Without the pragma the inner product loop is unrolled twice, not four
  times (434 lines against 493). Hoisting the row of `a` into four locals,
  one sum expression, and both together give 444 lines: still not the full
  expansion.
- ItemAliasSprite::Draw (`this` in r31): `DrawPrimarySprite(this)` before or
  after a `self` copy, `this->` everywhere, and the primary draw written out
  with Draw's own `color` are all the same register permutation (this r29,
  first colour r31). A parameter takes the lowest saved register here, so
  the receiver was a local of the original (an inlined loop over sprites is
  what the mark already models).
- NamCamFlow NamCam_TickCountdown (volatile reload of `timer`): decrement
  through an inline taking `int &` or `int *`, and post-decrement, are the
  same 90 lines off as the plain form.

## Unrolled checksum loops need no pragma (12-22)

`Card_VerifyChecksum` and `PlayerData_ReadCardVersion` carried
`#pragma ppc_unroll_factor_limit 1` / `opt_unroll_count 16` and a hand-split
16-byte loop. The plain `for (i = 0; i < 0x45; i++) sum += *p++;` already
gives the 16x unroll plus scalar remainder; the pragmas only fixed register
numbers. What fixes them naturally:

- a separate cursor `u8 *p;` assigned (`p = raw;`) in the statement right
  after the call that still uses `raw` (before the call, or inside the
  argument, gives other registers);
- the later signature loop indexed (`table[j] != value`) instead of walking
  an `expected` pointer.

When a pragma-marked loop differs only by a register swap, try a copy of the
pointer first.

## "Scaled index in the result register" fakematches: amnet, clCSSceneCourceAdj, amcoin (2026-12-22)

Three markers are one shape: the target computes `index * size` into the
register that becomes the element pointer and adds the table base from a
scratch (`addi r3, base; mulli r8, idx, 48; add r8, r3, r8`). Every pointer
form canonicalises to the other colouring (base in the result register).
Tried on amnet.c TracePacket, 24 lines off each time, all identical:
`&g_amNetTrace[n & 7]`, `(n & 7) + g_amNetTrace`, `n % 8`, `t = table; t +=
n & 7`, a named index local, the table inside a struct (`->e[n & 7]`), a
pointer to array of 8, and `(u8 *)table + (n & 7) * sizeof`. Indexing the
global directly in every statement (no pointer local) is 74 off. Only the
integer sum `i = idx * size; i += (u32)table` matches, so the original
probably did the arithmetic on integers itself (an offset kept as a number,
or a macro); nothing in the three units shows which.

- bitpack_init (src/util/bitpack.c), same day: six `self->schema[i]` loop
  forms (for/while, entry pointer local, a second counter `n` for the
  index) are all 24 lines off by register numbers only: the compiler's own
  induction variable takes r4, the dead `schema` parameter's register,
  while the target has the byte offset in r8 next to `bits` and `i`. A
  register above the parameters means a user variable set before the
  parameter stores, so the byte offset was a variable of the original; the
  marked form may simply be how it was written.

## Lane 1 naming pass, 12-22: renames table and header pitfalls

- `tools/extab_user_renames.json` still maps some real source names onto
  address labels (`"__dt__8WarpZoneFv": "dtor_800A9CC8"`, RTTI records,
  vtables, `tierTitles$423`). Putting the real name into symbols.txt and
  dropping the json line keeps main.dol identical in most cases. It did not
  for the CarBodyDamage RTTI records, `__vt__11clMenuInput` and
  `teSingleton<clCollPlayer>`'s vtable: with the real name, the link takes
  another unit's copy. Function-local statics take `scope:local`.
- Unnamed data in 0x800A0000..0x80140000 units is down to floats, strings,
  asserts and those vtables (about 200 names landed). Four units carry the
  `speed_curves.h` table as a global (`g_kartFxSpeedCurves`,
  `g_itemTickSpeedCurves`, `g_kartFootSpeedCurves`, `g_raceSceneSpeedCurves`)
  because their code reads later .rodata through it as a base; making those
  `sSpeedCurves` needs the real objects behind the base first.
- An inline member function added to a widely included header shifts the
  `@N` label numbers of every unit that parses it, even if never called, and
  main.dol changes (clCSSceneAccoladeTA.o via anon_8021BC44Private.h when
  `KeyGroup::HasCol` moved into a shared `KeyGroup.h`). Header-only type
  dedups need the same members in every copy, or a full rebuild
  (`rm -rf build/GNLJ82/src`) to catch this.
- The `*SpeedCurves` bases are local aggregate initializer templates:
  KartFx_DispatchGroupD_RingBurst copies 8 words from base+0x588 (a
  `float angles[8]` template of zeros) and, after the eight
  BuildOrientationFromYaw calls, `color[3] = {0.5, 1.0, 1.6}` and
  `order[8] = {1, 1}` from base+0x5A8. Writing those locals (C89: the second
  pair needs its own inner block) gives the template copies. Templates and
  file-scope objects land in .rodata in source order (functions too, under
  -inline deferred), so the objects after the templates move down to just
  before their functions. Landed in 0004ab0b4 (RingBurst, Slot5C, Slot60).
  BurstSpawner_30Frame still reads g_driftSparkColors[7..9] through the
  base: with `&g_driftSparkColors[7]` the compiler hoists the addresses
  instead of keeping the section anchor in r31.

Lane 1 pools (12-22): SpriteSlot, KartPreview and DbgMenu own their .sdata2.
- SpriteSlot: the header inline SpriteSlot_SetAnimFrame passes 1.0f before
  0.0f, the target pool has 0.0 first. The final `Object_SetField14_IfValid(...,
  0.0f)` became a plain `static` helper defined above the inline
  (SpriteSlotAnim.h), so its 0.0f is pooled first (see "Static helpers place
  their literals where they are defined").
- `x = x + 1.0f` loads the constant first; the target's `lfs x; lfs c` order is
  `x += 1.0f` (DbgMenu TplTest_UpdateCamera) or `t = x; t += 1.0f`
  (KartPreview Animate).
- DbgMenu DrawTexturedQuad: the target loads 0.0f and 1.0f once each for the
  four vertices; as literals the compiler reloads them per use. Two locals
  (`float zero = 0.0f; float one = 1.0f;`) give the target.
- Make such a fix while the labels are still externs, commit it locally (it
  need not match yet), then run own_pool: it refuses a dirty tree and does the
  `@N` key remap itself. `OWN_POOL_KEEP=1` leaves a failed rewrite to inspect.
- clCGameMR (not done): its pool has clCGameMRCoin::Draw's constants (0.0174,
  10, 2, 1.0, the int double) right after Draw's -180/-200 and Update's 5/360/70
  in the middle, while under `-inline deferred` they come out last. Same open
  question as FlowPanel's constructor constants.
- Item.c .rodata (not done): 0x8032D9C8..0x8032E060 holds the speed table,
  ItemHoming's two loop templates, two zero Vec templates that
  GabyouItem_BuildOrUpdateAttachTransform reads through the section anchor
  (base + 0x414/0x420), g_hitPropagateZero {0,5,0} (Item_PropagateHitToDriversInRadius),
  ItemHitRegistry's g_itemHitKinds, and "gabyou_motion_EX_center_joint"
  (Gabyou, base + 0x678). The Gabyou templates sit before the propagate one
  although propagate comes first in .text, and ItemHitRegistry (in front of
  Item.c) has a table in the middle. A test file (GC/2.6, -lang=c) shows the
  rules that rule out the easy layouts: templates go out in function order;
  a const object or a static that is declared (`extern`, or a tentative
  `static const V z;`) before its definition goes to .data, not .rodata; a
  plain string literal goes to .data without -rostr.

Lane 1 string literals (12-22): tools/str2lit.py turns string objects back
into literals (bytes from the DOL, Shift-JIS as UTF-8 text).
- clCGameKP: the 36 static char arrays were literals; with -rostr they land in
  .rodata in the order the functions use them. Anything placed "after the file
  names" (the assumed CheckCoinType, two clMenuInput names) moves behind the
  last function that names a file.
- clNameDisp: label tables of literals; the short ones go to .sdata2, so the
  unit's pool grows to cover them (autodata piece removed by hand). After the
  change mwld packed the literals 1-aligned (0x20 short) until the unit's
  rename entry got `"#preserve_comment": "1"`.
- RankLog: a "" shared with a table entry decides the .sdata variables' place;
  define them after the table so the literal is pooled there.

Lane 1 sweeps (12-22):
- RTTI: unnamed `.sdata` {name, bases} pairs are `__RTTI__<len><class>`, scope:local;
  their base lists and class-name strings are scope:local too. Check matched data per
  unit after renaming (report.json): clMiyazaki and SceneRoleTransitions/Render drop
  when their records get the name, so they keep lbl_.
- 10k `.rodata` strings that no file names are scope:local (compiler literals).
- tools/prune_pragmas.py with the default kinds can delete a trailing `#pragma pop`
  (object identical, stack left unbalanced) and once moved a pop out of its
  `#ifdef __MWERKS__`. Check push/pop counts per file after `--write`; rerun such
  files with `--kinds` minus push,pop.
- HudFlow's extab_order entry (Destroy generated first, placed last) is not fixed by
  making Destroy an inline virtual: that also moves it to the start of .text.

## Literals renumber the named @N keys too (lane 3, 12-23)

- A new string literal renumbers the unit's later `@N` objects. Besides the
  extab keys (tools/extab_renumber.py --write), tools/extab_user_renames.json
  can hold `"@N": "lbl_X"` and `"@N": "active:NAME"` keys for named objects.
  extab_renumber leaves those alone: a stale `active:` key stops the build
  ("active: symbols not found"), a stale plain key silently names the wrong
  object. Compile the unit by hand and match the keys to the objects by
  section offset (`objdump -t`). MapEffectFA's @1..@5 had already drifted
  before 12-23.
- When checking a change, delete build/GNLJ82/main.dol before ninja: a failed
  build leaves the old one, and its SHA still prints as a match.

## Lane 3 naming pass, 12-22: symbols.txt blobs and the DListUtil literals

- Many lane-3 units already name their tables in the source, but symbols.txt
  still had one `lbl_`/`*_rodata_*` entry covering a string plus the tables
  after it (dtk sized each label up to the next one). Splitting those entries
  into the objects the built .o defines (same names, sizes, local scope) keeps
  main.dol identical and gives the tables their names. Skip `.sdata2` pools,
  vtables and jumptables when doing this: their .o sizes do not tile the label.
- DListUtil (miyazakishare): turning the `DListUtil_rodata_80376F60` base-pointer reads into
  literals (`OSPanic("miyazakishare.cpp", 0x103, "Unknown DLCommand \n")`,
  `DebugPrintf("GX_VA_POS\n")`, the five zero `BoundsVec` initializers, the
  class-name strings in `AdjustColorMObj_InitClass`) matches every function
  (DObj_ExtendBounds needs the zero vector copied after the null check, in an
  inner block), but the pool order comes out templates, class names, panic
  strings, GX strings, while the DOL has the panic strings before the class
  names. Moving the index inlines, wrapping the class init in an inline, or
  making the class names static objects did not move them. WIP copy:
  /mnt/project-files/lane3/DListUtil_literals_wip.c.

## Shared-base tables still parked: clYokome and Terrain (lane 3, 2026-12-22)

- clYokome (.rodata 0x803C2840..0x803C2E4C, now autodata rodata_803C2840.c +
  clYokome.cpp with a data_order.json entry). Draw reads the job table and the
  three format strings through one `...rodata.0` base (`addi r31, r4, base@l`,
  then +0x4E0 / +0x568 / +0x57C / +0x590). Owning the range works part way:
  include speed_curves.h, define `static const JobEntry sYokomeJobs[14]` with
  plain literals, and write the formats as literals in Draw; MWCC then forms
  the base by itself. What is left is object order. In the .o, named objects
  (sSpeedCurves, the job strings, sYokomeJobs, the digit tables) always come
  first and @ literals (class names, Draw's formats) after them, whatever the
  source order: a global defined after Draw, a function-local static and a
  local const array all landed before the class names. The target has the
  digit tables AFTER Draw's formats (0x803C2DE8, 8-aligned), and Draw's
  offsets are immediates, so data_order.json cannot move them. Named char
  arrays for the formats put them before the class names instead (0x18 off).
  Needs: a way to get the two digit tables into the literal stream, or the
  class-name strings into the object stream.
- Terrain.c's zero segment (rodata_802E9828.c). The source keeps a non-const
  `static TerrainSegment` renamed onto the autodata object. `static const`
  moves the first `lwzu` ahead of the index load; a local initialiser copies
  with four `lwz` from `addi`. Neither matches.
## Fakematches at 0x801D0000 and up: natural forms retried after the type work (lane 1, 12-22)

Each mark below was put back to the form its `natural:` comment names (or the
`#else` branch), against the headers as of 3d35b0a15, and rebuilt; main.dol
differed every time, so every mark stays. One build each, with
`rm -f build/GNLJ82/main.dol && ninja` and the sha check.

- FlowPanel.c ShowPanelIcon / SetPanelIconPosition: plain `position.y` (both).
- clEnemyThink.cpp: all five `#ifdef __MWERKS__` blocks switched to the
  `#else` form one at a time (rear-point loop, left-point loop, the two OR
  row copies, the diagonal loop).
- ThinkBoxCreate.cpp: Pair with `Read_U32[kart]` and
  `EnemyParam_GetKartSpeedScales()[kart]` (one copy, then both copies);
  AI_SystemDtor with indexed loops, no `empty` local and propagation on.
- clEnemyRunInterface.cpp: groundedSetWaypoint `#else` (both ifdefs);
  SetScaledWallVector set-then-scale; the byte `switch` as `if (...) return 1`.
  apply_push `push = self->push` does not compile (PhysicsPlainVec vs Vec).
  The rival rayStart form cannot be tested by a plain edit: it renumbers the
  unit's function statics (`@1820 -> g_enemyAvoidAngle` then lands on the
  wrong object; at_label_remap reports 0 keys because the static is renamed
  by address, not by a renames key).
- NamCamFlow.cpp: both label positions read directly; `UiSE_TimeVoice(self->timer)`.
- clMnPopup.cpp MsgPopup_GetCurrent: plain read, `if (g_popupTasks)` first,
  ternary, result local, if/else. Target keeps `li -1; blr` and a separate
  `lwz; blr`.
- csSceneCoinMilage.cpp: `f` assigned before the cast.
- clDNStartDino.cpp: non-volatile reference to ember->vel.
- ItemAliasSprite.c: `DrawPrimarySprite(this)` with `self = this`.
- TireSprite.cpp: `s->vx[i]` etc. and the same UV pair twice.
- clMrrDisp2.cpp: `RivalVector projection(end)` then scale in place.
- clNameDisp.cpp: `g_nameDispPlatePos[index].x` without the mask.
- amcoin.c `&CoinTable[tmp.coinSetting]`; amnet.c `&g_amNetTrace[n & 7]`.
- acsocket.c: the four functions without `#pragma opt_lifetimes off` (one at
  a time), AcceptAddressOffset `#else`.

Not retried (no natural form written, or not this lane's): clEnemyParam.cpp
(natural unknown), clDNBress.cpp (natural unknown), THPDec.c (temporary's
name unknown), clEnemyRunInterface.cpp KartPhysics_GroundedMovement scope,
clMnPopup.cpp clMnPopupManager_Update, amsrv.c (TU-level setting),
PlayerData.c (lane 2), the file-level FAKEMATCH notes (clEzMenu, NamCamFlow
zero words, clNameDisp counters, clMnPopup data order), and the marks waiting
for the user (clMnYesNoWindow, clCSSceneAccoladeTA).

Single follow-ups, same day: MsgPopup_GetCurrent compiled naturally gives
`lwz; li r3,-1; cmplwi; beqlr; lwz; blr` (the -1 hoisted, beqlr formed);
an inline accessor, a `switch`, and an if/else result local all give the same.
clEnemyParam's cast `(const AILapRule *)kAILapBonusRules_NonRaceCommon`:
`&tbl[0]`, `tbl + 0`, `*&tbl`, an unsized `[]` declaration and a
`static const AILapRule *const` alias all lose the folded offset.

## Shared popup tables and a unit's .rodata without its .sdata2 (12-22, lane 2)

- `include/game/popup_tables.h` holds the yes/no popup tables (title sprite
  rows, Japanese and English texts) as static consts. Five units carry a copy:
  resultscene_nm1 (named, it reads them), CardCreditFlow (uses the header),
  clFlowCard, clCSSceneAccoladeTA and the rodata_803EFEA0.c autodata
  (ContinueScene); the last three still spell it out as raw data. Their short
  texts (" ", "%d00円", "作る", "する", "しない", "Please") are literals of 8 bytes
  or less, so they land in .sdata2.
- A unit can now own its .rodata while its .sdata2 stays in an autodata file:
  tools/postprocess_sdata2.py also renames the unit's local .sdata2 literals
  that its .rodata points at, by the target's .rela.rodata at the same offset
  (it already did this for .text). Plain float literals in the code are
  renamed the same way, so no `extern const float lbl_...` is needed.
- CardCreditFlow's .sdata2 order (244 450 400, magic, 193 346 454, 60 -1) did
  not come out of literals, named statics, or int/float spellings: C++ folds a
  `static const float` into a literal, so "named first" does not apply. Left in
  sdata2_806DBE08.c.
- An autodata file that nothing reads is dropped by the link: list its object
  under force_active in config.yml (MapAnim's tail lbl_803EEE68 and
  CardCreditFlow's <vector> texts lbl_803EF4B4).

## The "1.0f before 0.1f" pool order is shared by four challenge units (12-22, lane 2)

CoinChallenge.cpp's open note (the target pool has 0.8 1 0.1 while Update
loads 0.8, 0.1, then 1.0) is not one unit's oddity: ReverseChallenge.cpp
(0x806D4F48), RivalRun.c and clCGameDK.cpp have the same input block and the
same 0.8 1 0.1 head in their pools. With every `RCF(lbl_806D4Fxx)` in
ReverseChallenge.cpp written as a literal, its whole pool (0x806D4F40..
0x806D4F90, the autodata sdata2_806D4F48.c included) comes out right except
those two. Also tried there: a float local for 1.0, `float accel = 1.0f`,
`!(a >= 0.1f)`, and static inline helpers holding the 0.8 branch and the
NokoNoko result. Fix it once and four trailing autodata pools can go.
Note: ReverseChallenge's `3.141592f` (0x40490FD8) is the program's value, not
a typo for 3.1415927f; literal_value_audit.py confirms it.

Solved (later 12-22): the idle test `a < 0.1f && brake < 0.1f` goes in a
static inline helper (`IsIdleInput(a, brake) && IsRaceStarted()`). A float
constant compared twice in the function's own body is CSE'd and created
early, in source order (0.8 0.1 1); compared once, or inside an inlined
helper, it is created at code generation, after the constants assigned to
variables (0.8 1 0.1). The text is the same both ways. CoinChallenge and
ReverseChallenge now own their pools. ReverseChallenge also needed its timer
written as `float zero = 0.0f; if (zero <= RC_TIME) { RC_TIME -= ...;` to
keep the register use the old `RCF(lbl)` loads gave.
- clCGameDK.cpp: its floats are literals now, but the pool stays in autodata
  for another reason. The target creates clCGameDKCoin::Draw's constants
  (0.0174533, the int-to-float double, 10, 2, 1) right after
  clCGameDK::Draw's 2000, and clCGameDKCoin::Update's (0.85, 5, 360, 90)
  right after clCGameDK::Update's, before the constructor's. Ours creates
  them in .text order (both DKCoin functions after the constructor). Small
  probes (a virtual Draw called through a member pointer, loop-invariant
  constants, definitions moved after the callers) all follow .text order.
- RivalRun.c (C++ in a C region, no asm left): with the literals and the
  helper its pool comes out in the target order, but three loads (RR_Follow's
  zero and 150, the zero in RIRival's constructor, a permuter fakematch with
  volatile loads) are scheduled earlier as literals, so they still read the
  autodata labels and sdata2_806D7380.c stays. Natural forms tried for the
  RIRival block: plain copies, the copies in other orders, the test written
  on `courseInfo->speed` directly.

Probe facts about literal creation order (GC/2.6, -inline deferred):
- A local aggregate initializer (`float h[2] = {244.0f, 450.0f};`) creates
  its constants at parse time, before every function's code, and they are
  not shared: a second aggregate or a later `450.0f` makes another 450.
- A string literal in a file-scope data initializer is also created at parse
  time, so a table's short (.sdata2) strings land where the table sits in
  the source.
- An int constant passed to a float parameter is created at the call, like
  a float literal.

clMnCardT01 measured with these: the target pool is " " (the empty-ish third
line of g_noCardWarningText, so the table sat before the constructor), then
244 450 400 (back handle x, shared y, front handle x), Update's, Select's
int-to-float double, 193 346 454, Select's 60, then the constructor's text
positions. With the table moved to the top and the four prompt calls using
literals, ours is " " Update Select(60, double) ctor(116 92 140 -2, then 346
454 400 450 193 244). Two aggregates for the handles move 244/450/400 to the
front but add a second and third 450, so the original shared one 450 some
other way; 193/346/454 landing inside Select is still unexplained.

Pool order survey of the own_pool "order of literals" units (12-22, lane 2;
T = target, C = ours with every label written as a literal):
- clFlowEntry: T 0 1 0.0165 6 320 240 1.5 3 -1, C 0 6 0.0165 1.5 3 -1 320
  240 1. clFlowEntryBT: T 1000 0.5 6 320 240 1 0.0165 1.5 3 0 -1, C 1000 0.5
  6 0.0165 1.5 3 0 -1 320 240 1. The constructor's fade sprite arguments
  (320, 240, 1) are created between Draw and Update. A probe reproduces that
  only with a plain (not inline) function holding them, defined between
  Update and Draw: MWCC generates it in place and keeps it out of line, so
  the original probably had such a function that the linker dropped (the
  same finding as the clTPLLoad note above). Inline or static inline helpers
  keep the constants at the call site. Not written, since it would be an
  invented function.
- ThinkBoxCreate: T ... 0 2.4 M 4.2 60 0.25 ..., C ... 0 60 0.25 4.2 2.4 M.
  The 2.4/4.2/M belong to FollowBonus (inlined three times into
  clEnemyThinkBoxGrandPrix::CalcTargetSpeed), 60/0.25 to GPCatchup. Making
  FollowBonus a plain `static` function (not inline) defined after
  CalcTargetSpeed gets close: MWCC still inlines all three calls, generates
  the out-of-line copy first (the link drops it) and the pool becomes
  0 2.4 4.2 M 60 0.25; only M versus 4.2 is left. No change to that from
  splitting the ternary into if/else, an explicit `float value = delta`, or
  multiplying in each arm.
- Probe facts for this: a plain static function defined after its callers is
  inlined at every call and also generated out of line in its own place in
  the reverse order; its constants are created there. `static inline` or
  `inline` keeps them at the call sites. Within one function, constants
  assigned to a variable (and CSE'd ones) come before constants used only
  inside expressions, nested inline calls included.
- clDNStartDino: T opens with Hinoko::Spawn's 0.5 (SetEmberPosition's `half`)
  and 0.7, then all of Hinoko::Update's (-0.5 0.02 0.008 0.01 0.975 0), then
  the rest of Spawn (3 2.5 0.1 1 -0.01 0.005). Ours opens with the 0 of the
  Hinoko constructor (defined last on purpose, see its comment) and keeps
  Spawn together. Not tried further.
- clDNStartDino: T 0.5 0.7 -0.5 0.02 ... 0 3 ..., C 0 0.5 0.7 3 ... (0.0 is
  created first in ours, -0.5..0.975 later).
- clFlowGpPlease: ours opens with 1.75 0 2.125 0 (the doubles 0.5 and 3.0,
  MSL sqrtf's weak function-local statics, which the link drops). Past them
  the only difference is the tail: T M 255 640 480, C M 640 480 255, all from
  clFilterNode::Draw in FlowGpPleaseNodes.h. Computing the alpha into a local
  before `ctrl.mode = 2` gives the target order but moves the multiply up
  (text differs). No change from: a float local holding 255, the color
  packed by hand instead of PackRGBA, SetSize inside a static inline helper.

## Strings back to literals, lane 1 pass (12-22 evening)

`python3 -I tools/string_objects.py` counts them; per unit, try every name with
tools/str2lit.py, drop names the linker then reports undefined (another
unit's data points at them), and add names one at a time when the whole set
moves bytes. Units compiled without `-rostr` need the flag first (literals
otherwise go to .data): FlowDispatcher, SceneDrawList, DrawEffectKartFx,
ItemObject_KuppaShell, HeartCompoundItem, StarItem, BoomerangItem,
Item_SealMissile, Item_BikuriHako, Item_Tick_BananaTrain, csAnim, Item_Kumo
and four triforce units converted only with it. The sysdolphin baselib units
(tobj, mobj, lobj, cobj, texp, texpdag) change other bytes under -rostr; their
strings stay named. str2lit replaces the name everywhere, so a non-string
array that symbols.txt tags data:string (RaceVoice's short table) breaks the
compile; such names fall out of the greedy pass by themselves.

## 0x801D0000+ marks by the compiler's own output (lane 1, 12-22 evening)

`tools/regfix.py diag` on the natural form of each mark (all are register- or
order-only: same opcodes). What the allocator needs, and what was ruled out:

- FlowPanel_Open (ShowPanelIcon): x's load from the operator+ temp (f86)
  must be coloured before y's (f87); both are backend temps. A named y
  survives only as the volatile read; a plain named local, a reference
  parameter, FKShowIconAt and a local copy are all propagated away. operator+
  writing y first gives 63 differing lines; an aggregate initializer changes
  the code (394 insns). Same Y-before-X family as FKTextPosition's copy ctor in
  FlowKartPosition_private.h, so the cause is probably one type: how the
  original FKPosition (or its operator+) was declared.
- clEzNamCam2 ctor (NamCamFlow:194): two vregs off; the allocator would match
  if the English and Japanese table addresses were ONE variable, or with the
  creation order of `this->text` reload and the table address swapped. The
  target reloads `this->text` (lwz 0x28) for every call and forms the table
  address with `addi` before the y load while x is loaded directly. A shared
  inline taking the table pointer gives 56 differing lines; typing the tables
  as {x, y}[2] gives the natural result (12). Not solved.
- NamCam_TickCountdown (NamCamFlow:311): `self` must be created later (a
  frontend temp that should sit above the body locals); the named locals
  time/id/number are coloured first.
- ItemAliasSprite::Draw: `this` must be created after the first temps (r36,
  r37...): i.e. a named receiver declared after `color` and `show`, which is
  what the one-element loop gives. A plain `self = this` local is propagated.
- clGetCoinLine::Layout (csSceneCoinMilage): the 0xFF scale load (f80) must be
  created after f52 (the 1.0 load at line 1729): an earlier shared constant.
- clMrrDisp2_CalcCenter: the z load of `end` must be created after `amount`
  (fdivs): the projection is built after the division, from a copy taken late.
- clNoDisp::Update (clNameDisp:190): call arguments loaded in another order
  (the table address before `lwz r30,28(r31)`).
- clDNStartDino Hinoko::Spawn: 9 FPRs off, no 2-step allocator edit fits
  (the target's temp structure differs: velocityZ dies into f4, which then
  holds vel.x). Needs the real Ember/Vec3f operations, not a spelling.
- MsgPopup_GetCurrent: the target is the no-peephole output; `#pragma
  peephole off` around it does nothing under -inline deferred (checked), so
  either this function was in a TU with different settings or the read is
  of a type the peephole pass does not merge.

### Follow-up on the two leads (lane 1, 12-22 night)

FKPosition family (FlowPanel.c is the only user of FKPosition,
FlowKartPosition_private.h and FlowKartSetup_private.h):
- FlowPanel_SetPos, texts[0]/[1] (the FKTextPosition sites): the target is
  y-first all the way: `lfs y-offset; lfs x-offset; fadds y; fadds x; stfs
  y`, then the by-value copy goes word by word through ONE register
  (`lwz r0,y; stw r0; lwz r0,x; stw r0`), each load after the previous store.
  texts[2] (FKOffset) is x-first with two registers. So two things differ at
  those two sites: the offset is computed y first, and the copy is serialized
  as if done through a reference (a user copy constructor reading `const &`),
  copying y before x, as integer words.
- A plain FKTextOffset that computes y first (no copy constructor) gets the
  y-first arithmetic but copies with two registers and swaps f0/f1: 44 + 52
  differing lines. So the copy constructor is real; what is unknown is a
  natural member type that copies by lwz/stw (a 4-byte struct member, or a
  union with an int, would).
- ShowPanelIcon/SetPanelIconPosition (icons[0], the [0]+[9] sum that is also
  used for icons[1] when iconMode == 2): only x/y FPRs swap. Store order y
  before x in the inline (32/31 lines), named locals (propagated), and a
  reference parameter do not give it.

MsgPopup_GetCurrent: the target has no `beqlr` anywhere in clMnPopup and the
natural read hoists `li r3,-1` above the compare and forms `beqlr`. A
`volatile int cur` member, `#pragma peephole off` around the function, a
reference-returning accessor, an inline taking `const MsgPopupState *`, and a
`const int &` accessor all give the natural (6-line) result; only the
`*(int *)&` cast read keeps the target. g_popupState is one object (pending
is read through `li rN, g_popupState@sda21` + 4), so two separate globals is
not the answer either. Lead not closed: compare with a leaf function of the
same shape in a unit compiled by the same compiler that matches naturally.

## String objects that stay named arrays (lane 3, 2026-12-22)

- MWCC puts a unit's named .rodata objects first, in source order, and the
  string literals after all of them (the literals that initialise a
  .rodata table are the exception: they come right before that table). So a
  string the target has between two named tables cannot be a literal used by
  a .data pointer table or by code. It was a named array in the original too.
  Seen in clCSSceneAttract (the op_demo_* joint names moved to the end of
  .rodata when tried as literals), clPacnflower (the model names sit before
  the position tables), clYokome (the digit tables), and clKPTrap (three joint
  names nothing reads, right after sSpeedCurves).
- tools/string_objects.py also counts class names: every `clFlowX` that the
  clFlow units name as a type counts as an extern use of the RTTI string.

## Card and backup record views, lane 2 (12-22 evening)

- A typed struct assignment of PlayerData (or OSCalendarTime) copies member
  by member. Where the target copies the record as one block of words
  (CardDataCheck_UI, CardRW_ReadWriteTest_Page), assign through a word-image
  struct (`struct PlayerDataImage { unsigned int words[sizeof(PlayerData) / 4]; }`)
  and keep the typed fields around it.
- Bookkeeping_CardPage: `PlayStats *stats = &self->data->stats` shifts one
  register; `BackupData *data = self->data; data->stats.x` matches.
- PlayerData.c strings: with `-rostr` the tag literals of the .data card
  field layout and of the .rodata tag tables land in .rodata in the target
  order only when the .rodata tables are defined after the field layout.
  The short tags (.sdata2 0x806DA080..0x806DA110, autodata) are also read by
  PlayerDataCard.cpp ("LOSE", "MISS-GP"), and the player names there are
  Shift-JIS, so own_pool.py does not take them; the two units may be one TU.
- own_pool.py on the card units (12-22): CardPrinterChecker_Draw gave
  `"%s" 200 308 296 | "RPS:" 156 76 | "%02x" 284 368 452` where the target
  has `200 "%s" 308 296 | 156 76 "RPS:" | 284 "%02x" 368 452` (each call's
  floats before its string). Solved: the text helpers take the position
  before the format, `TexMgr_DrawText_Format_Variant3/4(int mode, float x,
  float y, const char *fmt, ...)` (same registers, so the code is the
  same), and the literals then come in the target's order; the unit owns
  .sdata2 0x806D33D8..0x806D3440 with its E51..E55 codes. CardTaskManager_RenderOverlay
  compiles 4 bytes longer with its floats first. Sci2Card, CardSaveData_Parser,
  clFlowCard and CardPrintFlow declare pool labels as non-float, non-ASCII
  objects, which the tool does not handle.
- CardSave_Tick_CaptureAndStart: `g_backupData.captured = 1;
  g_backupData.player = g_playerData;` with the real types does not match
  (the hand fakematch stays). Retried 12-22 after the card TU merges: the
  snapshot as six struct members 311 lines off, as six bases (the
  CardReadPlayer shape) 407, the nested members without operator= 279.
- CardSaveData_Parser's .sdata2 (0x806D3440..0x806D34B0: VERSION, COUNTRY,
  REMAIN, UPDATE, NAME, ..., MISS-GP, the two-pointer ITEMPACK list, "MKA",
  "%c", "\n") is its -rostr short strings and small const objects; it has
  the same tail as PlayerDataCard's (0x806DA0C0..0x806DA120).
- BattleContinueScene own_pool (12-22): compiled `1000 .5 .6 0 | 640 480 320
  240 1 | 232 213 217 426 346 454 | 400 450 193 244`, target `640 480 320
  240 1 | 244 450 400 | 1000 .5 .6 0 | 232 213 217 426 346 454 193`. The
  CourseBanner constants (new CourseBanner in the ctor's initialiser list)
  come first, then the last two SpritePairOwner position calls' constants in
  reverse, before the other functions' pools; not solved.
- PlayerData.c after the GrantItem merge (12-22): PlayerData_Construct's
  ConstructPool view (pool + 0x1280 = the three-word {0,0,0} template,
  + 0x1DA4/0x1DC8 = the two debug strings) tried as natural code:
  `int modes[3] = {0, 0, 0}` gives the template, but MWCC creates it when
  Construct is generated, so the card tables must be defined after
  Construct; then the two DebugPrintf literals land right after the
  template instead of at the end of .rodata. Named strings defined after
  the tables are addressed with lis/addi, not from the anchor, when Construct
  only sees an `extern` or tentative declaration (8 bytes longer). The C++
  form `int modes[3] = {count, b, c}` does not compile as C. Kept the view.

## A clean build without the MSL headers skips 10 units

configure.py builds the `MslObject` units (clCSSceneAccoladeTA, clFlowCard,
csSceneCoinMilage, clMnPopup, ...) only when `build/msl_cw25` exists; without
it they are not compiled at all, so `rm -rf build/GNLJ82/src` plus a build
can still give ea30f3b1 while main fails for everyone who has the headers.
Before landing a header change, unpack the headers
(`tar xzf /mnt/project-files/msl_cw25.tar.gz -C build`, or
`python3 -I tools/fetch_msl.py`), rerun configure, and check that
`ninja -t targets all | grep clFlowCard.o` lists the unit. Draw2D.h broke
main this way (fixed by 9498af9a3).

## Literal pools outside the card code (lane 2, 12-22)

- clEnemyRunInterface .sdata2 0x806DA428..0x806DA550 (not landed): the pool
  ORDER can be matched. The target has `1.0f, 0.5, 3.0` right after
  EnemyRun_PickRunChance's 60.0f, long before the first function that uses
  them. Two plain `static` (not inline) helpers defined between
  PhysicsState_RenewLine and EnemyRun_PickRunChance give exactly that:
  `static float MovementLength(const CollisionVec &)` (the frsqrte loop) and,
  defined after it, `static float MovementInverse(float length) { return
  1.0f / length; }`, called as `MovementInverse(MovementLength(delta))` in
  KartPhysics_ApplyMovementForce. Under `-inline deferred` each is still
  compiled at its own source position (its literals are pooled there) and
  auto-inlined into the callers; mwld strips the unused local copies. One
  helper `1.0f / MovementLength(v)` pools 0.5/3.0 BEFORE 1.0 (the inlined
  call's literals are created first), so the reciprocal must be its own
  function. The globals take `float g = Tuned(1000000.0f)` with
  `static inline float Tuned(float v) { return v; }` to stay dynamic (.sbss).
- What blocks it is code: with literals, KartPhysics_GroundedMovement (the
  `45.0f` clamp of the bend angle, and `savedStep != 0.0f`),
  KartPhysics_UpdateSmoothing and the volatile stack slots of
  ApplyMovementForce colour differently. A literal is a frontend
  `createfloatconstant` temp, numbered before every backend temp, while the
  old extern label was a codegen load (docs/mwcc_internals.md, "Vreg
  numbering"). Swapping the comparison, `?:`, a local holding the limit and
  `x >= 45.0f` change nothing. own_pool's automatic run also fails here,
  because the old source aliased the labels through a `#define` in a shared
  private header.
- clEnemyHitPosture .sdata2 0x806DA2D0..0x806DA388 (landed): every label is a
  literal; the __sinit tuning globals are `extern const float g = Tuned(x)`
  (`static inline float Tuned(float v) { return v; }`), which keeps them
  dynamic (.sbss) with their loads in first-use order, instead of the old
  `*(const float *)&lbl_` reads. The weak `std::deque<DriveStep>::
  default_bufsize_s` (0x40 at 0x806DA360) is first defined here, so the
  target keeps it in this pool: `OWN_POOL_DROP_WEAK=1
  OWN_POOL_KEEP_WEAK=default_bufsize_s tools/own_pool_manual.py ...`.
- Turning labels into literals renumbers every later `@N` of the TU (each
  literal takes a number), so ALL the TU's `@N` keys in
  tools/extab_user_renames.json go stale, not only the extab ones that
  tools/extab_renumber.py checks: here `"@3114": "extern:lbl_802E98BC"` came
  to name the deque ctor's extab entry, its extabindex entry vanished and
  extab came out 0x20 short. Use tools/at_label_remap.py (snapshot before the
  edit), or map each `@N` of the HEAD raw object to the new raw object by
  (section, offset, size) and rename the keys as a text edit
  (tools/rename_keys_by_place.py prints that map from two raw objects).
- clCGameMR .sdata2 0x806D7278..0x806D7300 (landed): the pool starts with
  the RTTI name "clCGame" (0x806D7278), which other units' type_info in
  autodata .sdata read, so its `@N` key becomes `global:lbl_806D7278`
  instead of `extern:`. The jobj.h assert strings are plain literals. The
  last six floats (0x806D7300..0x806D7318: the ball's -195/539.1 and the goal
  line's two end points) stay named in autodata: the target pools the first
  end point first, but `new GoalSegment(MkVec(a...), MkVec(b...))` numbers
  the second argument's literals first, while the code loads the first one
  first. Named locals for the end points fix the pool and break the code
  (the constants are then loaded before operator new).
- clEnemyThink .sdata2 0x806DA388..0x806DA3D8 (landed): the pool starts
  `0, 0.5, 1, 10, 2` although 0.5 and 10 are first used by
  KartController_Update, late in the text. Its velocity block (`HalfStep`)
  and UpdateTerrainColors became plain `static` helpers defined right before
  Respond (the last function in this reversed source), so they are compiled,
  and pooled, right after Respond. With the literal, `dx*0.5f` and
  `0.5f*dx` both give `fmuls f0,f2,f0`; the target's `fmuls f0,f0,f2` comes
  from `float half=0.5f; ... dx*half` (a `const float` does not do it).
  AI_GetYaw's `return 0.0f` became a double constant until AI_GetYaw and
  PhysicsState_GetYaw were declared `float`, as their callers and definition
  already were.
- ThinkBoxCreate .sdata2 0x806DA3E0..0x806DA428 (not landed): the GP target
  speed part pools `2.4, <int-to-float double>, 4.2, 60, 0.25`. Moving
  FollowBonus out as a plain `static` defined after
  clEnemyThinkBoxGrandPrix::CalcTargetSpeed puts its constants ahead of
  GPCatchup's 60/0.25 with the code unchanged, but its literals then come
  out `2.4, 4.2, <double>`: the conversion's 0x43300000_80000000 is made at
  code generation, after both frontend literals, whatever form the ternary
  takes (per-branch calls, `(float)delta` in each arm, if/else). Not solved.
- FlowPanel .sdata2 0x806DA1A8..0x806DA200 (landed): the pool starts with
  the table strings " " and "", then the constructor's 0.9, -4, -2.3, 0.75,
  although the constructor is generated last (deferred, last in .text).
  `#pragma defer_codegen off` on the constructor pools them early but also
  moves the constructor to the front of .text. What fits: four named
  `extern "C" const float` objects (g_flowPanelTextScale, ...Advance,
  ...AdvanceJP, ...ScaleJP), declared before the constructor and defined at
  the END of the file. File-scope data is placed at parse time, after the
  tables' strings; a definition visible before a use (FlowPanel_Open) folds
  that use into a second literal.
- DisplayContext .sdata2 0x806DA268..0x806DA290 (not landed, 4 labels): with
  prototypes for C_MTXOrtho/GXSetViewport (the implicit declarations pass
  doubles) the floats match, but the target pools the unsigned int-to-float
  double, then the signed one, then 0.0f, while TextRenderer_DrawEntry uses
  them signed, 0.0f, unsigned (code and source order alike); the compile
  gives 0.0f first. Not solved.
- clCpop .sdata2 0x806DAED8..0x806DAF30 (landed): with the TextRow part's
  five constants kept as named autodata labels, the rest of the file's
  literals pool exactly from 0x806DAED8, which supports TextRow being a unit
  of its own. When carrying `@N` keys over from the HEAD raw object, map
  them once only: a second pass sees the already renamed keys as unknown.
- clButtonLamp .sdata2 0x806DA260 (not landed, 2 labels): the two lamp bits
  are adjacent bytes (4, 8) read with `lbz ...@sda21`. Defined at the end of
  the file as `extern "C" const unsigned char` they match the code but land
  in .sdata; `static const` one-element arrays land in .sdata2 4-aligned; a
  two-byte array or struct is read through a base register; `static const`
  scalars fold and `const volatile` ones change the code.
- clFlowEntryBT .sdata2 0x806DACA8 (not landed, 11 labels): the pool holds
  the ctor's fade-sprite numbers 320, 240, 1 between Draw's 6 and Update's
  0.0165, but the ctor's own 0 after Update's 3. Plain literals give source
  order (320/240/1 at the end); `extern "C" const` objects defined before
  Update land after the literals, and declared early but defined at the end
  they go to .sdata. Text order is Step, Draw, Update, dtor, ctor.
- CardPrintFlow .sdata2 0x806DBF80 (not landed, 9 labels + 8 pointers): the
  eight g_nameKeys*Ptr objects can be defined here (`extern const char *const
  g_nameKeysXPtr = g_nameKeysX;` at the top lands them at the pool head), and
  "E%d" lands in .sdata2 at the pool end only with `#pragma readonly_strings
  on` (precedent: per-unit `-str reuse,readonly` in configure.py). Still
  open: 1.0 (DrawError's Show z) must come before 640/480/320/240; a local,
  `-inline deferred` and plain literals all give source order.

## Folding per-file item and effect views into ItemObject / DrawEffect (lane 2, 12-23)

Many item units declared their own partial ItemObject (FlightItem,
GabyouTickView, TaruItem, the old objview `Item`/`State`) and DrawEffect
copies with guessed names. Method that kept every step byte-identical:

- Map each view member to the real member by offset and size (sprite slot
  bytes 0x14..0x77 are `sprite.*`; a `char[0x14]` at 0x14 is `&sprite`; the
  vector at 0x30 is the slot's colour `sprite.r..b`, not a scale; members
  at 0xEC and up are `work` / `common.*`).
- Rename the view's members to unique temporary names, compile with
  `-maxerrors 2000` (take the command from `ninja -t commands`), and rewrite
  only the member at each reported column ("is not a struct/union/class
  member" in C, "undefined identifier" in C++). Names that exist in both
  structs (`step`, `scale`) would otherwise compile silently at the wrong
  offset. MWCC prints long lines shifted left, so find the printed text in
  the source line before applying the column; a macro body has to be fixed
  by hand, and in C++ an earlier error can make a local look undefined.
- Then turn the temporary names into member paths, drop the view, and
  switch the file's `Vec3` to `Vec` (ItemObject and DrawEffect use Vec).
- Signedness is visible: ItemObject::hitSource is plain `char` because
  item code compares it without `extsb`.

## Declarations and unnamed data, lane 1 (12-23)

- `tools/helpers/decl_to_header.py UNIT... [--write]` replaces a unit's
  hand-written declarations by the owners' headers and keeps a change only
  when the unit's code stays the same (PSMTX* / PSVEC* and the Vec3_* helpers
  are in `include/game/types/mtx_fns.h`). When code changes, the usual causes
  are a parameter the header types `bool` (the caller then normalises an
  `unsigned char`: type the member `bool`), and an inline member the header
  shows that the unit called out of line.
- Owner headers: `tools/owner_header.py` (functions) and `tools/data_header.py`
  (`extern` data) write a unit's header from its users' own declarations and
  move the users onto it one unit at a time (`use HEADER FILE`; `--loose` lets
  pointer parameters differ, `--any` drops every local copy and lets the build
  decide). The include goes where the first local copy was, so a declaration
  that sat after some code still comes before its users. Skip classes whose
  functions are emitted right behind their first user: those were inline in
  a header (ChoicePanel; see "Why a header function is generated behind its
  user" above).
- g_drawManager is `clDrawManager *` (include/game/types/clDrawManager.h).
  The header's inline Insert holds a string literal, so units that include it
  renumber their `@N`: run `tools/at_label_remap.py snapshot` before and
  `apply --write` after (clCGameDK, clCGameKP).
- g_raceCamera holds the clShadow every game mode creates and passes to
  SetActiveCamera, but declaring it `struct clShadow *` in clGame.h changes
  the register choice in clCGameMR (r23 -> r26 around AddBallToCamera): it
  stays `void *` there, with the clShadow views in TaModeInitPrivate.h,
  RaceScene_RenderPass.cpp and clGameBattle.cpp.
- g_screenEffect is `clScreenEffect *` (include/game/types/clScreenEffect.h,
  the class and its Transition*Init members cut from TransitionEffect.cpp).
  Its "warp.dat" literal renumbers `@N` in every includer (remapped). Not
  moved: TaMode_FrameUpdate (namespace view), the lane 3 Scene_* private
  headers, and ReverseChallenge while another thread held its claim.
- g_itemBoxManager stays a view (`void *`, VObj, Deletable...):
  clItemBoxManager has two `std::list` members, and the users are built
  without the MSL include path (`<list>` cannot be opened), so the class
  cannot go into a header they include.
- clCGameKP's float tail (0x806D7130..0x806D7278, behind its "clCGame"
  name): with every label a literal (CoinInput.h's 0.7f compared twice, its
  1.0f and 3.0f too) the pool is right except g_kpHeldButtonBit /
  g_kpAccelButtonBit (1 and 2, read from memory by CGameCoin_ProcessInput).
  The target has them after every function's literals and before
  ProcessInput's 0.7; defined at the end of the file or as statics inside
  ProcessInput they land at the front (parse time). Left in autodata.
- BiribiriLand's tail (0x806D7320..0x806D7378): with literals only the
  "clCGame" name is misplaced (after the destructor's literals; the target
  has it first). `-inline deferred` with the five functions in reverse
  source order (ctor, dtor, UpdateObstacles, Update, Draw) gives the exact
  pool and the same .text order, but the constructor then keeps `new`'s
  result in r0 instead of r26 (stmw r27 vs r26) and .rodata puts 0x20 zero
  bytes behind the class names instead of in front. Not landed.
  tools/own_pool.py now follows a unit's own renamed RTTI-name key
  (`"@229": "lbl_806D7318"`) by its bytes, as it did for `extern:` keys.
- clFlowItem.cpp keeps `extern long g_characterId;`: as `int` (clGame.h)
  ItemSelect_FillRemainingSlots allocates other registers (r30/r29 for
  r26) and reaches its layout table through the section symbol. Tachometer
  and the tornado fragments read g_ccClass through clGame.h.
- Unnamed data that code uses by name (restoration.py, 3,464 on 12-23): most
  are `.sdata2` floats (about 1,000 outside autodata; literals once their pool
  is written out) and `.rodata` strings kept named for pool order. Of the
  rest, tables named after the files they point at: g_itemAnimRanges_<model>
  (ItemModelTables.c) and g_zoneObjects_<first model> (CourseEnvironment).
  The small `.bss`/`.sdata` ones left are mostly only ever reset, which says
  nothing about what they hold.

## car.cpp and the shared kart headers

- The C part reads KartMovement, KartDriver, ItemEffectBus and CarObject
  through their headers, included at the top under `#pragma cplusplus on`
  (`reset` after). In C mode KartDriver.h's `struct clHitReaction` clashes
  with the class the C++ part defines, and KartMovement.h repeats
  KartAudioChannel. Include `game/types/Vec3.h` before the block, in C mode:
  if Vec3 is first seen as a C++ struct the output changes (the rodata
  `Vec3` copy in KartItem_PerFrameStep loads differently).
- KartMovement.cpp: write fixed matrix entries as `orientation[3][0]`, not
  `((float *)orientation)[12]`. The cast form compiles to the same bytes but
  reorders the anonymous symbols, so the postprocess names the wrong
  .sdata2 entries.
- The old views named 0x58 `mtx`/`transform` and 0x98 `mtx98`/`mtx`; 0x58
  is `orientation`, 0x98 is `previous` (one view called 0x98 `mtx`).
- Views left on purpose (12-23): car.cpp `OnHitEvent` is a stack object
  smaller than ItemObject (a bigger frame changes the code); `KartItemUser`
  in ItemUse_Gateway sits before ItemStateBlock is defined; the
  `(ItemEffectBus *)` cast in KartItem_ApplyImpactImpulseAndRumble changes
  the code although the type already matches. Item.c `ItemObject_p14` reads
  0xC8 unsigned (ItemObject::state is signed). DrawEffectKartFx `KartFxKart`
  types 0x304 as KartState where KartDriver has itemBus.
- clCarObject (12-23): the class lives in types/clCarObject.h; car.cpp
  includes it where the definition was, and defines the inline autoRunMode
  after it (g_gameMode has different types in the units that include the
  header). types/CarObject.h stays a second definition with the same names
  and offsets, because C code cannot see a class with bases and AIOwn
  members, and PlayerCar/RIPlayerCar/BLPlayerCar derive from it so as not to
  emit a vtable in their units. Units that include clCarObject.h renumber
  their `@N` (TaMode_FrameUpdate): snapshot/apply with at_label_remap.py.
- clCarObject's table (__vt__11clCarObject): RTTI, 0, Respond (+0x08), the
  destructor (+0x0C), then the clHitReaction table (+0x10..+0x30, the
  `this -= 12` thunks), then the overriders the class appends: +0x34
  ApplyIncomingItem, +0x38 PlayHitSE, +0x3C Collide (KartItem_OnKartHit),
  +0x40 CancelItem, +0x44 GrantItem. So the old views' "+0x34 applyEffect"
  and "+0x3C onKartCollide" were ApplyIncomingItem and Collide called through
  clCarObject; KartItem_OnKartHit and the collision sweep now do that. The
  stack `OnHitEvent` it passes is an ItemObject-shaped event (kind at 0x08,
  position at 0xA0). The destructor is the real ~clCarObject (12-23 04:40Z,
  extab included): the AIOwn members and the bases are left to the compiler,
  and `delete probe58` calls CollisionObject's destructor with no null test
  because MWCC destructors test `this` themselves. The old note that a
  template holder deferred it past CarObject_Init no longer holds now that
  the constructor is C++ too. Removing the holder structs renumbers `@N`.

## Partial views: what is left and why (lane 2, 12-23 04:10Z)

A "partial view" here is a struct in src/game with a `pad`/`unk` array
member. 164 on 12-23 03:45Z, 115 after this round. Classes:

- Real type already in a header: 37 -> 3. Left: PodiumPose's SceneModel (= LObjList)
  and clCSSceneAttract's CourseCamAnim (= clACamera; that file only takes
  mechanical renames), car.cpp's KartItemObj (the C body of ~clCarObject;
  needs a real destructor). KartItem.c's joint getter reads KartDriver's
  18 named joints from 0xE8 (wheel[4], ground[4], barJoint ... fireJoint).
- Real type known, no header yet: 43 -> 30. Most are one file's own struct
  (PowWork, LampTester, ObjGroup, PCB comm blocks) or the clAction* family
  in EffectSteering.c; ThinkBoxCreate.cpp has several views of one AI class
  (AIFrameOwner, KartAI, GPOwner, AIItemOwner, AIItemState).
- Stride cursors: 5 (car.cpp ItemLane*, ItemCat*, StlListValRef).
- Unknown: 48 -> 47. Not views (complete structs with alignment padding):
  31 -> 30. Unused views were dropped. clMenu and clFAllDisp have headers
  now; clFAllDisp is abstract there (a pure slot keeps its table), so
  KartItem.c still news a sized HUD28 stand-in for it.

Findings that may help later:
- A Scene3D is clCamera. Scene3D.c's C half now names `struct clCamera`;
  0x24 is the recorded point count, 0x28 (archive) is what the C helpers
  test, 0x34 holds 1024 recorded points before the projection block at
  0x3034. A 0x3090-byte camera with restart/speed/frame at 0x3084 is a
  clACamera (ChallengeGoalCamera, the attract course camera).
- HSD_CObj (game/types/HSD_CObj.h) and HSD_ClassInfo
  (game/types/HSD_ClassInfo.h, the class.h layout; release 0x30, destroy
  0x34) are shared now; HSD_DObj has pobj at 0x0C (DObj.h is gone).
- ItemObject work slots: a held item's kart is common.driver (0x98 of the
  work), the carrot's kart is common.target (0x9C); "launch" (0xA0) is also
  the flag that frees the await-then-free placeholder and the homing match.
- RivalRun: RRRivalAI is the C view of RIRival; both share RIRivalInfo
  (0x04 is the drift boost; > 0 marks a fast rival).
### Second round (lane 2, 12-23 05:00Z): 115 -> 83

header 3 -> 2, noheader 30 -> 21, cursor 5, unknown 47 -> 25, notview 30.

- ThinkBoxCreate: one clEnemyThinkBox family (GrandPrix 0x30, the others
  0x14) plus AISystem (game/types/AISystem.h; AI_SystemInit is its
  constructor). EffectSteering: the owner is EffectSteering, the class
  clCarObject names; its actions are AIOwn members newed in their
  initializers, the delay one last, which is why that holder needs no
  constructor cleanup (ESOwn.h is gone). car.cpp: ~clCarObject is real.
- Identified this round: ExprObj = KartDriver (bazooka joints 0x140..),
  CoinStatus = CoinSlot[4] (triforce/coin_config.h), ObjectView =
  clNormal3D (0x18/0x1C bound matrices, 0x3C the bound joint), the G2D
  texture views = TPLHolder / clTPLLoad / TPLTexture / TEXDescriptor,
  PathPoint = RivalWaypoint, EffectActor and CarrotEffect = ItemObject
  with Carrots work, OverlayRegistry = HudManager (0x0C is the
  PathManager; HUDInitView in the same file is its constructor's view of
  the same class, not folded yet), RenderOverlay = clMslDisp, BurstItem =
  the star ItemObject and its StarWork, Spinner = G2DLoad's sprite
  description (its 0x08/0x0C are sin and -cos of the angle, not an anchor),
  PosCache and MarkerHandle (HomingMarker.cpp) = EffectHandle,
  BrakeHoldState = clCGame (0x04 is the idle-input hold time), SpecialFace
  (clRom.cpp) = SpecialFaceSource (0x30 is the corner count, 3),
  ISESlotOwner (BtMode_RenderFrame) = ISESlot; the ghost's held item is
  hidden through item->sprite.animated.
- clCGameDK's NkSlot/NkModel are ISESlot and ItemObject too, but including
  ItemObject.h there pulls KartDriver.h and a weak Vec3c_Dtor the binary
  lacks (the dol grows), so they stay with a note.
- clCamera's 0x48-byte projection block (0x3034, CObj_GetLineBufferPtr)
  is the view frustum Frustum_Build writes: game/types/CameraFrustum.h
  (right/left/bottom/top planes, then nearZ, farZ). LensFlare and
  RainScreen use it (lane 3); clCGameDemoYI's LineBuffer view is left.
- Known but left as views: CoinJumpFlasher_Partial (ISESlot.c) is
  clCarObject (0x20 isPlayer, 0x38 camera, 0xFF renderGateFF) and
  VisualEffectHolder (KartItemRender.c) is TornadoEffect, but both units
  build with -lang=c and those classes are C++ only.
- Not a type: ItemModelPool. ItemModelSet.cpp reaches its own string
  literals as offsets from ModelBank.cpp's .rodata symbol (+0x708 ...),
  which hints that ModelBank.cpp and ItemModelSet.cpp were one unit.
- No more to learn from the code: SceneCleanupNode (two sentinels, only
  next/prev ever written), Debris (an own allocation; 0x14..0x1F unread),
  ItemKindDef (only `kind` read).
- Others' files, left alone: FigureUnlocks (clFlowCup, lane 3's range),
  CoinStrPcb (clCGameKP), Pair (clCSPartsTARanking), JointByNameView
  (SpriteSlot, lane 3), Node (clMiyazaki), SceneTpl (DbgMenu).

### ModelBank.cpp + ItemModelSet.cpp were one unit (lane 2, 12-23 05:10Z)

Evidence: ItemModelSet's constructor reached its strings as
ModelBank_rodata_803BF440 + 0x708.. (one base register for the unit's
.rodata, so both had to be in one unit); .text, extab and extabindex are
contiguous; the character names in .sdata2 (0x806DA778.., an autodata unit)
sit right before ItemModelSet's .sdata2; ItemModelSet's strings are in
.rodata, so it was built with -rostr like ModelBank. After
`join_units.py` (which dropped both units' rename entries: restore
ModelBank's by hand) the ItemModelPool view and the owned byte array became
plain string literals, and the character names became literals too: the
short ones land in .sdata2 by themselves and "MSPACMAN" (9 bytes) in .rodata.

### Searching for units that are one file (lane 2, 12-23 05:10Z)

Two mechanical scans over build/GNLJ82/src/**/*.o (scripts were throwaway):
1. a base register formed with `addi rX, sym@l` and then used with a
   displacement that leaves `sym` and lands in another unit's section;
2. a relocation to an unnamed object (`lbl_`, `X_rodata_N`, `@N`) that splits.txt
   places in a different real unit.
Most hits are noise: autodata .sdata2 float pools shared by many units,
vtables whose register is reused, loop end pointers. What was left:
- joined: ModelBank + ItemModelSet (base + 0x708), ItemAliasSprite + ItemTables
  (ItemTables' strings interleaved with ItemAliasSprite's .rodata objects).
- strong but blocked: PlayerDataCard -> PlayerData_AllCupsCleared3rd ->
  PlayerData.cpp. PlayerDataCard reads its messages as offsets from
  PlayerData's .rodata, but AllCupsCleared3rd sits between them and only
  matches with GC/1.2.5n (its 8-step loop is unrolled with `addi r3,r3,1`
  per step; the default compiler folds the offsets), and PlayerData.cpp uses
  `-inline deferred,noauto`.
- weak, left alone: Item_WaraiBukuro .. Item_Tick_Killer2Shot (8 units): the
  strings and tables of RarryX, KannsyakuDama, PetitMonster, BossGaraga and
  Killer2Shot sit in WaraiBukuro's .rodata range, but in .text order with no
  padding, so separate units fit too. clCSPartsPlayDemo reads two strings of
  clCSScenePlayDemo (lane 3's range). Five units read teSingleton_clMenuInput_vtable_803FDF28
  and two read clTimeupDisp_data_804ECAC0: shared globals, not one file.
- The `sSpeedCurves` copies (63 of them, each at the start of a unit's
  .rodata) are not a reliable unit boundary: units that never included the
  header have none.

### C units that match as C++ (lane 2, 12-23 05:30Z)

ISESlot.c, KartItemRender.c and ObjGroup.c (joined into clCSOrgKartModel.cpp)
build as C++ now, so they use the real classes (ISESlot's constructor and
destructor, clCarObject, TornadoEffect, clCSOrgKartModel). What changed in
the code when a C unit became C++:
- A struct assignment copies member by member in C++ (`tmp = color` of a
  GXColor became four byte copies, a Vec three float copies), where C
  copies words. An initialization (`GXColor tmp = color;`) or passing the
  struct by value (ItemObject_SetDirection takes its Vec by value, as
  ItemTracker.h said) gives the word copy back.
- ISESlot_FrameUpdate's stack order (vec below its by-value copy) came out
  only with the aim step in an inline helper (AimItem).
- A call to an inline member (`camera.get()`) moved CarObject_ToggleCoinJump
  after the next function; `camera.p` keeps the order.
- In C++ `void (*)()` takes no arguments, so callbacks of other shapes
  need a cast.
- The C names of constructors and destructors come back through
  tools/extab_user_renames.json (`__dt__13TornadoEffectFv` ->
  VisualEffectHolder_Dtor, `__dl__FPv` -> MemoryManager_TimedFree). The
  renames only run for units with `extab_padding` in configure.py; without
  it the link fails on the mangled names.
- at_label_remap's snapshot is per path: copy
  build/at_label_snapshots/src__game__X.c.json to X.cpp.json before `apply`.
- car.cpp sees ItemObject as 0xEC bytes (its frame shrank by
  0x100 with an ItemObject local), so the 0x1EC-byte hit event views stay.

## Function-body readability, lane 1 (12-23)

`python3 tools/decomp_style.py [--unused]` counts decompiler leftovers in
src/game and include/game: placeholder parameter/local names, gotos, raw
`(char *)p + N` offsets, and (with `--unused`) locals MWCC reports with
`-w unusedvar`. It skips `#ifndef __MWERKS__` host code. Start 12-23:
names 97, goto 153, offsets 42, unused 40; after the first pass: 88 / 84 /
42 / 14.

- A goto chain that restarts a frame counter (`if (step > 0) { if (end >=
  start) goto reset; goto skip; } else if (end > start) goto skip;`) is an
  inlined method with early returns: `if (step > 0) { if (end < start)
  return; } else if (end > start) return; ...reset...`. A bool-returning
  helper or a `?:` condition does not match (MWCC materialises the bool).
  Used for ESCounter::Restart (EffectSteering) and ef_speed's RestartTimer.
- A lookup inlined into several getters with `goto check_entry` becomes a
  static inline returning the entry (ResourceTable_Find).
- A `goto done` out of a top-tested loop can be `break` (PathManager), but
  a `return` inside an inline function adds a jump to a shared exit.
- Kept on purpose: `goto fail` error paths (DVDLoad, clRipple, clSea,
  CoinSystem, ClSound, ClStream); clButtonLamp's on/off mask gotos (if/else
  becomes two tests); WarpDashMgr's `goto done` (moving `zone = -1` before
  the loop changes code); Item.c's `null_item` (returns `(int)item`).
- Most raw offsets are strided cursors or `jobj + 0x44` with matching notes;
  left alone.
- Many "placeholder" hits are colour channels (r/g/b/a) and ratios; names
  were only given where a caller or a field says what the value is.

`tools/reindent.py FILE` fixes code left in column 0 without moving lines
(so __LINE__ and the object stay the same); `--all` also re-indents lines
that have some indentation, but it disagrees with several existing case
styles, so check its diff. It handles `extern "C" {`, `#if/#else` braces,
labels and initializers; it refuses a file when a top-level declaration
would be indented. Whitespace-only commits go into `.git-blame-ignore-revs`.

Only 10 files still have unindented bodies, and none were re-indented,
because each one is patched by mkgp2-pc (port/patches/src/game/*.patch;
re-indenting breaks the next upstream merge) or held by another lane:
RaceVoice.c (patched, lane 3 range), CardCreate_Page.cpp and
Sci2Card_BuildRetryReceiptLine.c / Sci2Card_ReceiptTables.c (card units,
noauto work), Item.c, KartItem.c, ThinkBoxCreate.cpp, clFlow.cpp
(patched), clCSSceneNextRace.cpp (lane 3), objview/clRipple.cpp (1 line).

Files that mkgp2-pc patches (as of 12-23), to leave out of whitespace
sweeps; the patch names are older unit names, mapped to today's files:
BootDispatcher.cpp, CoinChallenge.cpp, CollisionFile*, CalcSoundDirection.c
(AutoDrivePath_Load), DVDLoad.c, Debug.c, Scene3D.c (DebugTextOutput),
DrawNamCamImage.c, EnemyItemTable.c, FlowDispatcher.cpp (Flow_TransitionTo,
MainGameLoop), GabyouItem*, Backup.c (GameBoot_Init), Item.c, KartItem.c
(ItemHandler_Star), KartFx*, MukadeItem.c, clCGameDK.cpp
(NokoNoko_CheckHitAndKill), PCBCheck*, SpriteHandle*, texPalette.cpp,
TaMode_FrameUpdate.cpp, EName3D.cpp (TexMgr_SetTextureW), ThinkBoxCreate.cpp,
clCSScenePlayDemo.cpp, clFlow.cpp, clFlowEntry.cpp, clFlowItem.cpp,
clFlowTitle.cpp, clGame.c, clGameBattle.cpp, clLineManager.cpp,
clsound/ClSound.c, clstream/ClStream.c, main.c, mapobject/*, objview/*,
clCSSceneAttract.cpp (Draw2D_*), sprite/Sprite.cpp, voice/RaceVoice.c, and
src/triforce acsocket.c, amnet.c, amsys.c.

## Named ids: include/game/GameIds.h (lane 1, 12-23)

One shared header for the ids the game keeps in plain ints: GameMode
(g_gameMode), CcClass (g_ccClass), CupId (g_cupId), CharacterId, FlowStep
(kart2 flow steps) and ItemId (ItemObject::kind). Variables stay `int`;
only the values are named, so the code does not change. Each enum's
comment gives its source string or table.

`python3 tools/enum_apply.py VAR_REGEX PREFIX FILE...` replaces literals
compared with, assigned to or switched on VAR by the PREFIX constants and
adds the include. Check its diff for range checks (`x < 0` should stay 0).
With ITEM_ it also turns "no item" zeros into ITEM_TEST (`item = 0`,
`itemId == 0`); put those back to 0 (lane 2, 12-23).

Not applied (left as numbers): files patched by mkgp2-pc (see the list in
"Function-body readability" above), lane 3's 0x8014-0x801D range, and
units other threads hold. Remaining literal compares/assignments at the
first pass: g_gameMode 113, g_ccClass 31, g_cupId 23, g_characterId 13.
Kept as numbers for lack of a name source: cup 0 (collision file "grd"),
g_roundIndex 0-7, SE ids (no name table in the DOL), item ids named "***".
BgmId (lane 3): the BGM stream ids, named after kBgmDspFilenameTable's
files, applied to the ClSound_PlayBgmStream / clStream_* callers and
WeatherSystem's per-cup lists (not in the mkgp2-pc patched files).
Voice ids (RaceVoice file table) have names but are not applied yet.
Range checks (lane 2, 12-23): `CUP_COUNT` (17), `CHARA_COUNT` (13) and
`CCCLASS_COUNT` (3) end their enums for checks written `x >= 17` and the
like; keep the comparison as written (`>= CUP_COUNT`, not `> CUP_DN_CHALLENGE`),
so only the spelling changes (`> 16` was not tried). The 15-row
character tables in clGame.c have no name (13 characters plus two rows).

## Flags and state numbers (lane 1, 12-23)

- `JOBJ_*` (all bits, sysdolphin names) live in game/types/HSD_JObj.h; the
  game's own assert strings ("!(jobj->flags & JOBJ_USE_QUATERNION)") match.
- ItemObject.h: `ITEM_STATE_SPAWN/ACTIVE/REACT/DONE` (state 0-3, the same in
  every item tick) and `ITEM_STEP_SETUP/RUN` for the switches whose first
  case sets up and falls into a case that only breaks. DrawEffect.h has
  `DRAWEFFECT_STATE_SETUP/RUN` for the same idiom. Other step/subStep/mode
  values differ per item and keep their numbers.
- clResultInterface::State (result scene per state) and clRsContinue::Route
  (scene per continue route) are class enums read off the scene each case
  creates.
- InputButtons.h names only the bits clInputJAMMA derives from the analog
  inputs (steer past +-0.6, pedals past 0.7). The cabinet buttons (0x400,
  0x800, 0x1000, ...) are cursor/decide in the test menus, but which JVS
  button each is stays unproven, so they keep their numbers.
- Applying: `ENUM_HDR=<struct header> python3 tools/enum_apply.py VAR PREFIX
  FILES`; check each receiver's type (a file can have several `self` types).

## Folding hand-expanded inlines (lane 1, 12-23)

- `python3 tools/dup_blocks.py [--names] [FILES]` lists runs of lines that
  repeat (data tables left out); `--names` ignores variable names.
- Shared inlines go in small headers included only by their users
  (game/ItemTimer.h, game/JObjInline.h): an inline added to a widely included
  header renumbers the @N extab names of every TU that includes it, and
  tools/extab_renumber.py rewrites extab_user_renames.json with json.dumps,
  which we do not run.
- game/JObjInline.h holds the sysdolphin jobj.h accessors under their HSD
  names (the assert line names each). Still local: KartPreview (different
  code), KartTireFX (SetScale also asserts "scale"), and units in lane 3's
  range or patched by mkgp2-pc.
- Does not match: a block whose locals sit higher in the frame than the
  caller's own. MWCC puts an inline's locals at the bottom of the frame, so
  these stayed written out: the challenge demos' follow-the-joint block
  (ChallengeDemoObj/Shell/Tornado/Ura, as a template too), and MathLib's
  Mtx44_GetYawOfPosZ / GetPitchOfPosZ / GetPitchOfNegX_Lean, whose bodies
  equal the AngleOf_* inlines of the _Padded variants.
- Also kept apart: CarBodyDamage's four identical *Mtx_Identity(m, zero,
  one) copies (one per merged-unit namespace; one shared copy at file scope
  changes the code), extlib's GXChannel_BindInline (calling
  GXChannel_Bind itself is not auto-inlined), and the per-item
  *_OrbitBack statics (separate functions in the DOL, constants differ).
- The clMenuInput accessor (GetInput / input_state): lane 3 moved the
  copies in clFlowCup, clFlowRound, clFlowRoulette, clFlowNamcam,
  clCSSceneNextRace and clCSSceneCardBrowse to game/MenuInput.h (MenuInput_Get). The `if (s == 0)
  return 0; return s;` form compiles the same as SINGLETON_INSTANCE. Kept:
  clFlowCard's GetInput (a local copy first changes the register),
  clFlowChara (declares g_pInputState as char * and expands it by hand),
  and the copies in shared headers and pc-patched files.

## Permuter marks: natural forms tried (lane 1, 12-23)

One pass over the permuter fakematch marks, starting from the plainly written
form each time (not from the permuter output). Word counts are from a
function diff against the target. One mark came off (acsocket
AcceptAddressOffset, by the real request layout). Skipped: ThinkBoxCreate
(lane 2), CardCreate_Page, RivalRun, clMnPopup, KartMovement (excluded).

- clNameDisp clNoDisp::Update: natural x-then-Value (nd1) is off by one lwz r30 scheduled after addi; pointer/local/reorder forms worse.
- DrawEffectKartFx EffectItemChainIndicator_Tick: loop written in the caller with Chain_BuildMatrix + Chain_UpdateEnds(e, ec, &ec[1]) is one swap off (mr r31,r28 before addi r30); RebuildHead-in-loop, local e, hoisted right all much worse.
- FlowKartPosition_private.h FKTextPosition: plain FKPosition by value 56 words off (x computed first); y-then-x assignment 64 off (stores interleave differently); constructor (x,y) 160 off.
- TireSprite DrawTireVertices: s->vx[i]/vy[i]/vz[i] forms (tu/tv temps, pointer p[0]/p[4]/p[8], indexed table) 52-60 words off; the base-register sharing does not come back.
- csSceneCoinMilage clGetCoinLine::Layout: SetDigitScale member inline makes the 12-19 branch match; the 23-30 branch stays 18 words off (FPR numbering) in the natural f = 1 - t/7 form, and with FlashAlpha/FlashStep(f, 0.2f) helpers it gets worse.
- PodiumPose PoseChar ctor: field copies 28 off (target loads both vectors before storing), struct copies 32 off; the stores come after the prop setup's calls, so an initializer list cannot be it.
- TaPassword ShufflePacked: every natural row pointer (g_taPasswordSwaps[s], *(t + s), via a rows pointer, int pointer + 2 stepping, indexed loop) is the same 18 words: register choice only (table in r6 instead of r3).
- clCSSceneAccolade ItemTrio_Init: h->parts[i] (with or without a local model pointer, &parts[i] cursor, for-increment of the table pointers) 44-48 words off.
- clRipple MorphNode ctor: the natural indexed loop (rp1) differs only by r30/r31 swapped between the handles[] cursor and the this cursor (44 words); reordering the arrays, a local h, a per-side inline helper all worse.
- clGame ctor CPU slots: one loop over g_raceKartSlots (unrolled by CW) puts every slot on the anchor register; the target uses a second base (r6) for slots 1-6, 72 words off.
- acsocket acModifyMyIPaddr (and the other acsocket/staging marks using AcSocket_GetStagingBuffer): target has 'addi r29,r5,0' (a zero-displacement add, offsetof(address)=0) before 'add bufAddr'; plain bufAddr+bufOff forms drop the addi and reschedule (65-93 words off).
- acsocket AcceptAddressOffset: REMOVED. Real type struct AcAcceptRequest { u32 length; u8 address[0x40]; } and (u32)((AcAcceptRequest*)(base + off))->address matches. acsocket_staging: &req->address[n] and (bufOff+n)->address drop the zero-displacement addi (25/43 off).
- acsocket acInetAddr/acConnect/acBind opt_lifetimes off: without it only one register differs (4 words); 'off += k->bufAddr' / 'off + k->bufAddr' get to 2 words (add operand order), separate address local / base passed into the stage helper / no local all worse. acModifyMyIPaddr without the pragma 30 off.
- ClSound SoundMgr_Play: calling the existing SoundQueue_Release instead of StopExistingVoice is 230 words off (register roles r30/r31 swapped through the bubble loop); also giving SoundQueue_Push its own cursor 247 off.

### Second pass: structure first (lane 1, 12-23)

- FKTextPosition (FlowPanel_SetPos): the stack frame is 224 bytes against 160 for plain FKPosition: texts 0 and 1 each keep two 8-byte temporaries (the return value at 88/92 and the by-value argument at 176/180), copied as words, Y first. A plain copy constructor (y then x) lets CW elide both copies. So the original text-position type had a copy that CW could not elide; not found which.
- TireSprite DrawTireVertices: the single base register comes from a real 2-D layout, float vertex[3][4] (axis, corner) in place of vx/vy/vz, with kEnemyFaceUVs[4][2] indexed by the loop counter. With tv computed before tu (both locals), only one FPR pair is swapped (24 words, from 60). TireTexCoords(u,v) four-store helper, TireVertex helper, operand orders: worse.
- clCSSceneAccolade ItemTrio_Init: it has no callers in the source and returns h, so it is most likely the TripleHolder(int arg, float x, float y, float s) constructor (no this-null check, same length). As a constructor with h->parts[i] and the three table cursors the code is the same apart from register numbers: the parts cursor gets r31 where the target has r28 (the target allocates scale, pos, rot, then parts). A user cursor clCSModel **part = parts gets r28 but loses the +4 displacement (20 words). Renaming it needs a symbols.txt change, so it stays.
- csSceneCoinMilage clGetCoinLine::Layout 23-30 branch: REMOVED. f = (flashTimer - 23) / 7.0f, then 300 * (1 - f) and 0.2f * (1 - f) + 0.8f matches (the fade-out written from its progress, like the 12-19 fade-in).
- PodiumPose PoseChar ctor: natural form found (lane 3 asked before landing). The prop refcount pair is static inline PodiumProps_Acquire/Release (the destructor releases after the model, so the pair is a helper of its own); fields assigned plainly; rot is const Vec3 * (loads of rot are scheduled before the pos stores). 20 @N keys renumber.
- ClSound SoundMgr_Play: writing the stop loop in place in SoundMgr_Play with the function's own queue variable is also 247 off; the target's bubble loop gives the found slot's cursor the register that SoundQueue_Release gives to q, so the caller-owned cursor stays the only form found.
- Accolade: a per-part inline InitPart(parts[i], ...) gives the same register order as the indexed form (48).
- clGame ctor CPU slots: slot 0 written out with the constant index (RACE_SLOTS[0], no slot = 0) and the loop over 1..6 is 4 words off: slot 0's charId/unused08/kartVariant go through r25 where the target uses the loop's r6. The 24 orders of slot 0's stores all give the same code.
- FKTextPosition with only a user destructor: 228 off (copies elided differently, frame 215 words long).

### Non-permuter marks above 0x801D0000, structure first (lane 1, 12-23)

- clEnemyThink KartController_Update scale: REMOVED. for (i = 0; i < 3; ++i) scaled.m[i][i] = 1.2f; (CW unrolls it). The two baseRow OR marks with plain baseRow then differ by one mr's position each; TransformRearPoint without its one-step loop and the left/right terrain query (plain, wheel[2] array, loop) 100-240 off.
- clEnemyRunInterface SetScaledWallVector: the corner offset site matches naturally (scaled.set(offset); then x/y/z *= self->scale), but the wall push site needs the two-set form (in place 18, copy ctor 18, single scaled set 38, set then set from push 30), so the helper and its mark stay.
- ItemAliasSprite::Draw: a shared per-handle helper (by handle value 184 off, by index 178 off) is further from the target than the one-element range; the receiver's late creation is still the only lead.
- Vec operator hypothesis (12-23): Vec3c_Dtor (0x80036E40, the empty inline destructor of a float triple) is referenced from the extab of KartMovement (55), clEnemyRunInterface (20), auto_ONKARTHIT (19), EnmyFaceEffect (16), CarBodyDamage (15), clPlaneHitManager (14), clEnemyFace (12), WarpDashMgr (8), clEnemyThink (5) and a few more; our builds already emit the same entries, so the destructor-bearing vector types are already modelled. A value-returning operator* on PhysicsCollisionVec (which has that destructor) at the wall push site adds temporaries and cleanup actions (440-484 off); the target's extab has none there, so that site never built a temporary of a destructor type. FlowPanel's extab has no destructor actions, so FKTextPosition is not a destructor type either.
- apply_push: the copy source self->push is a PhysicsPlainVec while the parameter is a Vec, so the natural `push = self->push` needs push typed PhysicsPlainVec; with that, CW drops the copy's stores that set_vector overwrites (229 against 241 words, 96 off). The target keeps both sets of stores, as if the first copy went somewhere CW could not see as dead.

### Source-shape and permuter marks, second pass (lane 3, 12-23 evening)

- clNoDisp::Update (clNameDisp.cpp): REMOVED. `scale->Value()` twice
  through the owning pointer, in place of a local `clFloatCounter *y =
  scale.get()`, and a plain `g_nameDispPlatePos[index]`: the target's
  schedule. Keep the local only when a match needs it; an extra pointer
  local moves loads.
- clEzNamCamCount::Update (NamCamFlow.cpp): REMOVED. `0xFFFFFF00 |
  (unsigned char)fade->Value()` gives the rlwimi now (the counter types are
  real classes since). FlowPanel::Update's two `__rlwimi` (not marked) stay:
  the same form is 24 words off there (a float-to-int source).
- FlowPanel ShowPanelIcon: FKShowIcon / FKShowIconAt / Show with the sum in
  a local: 8, 8, 132 words off (x and y swap f0/f1). SetPanelIconPosition
  with a plain `icon->y = position.y`: SetPos 46 off.
- amcoin AmCoin_ApplyConfigBytes: `CoinTable + tmp.coinSetting`,
  `&CoinTable[tmp.coinSetting]`, an `(int)` index: 22 off; `src[3]` 35.
- clEnemyRunInterface KartCollisionCheck: `if (HasCollisionFlag(..))`, a
  plain mask test, the bus's mask, a bool-returning helper, a byte local: 94
  off; `== 1` 57. AI_CalcRivalAvoidance with `&candidate.position` in both
  raycasts: 100 off.
- clMrrDisp2 CalcCenter: `RivalVector projection(end); projection.Scale(amount);`
  (Scale: `x *= s; ...` or through three locals) is 12 words off, only x's
  load moves (target loads x first, into f6); `s * x` order 14, z-first 32,
  `end * amount` 366, the four-float constructor without the copy 27.
- DrawEffectKartFx EffectItemChainIndicator_Tick: the loop written in place
  (`for (i = 0; i < 5; i++)`, `Chain_UpdateEnds(CHILD(c, i), ec, &ec[1])` or
  `ec + 1`) is 2 words off: `addi r30,&ec[1]` comes after `mr r31,r28` where
  the target has it first. A named `Vec *right` (any declaration place, or a
  block): 291 off.
- clCarObject::Collide (car.cpp) second owner test: REMOVED. The volatile
  cast was standing in for the smart pointer: `this->driver->itemBus->mask`
  (operator->) reloads the bus pointer and flags; the other three tests keep
  `drv2` / `vf`. All four through `this->driver->` is 85 off. Lesson, also
  from clNoDisp: a mark that reloads through an owner may be an
  operator-> / .get() access, not a volatile.
- DListUtil ShiftWindow: plain `head->x = head[1].x` is 2 words off (pos[1].x
  read through `older` in r25, the target reads the frame slot 20(r1));
  `older->x` 16, struct copies `*head = *older; *older = *newer;` 52,
  `head[0] = head[1]; head[1] = head[2];` 238.
- KeyBoard.h KeyboardGroups (solved): there was no wrapper class.
  `KeyBoard::groups` is a plain `std::vector<KeyGroup>` member built with
  `groups(5)`; the function called ~KeyboardGroups (0x801C1CE8) is the weak
  `std::vector<KeyGroup>` destructor (two `this` tests: vector, then
  __vector_imp, then the deleter call), and ~KeyBoard's two `addic.` tests
  are the same chain inlined. A wrapper with the vector as its private base
  added one more level. The "+0x20" seen before was not .text: the vector's
  `T()` default argument is a .bss template whose @N key moved, so the
  extab_user_renames keys of clFlowCard (bss, data, rodata and extab alike)
  had to be renumbered; they were mapped by section and offset between two
  objects built with the unit's @N renames removed.
- clCarObject::Collide impact midpoint: REMOVED once the owner test above
  went through operator->: `mx = 0.5f * (rm[0][3] + pB[12]);` per component
  (or `(...) * 0.5f`) matches; the y-first locals were compensating for the
  volatile. clCarObject::ApplyImpact's unmarked `(ItemEffectBus *)` cast on
  `this->driver.p->itemBus` is `this->driver->itemBus` too. Its marked d
  reload is still open: `proj = -(pw · d)` 30 off, `mtx[8..10] · d` 60.
- ThinkBoxCreate ~AISystem: indexed loops (`delete Read_U32[i]` 7..0,
  `ResetRecordSlot(&g_aiPairRecords[i])`) are 158 off with the pragma and 76
  without it.
- clEnemyThink with every `.p->` written `->` builds the same; with that,
  the plain left terrain query (924) and TransformRearPoint without its
  one-pass loop (335) still change main.dol.
- FKTextPosition copy constructors: `y = o.y; x = o.x;` or `x; y` 204/160 off
  (Open/SetPos), `: FKPosition(other) {}` 48/48, a struct assignment 220/184.
- clGame clGame ctor CPU slots: one loop over 0..6, or slot 0 written with
  `[slot]` everywhere: 140 off.
- RaceVoice `_pN` calls (solved, 12-24): the unit is one TU (one .sdata2
  pool for 0x801A1798..0x801B70EC with no repeated constants), so there is
  no unit boundary behind the three marks. It builds with `-inline noauto`
  instead: every earlier-defined function is then called directly, and only
  BgmStateTimedOut, compiled in place (its 8.0 before TickItemAttackCall's
  2.5) and inlined into Race_PerFrameTickAndAudio, sits in `#pragma
  auto_inline on`. CheckGoalTrigger returns unsigned char (the caller tests
  `clrlwi.`); its own code is the same.
- clEzMenu counters (solved): the unit renamed FlowScene.h's counters to
  FlowFader / FlowFaderI and declared them again at the end. One
  declaration now: types/clCounters.h takes its base from
  types/clCounterInterface.h, with knobs CLCOUNTERS_INLINE_BASE_DTOR and
  CLINTCOUNTER_DTOR_KEY. Under -sym on a weak inline destructor's .text is
  filed under the header that defines it, so the base must stay in
  clCounterInterface.h (defined in clCounters.h, its weak copy shared a
  section with __sinit and could not be stripped). Losing the weak
  FlowFaderI dtor renumbered the extab keys: +2 for @192..@966, -6 from
  @1012, @995/996 unchanged (extab_renumber said RISKY, so shifted by hand).
  NamCamCounters.h (NamCamFlow) and clFloatCounter.h (HitMessageOverlay,
  both -sym on) then folded in too with CLCOUNTERS_INLINE_DTORS: only the
  base has to sit in its own header. clNameDisp's ten-pure-virtual clCounterInterface is a second class
  of the same name in the target, so its rename stays.

### Per-function compiler-setting marks against unit-wide settings (lane 3, 12-24)

Each pragma below was removed and the unit rebuilt with one unit-wide change
at a time: the matching `-opt no...` flag for the whole unit, `-sym on`,
`-inline noauto`, `-inline deferred`, `-O4,s`, compilers GC/1.3.2, 2.0, 2.5,
2.7 (and `-proc 603/603e/604/750/7400/generic` for the scheduling 603
ones). Compared function by function with `-sym off` added (a `-sym on`
unit otherwise shows section noise). None matches; the pragma stays.
Remaining functions off without the pragma, then with the unit-wide flag:

- clFlowCourse (opt_propagation, Update and ~clFlowCourse): 2 functions;
  `-opt nopropagation` fixes both but breaks Draw, the ctor and
  CourseBanner_Update. One push/pop over both would cover
  CourseBanner_Update too.
- EnmyFaceEffect DrawPoly (lifetimes + propagation): 1; unit-wide 4 others.
- clCSSceneCardBrowse DrawTimeAttackData (loop_invariants): 1; `-opt
  noloop` breaks the other three Draw*Data.
- clCrsDisp ~clCrsDisp (common_subs): 1; `-opt nocse` breaks three.
- clEnemyThink Collide (common_subs): 1 (+ the AIOwn dtor noise); `-opt
  nocse` breaks ApplyIncomingItem and KartController_Update.
- clMrrDisp2 ItemPanel_Draw (lifetimes): 1; unit-wide breaks two.
- clNormal3D clNormal3D_Exec (lifetimes): 1; unit-wide breaks
  ObjectTree_BlendOrCopy.
- csSceneCoinMilage (propagation + lifetimes): 2; unit-wide breaks 19.
- RainScreen Draw (propagation): 1; unit-wide breaks the ctor.
- VolumeCalibration clCab::Update, WarpDashMgr clWarpAutoRun ctor
  (scheduling 603): 1 each; no `-proc` value fixes them without breaking
  others.
- CardData_InitDefaults epilogue (natural fall-through): 2 lines off under
  GC/1.3..2.7 and with `-inline deferred`, `-use_lmw_stmw on`, C++, `-sym
  on`, `-O3`, `-inline off`; 1.0..1.2.5n, 3.0a3 and `-O4,s` are far off.
- clMiyoshiCardCreate Update `return status == 3 ? -4 : -2;`: 7 off under
  GC/1.3.2, 2.0, 2.5, 2.6, 2.7, with `-inline noauto` and with `-sym on`.
So these are real per-function settings (or code the compiler would only
give with them), not a unit setting written per function as RaceVoice's
`-inline noauto` was.

## C units that hold C++ become .cpp (lane 2, 12-23)

79 of the 322 non-autodata `.c` files in src/game show C++ traces (mangled
names written by hand, `#pragma cplusplus on` regions, vtables, constructor
and destructor shapes). Done in this round:

- Hand-written mangled names or stand-in classes removed: ZoneList (ZoneVolume
  members), bbox/BBox (octree node ctor/dtor, `delete`), ClRomTable_PurgeAll
  (`delete found->rom`), RenderTargetSingleton (RenderTargetHolder ctor),
  KartPreview, ItemSelect (`new`/`delete ItemSelectChildSprite`, the 0x44-byte
  stand-in class and its rename go), BiribiriLand and RivalRun (the unused
  clCGame dtor/vtable externs go; the dtors delete g_drawManager,
  g_screenEffect and g_itemBoxManager through clDrawManager, clScreenEffect
  and VObj).
- FaceIcon_Reset.c joined EName3D.cpp: the empty `FaceIcon::Reset` sits right
  after `__sinit_EnmyFaceEffect_cpp` (a static initializer is the last function
  of its unit), and EName3D.cpp already held `FaceRing::Reset`, written as
  `clENo3D::Reset` plus a rename. Defined last under `-inline deferred` it
  lands first, at 0x802300C8.
- Mechanical `.cpp` with tools/c_to_cpp.py: CObjLineBuffer, InputMgr, Metrics,
  clMiyoshiCardCreate, TransparentDraw, PcbListener, CardPrinterChecker_Draw,
  CardSave_Tick_CaptureAndStart, card_save_trigger, RaceContext, WarpDashMgr,
  ChallengeGoalCamera, csAnim, csAnim_Reset, ResultFx, FlowPanel, LampTester,
  OrthoCam, PcbConn, Backup. Every move is listed in docs/notes/unit_moves.md.

What breaks when a C part is compiled as C++, and the fix that kept the form:

- .sbss/.bss order: a C unit emits its zero data in reverse definition order,
  a C++ unit in definition order. Write the definitions reversed (OrthoCam,
  Backup, BBox, RenderTargetSingleton).
- `void *` does not convert implicitly: cast at the call (PcbConn) or give the
  declaration the real type.
- `L"..."` is `const wchar_t *`: Backup's `wchar` is `wchar_t` now.
- Stale `@N` keys: run `at_label_remap.py apply --write` on the `.cpp` with
  the snapshot copied from the `.c` name; a build can match with stale keys
  and break at the next edit, so check that apply reports 0 keys.
- A `delete` through a stand-in class can only become the real class if the
  real class has its destructor in the same vtable slot. BiribiriLand's car
  stays `BiribiriCarVirtual` (dtor in slot 2); clCarObject has more virtuals
  before its dtor.

Left as C, with the reason:

- TornadoEffect: calls `TornadoEffect_ClearItemVisual` through an
  unprototyped declaration with two arguments where the definition takes
  three; C++ cannot call it that way without adding `li r5,0`. This is
  evidence that the original was C.
- AnimState: as C++ the static inline `AnimState_InitEntries` is no longer
  inlined into `AnimState_Init` (0x2FC body); the C inliner takes it.
- Scene3D: as C++ the unit emits `clCamera::PrintTypeName` (0x2C) itself and
  `CObj_ProjectPoint` is 4 bytes shorter.
- PCBCheck: nested `#pragma push`/`pop` with `cplusplus` and `exceptions`
  switches; the converter does not untangle it yet.
- Terrain (Terrain_WallEdgeTest differs) and Sci2Card_BuildRetryReceiptLine
  (compile errors) not looked at closely.
- Second pass (06:40Z): ItemObjectManager, SuikaBallObj, BtMode_RenderFrame,
  ItemAliasSprite, KartPreviewObj, StrPcbDevice and KartItem became .cpp.
  KartItem needed `(void *)` on the literals of its raw CharacterEntry
  tables and Cull_SphereInFrustum.h's `struct Vec3f` tag replaced by the
  typedef; its Update/Draw/Show calls of clFAllDisp, clMslDisp and clRubDisp
  are member calls now (clRubDisp got a header). CreditMgr, BananaTriple,
  Item_NezumiBakudan, Item_NiseMarioCoin and LapBanner differ or do not
  compile as C++. No conversion added a permuter or fakematch mark; the two
  in FlowPanel were in the .c already.
- First pass, not tried: units other lanes edited in the last 90 minutes (StrPcbDevice,
  CreditMgr, LapBanner, BtMode_RenderFrame, DrawEffectSpriteFx,
  ItemObjectManager, BananaTriple, Item_NezumiBakudan, Item_NiseMarioCoin,
  SuikaBallObj, KartPreviewObj, CoinSystem, ItemAliasSprite, KartItem),
  Item.c and clGame.c (mkgp2-pc patches), PodiumPose (owned), SpriteSlot and
  0x80140000..0x801D0000 (lane 3). In that range zprobe/ZProbe.c is a C++
  class: `__dt__6ZProbeFv` is written as a C function, `ZProbe_Register`
  leaves r3 alone like a constructor, and LensFlare.cpp's `FlareState`
  (renamed to both) has the same layout with `next` hidden in `pad78`.

### PlayerData_AllCupsCleared3rd stays its own GC/1.2.5n unit

The target unrolls the 8-step loop and keeps a pointer increment per step:
`lbz r0,442(r3)`, then six times `lbz r0,443(r3); addi r3,r3,1`, then
`lbz r0,443(r3)`. The natural loop (`p->cupRank[cc][i] < 4`, as C or C++)
gives exactly that on GC/1.0 through 1.2.5n and folds the increments into
offsets 442..449 on every compiler from 1.3 on (1.3, 1.3.2, 2.0, 2.5, 2.6,
2.7, 3.0a*). On GC/2.6 no form gives it: a pointer cursor (`*r++`, `r[i]`)
leaves one `addi`, `int i` in the loop header and `<= 3` change nothing, and
neither do `-opt nopeephole/nostrength/noloop`, `#pragma peephole off`, `-O3`
or `-O4,s`. So the difference is the compiler generation, not inlining or
types: the function was built by an older compiler, as a unit of its own, and
PlayerDataCard.cpp + PlayerData_AllCupsCleared3rd.c + PlayerData.cpp are not
joined.

## Tricks without a mark, and hand-unrolled loops (lane 1, 12-23)

`python3 tools/odd_scan.py src/game include/game` counts rarely-natural
constructs (one-step loops, `do { } while (0)`, `(void)`, `x = x`, `+ 0`,
`volatile`, `register`, pointer/integer round trips, per-function optimizer
pragmas, PowerPC intrinsics) and splits them by whether a `fakematch`
comment sits from 12 lines before to 4 lines after; `--list KIND` prints them.

What the first pass did:
- Per-function `#pragma opt_*` / `optimization_level`: 23 unmarked sites
  outside other lanes' units were each built without their pragma. One was
  not needed (resultscene clStaffrollTask::Update, removed); the other 19
  now carry `fakematch (pragma)`. A pragma for a whole file
  (CollisionFile.cpp, ItemSelectAllowed.c) is left as a plausible build
  flag. Still unmarked on purpose: `on`/`reset` lines, `inline_max_size`,
  `optimize_for_size`, other lanes' units and pc-patched files.
- `volatile`: most unmarked hits are the MSL sqrtf idiom
  (`volatile float y;` after `__frsqrte`), extern hardware/OS globals and
  `*(volatile u32 *)0x800000F8` bus-clock reads; those are natural. The
  tricks (car.cpp's bit-reference proxies, timer record, CSE-defeating read,
  velocity spill; Terrain's offsetX view; clActionDelay::Step's out) now
  carry marks.
- `__rlwimi(0xFFFFFF00, a, 0, 24, 31)`: plain `0xFFFFFF00 | (a & 0xFF)`
  matches in KartInfoPanel and clCSSceneAccolade; NamCamFlow still needs the
  intrinsic (marked); FlowPanel (lane 2) and ChoicePanelInline.h (fable
  thread) untouched.
- One-step loops over a one-entry array (clCSSceneGetRace, clFlowRoulette)
  and over one peer (PCBCheck) read as the original's constant-count loops;
  left alone. RaceVoice's `do { } while (0)` lines are expanded macros in a
  pc-patched file.
- Hand-unrolled runs (a scanner for 3 or more consecutive lines
  equal but for a counting index; 536 runs, mostly x/y/z or 4x4 maths kept
  as written): runs of 4 or more were rewritten as loops one at a time and
  built. 16 runs of 5-32 stores and 20 of 4 (item/effect timer ticks,
  pointer clears) became loops; 16 four-store colour writes were the
  inline ResCtrl::SetColor written out and now call it. clEnemyThink's scale
  diagonal (`m[i][i] = 1.2f` for i < 3) removed a mark the same way.
- Pitfall: comparing only `.text` disassembly misses extab changes; a loop
  in clCGameKP's constructor matched the text but changed the extab (and
  moved RaceScene_RenderFrame), so always finish with the full DOL build.
- Not loops after all (worse as a loop): PlayStats copies, PreloadItemResources
  opens, clFlowFigure/clFlowFigureBT, clFlowKart_Init destroys, clCGameDN.

### The marked function pragmas and volatiles, second look (lane 1, 12-23)

- Every per-function pragma was also tried over the whole file. Two still
  match that way and are now file settings without a mark:
  `opt_propagation off` in BootDispatcher.cpp and `optimization_level 3` in
  clRecDisp.cpp. clEzMenu and RainScreen match in .text file-wide but the
  DOL differs, so they stay per function.
- The others are all `opt_*` switches (common_subs, propagation, lifetimes,
  dead_assignments, strength_reduction, loop_invariants); none turns off
  auto-inline, scheduling or peephole, so the 512/30 inline rule and asm
  seams do not explain them. Moving the start of the pragma earlier, or its
  end later, breaks the match at the first neighbouring function, so they
  are not a hidden boundary between two original files (tools: ranges were
  tried for CourseEnvironment, clCSSceneCardBrowse, clEnemyThink, clNormal3D,
  clPlaneHitManager, clMrrDisp2, EnmyFaceEffect).
- The marked volatiles in car.cpp, Terrain.c and
  clActionDelay::Step are stack locals or plain reads of collision data, not
  variables an interrupt or another thread reads, so they keep their marks.
  clActionDelay: plain `float out`, `float out[1]`, a pointer copy and a
  one-member struct all let the inlined Pop keep the value in a register.

## Data tables by name (lane 1, 12-23)

- `tools/table_enum.py FILE TABLE PREFIX` writes the ids in one initializer
  as `include/game/GameIds.h` names (`--cols`, `--width` for struct rows and
  flat arrays); `--row-comments [BASE]` writes one row per line with the id
  name of row BASE + i (0 for tables read with `[g_cupId]`, 1 for
  `[g_cupId - 1]`; check the reader first). It flattens rows that already
  span several lines, so rename an existing `/* cup N */` by hand instead.
  A brace-elided 2-D array (`int t[13][2] = { a, b, c, ... }`) needs its
  rows written out by hand.
- `tools/float_lits.py FILE [TABLE...]` writes `1.79999995f` as `1.8f`
  (same float). Run on src/game and include/game except files the PC port
  patches, card/PlayerData units, parked units and LUT_Trig.c.
- Done 12-23: ItemClassRow (selectable), g_roundItemTable, g_multiItemByCount
  (now [box][count - 1]), every KartCond row of clEnemyParam (mode, cup, cc
  class), g_aiItemLists, g_itemTargetingTable rows, per-character tables in
  DrawEffectKartFx, BananaField, FaceEffect, KartAudioChannel, MiniGame,
  clFlowChara, clFlowKart_Init, per-cup tables in CSPartsResultStage,
  CourseUiTables, clFlowRound, clCSPartsTARanking, RaceScene_RenderPass.
- Left, with the reason: RaceVoice, EnemyItemTable, clGame's
  g_courseParamTable and GabyouItemHeld's `kind == 0x31` (the PC port patches
  those files); g_itemUnlockGrid goes through
  PlayerData_ResolveUnlockedIdByIndex, so it may hold unlock indices rather
  than item ids (not settled; its rows mix unrelated items);
  RowLayout a/b/c and RoundResPair a/b are the resources of sprite parts
  0x19AC/0x19B0/0x19AE, whose names nothing in the game shows.

## Member functions with free-function symbol names (lane 2, 12-23)

- A matching main.dol does not check symbols.txt names. A free-style alias in
  symbols.txt for a real member function comes from a `"mangled": "Alias"`
  line in tools/extab_user_renames.json in the defining unit. To give the
  symbol its mangled name, rename it in symbols.txt and the name tables (the
  identity line then goes), and check with `python3 -I tools/symcheck.py NAME`
  that main.elf has it at that address.
- Skip an alias that a source file still defines as a free function (a
  stand-in class's constructor mapped onto it, as in clCSSceneAttract's
  lists), or that a C unit or a mkgp2-pc patch calls.
- Do not rename a word that is also a unit file name with a plain text
  replace: `src/game/RaceScene_RenderPass.cpp` is a key of the renames json.
- A caller that read the old free function's result as a byte needs the
  member to return `unsigned char` (KartPreview::AnimHoldShell) or `int`
  (clEnemyItemDegu::GetItemType) as the caller compares it.

## Host compiler check before a push (lane 1, 12-23)

The PC port (mkgp2-pc) compiles this tree with clang. A change can keep
main.dol identical and still break that build; the next upstream sync then
has to find and fix it. Check the units you touched before you push:

    python3 -I tools/host_check.py              # units changed vs origin/main (and users of changed headers)
    python3 -I tools/host_check.py src/game/Foo.cpp --show   # clang's messages with line numbers
    python3 -I tools/host_check.py --all        # every unit, about 10 s

It needs a mkgp2-pc checkout for the port's flags and compatibility headers
(`$MKGP2PC`, `../mkgp2-pc`, or a shallow clone it makes in build/mkgp2-pc).
It exits 1 only for a unit that is not in tools/host_check_baseline.txt or
has more errors than listed there. After fixing a listed unit, lower the
baseline with `--all --update-baseline`. 12-23: 62 failing units before,
9 after (663 / 672 accepted).

What the fixes look like (all keep the objects identical):

- A template or `operator new` in a header that a unit includes inside
  `extern "C" { }`: wrap it in `extern "C++" { }` in the header. MWCC takes
  templates under C linkage, clang does not. Never wrap the whole header:
  its plain function declarations must keep C linkage.
- A mixed unit (`#pragma cplusplus on/off/reset`) is one C++ file for clang.
  The parts MWCC compiles as C need `C_REGION_BEGIN/END`
  (include/game/types/c_region.h, `tools/c_regions.py`). Count `reset` as
  "back to what it was before the last on/off", which `c_regions.py` gets
  wrong when resets nest (CoinSystem.c, Scene3D.c, BananaTriple.c,
  SpriteHandle.cpp, Tachometer.c were placed by hand).
- Code in a C part still compiles as C++ on the host, so `void *` to a typed
  pointer needs a cast: `(HSD_JObj *)Object_GetRootJObj(obj)`. A function
  passed as `void *`: `DrawEffect_SpawnDirect((void *)Fn)`. A string in a
  `void *` table: make the table `char *` when it holds only strings and
  nulls (clGame.c), or cast the strings when it is a record table in
  disguise.
- A function MWCC calls with a struct by value but defines by address
  (docs/notes/port_abi.md): owner headers declare the MWCC form under
  `#ifdef __MWERKS__` and the definition's own form in `#else`. A unit with
  its own `_ByValue` wrapper keeps it; after a unit merge, delete the second
  copy of a wrapper (only the `#else` branch).
- Data headers (tools/data_header.py) put their block in `extern "C"`: MWCC
  does not mangle data, clang checks that all declarations of a name agree.
- Pointers to member functions: `PMF_CLEAR(pmf)` for `pmf = 0`
  (include/game/types/pmf.h).

Left in the baseline on 12-23, with the reason:

| unit | why |
| --- | --- |
| Item.c, KartItem.cpp, nokonoko/NokoNoko.c, voice/RaceVoice.c | a non-void function that falls off its end (`Item_OrbitAnchorKart`, `ItemHandler_Star`, `NokoNoko_CheckHitAndKill`, `RaceVoice_OnItemUse`); a `return` changes MWCC's code, so mkgp2-pc's port/patches add it |
| sysdolphin/baselib/debug.c | PowerPC `asm` function; the port replaces the unit (port/nogfx/os_min.c) |
| CardCreate_Page.cpp, RivalRun.cpp, car.cpp, kartmove/KartMovement.cpp | parked units (docs/open_work.md "Do not touch without asking"); linkage of a few data names and functions, an `extern "C"` brace that only MWCC opens, three dtors declared with other types in cmd.h. Small; whoever takes the unit fixes them |

Data that mkgp2-pc's own code reads by name with `extern` (port/platform):
keep these defined at file scope with external linkage, under these names.
A local `static` view that refers to `::name` is fine; renaming one means
editing mkgp2-pc too (list it in docs/notes/function_renames.md).

    g_SpriteHandlePool g_accelRange g_backupData g_brakeRange g_carObjects
    g_currentSceneState g_glyphTable g_isCommHost g_namCam g_pathManager
    g_raceEnded g_raceTimeRemaining g_steeringMaxRange
    g_flowDispatcher g_pcbBroadcastSlot g_taPathManager g_vsPathManager
    g_vsMyPcb g_spriteList

(The last six still have their old names in mkgp2-pc: FlowDispatcher_Create_bss_806D0F80,
PCBComm_BuildBroadcastSlot_bss_805A60C4, TaMode/VSMode_FrameUpdate_bss_*,
lbl_806CF140, lbl_806D1500.)

## sysdolphin assert strings as char objects (lane 1, 12-23)

Most sysdolphin units (tobj.c, mobj.c, lobj.c, cobj.c) still pass named
char objects to `__assert` (pooled .data blobs for longer conditions) and
redefine HSD_ASSERT per segment.

texp.c (solved 12-23 evening, lane 1): its five short strings are literals
now ("texp.c" through `#define __FILE__ "texp.c"`, the rest through
`#cond`). Two things were wrong. TevAlloc/CnstAlloc sit right after
HSD_TExpGetType, as in the melee source; they are inlined everywhere, so
moving them does not move .text, and their "texp" then comes before
FreeList's "0". And "tevdesc" belongs to `HSD_ASSERT(0x650, tevdesc)` in
HSD_TExpCompile: texp_compile.c was the tail of texp.c (it only had .text
and read texp.c's strings), so it is merged back. The .data blobs went the
same way: the `char *strings` base of two functions is what MWCC does by
itself for three or more literals in one function.

Same evening: tobj, lobj, cobj, mobj and texpdag. What it took, per unit:
one `__FILE__` literal and a `#cond` HSD_ASSERT instead of the line-keyed
macros; function statics back inside their function (texpdag's c_in/a_in/
args, cobj's up vectors defined beside their users) so literals interleave
with them; header-style alloc functions extern again (lobj's HSD_LObjAlloc,
inlined anyway); and the melee functions that have no caller in this game
(Set*DefaultClass, HSD_LObjSetPosition/SetInterest) compiled again, because
their asserts are the unreferenced strings in the target. That last step
needs the unit's .comment: mobj.c is linked without it
(postprocess_data_alignment.py), so the linker keeps an uncalled function
there and its two toon strings stay named.
Sites that already use `__FILE__` and a literal (dobj.c) convert
cleanly; id.c and util.c carry their own typedefs and cannot include debug.h
without a header cleanup.

## Weak inline functions in a .c unit with C++ regions (car.cpp, 12-23)

CW emits a pending out-of-line inline function (an inline destructor that
an EH cleanup action needs, e.g. `__dt__7CmuQuatFv`,
`__dt__15StlInsNodeGuardFv`) right after the next function definition. If
that next function is compiled as C (`#pragma cplusplus off`), the weak
function gets no extab entry; if it is C++, it gets one, whatever
`#pragma exceptions` says around either definition. That is why
car.cpp keeps CarObject_FrameUpdate (after
CarObject_MainUpdate) and the tail StlList_InitEmpty /
KartMovement_UpdateBoostVisualBlend (after StlList_InsertBefore) as C: an
extra extabindex entry renames every later `@etb`/`@eti` and breaks the
DOL. Check with the extabindex relocation list of the raw object (compile
command without the postprocess steps).

A function-local `typedef struct { int a, b; } Pair;` copied with
`*(Pair *)&x = *(const Pair *)&y;` schedules differently in C++ than in C;
a file-scope struct type copies the same in both.

Inline budget: CarObject_MainUpdate is one `always_inline` body
(CmuMainBody) with nested inlines. Three extra `AIOwn::get()` calls in it
were enough for CW to emit CmuMainBody and CmuRotateByAxis out of line;
reading the member (`guard.p`) there keeps the body inlined.

AIOwn accessors and codegen (car.cpp): `get()` and `operator->` are inline
member functions, and calling them is not free in this unit. In a function
under `#pragma exceptions off` an inlined call made CW emit a compiler
extab entry for the function (KartItem_ApplyImpactImpulseAndRumble,
KartItem_PerFrameStep), and in about ten functions the calls moved register
allocation. Those functions read the member (`movement.p->x`); the others
use `get()` / `->`. Check a conversion with the extabindex relocation list
of the raw object and the per-function diff of main.dol.

## Real MSL templates in a unit with C regions (car.cpp, 12-23)

car.cpp became an MslObject and its Bitset_* helpers the weak members of
the real `std::vector<bool>` (MSL's layout {capacity, size, data} and
`reference {vec_, pos_}` are exactly the old view and its dead stores).
What it took:

- MWCC instantiates templates at the end of the unit, with the pragmas in
  force there. A unit that ends in a C region (`#pragma cplusplus off`) or
  with `#pragma exceptions off` fails ("name has not been declared",
  "exception handling option is disabled"); end the file with
  `#pragma cplusplus on` and `#pragma exceptions on`.
- A function that needs template instantiation is generated at the end
  too, so it can inline functions defined later in the file (Bitset_Init
  inlined Bitset_MaxSize while it threw the real `std::length_error`
  written by hand). With the real template members this solves itself.
- The weak copies of `std::exception`/`logic_error`/`length_error` (vtables,
  RTTI, base lists, destructors) that another unit owns in the target are
  emitted here as well; mwld drops them, but tools/data_order.json and
  tools/extab_order.json must list them, or the whole reorder is skipped.
  The unit needs `"__nwa__FUl": "AllocArray"` (`_MSLstring` uses new[]).
- Stand-ins for MSL types in game headers clash with the real headers
  (placement new, std::length_error, std::_RefCountedPtr): remove them.
- tools/at_label_remap.py now also matches data `@N` by their bytes and
  relocations, and extab owners through the unit's rename entries, so a
  function turned into a template member keeps its extab names.
- The port's compat headers have <vector>, <list>, <deque>, <new>,
  <memory> but no <stdexcept>: include <vector> only.
- The list walk matched only with an iterator object; plain node pointers
  gave four registers in another order whatever the declaration order.
  With the real `std::list<clCarObject *>` the inner iterator has to be
  declared inside the outer loop (`iterator nb = list.begin();`); assigning
  begin() to an outer iterator goes through two stack copies.
- `list.remove(me)` needed `clCarObject *const me = this;`: with a plain
  local or `this` the compiler drops the `mr r5,r29` copy of the target.
- The list<T*> destructors and Metrowerks::alloc_ptr's destructor are weak
  copies that mwld drops; list them in tools/extab_order.json too.

## Hand-written extab back to the compiler (car.cpp, 12-23)

A function with a hand-written entry (`.extab_user`) can get its table
from the compiler again: give its locals their real class (`Vec3c`, with
its empty destructor), declare each one where the target's table says its
cleanup range starts, and compile it with exceptions on. Then name the
compiler's `@N` entry and index with the old `@etb_`/`@eti_` names
(`tools/at_label_remap.py apply --write` first, then replace the
`extab_X`/`extabindex_X` keys).

The catch: exceptions must be on both where the function starts and where
the next function definition starts (an inline one counts), since MWCC
generates a function only when it reaches the next one. A `#pragma
exceptions off` right after the closing brace already takes the table
away. What counts for the function itself is the state inside its body: a
`#pragma exceptions reset` as the first line of CarObject_FrameUpdate's
body gives that function its table while the previous function (still in
the off region) is generated without one, and without referencing the
destructors of its locals (a reset before the definition made MWCC emit
CmuQuat's weak destructor with an extab entry of its own).
In car.cpp the whole ItemStateBlock group (TryStartByCategory,
Explosion, Trap, Projectile) now runs with exceptions on; each local that
the target's table destroys is a Vec3c declared where its range starts, in
a block that ends where its range ends.

## Check extab label names after a member-function pass (lane 2, 12-23)

main.dol stays identical when the `@N -> @etb_/@eti_` keys of a unit go
stale, so the sha check does not catch it. After editing a C++ unit, run
`python3 -I tools/extab_renumber.py FILE` (dry run): anything but `ok` means
the keys need the printed mapping. On 12-23 lane 2 found 28 of its units
stale or RISKY after at_label_remap plus a put-back of dropped keys, and
applied the dry-run mapping to the json by text (no json.dump). Units
without a json section print STALE too; that is their normal state.

The data keys (`@N -> lbl_/jumptable_/string names`) go stale the same way
and the sha does not catch them either. `python3 -I tools/data_key_check.py`
looks each name up in main.elf (address from its suffix or symbols.txt) and,
with `--write`, moves a key to the unit's unnamed @M at that address. On 12-23
it moved about 300 keys over 50 units; repeat build + check until nothing is
fixable, then run extab_renumber on the changed units. Do not move a key
whose name is already at its address: a .sdata2 literal can change size.

Merged units keep each piece's own prototypes: CardCreate_Page declared
DrawText 33 times. `python3 -I tools/repeat_decls.py FILE...` drops a later
file-scope prototype that repeats an earlier one (same return and parameter
types; names, `void`, `extern "C"` ignored; #if blocks left alone). On 12-23
it took about 300 lines out of 35 units below 0x80140000 with the dol
unchanged. Build, check the sha and run host_check after it.
`python3 -I tools/reindent_flat.py FILE` clang-formats only the function and
struct bodies that were pasted flush left (ColumnLimit 0, includes not
sorted, the file's own function brace style); run it until it prints
"none". It changes no code, but a file with a PC port patch then fails that
patch's hunks, so leave patched files alone (CardCreate_Page, KartItem and
Sci2Card_BuildRetryReceiptLine were done on 12-23).

## Free functions left as they are, and why (lane 2, 12-23)

- NamCamTexture_ctor/Restore: defined in a C region of clTPLLoad.cpp; the
  callers pass SavedGXState-shaped views (G2DGXState, TransitionEffect's
  rest + 3, NamCamFlow's display bytes, a local in clCSSceneAttract).
- Sci2Card_Tick: its only caller is BootDispatcher, and game/types/Sci2Card.h
  does not compile there (Sci2Port.h needs AmUart_* declarations);
  Sci2Card_Singleton_Get is `void *` in about ten units, two of them C.
- clItemBoxManager Draw/Update/RegisterResponder/UnregisterResponder: the
  class holds two std::list members, so moving it to clItemBoxManager.h
  would make every caller (about 18 units, none built with cflags_msl_cpp)
  need the MSL C++ headers. Draw_Inner and Update_Inner, called only inside
  the unit, are members.
- clEnemyRunInterface (12-23; the functions below became members 12-27 except
  EnemyRun_GetWaypointIndex): the five partial views of the class
  (SmoothingState, GroundedMovementState, PhysicsGroundState,
  CollisionForceState, RivalAvoidanceState) are gone; the KartPhysics_* and
  AI_CalcRivalAvoidance functions take the class. Still free:
  PhysicsState_RenewLine (its namespace defines the rodata block that
  PhysicsCollisionPrivate.h declares as char[]), GetOrientMatrixPtr and
  GetPositionPtr (clEnemyThink reads them as its KCMatrix / AIPosition
  views), Wall/KartCollisionCheck (in namespaces with their own helpers),
  EnemyRun_GetWaypointIndex (a second copy of GetWaypointIndex).
  ThinkBoxCreate's AIKart copy is gone (12-24, lane 3): the class is
  include/game/types/clEnemyThink.h and Read_U32 holds clEnemyThink *.
- clMrrDisp2_SetPath: now a member (12-24, lane 1); RivalPath was the
  PathManager.
- PlayerData_GetStreak: the body returns int (extsb in the callee) while
  RankLog's call expects signed char (extsb in the caller).
- PlayerData_HasReachedRound: the same split. The body returns int (no
  clrlwi in the callee) while every caller tests an unsigned char.
- PlayerData_LoadFromCard: Sci2Card_BuildRetryReceiptLine.c calls it on
  g_playerData_p23, its CardReadPlayer copy view of g_playerData.
- PlayerData_RecordCupClear: its one caller sits in MiniGame.c's C region.
- clMnTimeSprTask_SetTimer, clMnHandleTask_Close, clMnPedalSprTask_Close:
  CardSetupFlowDraw.cpp calls them on hand-written __dynamic_cast results
  against its own RTTI objects, and including types/clMnTimeSprTask.h there
  moves its data (the class header's RTTI strings).
- KartDriver_GetJObjRootIfReady: the enemy AI calls it on `void *` drivers.
- KartDriver_SetTiresVisible/SetLeftTireStage/SetRightTireStage
  (ItemEffectBus.c), SetUniformScale_4Wheels (TornadoEffect.c),
  GetJointMatrix4x3 (SpriteSlot.c), clRom_Release (Scene3D.c): a caller is
  a C unit.
- CardBuy_RWError (clFlowCard.cpp): as an inline member of CardBuy the
  unit's code changes; it stays a static inline.
- PlayerData_IsCurrentCupStageCleared: the PC port's patches call it by
  that name.
- clCSSceneAttract: `delete drivers[i]` is 4 bytes shorter than the
  KartDriver_Dtor call, so the calls stay.
- CollisionObject_SetBox/SetPosAndBounds: now members (12-24, lane 1); all
  three callers pass Vec.
- ChallengeGoalCamera_Update: it takes float (*)[4], and its eight callers
  pass KartDriver_GetKartRootMtx, which units declare as float *, const
  float * or float (*)[4]. Typing that function once comes first.
- RaceDigitList_Insert: returns the iterator by hidden pointer; clRecDisp
  and RaceDigitGapPrivate.h call it with their own DigitList/LapNode views.
- ResourceSlot_Load/Clear: in a C region of SpriteHandle.cpp.
- PtrHolder_Destroy: a deleting destructor written out by hand (flag
  argument, returns this).
- ItemStateGuard_IsActive/PruneIfDeadAndReport: members of C7ItemOwners
  since 12-24 (types/C7ItemOwners.h is the shared header; Prune returns
  unsigned char, which car.cpp's test needs and the body does not change).
  CarBodyDamage's ItemEffect_BossGrab / _TornadoLift / ItemEffectImpact_TryArm
  / ItemStateSlotC_TryArm are still free: car.cpp passes float * and void *
  views (orientation rows, the grab argument) where they take FxMatrix / int.

## C units built with -Cpp_exceptions on, moved to .cpp (lane 3, 12-23)

- Done: WeatherSystem, ClStream, RaceVoice (its trailing zero data block reversed), ShadowTree, NokoNoko, BananaField, HomingTarget_Draw, SceneFog, TaPassword, DebugOverlay_KartPhysics, Backup_Region, BBox_HideAll, PathCursor (lane 2, 12-24: its InitFromPath/Free/ResetToPath are now the real constructor, destructor and member), KartEffectFadeTransit (lane 2, 12-24: methods, ctor, dtor; it needed `extab_padding=b""` in configure.py, else the json `__dl__FPv` key is never applied and the link fails on `operator delete`). Steps: `git mv`, `tools/c_to_cpp.py`, rename the unit in configure.py / splits.txt / the json key, rerun configure (it decides from the json whether a unit gets the extab rename step), then `tools/extab_renumber.py`.
- What C allowed and C++ does not: `void *` from OSAllocFromHeap assigned to a typed pointer (cast it); a char array exactly filled by a string literal (`char a[32] = "..32 chars.."`, write it as a char list); file-scope `const` data is internal in C++ (`extern const` keeps it global); zero data is emitted in definition order in C++ and in reverse in C (swap the definitions).
- ClSound stays C: as C++ eight functions with an early `return 1;` before an inline slot search (ClSound_Stop, _FadeOut, ...) set up the stack frame before the test instead of after it.
- `#pragma cplusplus off` regions in .cpp units: KartMovement.cpp (8) and clFlow.cpp (6) compile to the same bytes as C++ inside `extern "C" { }`. clRBBubble.cpp's one region does not (clRBBubble::Update changes), so it stays.
- A unit whose static initializer is `__sinit_<name>_c` in the target was a .c file compiled as C++: keep the .c name and add `-lang=c++` (Sci2Card_BuildRetryReceiptLine.c, clGame.c, like clFlowKart_Init.c); a .cpp rename gives `__sinit_<name>_cpp`.
- Stay C: Item_MameBlock and DListUtil. KartAudioChannel (lane 2, 12-24): as C++ the copies of the kKartAudioZeroPos Vec3 come out as float loads where the target has lwz/stw (KartAudioChannel_PlaySE and others), besides the const data turning local, so its constructor and destructor stay C functions.
- Turning `X_Foo(T *self)` into `T::Foo()` by deleting `self->`: watch for locals that shadow a member (SharedRef::Update has `float t = Clamp(self->t / 10.0f)` blocks; those reads must stay `this->t`). They pass a `Vec` by value (or copy one), and C++ copies the trivially copyable struct with `lwz`/`stw` where the original has `lfs`/`stfs` (Item_Tick_MameBlock's FindNearestDriverWithinConeAndRadius call).

## Own declarations left beside an owner header, and why (lane 1, 12-23)

Most units now include the owner header (include/game/<Unit>.h) of the
functions they call, with the header's types taken from the definition.
The units below keep a hand-written declaration on purpose; switching them
changes main.dol or does not compile:

- `g_raceCamera`: clGame.h says `void *`; clCGameMR's constructor allocates
  different registers when it is `clShadow *` (car.cpp, RaceScene_RenderPass
  and TaModeInitPrivate.h keep `clShadow *`).
- `SpriteHandle_SetCornerAlpha` / `SetActiveFlag`: the definition takes
  `unsigned char`; SpritePairOwner.h, KartAlertPanel, ResultFx and clFlowItem
  pass `int` and their call code depends on it. Units that hold handles as
  pointers (CoinChallenge, ItemBanner) or `unsigned int` (Tachometer .inc
  files) keep theirs too.
- `SoundMgr_PlaySE_Positional` is defined by value; callers that pass `&pos`
  without a copy (EggItem, ShellItem, TaruItem, MukadeItem, PowItem,
  TornadoItem/TornadoFlight) keep a pointer declaration.
- `ItemObject_GetGroundTypeAt` and `SpriteSlot_SetTransform`: the headers take
  pointers (the definitions'); units that pass by value use a
  `static inline *_ByValue` wrapper, except where the wrapper moves a float
  load (BombItem, GabyouItem*, PowItem, ... keep their own declarations).
- MathLib.h: PowItem, GabyouTriple, HandOverItem (float-order and by-value
  differences) and clEnemyRunInterface (its own `PhysicsPlainVec`, a C++
  type with a `set` method).
- Including MiniGame.h in clCGameMR/RivalRun, TornadoEffect.h or
  ItemTracker.h in car.cpp/KartItem.cpp changes code; they keep theirs.

To retry one: `rmlocal`-style removal of the declaration, a clean build
(`rm -rf build/GNLJ82/src`), and `python3 -I tools/host_check.py`.
- Lines with several statements were split one per line in lane 2's card and
  pre-0x80140000 units (12-23); codegen does not change. A script doing this
  must skip block comments (a `;` in comment prose is not a statement end).
- tools/gx_enum_apply.py (12-23, lane 2) writes GX enum names for literal
  or cast-literal arguments of GX calls (types from the prototypes in
  include/dolphin/gx, names from GXEnum.h; GXSetVtxAttrFmt's count and type
  names follow the attribute). Used on CardCreate_Page. DrawNamCamImage.c
  was left as is: the mkgp2-pc patch rewrites those GX lines and two hunks
  stop applying. Compare the patch's dry run before taking a file.
  A unit without GXEnum.h needs `#include <dolphin/gx/GXEnum.h>` and, if
  it is not an MslObject, `-i include/libc` in configure.py (dolphin/types.h
  pulls libc/stdio.h, which wants <stdarg.h>). The include renumbers @N:
  take the at_label_remap snapshot before adding it (DbgMenu 165 keys,
  KartItemRender 38). Done: KartItemRender, DbgMenu, SpriteHandle,
  TransitionEffect, clCGameMR.

## Static inline copies of an extern function are not needed (sysdolphin, 12-23)

Several sysdolphin units carried `static inline` copies of functions the
header declares extern (texp_inline.h, lobj_inline.h, `Private*` copies,
"own static copy" blocks with `__<unit>` rename macros for other
compilers), switched on per old piece with `#define`/`#undef`. None was
needed: the units compile with `-inline auto`, so a plain definition of the
real function earlier in the file is expanded at every later use, and the
linker drops the out-of-line copy when nothing calls it (the unit keeps its
.comment). What to do with another such copy:

- Put the real function where melee has it (before its first use), as a
  plain function, and call it by its real name. Assert texts are a check:
  `#cond` spells the name the original wrote (texp's asserts say
  `HSD_TExpGetType(texp)`).
- Use melee's storage class (`static`, `static inline`, extern) where melee
  has the function; a helper melee lacks is game-version code, leave it.
- Plain `static` helpers (lobj setup_*_lightobj) are still compiled in
  place by the deferred inliner, so their literals are pooled where they
  stand: that put lobj's 50.0F before 1048576.0F and let lobj_constants.c go.
- Not every copy goes: lobj's LObjGetActiveByIndex/ByID/GetNbActive differ
  from the real ones in register use, and stay with a comment.

## A unit split only because one function needed another compiler (lane 1, 12-23)

sysdolphin's state.c was four units (state, state_render, state_color,
state_cache) because HSD_SetMaterialColor matched only under GC/2.7 while
the rest had been matched under the library's GC/1.3.2. All four also
match under GC/2.7, so state.c is one unit again, built with GC/2.7. Before
keeping a split whose only reason is a per-object `mw_version`, build the
neighbours with that version too. The same check did not help cobj's pool
order, MWRTTI_bad_cast's string order, or the pragmas left in cobj and texp.

## clCSSceneAttract with real std::list: one order left (12-23, lane 1)

The unit is an MslObject; its scene set is `SprScene` with three
`std::list`s (docs/notes/function_renames.md, same date). All 98 functions
match. What decided the generation order, in case it helps elsewhere:

- `-inline deferred`: an inline function generated by reference (a vtable
  slot, an EH action, a call it could not expand) does not run the pending
  template instantiations first. A template inline member (iterator copy
  ctor, `operator=`, `operator->`, `push_back`) first needed in such a
  function is "body not seen" and stays a call. Fix by having an earlier
  generated plain function use it: the copy-init
  `for (iterator n = cache->begin(); ...)` in SprCache_Get (expanded into
  the Explain ctor) gives the copy ctor, the shared ReleaseUnused gives
  `operator=`; `(*n).x` instead of `n->x` uses the already instantiated
  `operator*`; Draw's push_back is written as `l->insert(l->end(), *h)`.
- A reference local (`SprCacheVal &v = *n; if (v.key == key)`) gives the
  target's `cmplw` operand order; `n->key == key` and `key == n->key` both
  give the other one.
- ~SprScene is `ClearLayers(); FreeSprites(); FreeScenes();` (three inline
  members). Written out in the destructor the loop counter and pointer
  swap registers and the erase temporaries swap stack slots.
- Class templates are instantiated at the member declarations of SprScene
  (scenes, cache, layers): the template instances come out in that class
  order, each class's members in reverse declaration order. SprCache_Get
  had to move behind the class, or `cache->size()` instantiated
  list<SprCacheVal> first.
- SceneCache_Acquire and its three wrappers are inline: Acquire is over the
  512 limit, so the wrappers (estimate includes Acquire) are never expanded
  and are generated as references of the Explain ctor, after the list
  destructors it names. That put LayerList/SprListC/SceneListA after
  SceneCache_AcquireACamera as in the image. SprScene::Draw is inline for
  the same reason (generated after Sales::Update, its first user); the
  Explain sprites call it through a macro, an inline wrapper would not be
  expanded either.
- The __list_imp / __list_deleter destructor copies and two alloc_ptr
  destructors are referenced only by their own extabindex entries and are
  dropped at link; they are listed at the end of the extab order.

Left: the image generates ~clTaskInterface as the first reference of the
Explain ctor (#12), we generate it behind clCSSceneAttract(int, void *)
(the inline clCSPartsNamcam ctor runs clTaskInterface's class action
there). The text layout is `-sym on`: with that flag, the text_order entry
removed and clTaskInterface's Draw/IsDone/Update/Release defined in
clCSSceneAttract.h (guarded; clCSPartsPlayDemo includes the header) only
the header section's order differs: image Draw, IsDone, Update,
~clTaskInterface, Release; ours ~clTaskInterface, Draw, Update, IsDone,
Release. Tried without effect: ~clTaskInterface defined out of class in
the header or before SceneCache_AcquireACamera, Release non-inline (key
function), the Sales ctor inline after clCSPartsSales_Create. So the
declared extab and text orders stay.

Looked at again 12-24 14:20Z (lane 1, with fable's helper rule and
"deferred = last function first"): the target's own extab for
clCSSceneAttract(int, void *) (its first entry, offset 0x98 in
build/GNLJ82/obj/game/clCSSceneAttract.o) already names
~clTaskInterface as a cleanup action, so the image does not generate it at
its first reference either; what is late in the image is the moment the
destructor is generated, i.e. clTaskInterface's class action. Moving
clCSPartsNamcam's constructor out of the class to the end of the file
(`inline`, still expanded under deferred) changes nothing. The helper rule
does not apply here: the unit is `-inline deferred,noauto`, so no ordinary
function is expanded. Raw compiles (rawcmp-style, generation order
against the target): with `case 3` of clCSSceneAttract(int, void *) not
creating a clCSPartsNamcam the destructor lands where the image has it
(and Namcam's four members move up instead), so the expanded Namcam
constructor is what pulls it in. No change from: dropping
`clTaskInterface() {}`, ~clTaskInterface declared in the class and defined
`inline` at the end of the file or right after the Explain constructor.
Not tried: what makes a class action run after a given round
(CParser_GlobalCleanup).

## NamCamFlow: the Y-before-X label position (12-23, lane 1)

clEzNamCam2's constructor loads the first label's Y through a pointer to
the position table (in r4) before X (straight from the base, r31+1580) and
the text pointer goes to r3; the mark at the volatile Y load stands. Passing
both values from the table gives 16 words of difference (lane 3); any
inline wrapper (x and y, the table pointer, the pair as a reference,
parameters in either order) gives 10: X is loaded first, the table pointer
takes r3 and the text pointer r4.

## Register-allocation marks: forms tried (lane 2, 12-23)

Compare with `objdump -dr` of `build/GNLJ82/obj/<unit>.o` (target) against
`build/GNLJ82/src/<unit>.o`; diffing against the .s mixes hex and decimal.

- EffectSteering.c clActionDelay::Step (volatile out): `float out[1]`, a
  struct holding the float, assignment apart from the declaration, the plain
  form, and ESRing as a template `ESRingT<float>`: all keep `out` in f1 and
  drop the stack frame (13 lines off).
- ItemAliasSprite.cpp Draw (one-element range): `self = this` before or
  after `DrawPrimarySprite(self)`, the helper returning `self`, and taking
  `self` by reference all give 92 lines off.
- NamCamFlow.cpp NamCam_TickCountdown: `UiSE_TimeVoice(--self->timer)`
  (also `-= 1`, `= self->timer - 1`, through `int *`) is 5 lines off: the
  target stores the decrement from r0 and reloads it into r3. The split
  form `--self->timer; UiSE_TimeVoice(self->timer);` has that reload but
  puts self in r26 instead of r31; moving `number` / `input` / `id`
  declarations or making `finish` an int only brings it to 66..92 off.
- PowItem.c: `sub->child = j = 0;` is an error in C (int to pointer);
  `(ItemObject *)(j = 0)` matches without the `(long)` but is the same
  trick. `j = 0;` beside `sub->child = 0;` (either order) loads the zero
  into r0 again (15 lines off).
- clDNStartDino.cpp SetEmberPosition: the velocity is reloaded in every
  natural form; only the FPR choice differs (26 lines off). Scaling a copy
  of g_emberScale, `sx *= vel.x`, or no locals at all do not help.
- clEnemyRunInterface.cpp apply_push: copying self->push with set_vector,
  member by member, or as a whole struct lets MWCC drop the stores that
  set_vector overwrites (12 lines short).
- RaceVoice.cpp `_p14` (RaceVoice_FindEntryByPlayer): calling the
  definition directly inlines it into RaceVoice_TickMidRaceCall (1638
  lines against 1431). `#pragma push` / `auto_inline off` / `pop` around
  the definition matches byte for byte; 1 to 8 compiled-out `((void)0);`
  in it do not stop the inlining in this C++ unit. Since the function lies
  in front of its caller and is a call in the target, check the unit
  boundary first (see "Lead for the `auto_inline off` pragmas" above); the
  `_p47` and `_p50` marks are the same case. tools/inltrace.py with the
  direct call: `AUTOINL RaceVoice_FindEntryByPlayer statements=8 yes`,
  TickMidRaceCall `total=3274` (far under 7000, so its limit stays 512),
  `INLCHK ... <- RaceVoice_FindEntryByPlayer est=54 yes`, and RankVoice
  (30) and MidRaceParticipant (9) are expanded in the same caller, as in
  the target. Neither caller size nor the estimate can refuse it, so in the
  original the function was not an automatic candidate here: another unit,
  `auto_inline off`, or more than 30 statements.
- ThinkBoxCreate.cpp Pair (scaleOffset): indexing both `Read_U32[kart]`
  and `EnemyParam_GetKartSpeedScales()[kart]` already shares one `slwi`,
  but the offset takes r24 instead of r26 (6 lines off), also with the
  start-phase locals scoped inside the `if`. Passing `imin * scale` straight
  to PairSetSpeed reorders the products (20 off).
- amnet.c / amnet_priv.h trace slot: `g_amNetTrace + (n & 7)`,
  `[n % 8]`, `(n & 7) + g_amNetTrace`, and byte-pointer sums with either
  operand first all leave `add` with the operands swapped.
- car.cpp PerFrameStep mode snapshots: an inline that writes terrainL/R
  through two out pointers (`&modeA`, `&modeB`) drops the stack slots and
  the frame shrinks by 16 (246 off).
- CardSave_Tick_CaptureAndStart.cpp: the plain struct copy
  `g_backupData.player = g_playerData;` (directly or through `bk`) is
  still far off with the real PlayerData type (186 lines shorter).
- car.cpp PerFrameStep v_vb: `PfsVecSet(&v_nb, v_vb.x, v_vb.y, v_vb.z)`
  and `v_nb = v_vb;` are 14 lines off; member stores, or locals read x,y,z
  or z,y,x, are 12 off: only x and z of the copy swap f4 and f6.
- clEnemyRunInterface.cpp groundedSetWaypoint: `const GroundedWaypoint
  &point = path[index]; start.set(point.x, point.y, point.z);` (or through
  `path + index`) is 18 lines off: r10 and r12 swap around the stride.
  Taking `follower->GetWaypointIndex()` or `self->path->GetPath()` in the
  caller makes it worse (95, 20). pragmasweep on that form (GC/2.6, single
  pragmas, 150 declaration orders) finds nothing under 14.
- NamCamFlow.cpp with the split form and plain declarations: pragmasweep
  (GC/2.6, single pragmas, 120 declaration orders) gets 96 down to 76 only.
- car.cpp ItemSecondaryLane::Handle, cancel routine: one inline with
  HIE_CancelBodyA's declaration order behind one wrapper, called from all
  three case groups, is now 100 lines off (the mark says 172; lane 3's
  operator-> changes came in between). The bus reads through
  `driver->itemBus` change nothing; the body called without the wrapper is
  198; CancelEffects' own declaration order 130; 80 random orders no better
  than 120. `this->owner->CancelEffects()` is not expanded (a call).
  With HIE_CancelBodyB's declaration order as the one body it is 76:
  the second expansion (0x26.. group) is then exact; the first swaps every
  register class (A's order fixes that copy and breaks the other two), and
  the third (0x141, result unused) swaps only i/tbl (r27/r28) and
  owner/mediaReq. A hill climb over swaps and moves from B finds nothing
  below 76. No effect: Handle's own declaration order (70 orders), the type
  of `ok`, a reference parameter, a lane-taking wrapper, one or two wrapper
  levels per site, and the real `ItemEffectLane` array (`&tbl->lanes[i]`
  150, `cursor = tbl->lanes; cursor++` 116). Per-site wrapper depth matters
  most (body called directly at any site: 146..238).
- clMnCardT0.cpp Start/Advance (fable thread's report, solved 12-24): the
  StepSeq stand-in and the dead-local reuse (`mode = (int)seq.get()`) went.
  The real `FlowSceneList *seq = (FlowSceneList *)self->seq.get();` with a
  cast to its own type matches; without the cast the list and mode trade
  r29/r30. Where the target reuses the dead local's register (Start's 0x28
  T02 branch, both Advance calls), a fresh uncast local
  `FlowSceneList *list = self->seq.get();` takes that register.
- CardCreate_Page.cpp SwitchTest_Page, `opt_propagation off` mark (lane 2,
  12-24, after the fable thread's note): without the pragma, 34 lines off.
  Dropping `ac` and dividing `phase` in place (`phase = phase / 64;`, the
  prints use phase) gets 28, with every register right: what is left is
  the three `/ 64` (srawi/addze), which the target computes right after the
  clamps and ours computes inside `if (self->text != 0)` at each first use.
  No better: a separate `ac` local (38), `/=` (42), the clamp in a `?:`
  (60), fresh block locals (32), steer divided at its subtraction (36), the
  divisions in a `do {} while (0)` (28), an early `goto` past the text
  block (36).
- car.cpp ItemEffectTable::TickStatus (lane 2, 12-24): the `void *fx`
  local typed `TornadoEffect *` swaps fx and the bus (r30/r31); with
  `fx = (TornadoEffect *)this->owner->tornado.get();`, a cast to its own
  type as in clMnCardT0, it matches (was marked fakematch). Natural form
  found the same day: read the member, `fx = this->owner->tornado.p;`,
  which matches with no cast; declaration and statement order changed
  nothing (44 lines each). (Solved later by the fable thread, 12-24 05:52:
  `FlowSceneList *const seq = self->seq.get();`.) clMnCardT0 Start kept its
  marked casts at first: without
  them 24 lines off (mode and the list trade r29/r30) whatever the order of
  `mode`, `p` and a function-level `seq`, with `self->seq->Add` directly,
  `&*self->seq`, `operator->()`, an inline `SeqOf(self)`, or `this` for the
  `self` alias (the alias itself is not needed: `this` with the casts also
  matches). Advance matches without casts in every one of these forms.
  mwtrace COLOR shows why: with the cast each `seq` stays a named local
  (vregs below `mode`, coloured after it, r29); without it `seq` is
  copy-propagated into get()'s inline temporaries, numbered above `mode`,
  which then take r30 first. auto_ptr's `ptr_` is private, so the car.cpp
  fix (read the member) is not open here.

## car.cpp under -sym on (12-23 night, lane 1)

car.cpp's text order needs no table any more (113 entries gone). What did it:

- The target's extab is in generation order, and read next to the text
  order it shows the file layout: under `-sym on` every file that functions
  are generated from gets its own .text, in the order its first function
  (including weak copies the linker drops) was generated, and inside one
  .text the functions are in generation order. (The clFloatCntSchedule note
  above says "first function body read"; here CmuQuat.h is read at car.cpp
  line 2570, long before car_clCollPlayer.inc, and its .text still comes
  behind that file's and <vector>'s, so it is the first generated function
  that counts.) A function whose extab entry
  sits early but whose code comes after the unit's own functions is in
  another file. For car.cpp: RunCollisionSweep's entry follows MainUpdate's,
  ~clCollPlayer's follows ~clCarObject's, but both are coded behind
  CarObject_GetWallPoint; so they are a file of their own
  (src/game/car_clCollPlayer.inc), and so are Quat_Dtor (CmuQuat's
  destructor, include/game/types/CmuQuat.h), the teSingleton destructor
  (include/game/types/teSingletonCarList.h) and
  KartMovement_UpdateBoostVisualBlend (src/game/car_BoostVisualBlend.inc).
- The section order then follows: car.cpp, car_clCollPlayer.inc, <vector>
  (std::vector<bool>; the `this -= 12` thunks, generated at the end of the
  unit, land in the .text that is current then), CmuQuat.h, <list> (created
  early by a dropped __list_deleter destructor), teSingletonCarList.h,
  AIOwn.h, car_BoostVisualBlend.inc.
- In the target RunCollisionSweep, Bitset_Dtor, TickLanes, TickStatus and
  Quat_Dtor are generated right after MainUpdate in that order: last-in
  first-out of the inline functions MainUpdate referenced. So in the original
  RunCollisionSweep is an inline function that was not expanded, and
  ItemEffectTable's TickLanes/TickStatus (and probably the other functions
  whose entries jump: ItemSecondaryLane::Handle, the ItemEffectTable and
  ItemStateBlock members, the OnApply functions) are inline member functions
  in headers. Here that clashes with CmuMainBody's `always_inline`: under it
  every inline function is expanded (CInline.c: `if (copts.alwaysinline)
  return TRUE`), and an inline RunCollisionSweep in reach makes CmuMainBody's
  estimate 515 > 512, so MainUpdate stops expanding it. RunCollisionSweep is
  therefore an ordinary function included before MainUpdate, which gives the
  same sections; only its extab entry comes before MainUpdate's (the extab
  order stays declared).
- Quat_Dtor needs its compiler extab entry: a pending inline destructor is
  generated when the next definition starts, with the exceptions state in
  force there. MainUpdate keeps its hand-written table with `#pragma
  exceptions off` inside its body and `reset` after it.
- The @N keys moved: `at_label_remap.py snapshot` on the old tree, then
  `apply --write` (139 keys; it edits the json as text).
- tools/reorder_text.py moves functions inside one .text only, so it cannot
  be combined with `-sym on`; its docstring's example (clEnemyHitPosture,
  inline copies coded after the deque members but generated before them) is
  the same pattern and worth the same reading.

## car.cpp data order: what the target's tables say (12-24, lane 1)

Still declared (tools/data_order.json). Two readings checked:

- The target writes clCarObject's class data (base list, vtable, RTTI names
  "clCarObject", "clItemBoxResponder") before MainUpdate's string and the
  two jump tables, and clCollPlayer's after them. GC/2.6 runs class actions
  only in CParser_GlobalCleanup(TRUE) at the end of the unit, one action per
  round, each round followed by the deferred functions
  (CInline_GenerateDeferredFuncs). Class data in front of function data is
  therefore what deferred code generation gives: with `-inline deferred`
  clCarObject's vtable moves in front of clCollPlayer's. But the unit then
  expands functions defined after their callers (GenericHandler,
  SelectAndDispatch, TryStartByCategory, Handle, PerFrameStep change; with
  `deferred,noauto` still five), CmuMainBody is not expanded and the text
  order falls apart (188 lines). Not followed further. Note the two jump
  tables belong to ItemEffect_Dispatch (15th function in the target's extab
  order, just after the key function ApplyIncomingItem) and TickLanes, so
  the target wrote clCarObject's vtable before the 15th function was
  generated; class actions are a stack (CParser_NewClassAction pushes),
  so a deferred unit writes the class pushed last first.
- Was car.cpp two units in the original? Nothing in the pool says so: its
  .sdata2 (0x806D26E0..0x806D27F8, still autodata) holds no constant twice
  (the two 0x43300000 doubles are the signed and unsigned conversion
  constants) and one "car.cpp" string. MWCC pools equal constants per
  unit, so a second unit would most likely repeat 0.0f or 1.0f. (Not
  checked: where a split inside the text run would fall.)

- .sdata2 pool (12-24 02:50Z, own_pool.py on main 810bc1243): the pool is
  still out of order, and it says the same thing as the extab_order table.
  The target's pool opens with the item-effect handlers' constants: 62 (the
  one-entry id list FindIgnored reads, a function-local `static const int`
  works), -1, 0.1, 0.0, 3.0 (ApplyBoost in the handlers ~line 3658), 0.858,
  6.0, 1.0, 0.5, 8.0, 1.5, 5.0, 7.0, 10.0 (the same handlers), 0.35
  (~3921), 20 (~4515), then sqrtf's 0.5 / 3.0 and the clCarObject methods'
  constants. Our build allocates them in definition order, so these come
  last. Text order is right only because `-sym on` files the sections;
  the generation order (what the extab table and the pool record) is
  still not. Constants are allocated in generation order, so the pool
  needs the same fix as the extab_order entry. car.cpp's 29 extern
  declarations of pool labels that no code read are gone.

## car.cpp and the enemy-run units, 12-24 17:50Z (lane 1)

- CarObject_FrameUpdate is clCarObject::FrameUpdate now (no change to the
  object). CarObject_GetDrift as a member (`GetDrift(float *__restrict)`,
  `this` copied into a `__restrict` local, or read into locals first)
  gives the target's three instructions only with both restricts, but the
  unit's `@N` numbering moves (data_key_check: 22 misplaced, car.cpp's
  rodata strings and the 0x803F75EC table out of place) and main.dol
  changes, so it stays a free function. KartItem_GetMaxSpeedWithBonus:
  see its comment (as a member the loop gets other registers).
- ApplyImpact's hand-written table: its one range is 0x148..0x160, the
  return address of `bl EffectState_HasContent` only, with one action,
  Vec3c_Dtor on sp+0x2C, which is `d` (d at 0x2C..0x34, mtx at 0x38). The
  two StrPcb calls a few instructions later (returns at 0x19C and 0x1A8)
  have no range although `d` is still read after them. So either the
  original's Vec3c at 0x2C is a temporary whose full expression ends
  right after EffectState_HasContent, or the StrPcb functions were
  declared `throw()` there. Done 12-24 18:00Z: `Vec3c dv; float *const d
  = &dv.x;` with the function under exceptions on gives the same code and
  the target's entry (108a0000 00000148 00180010 0 8200002c Vec3c_Dtor),
  so the hand-written ApplyImpact entry is gone (keys "@1210"/"@1211").
  Tick (Vec3c_Dtor on sp+0x14, the `s.row` slot, range from the return of
  TornadoEffect_SetMatrixRow): a block-local `Vec3c row(k0, vy, k0)`
  in place of s.row moves the frame (231 lines); splitting the `s` struct
  into separate locals 550. Closest: s.row taken out of the struct (so
  the struct is sqD, col2c8, col2c4, vel, m) and the block-local Vec3c:
  48 lines, all stack slots: the Vec3c goes to sp+0x8 below the struct
  (target: sqD 0x8, col2c8 0xc, col2c4 0x10, row 0x14, vel 0x20). With
  sqD and the two terrain ints as block locals too, the ints go to
  registers (280). So in the original sqD and the terrain ints are
  memory locals declared after the row block's Vec3c, or temporaries of
  inline functions. Still hand-written, with MainUpdate.
- clEnemyRunInterface apply_push (mark at the pointer copy): writing the
  copy as three member stores followed by `float rawX = push.x, ...` grows
  the frame by 0x10 (142 lines against 8 for the marked form). The marks
  of clEnemyRunInterface and clEnemyThink were read together for a shared
  cause: the two Vec copy marks (apply_push z,y,x / y,x,z; the corner
  offset x,z,y) and the three row-pointer marks of clEnemyThink (279, 355,
  383, 886: `for (i = 0; i < 1; ++i)` loops and an OR copy that keep an
  address in its own register) have no single type or inline method in
  common that we found; the row ones all come from KCMatrix's
  `multiply<const float *&>` taking the row pointer by reference.

## car.cpp marks: forms tried (12-24 01:00Z, lane 1)

Counts are normalized fdiff lines for the one function; a clean build of the
marked HEAD form gives 10 (relocation noise only), so 10 means matched.

- 1787 ApplyImpact (`d` reload): replacing the `pd = &mtx[-3]` block with an
  inline `DotAI(q, pd)` whose products are named locals (t0 = q0*d0, t1, sum,
  t2, return t2 + sum) reproduces the reload and the whole schedule: 50 lines,
  register colouring only. Other forms: one pw expression 30 lines but fused
  fmadds and no reload; named q/d temps 81; a mtxd helper 60/89; dot3 through
  a pointer 104. A 20-minute cperm on the DotAI form stayed at score 24.
- 2142 PerFrameStep (mode snapshots): any form without the pointer (an inline
  `CarGetTerrain(mv, &a, &b)`, `unsigned mode[2]` in either index order, two
  one-element arrays) keeps the values in registers, the frame shrinks by
  0x10 and every slot moves: 434-480 lines.
- 2322 PerFrameStep (v_vb copy): member-wise copy written z, y, x gives 14
  lines; the only difference left is that the target stores x (sp+0x24)
  before z (sp+0x2c). Load order and named float locals change nothing; all
  36 load/store orders give 14, 22 or 26. `v_nb = v_vb`, PfsVecSet on the
  members, a reference or a pointer give 22; a Vec3c constructor 309.
- 2602 CmuVecCross: a double-argument inline in between
  (`CmuVecCrossD(o, a, b->x, b->y, b->z)` with `(float)` casts inside) brings
  the frsp in naturally: 72 lines (32 words); plain member reads 76 (size
  0xAC0 against 0xAC8, the frsp go missing).
- 4686 Projectile: `Vec3c v(mv->velocity)` with one length gives about 30
  lines; the target keeps two velocity copies and rounds the loaded values.

## car.cpp generation order: one list, no contradiction (12-24 03:00Z, lane 1)

Checked for the coordinator: do the target's extab order, the order in which
the pool first holds each function's constants, and the string order give
one generation order? They do, and it is not `-inline deferred` (that
generates a unit's functions last-defined first: a raw compile of car.cpp
with it gives `112 73 72 ... 1 0`). In target text indices (car.cpp = 0..57
plus the helpers 74..79, then 58..73, then the other files) the target's
extab order is

    0 1 2 3 4 5 58 6 7 8 59 60 61 62 63 69 70 71 72 73 9 10 ... 19 20
    80 82 64 65 93 21 22 23 24 81 25 98..111 26 27 30 39..57 66 67 68 112
    94 95 96 85

(58 ItemSecondaryLane::Handle, 59..63 ItemEffectTable::Apply,
SelectAndDispatch, GenericHandler, OnHit, ItemEffect_Dispatch, 64/65
TickLanes/TickStatus, 66..68 the three OnApply functions, 69..73
ItemStateBlock). Every jump is the known rule: an inline function that is
referenced but not expanded is generated right after its first user. The
pool's first constants (62, -1, 0.1, then the handlers') and the strings
fit the same list.

What a raw compile of a reworked car.cpp showed (files and scripts:
/mnt/project-files/lane1/car_genorder/, based on main cd436e5c8; `ord2.py
car.o` prints ours against the target, `calls.py car.o NAME...` the calls
per function, objdump labels a multi-section object wrongly):

- Lines ~3446-4680 (the HIE_* helpers, Handle, ItemEffectTable, OnApply,
  ItemStateBlock) as `inline` functions in one file, car_items.inc,
  included before UseItem; UseItem and the OnHit_Sub3/OnHit_Test/Collide
  block moved behind the include. The generation order then matches the
  target from 0 to 19, and 58..63, 69..73 are one .text behind car.cpp's.
- The OnApply functions: the table (sItemEffectDescs, which must stay
  `static const` in its old place; `extern const` with an initializer puts
  it in .data) references them before their definition, so they are
  generated where they are defined. Defined in the same file, entered a
  second time after OnFallOff (`#define CAR_ITEMS_PART2` and the include
  again), they come out as 57 66 67 68 112 in the same .text as 58..63: a
  file entered twice keeps one section. Defined inline before the table
  they come out reversed (68 67 66) after the next definition.
- TickLanes/TickStatus defined the same way right after MainUpdate give
  `80 82 93 64 65` (target `80 82 64 65 93`): Quat_Dtor, still pending from
  MainUpdate, is generated when the next definition starts.
- Handle and GenericHandler expand ApplyBoost in the target although
  ApplyBoost (45) is generated much later. An inline helper with
  ApplyBoost's body, defined before the include and called by Handle,
  GenericHandler and ApplyBoost, gives both handlers the target's calls.
- Blocker (before 04:00Z): MainUpdate. Its old fakematch (CmuMainBody under
  `always_inline`) expanded every inline function in reach, so
  ItemEffectTable::Apply and TickLanes went into MainUpdate (the target
  calls them). With
  `inline_max_size` in place of `always_inline` CmuMainBody is expanded at
  20000 and up, and Apply with it. So the order can only move after
  MainUpdate is written naturally, which is also what the three
  hand-written extab entries (ApplyImpact, Tick, MainUpdate: their Vec3c /
  CmuQuat locals) wait for. Until then the extab_order and data order
  tables and the pool stay as they are.
- MainUpdate without `always_inline` (12-24 04:00Z, on main): MainUpdate is
  an ordinary member function again; it expands two inline helpers,
  CmuStateBody (the guard update and the switch on its result, locals
  declared id, sl2, ev, obj, state, guard) and CmuUpright (the `case 0`
  block, locals t, b, a2; axis, colY, up; the old CmuRotateByAxis with
  the row pointer by value), under `#pragma inline_max_size(2000)` (1600
  is too small; the mark stays for that knob). How the order was found,
  from the colouring trace (`python3 tools/mwtrace.py UNIT FN --only
  COLOR,VREG`; mwt.py in /mnt/project-files/lane1/car_genorder/ compiles
  a copy outside the tree): a node takes the lowest register already in
  use that none of its neighbours holds, nodes are coloured from the
  highest vreg down, and an inline function's locals become temporaries in
  reverse declaration order, above all named locals. The target colours
  bus, slot, guard, obj, ev, sl2, id, row, so ev and sl2 must come after
  obj (r27 already in use) and before id (r26 not yet): id, sl2, ev and
  obj are locals of one inline function. With smaller helpers (guard
  update and guard clear only) everything but ev/sl2 matched.
- The new MainUpdate with the reworked file (Apply inline in car_items.inc,
  /mnt/project-files/lane1/car_genorder/): the order up to MainUpdate is the
  target's, but CmuStateBody is no longer expanded. The inline trace
  (MWCC_TRACE_INLINE, inlt.py in the same folder) gives the reason:
  ItemEffectTable::Apply is a 0x20-byte wrapper, but its estimate counts
  SelectAndDispatch and everything below it, 1975 (515 against 512 in
  ApplyIncomingItem, so it is generated behind it, as in the target);
  CmuStateBody calls it, so its estimate is 3749. Any limit that expands
  CmuStateBody also expands Apply (checked at 4000, 8000, 20000), and
  defining CmuStateBody before Apply's body changes nothing (the estimate is
  taken when the call is checked). So in the original either the code that
  calls Apply is not in one inline function with id, sl2, ev and obj, or
  Apply is not an inline function visible there. Open.
- Fable's rule (an ordinary, non-inline function that `-inline auto` may
  expand is numbered where it is defined) checked against this, 12-24
  14:15Z (lane 1): the four ordinary functions Apply, SelectAndDispatch,
  GenericHandler and OnHit moved, unchanged, in front of CmuStateBody (they
  are defined after MainUpdate today). MainUpdate then calls CmuStateBody
  instead of expanding it (542 diff lines) at `inline_max_size(2000)`, and
  at 8000 it expands both and Apply too (814). So an ordinary function in
  view counts into the estimate like an inline one; being non-inline is
  not the way out. What is left: Apply defined behind MainUpdate (as now)
  but generated in front of it, which only a header or a second pass
  could give.

## Owner headers typed, and the ones left void * (lane 2, 12-24)

- `StrPcbDevice.h` and `clGame.h` (`GetCourseScene3D` now returns
  `struct clCamera *`) took real types with no other change: a clean build
  stayed byte-identical and host_check accepted every includer. Try the owner
  header first; a probe is `rm -rf build/GNLJ82/src; ninja -k 0` and a count
  of the FAILED lines.
- `KartItem.h`: typing the `void *kart` parameters as `struct KartDriver *`
  breaks 7 units (ItemSelect, Item.c, RaceScene_RenderFrame/_RenderPass,
  BtMode_RenderFrame, RivalRun, clEnemyRunInterface). Their callers hold the
  kart as `void *`, and private headers (ItemBoxProcessPickupPrivate.h,
  PhysicsCollisionPrivate.h) repeat the old `void *` declarations, which C++
  then calls an illegal overload. Only `KartMovement_EquipItem` is typed so far.
- Stand-in console classes (`MiyoshiDisplay`, `BootDisplay`, 0xD8 bytes) are
  `DisplayContext`: the ctor key in extab_user_renames.json becomes
  `__ct__14DisplayContextFv` (sed on that line) and the output is unchanged.
- Hand calls of a destructor by its C name (`DisplayContext_Dtor(p, 1)`,
  `Object_DtorWithGXSync(model, 1)`, `ItemEffectBus_Dtor(bus, 1)`) become
  `delete p;` with a `"__dt__14DisplayContextFv": "DisplayContext_Dtor"` key
  in the unit's section: MWCC calls the destructor with flag 1 and no null
  test, as the C call did (KartDriver::~KartDriver, clItemBox, BootDispatcher,
  CardCreate_Page, clMiyoshiCardCreate). `MemoryManager_TimedFree(p)` of a
  struct with no destructor is `delete p;` too. Static members called by C
  name (JvsInput_Set*Calibration) take the same kind of key.
- PathManager.cpp Path_LookupCheckpointOffset/MaxProgressOffset stay on
  `void *self` and the PathSlot view: with `PathManager *` and
  `PathEntry *entry = self->entries; entry += k;` CW adds an extra
  `addi r3,self,16` (the target folds 0x10 into the load offset);
  `&self->entries[k]` and `self->entries + k` give the addi+lwzx form the
  file's comment warns about. GetEntrySubStruct takes the class.
- clNormal3D_Exec `opt_lifetimes off` mark (lane 2, 12-24, quick look):
  without the pragma 120 lines off, registers only. mwtrace COLOR: one
  extra vreg appears without the pragma (every number above ~34 moves up
  by one) and the first node coloured differently is the inline temporary
  @1255 (r30 -> r29); the pass cursors then follow. Not tried further.
- car.cpp g_carObjectList stays `unsigned int`, read through the
  `gCarList` cast macro: typed `clCollPlayer *` (with the macro gone) the
  DOL no longer matches and 126 @N keys move, with the class declared
  inside or outside the extern "C" block. g_playerCarObject took
  `clCarObject *` without trouble.

## Reading the colouring trace: a recipe for register-only diffs (12-24 04:30Z, lane 1)

For a function whose diff is only register numbers. Collected from
MainUpdate (car.cpp), the KartMovement PhysicsStep block, clItemboxCheck
and the older notes above ("mwcc-debugger", "PCBComm_Process").

1. Trace: `python3 -I tools/mwtrace.py UNIT FN --only COLOR,VREG,PCODE`
   (FN is the link name). To trace a variant without touching the tree,
   copy the source elsewhere and call `mwtrace.command(UNIT)`, swap the
   source argument and `-o`, and run with `MWCC_TRACE=<file>
   MWCC_TRACE_FN=<FN>` (lane 1's wrappers: mwt.py in
   /mnt/project-files/lane1/car_genorder/; a whole trial tree for
   KartMovement works the same way with `cwd` set to the copy).
2. Map target registers to vregs: `PCODE pre` lines are the code before
   allocation (f32+/r32+ virtual), `PCODE post` the same code with machine
   registers. Line them up with the target asm by offsets and opcodes and
   write down, for each vreg that differs, ours and the target's register.
3. Read `COLOR` lines top to bottom: that is the colouring order (highest
   vreg first; high-degree nodes are pushed first). Each node takes the
   lowest register none of its already coloured neighbours (`nb=`) holds:
   volatile registers first, otherwise a fresh non-volatile from r31/f31
   down. The first differing node in this order is the cause; every later
   difference usually follows from it. Check by hand: with the first node
   fixed, recompute the next ones from their `nb=` lists.
4. Where the numbers come from:
   - named locals of the function: lowest numbers, in reverse declaration
     order;
   - arguments and locals of an expanded inline function: `@N` temporaries
     above every named local, also in reverse declaration order;
   - everything else (loads, products, CSE and hoisted constants): fresh
     numbers above those, in the order the code is generated.
   So a value can move up only by being created later, and a fresh value
   can never sit below a named one. Declaration order matters only between
   names of the same kind.
5. Seen so far:
   - MainUpdate: ev and sl2 had to colour between obj and id, so id, sl2,
     ev and obj had to be locals of one inline function (CmuStateBody).
   - KartMovement PhysicsStep (trial without the size knob): the only real
     difference is the order of two fresh values, the projected copy's x
     load (f700) and the dot's z product (f703). 703 is coloured first and
     takes f3, 700 then f4; the negated dot (@ temporary f104) finds f3
     free. With 700 above 703, 700 gets f3, 703 f4, and f104 gets f9 by
     itself, as in the target (its neighbours then hold f0..f8, f11, f12).
     In `Vec3c projected(n.x, n.y, n.z)` the y and z arguments are named
     temporaries (f106, f105) and x is a fresh load made at its use.
   - clItemboxCheck FindWithinRadiusXZ with literals: the hoisted 0.0 gets
     a fresh number above the named `pz`, so no statement or declaration
     order can put it between pz and px (eight forms gave the same swap).
   - ItemAliasSprite::Draw (mark at its DrawPrimarySprites): the target
     keeps the receiver in r31, coloured before every named local, so it is
     a temporary above them (the mark's loop variable `last`), not `this`
     (argument r32, coloured last, r29). An inline returning its argument
     (`self = DrawPrimarySprite(this)`) or the whole body in an inline taking
     `self` is copy-propagated back to `this` (94 lines).
   - clDNStartDino SetEmberPosition (mark at the volatile velocity): in the
     target vx, vy, vz survive as temporaries numbered below sx, sy, sz, so
     the scale registers are coloured first (f3, f2, f1) and the velocity
     loads after them (f4, f3, f2). Read plainly they are copy-propagated
     into fresh loads, coloured first (26 lines). Not fixed by a multiply
     helper taking the velocity as an argument (either order) or by passing
     the three components as arguments of SetEmberPosition (the loads are
     then hoisted, 32). Copying ember->vel into a local Vec3f member by
     member at the top keeps the three as surviving values and gives every
     register of the target, but the three loads then come before the
     position stores (16 lines); the same member copies placed where the
     target loads them are propagated again (26). The target's loads sit
     right after the previous position store with nothing between load and
     use, so what keeps them named there is still open.
6. Levers that change numbering, in the order to try: declaration order
   within one kind; moving a value into or out of an inline helper (named
   temporary versus fresh); creating a value later in the code (statement
   order, argument order: by-value arguments that are inline calls are
   evaluated last argument first); a named block local declared right
   after the local it must follow (PCBComm_Process).
7. Measured 12-24 06:00Z (lane 1), the same shape in three places: a
   vector copied member by member and then used (clMrrDisp2::CalcCenter
   projection, KartMovement_PhysicsStep ground projection, CarBodyDamage arm
   copy). The copy's loads must be created in an order other than x, y, z
   while the stores stay x, y, z. clMrrDisp2: member assigns x, z, y give
   every register, 6 lines left (load position and store order); a copy
   constructor, `= end`, a 3-float constructor or a separate Scale all give
   x, y, z (12 lines). If one natural spelling turns up for one of them,
   try it on the other two.
   - A named local the target treats as a fresh value: Terrain
     GetGroundHeightWithPenetration's z. Named, it gets the lowest vreg
     and is coloured last (41 lines); read as `pos[2]` in the expression
     it is a fresh load and every register matches (4 lines, scheduling).
   - Count lines beyond the matching build's own: a .o diff of a matching
     function still shows the SDA relocations (clMnPopup: 29 lines).
## Two classes with one name in one TU: a local class (lane 3, 12-24)

clNameDisp.cpp emits the type info of a ten-slot `clCounterInterface` that
is not the counter base of types/clCounterInterface.h. Declared as a local
class inside the function that uses it (ProbeCounter), it no longer needs
the `#define clCounterInterface FlowFader` fakematch: MWCC writes the plain
class name into a local class's type-info string and only suffixes the
symbol names (`__vt__36clCounterInterface$609clNameDisp_cpp`), which the
unit's json block renames. The same works wherever a unit must emit type
info for a name that a header already uses for another class.

## g_rankLog is the clRankLog singleton (lane 2, 12-24)

`g_rankLog` is `teSingleton<clRankLog>::ms_instance` (RankLog.cpp's json
block names it). Every unit now declares it as `clRankLog *` and the
title-tracker functions of RankLog.cpp take a `clRankLog *`; the old names
RankLog, TitleDB and GMPlayerRecord for the same object are gone. C files
use `struct clRankLog`. (TaMode_FrameUpdate.cpp no longer has the `tafu` /
`tadtor` namespaces of its three merged units since 12-24 13:40Z.)

Left as it is: `void *db` in clCSPartsRanking::Update (clCSSceneAttract.cpp).
With a `clRankLog *` local the target's copy after the null check
(`lwz r0` / `li r0,0` / `mr r30,r0`) goes away; the void * conversion is what
makes that copy, so get_title_name and TaDrawTitle keep a void * there.

## void * redeclarations of typed functions (lane 2, 12-24)

`tools/helpers/redecl_void_params.py` lists every local or header
declaration whose parameter is `void *` while the function's own definition
takes `T *` (1227 at the start of 12-24, 705 after lane 2's first passes).
`tools/helpers/header_param_trial.py` tries the header rows one function at
a time against all includers. What stops a row:
- the caller passes a member of a view struct (`unsigned char target[4]`,
  `char slot[20]`, `Vec3f` where the definition has `Vec`): type the member
  first, or leave the row;
- C units: two headers that declare the same function must agree, or the C
  compiler calls it a redeclaration;
- host_check compiles C as C++: the `#ifndef __MWERKS__` `_ByValue` wrappers
  pass their own `void *` parameter and need the same type;
`tools/owner_header.py use HEADER FILE --loose` replaces local copies by the
owner header where they agree. In BombItem_Active.c and ItemObject_GreenShell.c
including Item.h moved .sdata2 (main.dol grew by 0x60) though every unit
compiled, so those two keep their own copies for now.
More from the later passes (12-24 morning):
- the tool reports the typedef name: `Vec3f` and `Vec3` are typedefs of
  `struct Vec`, so retype those rows as `struct Vec *`, never `struct Vec3f *`
  (a different tag; include/game/Terrain.h had that mistake);
- rows inside `#else` (host only) build nothing under MWCC, so the trial
  keeps them without testing; type the `_ByValue` wrapper too and run
  host_check on the unit;
- a `(float *)&v` cast at the call goes once the declaration takes `Vec *`;
- a declaration inside a namespace without C linkage (clMiyazaki's
  `namespace view10 { extern "C++" { ... } }`) links through a mangled key in
  tools/extab_user_renames.json: retyping it changes the key
  (`InputMgr_GetPlayer__6view10FP12InputManageri`), and a `struct X;` inside
  the namespace makes `view10::X`, so leave the forward declaration outside;
- return types count too: about 100 copies returned `void *` where the
  definition returns `T *` (GetInputManager alone 54).

## Unnamed zero-data gap that ends on a 32-byte boundary (lane 1, 2026-12-25)

A .bss / .sbss gap of 1..0x1F bytes that no source names, followed by an
object at a 32-byte aligned address, is usually that object's alignment:
declare it `__attribute__((aligned(32)))` and start its unit's split at the
gap (RoundResult, jvsio, amsrv). For a singleton pointer followed 0x20
later by its storage in the same unit, align the storage (CupRoundTable,
clYokome). Check with `objdump -h` that the section says `2**5`.
The same holds for initialised data: dtk's `pad_*` objects in
`auto_*_data` / `auto_*_rodata` units (`grep auto_ build/GNLJ82/config.json`)
that are zero and end on a 32-byte boundary went away the same way on
12-25 (KartItemRender, Terrain_FlagsToTypeId, G2DLoad, hw_dolphin's
dspSlave; NamCamFlow's array was already aligned, only its split moved).

## Order of a unit's .rodata under `-inline deferred -rostr` (lane 1, 2026-12-25, DListUtil)

Measured on DListUtil.c (GC/2.6): constants for initialised locals and
function-local statics are made while the function is parsed (source
order); string literals are made when the function is compiled, and with
`-inline deferred` the file is compiled from the bottom up (the .text order),
so literals come out in .text order; a literal inside a static inline is
made at the first compiled use. File-scope objects come out where they are
defined. So a pool "vectors, named strings, literals" is: initialised locals
in the functions, the named strings defined after the last function, the
rest as literals. An initialised local in a static inline gets its
constant when the inline's definition is parsed (clCGameDN 12-25: moving
the inline above a function swapped two .sbss2 initialisers); all-zero
aggregates go to .sbss2. A pointer into the pool passed around by hand (`messages
+ 0x3c`) was the TU's own base register: functions that touch three or more
of these objects address them from one register anyway.

- A `?:` whose both arms are enum constants has the enum's type, and MWCC
  then generates different code than for int literals
  (CardTaskManager::Tick `linger <= 0 ? BOOTRUN_DONE : BOOTRUN_RUNNING`
  broke the unit's data match). Cast both arms to int, or keep the
  literals. Plain `return ENUM;` and compares are unaffected.
- When naming a loop bound, keep the comparison operator: `cup < 9` and
  `cup <= CUP_DN` (8) compile differently (PlayerData::Construct); write
  `cup < CUP_DN + 1`.

## A cursor that is advanced by hand hides the target of a store

When two expansions of the same arithmetic keep their loads apart until the
backend merges them, and addresses used later (`&left`, `&normal`) are formed
ahead of the arithmetic, look for `*dst++ = ...` in the shared function. The
front end follows a pointer that is assigned once back to its variable, and
then merges the loads of both expansions itself; a pointer that moves is not
followed, so every store through it may change any float, and the merging is
left to the backend, which knows the stack slots. In clEnemyThink.cpp
`TransformPoint(mat, x, y, z, out)` with `out->x = ...` was 96 lines off in
2600 forms and needed two one-pass loops; with `*dst++` three times it matches,
with nothing else changed, and the variables of the inlined function are its
own again. The sign to look for: a loop over the three components came within
8 lines (only the operand order differed, which plain statements keep and a
loop does not). `++dst` as a statement of its own is not the same (82 lines).

Same day, clDNStartDino.cpp: a local that is changed by its own value
(`v = v * s;`, `v *= s;`) is not folded into its use either, unlike one that is
set once. Its product stays in the local's register; `v = s * v;` or a cast on
the product, `v = (float)(v * s);`, gives it a new one, and only the cast keeps
the operand order. Try "loaded into a local, then scaled in place" wherever a
volatile read keeps a component in a register of its own.

Same day, ChoicePanel::SetRect (ChoicePanelInline.h): in
clCSPartsGetTitle::Update two saved registers were swapped, and the cost count
said that one more merged copy was missing. It came from two locals of the
inline that are set once per label: `label = labels.at(n); offset = offs[n];
x = ax + *offset++; y = ay + *offset++;`. One wording now matches in all three
units that expand the function (it was three functions before, one with
volatile reads). When an inline has several users, score every candidate
against all of them: eight forms matched the first user, four the first two.
With `labels.at(n)->SetPos(ax + offs[n][0], ...)` two of the three match, which
had made that form look proven.
clPlaneHitManager::Raycast: two loads through a pointer that moves between them
stay in variables of their own, where a `(double)` cast was needed before.
`tools/helpers/rekey.py` compiles HEAD's version with HEAD's headers since then,
so it also carries the keys over a header change.

## `-inline deferred,noauto` plus one `auto_inline on` helper: the unit was probably automatic

CardCreate_Page.cpp was built `noauto` with a pragma around the one helper
that its pages expand. Built `deferred,auto` without the pragma, everything
came out right except SystemInfo_UI, which was expanded into its caller: it
has 22 statements, and a function with more than 30 stays a call. With the
date's fields and the input object read into locals first (31 statements, same
code) the whole unit matches under `deferred,auto`. So for such a unit: build
it `auto` without the pragma, list the functions that differ, and look for the
wording that puts those few over 30 statements or over an estimate of 512
(assignments that leave no code count).

## `T *self = this;` at the top of a member function

A leftover of functions that were converted from C. `tools/helpers/this_alias.py
[--write] SRC...` replaces the alias by plain member access and keeps each
change only when the unit's code is the same. On 12-25 it removed 94 of 97 in
19 files; two in car.cpp decide registers and stay, one in clFloatCntScheduler.cpp
is a real list cursor.

## Header inline functions: the caller sets the limit (KartMovement, 12-25)

KartMovement.cpp is built with plain `-inline auto -sym on` now: no file-wide
size pragma, no extab order entry. What was needed, for the next unit of this
kind (car.cpp, clCSSceneAttract.cpp, clFlowCard.cpp):

- The limit for one call is an estimate of 512, but in a very long caller
  (PhysicsStep) it falls to 128. The same inline function is therefore
  expanded in short callers and called in the long one. "The target calls it
  there" does not mean that it is not inline, and "the target expands it here"
  does not mean that there are two versions.
- Such a function is generated right behind its first user that calls it,
  followed at once by the ones it calls itself. If the target has a group of
  helpers in that order, they are header inline functions, one header per
  `.text` block under `-sym on`.
- A block is created by the first function generated from its header, also one
  the linker drops later. So a weak destructor used early (Vec3c, MovementQuat)
  puts its header's block first: the class and the free functions next to it in
  the image belong in the same header. That is why Car_Vec3* are in
  types/Vec3c.h and Car_Mtx44* are next to MovementQuat in KartMatrix.h.
- A dropped weak function leaves no table, so the target cannot say where it
  was. The reading "the target has the destructors last" was wrong.
- A named local raises the estimate without changing the code. Use that when a
  function must stay above a limit and its text is right: the four curve
  weights as locals, `const Vec3 &v = *b;` and a `sum` in the cross product.
  A callee's estimate counts into its caller's.
- Literals passed to an inline function keep their operand order
  (`ScaleOffset(x, 0.5f, 0.3f)`). `speed *= 3.6f; return speed;` gives the
  value-first fmuls. `static inline float sinf(float)` keeps the constant beside
  it a float.
- A class template's member that is defined outside the class without `inline`
  is generated at the end of the unit and never expanded.
- `Turn` in KartMovement_ApplyYaw (estimate about 690) is not an inline
  function: written out in ApplyYaw it needs no larger limit. See "Dropping
  inline_max_size and opt_propagation" at the end of this file.

## clCSSceneAttract: the text order comes out by itself (12-25 17:35Z)

The 98 names in tools/text_order.json are gone (the file is `{}`; no unit has
a declared text or extab order any more). What it took: `-sym on`,
clTaskInterface's four members written in its class body in the header, and
one function that the linker drops, defined last (so generated first), that
calls `Update()`, `IsDone()` and `Draw()` on a page. How it was read off the
image, for other units with a leftover order:

- Under `-sym on` a header's block of .text is created by the first function
  generated from that header. A block that stands too early in the image
  means that something generated earlier asked for a function of the header.
- A function's calls ask for inline callees from the last statement to the
  first. The order Draw, IsDone, Update in the image is therefore a function
  that says Update, IsDone, Draw: the ordinary step of a task.
- When such a function is not in the image, the linker dropped it. Both facts
  (block position, member order) come out of the one function; that is the
  evidence for it. It is marked as an assumed function.

The section below is the state before this; its "Left" item is solved.

## clCSSceneAttract: the exception tables in order, the text order still declared (12-25)

- `noauto` was not needed: `-inline deferred` gives the same 98 functions.
- ~clTaskInterface came too early (right behind clCSSceneAttract(int, void *))
  because clCSPartsExplain_Create, clCSPartsSales_Create and the two page
  constructors were plain functions. As `inline` functions (too large to be
  expanded) they are generated behind their first user, last statement first
  and depth first: case 6 (Explain, whose own first statement names the
  destructor), then case 3 (Namcam), then case 0 (Sales). That is the image's
  order, so the entry in tools/extab_order.json is gone. Sign to look for: a
  target table order that is a depth-first walk of one function's calls.
- A virtual function that is called through a pointer (`scene->Draw()`) and is
  inline is generated in the order of those calls: users in generation order,
  inside a user last statement first. The calls decide, not the class body or
  the order of the definitions; members nobody calls follow in class order.
- Left, with `-sym on` and no text order entry: Update and IsDone of
  clTaskInterface are swapped (image Draw, IsDone, Update, destructor,
  Release), and the header's block (destructor, Release) comes behind the one
  of <list> instead of in front. Both would follow from a function that calls
  clTaskInterface::Update, is generated before the lists' constructors and was
  dropped by the linker; nothing in the image shows it.
- Ruled out: the pages' members as plain functions. The text order is then
  right for all pages and clTaskInterface (Update, IsDone, Draw defined first
  in the file), but the vtables get key functions and come out after
  clCSPartsNamcam2's, where the image has them before.

## clFlowCard owns its pool: put everything back as literals at once (12-25 17:40Z)

autodata/sdata2_806D9988.c (73 objects) is gone. Earlier tries moved the pool in
as named objects and failed on the values the compiler makes itself. What
worked was the opposite, in one step for the unit and all its .hpp files:

- every float, double and short string became a literal, including the empty
  string (`errTex("")`) and the short captions in the tables; literals in a
  table are numbered where the table is, literals in functions in generation
  order;
- objects that the code really indexes or points at (the eight keyboard
  pointers, the three two-element caption arrays) are `const` definitions at
  the place their address says: behind the caption tables, in front of the
  first function that is generated;
- then compare the raw .sdata2 with the image. Values that only we have come
  from weak functions the linker drops (ChoicePanel, std::sqrtf) and drop with
  them; only the order of the rest counts.

The data keys in tools/extab_user_renames.json have to be renumbered
afterwards (literals take `@N` numbers), or tools/data_key_check.py lists them.

## car.cpp: the source runs backwards (12-25)

car.cpp needed 95 extab order entries, 31 data order entries, two
hand-written exception tables and 56 named pool constants. All are gone; the
unit's text, tables, .data, .rodata, .sdata and .sdata2 come out of the
compiler in the target's order. The one cause behind nearly all of it: **the
unit was built with `-inline deferred`, and deferred functions are generated
from the last to the first.** The image has the functions the other way round,
so the source has to be reversed (constructor, destructor, ApplyInput, ... with
SetReverse at the end).

Signs of such a unit, readable from the target alone:

- the destructor stands in front of the constructor, and setters and small
  getters stand behind the big functions;
- its class tables (.data, RTTI names in .rodata) stand in front of the jump
  tables of functions that come early in .text;
- its pool does not follow the text order.

What else it took, each found by reading one remaining difference:

- **Automatic inlining sees the whole file.** An ordinary function is expanded
  in callers defined before it, so copies such as Car_ApplyBoost or
  HIE_Cancel are not needed: the callers call `owner->ApplyBoost(...)` and
  `owner->CancelEffects()`.
- **A constant that stands too early in the pool belongs to an ordinary
  function that every caller expands** and that the linker then drops.
  -7.0f ahead of Tick's constants is StartDrift (between Tick and
  ApplyImpact), -1.0f ahead of everything is ShakeWheel (last in the file).
  The names are ours; the places and what they contain come from the pool and
  from the repeated code.
- **Helpers that only differ in the stride of a table are one function
  template.** The five ItemTable_Find* are `template <class T> int
  ItemTable_Find(const T *, int, int)`: generated in the unit's order of
  first use and never expanded. Two tables with the same layout but separate
  copies have two row types.
- **A small function that is called although everything else is expanded
  returns a class with a destructor**: CarObject_GetWallPoint returns Vec3c.
- `v * 0.5f` with the constant as the second operand of the fmuls is
  `v / 2.0f`; `x = x * s` through an inline function keeps
  the multiplication by 0.0f that a literal folds away (Car_ScaleSpeed).
- **Template members follow the headers, not their users**: remove_if, erase,
  insert (std::list) and init (std::vector<bool>) are generated at the end in
  the order <list> and <vector> are included.
- A target extab order that jumps is a walk over inline functions: one too
  big to expand is generated behind its first user, its callees behind it.
  They sit in files of their own (car_*.inc), and -sym on gives each file its
  .text.
- A table with one range too many (Tick): objects with a destructor were
  declared ahead of a call the target leaves unprotected.
- `const unsigned int &x = intMember` makes a temporary in memory (Tick's
  terrain values). Rotating a Vec3c through an inline function gives the load
  order that hand-written locals could not.

Earlier sections that call car.cpp's order unsolved are overtaken by this one.

## clCSSceneAccoladeTA: the pool stand-ins go once the name entry header is shared

2026-12-25 (fable thread). The unit had two never-called functions that put
literals into `.rodata` / `.sdata2`, a table `.inc` and an autodata pool file.
All four are gone; the unit owns `.sdata2` 0x806DB018-0x806DB188.

- clFlowCard and this unit include one header set: game/flowcard/
  name_entry.hpp (members), name_tables.h (static key tables),
  menu_input.hpp. The weak NameEntry and KeyBoard functions generated here
  are dropped by the linker, but their literals stay: they are the pool
  entries no code of the unit reads.
- `FadeText` was nsMenuUtil::clStringNode with a delay of 20. The class has
  two constructors: a Shift-JIS line (TexMgr_SetTextureW) and a plain string
  (TexMgr_SetTexture).
- A unit that sees NameEntry but has no key tables (CardSetupFlowDraw) must
  not include name_tables.h: static tables in a header are emitted even when
  unused, and add an initializer. So the KeyBoard members that read them are
  declared in KeyBoard.h and defined in name_entry.hpp.
- extab_padding is consumed entry by entry, before the linker drops the weak
  copies: a new weak function with a padded entry ahead of the kept one needs
  one more pair in configure.py.
- `x / 8.0f` and `x * 0.125f` give the same pool value and nearly the same
  code; the register of the int-to-float constant tells them apart (here the
  division).
- Changing a header shifts the `@N` keys of every unit that includes it. For a
  unit with `extern:` / `global:` entries in tools/extab_user_renames.json,
  shift those keys by hand; do not regenerate them from the target object.

## A function the compiler expanded still leaves its constants at its own place (12-25, fable thread)

An ordinary function (no `inline`, not a member defined in the class) that
automatic inlining expands into its caller is still generated at the place
where it is defined. Its literals and its int-to-float conversion constants
enter the .sdata2 pool there, and the linker drops the unused copy. So a pool
whose order fits none of the unit's functions (a conversion constant ahead of
the literals, two literals swapped) can mean a small dropped function defined
ahead of them:

- DisplayContext.c: `DrawGlyph` (the unsigned conversion constant opens the pool);
- Tachometer.c: `Tach_GetDigitSpeed` and `Tach_PlaceFrame`, two steps of
  Tachometer_RenderDigits (0.5, 1.6, 612, 443, 559, 427 stand ahead of
  UpdateDisplaySpeed's values);
- KartMovement.cpp: `KartMovement_ProbeGround` (10.0 ahead of 0.1).

The names are ours; that such functions existed is what the pool order shows.

## Leaving `-inline noauto`: which functions automatic inlining takes (12-25, fable thread)

A function not marked inline is a candidate when it has at most 30 statements,
and a call to a candidate is expanded when its size estimate is at most 512.
A small function that the target keeps as a call therefore fails one of two tests:

- More than 30 statements as written. Assignments to locals that leave no code
  count. csSceneCoinMilage, clFlowRoulette (`n` computed ahead of SetKey),
  clCSSceneCourceAdj (the eye position set in a local, then copied), Tachometer
  (UpdateDisplaySpeed), CardCreate_Page, RankLog (DateTitle_GetMonthSeasonIndex:
  the time and the hour in locals, 31 statements).
- An estimate above 512 with 30 statements or fewer: the body sits in inline
  members it calls, and the estimate counts them expanded. RacePopups
  (`clStartNum::SetVisible`), csSceneCoinMilage (`NextWnd::SetDigits`,
  `ItemWnd::LoadItem`).

A third reason: without `-inline deferred` a function defined after its caller
cannot be expanded. clPCGrass.cpp was written backwards with `-inline deferred`;
in address order, without it, Float_Abs comes after Update and stays a call.
And a chain that looked like a helper can be what makes the caller long:
ISESlot's `remap_item` stands in ItemSpawner_TimedRemapAndSpawn (over 30
statements), so FrameUpdate calls that one.

Recursion is a fourth sign. A function that calls itself is expanded into
itself once, and the estimate of that self-call is over 512, so every function
that calls it (directly or through others) has an estimate over 512 too and
stays a call:

- ShadowTree.cpp: ShadowTree_Free written twice (once as `FreeJoint`) is the
  compiler expanding `ShadowTree_Free(j->child, 0)`; that alone keeps ~Proxy,
  FreeProxies, Clear, Setup and the caster's constructor and destructor calls.
- BBox.cpp: Clear does `delete next; delete child;` and ~BBox calls Clear;
  DeleteOuter / DeleteInner were the expansion. Insert calls itself but is not
  expanded: it has over 30 statements, the entry is written out in both branches.

Both units are `-inline deferred,auto` with their functions in reverse order.

A mixture is the fifth: the same small function expanded in some callers and
called in others. While a caller's expanded size is above 7000
(inline_max_total_size) the limit is halved, so in a big function a callee with
an estimate of 276 is over the limit of 256 and stays a call. RaceVoice.cpp had
over 15 hand-written copies of VoiceQueue_Push, VoiceQueue_PushSimple,
Voice_LookupCharacterLine, VoiceQueue_GetRemainingSeconds,
RaceVoice_FindEntryByPlayer, RaceVoice_RemapVoiceId, VoiceStream_Play and
VoiceStream_Poll next to calls of them. With the real functions called everywhere,
`-inline deferred,auto` and the file in reverse order, the compiler makes the
same choice in every place, and the constant argument (`variant`) of
Voice_LookupCharacterLine folds away. Before writing an inline copy of a real
function "because the target has it expanded here", try the call with automatic
inlining on.

`tools/inline_copies.py` lists such copies (lane 3, 12-26): every function
body of src/ and include/ is compared, line by line with names and numbers
blanked, against the other functions; `--range 80140000-FFFFFFFF` keeps the
copies in units from that address up. It finds the RaceVoice copies in the
file as it was before 0b57b94fa. Results of the first pass over
0x80140000 and up:
- CoinMilage.cpp: FindMilestone / GetMilestone were CoinMilestone_FindIndex /
  CoinMilestone_Get; the file in reverse order with `-inline deferred,auto`
  matches, and CheckCoinMilestones calls the real functions.
- clMnPopup.cpp: OpenMsgPopup is MsgPopup_Open, expanded in
  clMnPopupManager_Update; tied to the unit's noauto (MsgPopup_GetText and
  GetBadge, above).
- FaceEffect.cpp: NameResOf has FaceEffect_GetNameRes's body, but
  GetNameRes is the last function by address and the target expands it in
  GetSlotRes and GetRes. Under `-inline deferred` it is generated last, so
  it is not a candidate yet; plain `-inline auto` puts the functions in
  source order (reversed). GetNameRes calling NameResOf differs in the
  return registers. Left as it is.
- clCSSceneAccolade.cpp: ObjTrio / ObjPair are TripleHolder / PairHolder
  built with layer 1 at (114, 358) scale 0.02; the holders' members are
  defined before the scene in the file, so under `-inline deferred,auto`
  they are generated after it and stay calls. Not tried further.
- Look-alikes that are not copies: TextRenderer_Draw's LookupNarrow (another
  glyph range), sibling functions with the same shape (WeatherSystem's
  SoundMgr_*, FlowCardCheck's Draw members, clEzMenu's Tick* steps).
- The address rule (12-26): automatic inlining expands only a callee that
  was generated before its caller, and with or without `-inline deferred`
  that is a callee at a lower address in the same unit. A real function at
  a higher address than its user (FaceEffect_GetNameRes, amsock's
  NetSock_PollReply / PollReplyRaw against NetReply / NetReplyRaw,
  NetSys_RequestIp against NetRequest0) cannot be the source of the
  expanded code, so the copy was in the original too; written as
  `return Helper(id);` the real function differs in its return registers
  (tried for FaceEffect and amsock). The tool prints `[real fn above: copy
  needed]` or `[real fn below: call may work]` for written-out copies.
- The same rule over the units kept `noauto` at 0x801D0000 and up (lane 3,
  12-27): clMnPopup's MsgPopup_GetText / GetBadge (0x80202E78 / 0x80202F28)
  lie below the clMnPopup constructor and clMnPopupCoin::Update, so under
  automatic inlining they would be expanded whether the file is deferred
  or not; the target calls them, so the unit's noauto (or an equivalent
  setting) is real. cLNormal3DWrap's reason is the class-name order, which
  the rule does not touch.
- Libraries: amnet.c's LockedSend / SendChan (amnet_priv.h) are
  Net_SendChannel / NetChan_Reply, both below their users, but under
  `-inline auto` Net_SendChannel has an estimate of 521 (over 512) and stays
  a call. The rest of the library hits are siblings (GXLight's
  GXInitLight* / GXGetLight*, OSCache, fobj's FObjAnim*, the *Amnesia
  functions, amexi's ReadReg / WriteBlock / ReadBlock address phase) or SDK
  code taken from the reference sources (musyx, THPDec, robj's
  inlined_HSD_RObjGetByType).

An estimate over 512 leaks to the callers even when nothing recurses: a one-line
`X *X_Create() { return new X; }` stays a call when X's constructor is a
candidate (30 statements or fewer) with an estimate over 512. Then Create's own
estimate becomes 513. If the constructor has over 30 statements, Create counts 15
and is expanded. clMnSystem.cpp: clMnSystem01Battle_Create was right for that
reason, clMnSystem01Single_Create was not until the constructor had 30
statements (the menu switch as `Factory(id, mode, chara)`, the arguments its
debug line prints in the battle menu, and two small members).

clFlowNamcam.cpp: Confirm's helper was there to swap r31 and r30. Written in one
piece (55 statements, a call) the same swap comes from declaring cfgY before
cfgX: the one with 29 neighbours has to be numbered first, then it waits for the
second simplify pass like `this` and is coloured before it
(`tools/mwtrace_passes.py` shows the passes).

Sci2Card.cpp: AllocAndOpenSci2 (6 statements, estimate 345) needed over 512, and
then its caller, the constructor, and GetOrCreate stay calls by themselves. What
was missing is code that leaves nothing behind: the port's settings as
constructor arguments with a setter each, whose switches fold because the
arguments are constants. The estimate is taken before folding. The same reading
removed two named doubles: `16423200.0 / (16 * baud)` with baud = 9600 folds to
106.921875, but its conversion to int is no longer folded at that point and
stays as lfd + fctiwz.

AnimState.cpp (was AnimState.c): AnimState_New is the constructor
`AnimState::AnimState(void *)` and AnimStatePool_Alloc is `new AnimState(data)`
(a hand copy of the class stood in for it; 0xE8 bytes, a member of DbgMenu's
Particle: `Particle::Particle() : anim(0)`). With the entry walk in Init itself (over 30 statements) its zero
came out in two registers; `e = &entries[++k]` with k = 0 declared after the
two signed char counters shares it. The order of the zero templates in .sbss2
(Init's before Step's) said that the file is deferred and written in reverse.

clInputJAMMA.cpp: Initialize calls the three-statement ClearBuffers, and nothing
written in ClearBuffers stops the expansion (tried: static local, label, goto,
try, loop, local class; estimates 13 to 30). The call is one into another file:
the last two functions of the range, ClearBuffers and Poll, own its whole .bss,
use nothing else of it, and other screens read the same arrays directly. They
are JvsInput.cpp now. So a small function that stays a call can also mean a file
boundary: look at whether it, its neighbours and their data sit at the end of
the unit's ranges.

`#pragma exceptions on` in a unit whose flag is off: compile the unit once with
the pragmas removed and `-Cpp_exceptions on`, and compare the section sizes. If
.extab and extabindex keep theirs, it is the unit's flag (12-25: bitpack.c,
MnPromptPair, BiribiriLand, TornadoFlight, TornadoItem, main.c). If the flag adds
tables (ShadowBillboard, Tachometer, RivalRun, ItemAliasSprite, TextRenderer_Draw,
texconfig, BananaTriple, LampTester, extlib), some functions with calls really have
none, so the unit still joins files of two settings.

PlayerData.cpp: GrantItem has an estimate over 512, so an inline that calls it
(GrantMilageItem) is not expanded either; its lines stand in Construct.

To work on a unit: build it `auto`, list the functions that differ, and use
`tools/inltrace.py` for the statement count and the estimate of each callee
that got expanded. Units still built `noauto` (`grep noauto configure.py`), with
what is known:

- clCTaskManager.cpp: built `-inline deferred,auto` since 12-25 (lane 3). The
  inner loop of Sort written with postfix increments (`for (b++; b != tasks.end();
  b++)`) takes Sort's estimate from 455 to 514 (a postfix `operator++` copies the
  iterator, and the copy constructor counts); the code is the same, so Update
  keeps the call. Postfix on `--last` or on `a` changes the code.
- clMnPopup.cpp: the same Sort wording works, but the unit is reversed source
  (`-inline deferred`), and with automatic inlining the clMnPopup constructor
  and clMnPopupCoin::Update expand MsgPopup_GetText and MsgPopup_GetBadge
  (estimates 79 and 23, a few statements each), which the target calls. Plain
  `-inline auto` without deferred breaks the order. Still noauto.
  Its three data-order entries (the two class-name strings): the compiled
  order is "clMnPopupManager::load()", base name, derived name under
  deferred,noauto, plain auto and plain noauto alike, and dropping the
  explicit `clMnTaskManager() {}` changes nothing; the target has the
  derived name before the base name (lane 3, 12-25).
  Not two files at MsgPopup_GetBadge (lane 3, 12-25, tried on the fable
  thread's hint): a unit for the message tables and their lookups
  (0x80202CC0..0x80202F54, .rodata 0x803C0390.., .sdata2 0x806DA910..)
  compiles byte-identical on its own, but the functions in front of it,
  clMnLabelManager_Free/Load, `delete` the clMnTaskManager and so emit its
  weak destructor chain (clYTaskManager, list, auto_ptr, clFloatCounter...);
  in the target those copies sit in clMnPopup's .text, so Free/Load share
  the unit with clMnPopup, and the tables between them do too. Moved into
  clMnLabel instead, the copies land in clMnLabel and its .sdata2 gets two
  doubles in front.
- cLNormal3DWrap.cpp (lane 3, 12-25): in address order with plain `-inline
  auto` and no pragma, text and data match but the two class-name strings
  come out base first ("clNodeManager<char *, clNormal3D *>", then
  "clNormal3DNodeManager"); the target has the derived name first. The names
  are made in code-generation order: with the constructor defined first the
  derived name comes first (the constructor needs its own type first), with
  the destructor first the base name. The target places the destructor
  (0x8008909C) ahead of the constructor (0x800891CC), so only a reversed
  generation order (`deferred`) gives both, and `deferred,auto` expands
  ModelHandle's one-line members. Still `noauto,deferred` with the
  `auto_inline on` line for the map members.

## Dropping inline_max_size and opt_propagation (12-25, fable thread)

Three files lost `inline_max_size` and one lost a file-wide `#pragma
opt_propagation off`. What did it:

- An "inline" over the 512 limit was never one. Write its body out at the
  call site (BootDispatcher `ServiceFrame`, KartMovement `Turn`). Splitting it
  does not help, the estimate counts nested inlines. Locals of an inline are
  numbered in reverse declaration order, locals of the caller are not, so
  reverse the declarations when the body moves.
- Look for the file's own small extern functions inside the big one:
  `-inline auto` expands them. BootDispatcher's `g_serviceEnable` tests are
  `ServiceEnable_Set`, `VBlankEnable_Set` and `ServiceValue_Set`.
- What looks like "propagation is off" is often a value the source copies:
  * `T *p = (T *)&global;` (same type) keeps the address in a register;
    without the cast each access forms it again.
  * `int a = (int)b;` keeps a copy of `b`.
  * `x = y = expr;` keeps `y` apart from `x`: `enabled = mode = 1` gives both
    names one register, `z = qz = v*s` fixes the evaluation order of products
    that are passed on later.
- 0/1 stored in a byte: `x == 0` and `x ? 0 : 1` narrow with `rlwinm
  ,27,24,31`. `if (x) b = 0; else b = 1;` gives `cntlzw; srwi 5`, and so does
  an `int` argument that goes through `flag ? value : 1`.

### Hand-unrolled code that is a loop (12-26, fable thread)

- Four blocks that differ only by constant offsets, with the same register for
  the same value in every block, are a `for (k = 0; k < 4; ++k)` loop: the
  compiler unrolls it after the registers' variables are fixed. Written out by
  hand every block gets its own live ranges, and the file then seems to need
  `opt_propagation off` (EnmyFaceEffect's quad writers).
- Writes to the GX FIFO: `FIFO.f32 = u + uv[i * 2];` straight, through a helper
  (`TexCoord(u, v)`) and through a local give three different register
  assignments. Try each attribute separately (TireSprite: position through the
  helper, texture coordinates straight; EnmyFaceEffect: every value through
  one local `f`).
- `opt_lifetimes off` changes about 1 function in 40 (26 files tried), so "the
  whole file also matches with it" says little about the build options.
- Tried with these forms and unchanged: ItemAliasSprite::Draw (91 lines),
  Terrain_GetGroundHeightWithPenetration (one swapped pair), Hinoko's ember
  position (12), RIRival's constructor (4), CardSaveData_Parser (36).

### Local copies of prototypes in a merged C file (12-26, fable thread)

- `{ extern Vec f(const float *m, Vec v); dst = f(m, v); }` (a struct result
  and a struct argument through a block-scope prototype) is the same code as
  an inline that takes the out pointer and the vector by value and passes
  `&v` on: `game/byvalue/Mtx44_TransformVec3.h`. An inline that returns the
  vector is not (a second copy). If one function passes the address of its
  own copy, include the header, `#undef` the name and call `..._ByValue`.
- A by-value call whose last argument is loaded after the vector copies is
  `Item_PlaceSprite` or `Item_PlaceSpriteVia` (`pos`, `rot` as locals), not
  the `_ByValue` inline, which loads it first.
- GX FIFO writes one word at a time through a private union are the SDK's
  `GXPosition3f32` / `GXColor1u32` / `GXTexCoord2f32`; with those the
  quad loops match with plain indices (`out[i].x`, `uv[idx[i][0]][0]`), no
  walking pointers. The union was what asked for the pointers.
- "including it renumbers the unit's @N" is no reason to keep a local copy:
  regenerate the unit's names in `tools/extab_user_renames.json` afterwards
  (docs above), and those of every unit that `data_key_check.py` then lists.

### Copies of real functions mean one file (12-27, fable thread)

- A `static inline` helper whose body is also a real function of a nearby unit
  (`tools/inline_copies.py` lists them) is not a helper: the caller called the
  real function and the compiler inlined it. The two were in one file. The
  card units 0x80091FD4..0x80099958 were split into 21 files with nine such
  copies; as one file with `-inline deferred,auto`, functions written last
  address first, plain calls match everywhere, and so do the calls to the
  methods of `Sci2Card` in place of C names.
- What had blocked the merge before, and what it was: a swapped r30/r31 was an
  `int` flag that is `bool` (argument and parameter); a byte widened after a
  call was a function that returns `int` from an `unsigned char` local.
- A function that must not be inlined although it is small is over the limit
  of 30 statements (`tools/inltrace.py`, AUTOINL): there it had eight written
  assignments instead of a loop, which gives the same code on its own.
- Quick test before moving anything: concatenate the units off-tree in reverse
  order, helpers first, and compare the objects function by function. If most
  match at once, it is one file.

### Reverse a plain C file before keeping its inline copies (12-27, fable thread)

KartAudioChannel.c matched in address order with four `static inline` copies of
its own functions. In reverse order with `-inline deferred,auto` the object is
the same, and every copy becomes a call of the real function:

- `KAC_PlaySkid` was `KartAudioChannel_PlayJumpSE(self, 2)`,
- `KartAudio_PlayVoice` was `KartAudioChannel_PlayVoice(self, ofs)`; its `isJapanese()`
  call with an unused result is what is left of the callee's `ofs == 0` test,
- the two `if (skidState != -1) stop` blocks were `KartAudioChannel_StopSkidSE`,
- `KartAudio_Play` was `KartAudioChannel_PlaySE`.

Signs in the source: a comment on "a second level of inlining", a call whose
result is thrown away, a static inline equal to a function of the same file.
When only the offsets of `{0, 0, 0}` initialisers differ afterwards, a remaining
static inline stands too early: put it next to its user, because each
initialiser gets its .rodata where its function is written.

PCBCheck.c (12-27) was the same case at 2,100 lines, and is C++
(PCBCheck.cpp). What the reversed file allowed, in the order it was found:

- three inline copies of its own functions became calls, and the fakematch in
  `PCBComm_Process` went away with them;
- a "defined returning int, callers read a byte" function is a `bool`
  function: the caller's `clrlwi` is the bool, the callee's code is the same;
- pointers walked by hand over a global array (`p += 0xA3C`) are plain
  `g_pcbLinkSlots[i].member`;
- constants passed to an inlined callee fold, so `f(-1)` can stand for a body
  that shows no argument at all;
- "this unit does not build with the shared header" was true only for the C
  half: with the whole file C++ the real TextManager and its setters match.

OSAlloc_Game.c (12-27) had its messages as one 920-byte table read by byte
offset (`strings + 0x9C`). The functions stand in the image in the reverse of
the SDK's order, so the file is the SDK's order with `-inline deferred,auto`;
with `-rostr` and plain literals (`"OSCheckHeap: Failed " #cond " in %d"`) the
compiler builds the same table and the same base register. The table's first
six messages belong to a function nothing calls (OSDumpHeap): write it, the
linker drops the code and keeps the strings. Sign to look for: one const char
array with several `\0`-padded messages and numeric offsets into it.

CourseEnvironment.cpp (12-27): the same for .data. `(CourseZone *)(tables +
0x738)` with `char *tables = (char *)firstTable` stood for tables that are
`static` in the original. Declared `static` with their real types and used by
name, the compiler makes the pool base itself; as `extern "C"` objects every
address is loaded on its own, which is why "naming the tables does not match"
had been noted. A `static` table nobody reads stays in the image when the
unit uses its .data pool, so an unread table at the start is no obstacle.
The number of objects matters: DrawEffectKartFx.c's burst spawner needed three
separate `static const Vec` colours. One array of three, `static` or not, has
its address loaded on its own; three objects are reached from the pool base.

### An object walked by hand (`cursor = (T *)((char *)cursor + 4)`) (12-27, fable thread)

`for (i = 0, cursor = this; ...; cursor = (T *)((char *)cursor + 4))` with
`cursor->x[0]`, or an `offset += sizeof(T)` beside the counter, is
`x[i]`: the compiler makes the walking pointer itself. When the index form
gives the right instructions with the counter and the pointer in each other's
register (it had been noted as "compiles differently" in four files), the loop
or its body was an inlined function:

- the whole loop in an inline taking the object: Rumble.cpp (Rumble_Tick),
  clFlowItem.cpp (RefillChoice_InitTexts);
- the body in an inline, its `continue`s being `return`s:
  clCSPartsContPlayerBT.cpp (SetTeam), clFlowRoulette.cpp (RandomState_Step);
- index form alone, no other change: FlowPanel.cpp, PathManager.cpp
  (`&self->entries[i]`), clRBShootingStar.cpp, clEzMenu.cpp (there the local
  order counted: the counter declared after the colour).

An offset local that only advances with the counter also hides a parameter
nobody needs (clRBShootingStar's updateMatrices).

## SDK headers in game units (12-27)

include/libc's headers now include each other with quoted "libc/..." paths,
so a game unit can include <dolphin/gx.h>, <dolphin/os.h> and the rest with
or without MSL's headers (G2DLoad.cpp dropped its 21 hand-written GX
prototypes this way; tools/gx_enum_apply.py then wrote the enum names).
What still stops a unit:

- The SDK prototypes take enums. A struct member or parameter typed int
  needs a cast at the call (G2DLoad casts G2DSprite's blend fields).
- A new include renumbers the compiler's @N labels, so every includer of a
  changed header needs `tools/extab_renumber.py --write` (G2DSprite.h with
  <dolphin/gx/GXEnum.h> "broke" clEzMenu.cpp only through stale extab
  names; the .o's .sdata2 always holds two unused doubles, ignore them).
- The game's own copies of SDK types clash with the SDK headers. Vec now
  shares the VEC_DEFINED guard between game/types/Vec.h and
  <dolphin/mtx.h>; GXTexObj (game/types/GXTexObj.h, tag GXTexObj versus the
  SDK's _GXTexObj) still clashes, which blocks clTPLLoad.cpp.
- Most of the remaining reasoned declarations are a game header that
  declares the same function with other types (illegal function
  overloading, 'Vec' redeclared by game/types/clEnemyFace.h).

### Hand-unrolled array stores roll back into loops (lane 2, 12-27)

Runs like `grp[0] = 0; ... grp[5] = 0;` or `text[6]->font = 0; ...
text[11]->font = 0;` are what a decompiler writes for a small loop that MWCC
unrolled. Written as `for (int k = 0; k < 6; k++) grp[k] = 0;` they compile
to the same stores at -O4 (21 runs in 12 files, same main.dol). One run, in
Sci2CardRW.cpp's receipt code, changed the code and stays written out.
`python3 -I tools/roll_runs.py [--write] FILE...` lists or rolls runs of
four or more; compile and compare each file, apply at_label_remap, build
clean.

### Leftovers of merged page files (lane 2, 12-27)

A file built from several merged units often keeps one copy of a helper per
old file: CardCreate_Page.cpp had seven identical item-list drawers, five
identical card error checks and three copies of the fatal-error test under
page-specific names. One static inline per helper, with every caller
pointed at it, gave the same main.dol, and so did removing the empty
`extern "C" { }` blocks whose includes had moved to headers (16 files).
`python3 -I tools/merge_leftovers.py [--write] [FILE...]` reports both, and
static inlines nothing calls (dropping those in 13 files also gave the same
main.dol; ASSUMED CheckType/Probe helpers stay). It only removes the empty
blocks. Bodies are compared as text, so copies that
differ in braces or hex versus enum spelling (TestPage_DrawItems versus the
page drawers, CardData_IsError) need a look by eye. Still reported outside
lane 2's range: CarBodyDamage.cpp, TransitionEffect.cpp and KartMovement.cpp.

### Repeated extern declarations (lane 2, 12-27)

Merged files often declare one global again in each former part (RaceVoice
had 56 repeats, clFlow 96). A repeat with the same type compiles to nothing,
so it can go: `python3 -I tools/dup_externs.py [--write] [FILE...]` lists
and drops them (variables only, no namespaced files). Declarations of one
name with different types are printed but left alone: they are views of the
same object to fix by hand (RaceVoice's pending speaker was three structs
over one global; one struct gave the same main.dol). Run
tools/merge_leftovers.py --write afterwards for extern "C" blocks it empties.

### Byte-offset array walks (lane 2, 12-27)

`(T *)((unsigned char *)base + offset)` with `offset += sizeof(T)` beside the
real index is a decompiler's array walk. Indexing (`&base[i]`) gave the same
main.dol in clMnPopup's text cursor and clFlowCourse's slot, row and icon
loops; it changed the code in CoinSystem, PlayerData's course flags,
DListUtil's quads, clNormal3D's joint table, clRBShootingStar and clWCSnow,
which are now marked fakematches. Try the fable thread's two forms first
(a small static inline that reads the count or the compared value, and the
element pointer taken inside the loop). `python3 -I tools/byte_walks.py
[FILE...]` lists the walks not already under a fakematch comment.

### Old function names in comments (lane 2, 12-27)

`python3 -I tools/stale_names.py [FILE...]` lists comments that still use a
name docs/notes/function_renames.md has replaced, with the current one
(mangled names shown as Class::Method). "was X.c" / "formerly" section
markers are skipped on purpose. Lane 2's range is clean as of 12-27.

### Casts of a member to its own type (lane 2, 12-27)

`python3 -I tools/same_type_casts.py [FILE...]` lists `(T)x->member` where
every declaration of `member` in include/ and src/ is already `T`. Dropping
them kept main.dol in about 30 files on 12-27 (the item `hitState` casts and
three more); clGame.c's `(signed char)g_backupData.cabinet` changes its
code and is marked. The script only knows scalar types and plain member
names, so a hit is a candidate: build and check the SHA-1.

### Repeated code (lane 2, 12-27)

Spelled-out copies often fold into an inline without changing the code:
the four timer countdowns (`ItemObject_TickTimers`, `DrawEffect_TickTimers`),
Item.c's per-character scale and height tables, SpriteHandle's GX restore,
Teresa_Burst. RaceVoice's race-call block (two copies in
Race_PerFrameTickAndAudio) does not fold.

`python3 -I tools/inline_copies.py [FILE...]` lists places where a file
spells out the body of one of its own static functions instead of calling
it (candidates; TaruItem_Shatter and Dossun_Kick did not fold).

`python3 -I tools/unrolled_loops.py [FILE...]` lists hand-unrolled loops
(four or more lines differing only in an index that counts up). A loop
keeps main.dol for some and not for others; mark the ones that do not
fold. A code edit in SpriteHandle.cpp moves its `active:` string labels;
`tools/at_label_remap.py apply --write` (after a snapshot) carries them,
and with it the SpriteHandle runs and the End2D copy folded (12-27).

## Item handlers named after the wrong item (lane 2, 12-27)

`python3 -I tools/item_handler_names.py [substring]` prints, for each
handler in g_itemClassTable (indexed by the ITEM_ id), the ids and debug
names it serves, its file, and the item models that file loads. Several
units were named by resemblance to another item: MukadeItem.c served the
tarai (now TaraiItem.c), StarItem_Tick serves the rakugaki pen,
BoomerangItem_Tick the pakkun flower, ShellItem the poison and magic
mushrooms, PowItem the nebaneba oil, GabyouItem_Tick the pie,
GabyouItem_Update the blocks, TornadoLaunch_Tick the wanwan; hex suffixes
like `_3B3C` named other ids. Renames go in docs/notes/function_renames.md.
All of these are renamed now (12-27 04:50Z), as are the harisenbon (was
ChainShellPair), the conga (was HornBlastShockwave), the onara and high
beam (BombItem.c) and Item.c's shared GabyouItem_* helpers. A behaviour
word in a name (Boomerang, Shell, Bomb) was the usual cause: check the
model the handler loads before naming an item unit.

## Destructor calls by their C names (lane 3, 12-27)

`Sprite_Destroy(p, 1)` is `Sprite::~Sprite` with the delete flag, so in a
C++ unit it is `delete p;`. The destructor keeps its C symbol, so the unit
also needs `"__dt__6SpriteFv": "Sprite_Destroy"` in its entry of
tools/extab_user_renames.json (edit the file as text), or the link fails
on `Sprite::~Sprite()`. The same goes for `KartDriver_Dtor(p, 1)`
(`__dt__10KartDriverFv`) and `TPLHolder_dtor(p, 1)` (`__dt__9TPLHolderFv`).
Hand-unrolled runs of these calls are one `delete` per member, not a loop:
clFlowFigure, clFlowFigureBT, clFlowKart_Init.c (C++ despite the name),
FlowPanel, clFlowEntryBT, clFlowBtPlease, clEzMenu and three viewers kept
main.dol with `delete` on 12-27. Units compiled as C keep the calls.

## Class methods called by their C link names (lane 2, 12-27)

`python3 -I tools/c_named_methods.py [FILE...]` lists C++ units that call
a class method by the C name the json maps it to
(`CObj_GetEyePosition(cam, &p)` for `cam->GetEyePosition(&p)`). Write
the member call, add the same `"Method__NClassF...": "C_Name"` key to the
unit's own entry (text edit), include the class header if the unit lacks
it, clean build. The 27 camera users in 0x800D0000..0x801D0000 and five
of six Sprite::SetAnimParam users kept main.dol; clFlowGpPlease did not
(marked), and BootDispatcher cannot include Sci2Card.h (memset clash).
On 12-27 05:20Z the tool still listed about 400 calls project-wide, most
of them clFloatCounter::Set / Value (Tween_*), TextManager::SetTexture and
Sci2Card's status getters.

## File-local by-value wrappers (lane 2, 12-27)

`python3 -I tools/byvalue_wrappers.py [FILE...]` (or `--summary`) lists
the `static inline X_ByValue(...) { X(&v ...); } #define X X_ByValue`
triples that units still keep, skipping host-only blocks (`#ifndef
__MWERKS__`, the #else of `#ifdef __MWERKS__`). "header" means
include/game/byvalue/X.h exists: include it instead. ItemObjectManager,
SoundMgr_SE, TaruItem, BiribiriLand, clCGameDK and clCGameMR did so with
the same main.dol; game/byvalue/VfxSlotMgr_Update.h is new (Vec3 is
Vec, so the Vec3 copies fold too). Five more units outside 0x800D0000-
0x801D0000 keep a VfxSlotMgr_Update copy.

## Names from the Ghidra pass (lane 3, 12-27)

`python3 -I tools/ghidra_names.py --game [--range LO-HI]` lists functions
whose name in symbols.txt is still the one tools/ghidra_symbol_dump.json
gave them, so nobody has checked it against the body. Read the body, its
strings and callers: on 12-27 lane 3 found G2D_Begin / G2D_End swapped
(GX_EndDraw / GX_BeginDraw), a "PlaySe" that stops a sound, an item
category lookup named GetCourseSectionType, AI_UseItem that only sets a
target, and item text tables whose _EN / _JP suffixes were the wrong way
round. Names read and kept go in docs/notes/ghidra_names_checked.txt (one
per line; `--checked docs/notes/ghidra_names_checked.txt` skips them).

## Names in comments that no longer exist (lane 2, 12-27)

`python3 -I tools/stale_comment_names.py [FILE...]` lists words in
comments shaped like a function or type name (`Foo_Bar`, `clFoo`) that no
code under src/ or include/ and no symbols.txt entry uses any more:
renamed functions, moved files. Most hits are deliberate history (the
`/* ---- OldUnit.c ---- */` markers of merged units, "split from ..."),
which you leave alone; lines saying was / formerly / renamed are skipped.
In 0x800D0000-0x801D0000 seven were real (a moved file, three renamed
functions, two constructors still called *_Init).

2026-12-27 (lane 1): local names can change MWCC's register allocation.
In clGameBattle::Update the two input locals (declared accel, steer) held
the steering and the accelerator the wrong way round. Swapping the two
names, declarations left in place, changed the code; renaming them to
steering / pedal kept it identical. When a name-only fix of locals moves
registers, try other names before giving up.

An anonymous enum (`enum { STATE_DONE = 9 };`) gets an @N name from MWCC,
so adding one shifts every later @ label of the unit and the extab /
data keys no longer match (main.dol fails until at_label_remap moves
them). Give the enum a name (`enum PageState { ... }`): a named enum
takes no @ number. If a failed build already ran chk.sh's apply, restore
tools/extab_user_renames.json and take the snapshot again on the
unedited file before applying.

2026-12-27 (lane 3): a named enum is not always free either. Five
enumerators added to two named enums in game/GameIds.h shifted the @N data
keys of clFlow.cpp by five (main.dol still matched, data_key_check showed
2 fixable). After adding enum values to a shared header, run
`python3 -I tools/data_key_check.py` and fix with `--write`.

- A byte-offset walker next to a counter (`p = (T *)((char *)base + off); off += sizeof(T)`): when `&base[i]` swaps the counter's or the count's register with the walker's, read the count through an inline accessor (`count = EntryCount(self)`; DisplayContext_Flush, exact, 11 lines without). When the walker is written inside the innermost of nested loops, drop the pointer and write `self->entries[j].x` each time (PathManager_UpdateAll, exact; a named `PathEntry *scan` is 20 lines off). Two walkers in one struct (`dy += 30; byteOffset += sizeof`) were a plain `line * 30` and `texts[line]` (clMnPopup). When the inner loop walks a list found through the outer element, write both loops with an index: with only the outer one indexed, the two walkers swap (CourseEnvironment::UpdateAndCullZones, exact with `&objects[n]`, 23 lines with `++objects`). Still open with the same swap: CoinSystem_Init (36 lines with the loop written in Init), clWCSnow (13 as an inline, 3 in Update), clRBShootingStar (7), FreeBoostChildren (19).

### Three more byte-offset forms written naturally (12-27)

- A table row picked by a global flag and reached several times: read the
  flag once into a local and index the whole table at every use
  (`int round = g_longRoundFlag; g_raceResultRankEntries[round][i].time`).
  A pointer to the row (`e = table[flag]`) or the flag read again at each
  use both changed RaceResult_InsertSortedRank.
- A row used before and after a call: take its address first
  (`entry = &RankLog_titleEntries[title];`), not the table's.
- A range check on `cc` followed by `(cc - 1) * 32`: give `cc - 1` its own
  local (`int row = cc - 1; completed[row][0][index]`), else the -1 is folded
  into the member offset (PlayerData::MarkCourseCompleted).
- The same long expression written out at every use can be the exact form:
  `mv->speedCurve.speedTable[mv->speedCurve.speedClass].pts[i].key` three
  times in one loop, no pointer to the table row (car.cpp).
- A global read into an int local straight into its saved register, or read
  afresh for an int parameter, where an `int` global is folded: the global has
  an enum type (`extern enum CcClass g_ccClass;`, clCSSceneAccolade.cpp,
  clFlowItem.cpp). `long` gives the same code and was the fake. A local that
  then changes registers takes the enum type too (`CcClass cc = g_ccClass;`,
  RoundResult.cpp).
- "The cast changes nothing but the code needs it" usually means a declared
  type is wrong. Found 12-27: `char` against `signed char` (clGame.c cabinet),
  a table declared `const` (clRecDisp.cpp), `bool` members on both sides of a
  copy (PlayerData::camera), a function returning `short` (CourseUiTables.c).
  Change the declaration before trying other wordings.
- An explicit `X_dtor(p, 1)` is `delete p;` with the class declared and
  "__dt__...Fv" named in tools/extab_user_renames.json. With only a forward
  declaration the delete loses its `li r4,1`.
- A run of equal stores (`flags[0] = 1; ... flags[13] = 1;`) can be a loop the
  compiler unrolled: `for (i = 0; i < 14; i++) *flag++ = 1;` is exact where the
  indexed loop is not (PlayerData::Reset, Sci2CardRW.cpp). Loops with a call in
  the body are never unrolled this way.
- The same few lines written out per value (channels, counts) where an inline
  helper "changes the code": pass by reference. An output as `short &value`
  (Sprite.cpp OffsetChannel) or the input as `const unsigned short &count`
  (clCSSceneCardBrowse.cpp SplitDigits3) is exact where by value is not.
- A `goto` out of a loop past a default is an inline that returns
  (Sprite.cpp SetSlotBlend, Item.c Item_HomingSteerAngle). An inline's locals
  lie on the stack in the reverse of the order they had when written in the
  caller: reverse the declarations when only stack offsets differ.
- "The result's register holds the scaled index, the table is added to it": the
  row was never named. Index the table at every use AND drop the locals that
  hold a value used twice in one call (`2.0f * table[i].iconScale` written for
  both scales, clCSSceneCourceAdj.cpp). Either change alone does nothing.
- Vary the inline's boundary together with the indexing: TaPassword.cpp's
  ShufflePacked needed the table indexed at every use, the modulo in the
  caller and an `int` parameter for its `unsigned char` argument, all three.
- A value set in two steps (`k = 0; k += x;`) stands for a copy the compiler
  could not fold. Two ordinary sources of one: a `const int &` parameter bound
  to a value of another type (an enum member: clEFacePoly::DrawPen), and a
  `char` local between a bool and an unsigned char (clWarpAutoRun).
- A flat array of floats indexed by two scaled numbers is a table of
  structs: g_taDemoCameraBookends[204] is TaBookend[17][2].
- A 4x4 copy loop that needed an unsigned index was a call: Matrix4_Multiply
  ends in Matrix4_Copy, inlined.

### A view kept in a register is a nested struct (12-27)

About 30 DrawEffect callbacks kept `&effect->target` (0xCC) in a register and
reached everything from there through a cast to a second struct. The members
from 0xCC to the end are 0x100 bytes, and the kart effect controller's own
state (KartFxState) is also 0x100 bytes there: DrawEffect ends in a work area,
`DrawEffectWork work`, and those callbacks take its address. With the struct
nested, 29 marks went away and every function kept its code, also the ones
that write `effect->work.children[i]` directly. When many functions keep the
address of the same inner member, look for the struct that starts there.
The 2000 accesses were rewritten from clang's "no member named" errors (file,
line and column) with `-ferror-limit=0` through tools/host_check.py.

### Index every loop of the function at once (12-27)

CardSaveData_Parser had four marked byte-pointer loops. Each one written
alone with `dest->winGhost[group][i]` was 17 to 60 lines off, only registers;
all of them together, and the two unmarked pointer walks (the name and the GP
results) as `dest->name[i]` and `kCupResultFields[group]`, gave the exact
code. A walker variable left in one loop shifts the registers of the others.
What also mattered there: outputs passed to a helper by `const u32 &`, and one
local per value in it instead of one reused for two.

clPlaneHitManager's constructor is `faces.push_back(new
SpecialFaceNative(&src->data[i]))` with `src->data` and `src->count` read in
the loop, no locals; clGameTimeAttack reads the ghost frame as
`g_taGhostCursor[g_taGhostFrame].steer`, `.accel`, ... six times, where a
frame pointer gives other registers.

### C-name calls to member calls

A call such as `CObj_SetEyePosition(cam, &v)` usually compiles to the same
bytes as `cam->SetEyePosition(&v)` once the class header is included and the
unit's key in `tools/extab_user_renames.json` maps the mangled name to the C
name. Where the bytes differ, the class declaration is wrong, not the call:
a `clrlwi. r0,r3,24` after the call means the method returns `bool`
(`ItemShowcase::Update`), an `extsh` before it means the parameter is `short`
(`Sprite::SetAnimParam(short, short)`). `delete p` on a class that is only
forward declared drops the `li r4,1`; include its header.

### Remapping a unit's @N keys

`extab_renumber.py` says RISKY when a source change moved MWCC's `@N` numbers
and a data key now points at another object. The numbers are not in main.dol;
only the keys in `tools/extab_user_renames.json` need to follow. From the repo
root: copy the json, run `sh tools/helpers/remap/rawall.sh src/game/X.cpp`,
then `python3 -I tools/helpers/remap/dropdata.py game/X.cpp OLD.json`, which
should print `lost []`. If it lists names, `tools/helpers/remap/datamap.py
src/game/X.cpp OLD.json OLDSRC` puts them back. Rebuild and check main.dol and
`tools/data_key_check.py` (fixable 0).
## A new comment at the top of a file can break a mkgp2-pc patch

Many patches in mkgp2-pc `port/patches/` add `#include "game/types/port_hooks.h"`
with a hunk `@@ -1,3 +1,4 @@`, which only applies at the start of the file.
Before putting a new comment on line 1, dry-run that file's patch
(`patch --dry-run -p1 < build/mkgp2-pc/port/patches/<path>.patch`); if it
fails, put the comment after the first three lines instead (lane 2, 12-27:
clCSScenePlayDemo.cpp, ClStream.cpp).

### Turning a class's C functions into members in one sweep

`X_Foo(X *self, ...)` definitions become `X::Foo(...)`, and all C++ callers
`p->Foo(...)`. clNormal3D (27), ResCtrl (4), InputManager (1) and KartItem.cpp's
KartDriver functions (53), then PathCursor (9), clDrawManager (6) and
clEnemyThink (23), about 2250 calls, all compiled to the same instructions
(12-27). What needed attention:

- Compare the order of the functions as well as their code. Only the link
  shows it: ObjectTree_BlendOrCopy has to stay `extern "C"`, because as a
  member MWCC puts the out-of-line copy of its inline helper right behind it.
- A caller that differs shows a wrong declaration, as with the C prototypes:
  `clEnemyItemDegu::SetItem`'s second parameter is `unsigned char`,
  `IsForwardDotBelowThreshold` returns `unsigned char`, `GetAnimState` returns
  `int`. A method that returns another method's flag without masking it returns
  `bool`, and so does the other one (`HasItem` of clEnemyThink and
  clEnemyItemDegu). clDKRain needed a two-word prototype for SetColorAlphaOnly only
  because its real one was not used.
- `struct Vec` seen first in C++ code is copied as floats, seen first in a C
  region as words (clRBBubble): the class header must not come before the C
  region there.
- The owner header keeps the C prototypes for the C units, also when it is
  read as C++: the port compiles those units as C++.
- A unit without extab entries needs the rename step switched on in
  configure.py (`_inject_jvs_metrics_ctor_bridge`).
- After the sweep MWCC's `@N` numbers have moved in about 90 units: see
  "Remapping a unit's @N keys".

## StrPcb: one body where the unit had four (2026-12-27)

After its functions became members, `~StrPcb` turned out to be
`WaitForState1(); AmUart_Close0();`: the wait loop written out in the
destructor was WaitForState1 inlined into StrPcb_Shutdown. The two inline
copies of `HasError` (one with `(int)` casts, one with `(char)`) went too: the
callers inline the member itself once its body has no casts, because the casts
were what made each copy match only its own callers. When a unit holds several
near copies of one function that differ in casts, drop the casts first and call
the real one.

Two traps of the sweep: a parameter or local with a member's name (`entries`,
`status`, `callback`) silently changes meaning once `self->` is gone, so rename
it first; and a header with `extern "C++"` must not be reached for the first
time inside a namespace (clMiyazaki.cpp's views): MWCC takes it, the host does
not.

Units with their own teSingleton template (car.cpp, RankLog.cpp) define
TESINGLETON_OWN before RankLog.h / TransitionEffect.h, which then only
forward-declare the class.

## A type name out of order can mean two files (12-27, fable thread)

clMnPopup.cpp needed a data_order entry: "clMnTaskManager" stood before its
base's name, with 4 zero bytes in front, and the next unit's .rodata had to
be forced to 4-byte alignment. No arrangement of one file gave that. All
three are the marks of a file boundary at 0x803C2548:

- An 8-aligned string after a gap that 4-byte alignment does not explain is
  the start of a file's .rodata.
- The next unit's section then does not start 8-aligned: its functions belong
  to the same file (here clMnTaskManager and clMnTaskInterface, 6 functions
  in one deferred file, whose tables, records and names then come out in the
  target's order).
- The first half must not keep the type names it also makes. The linker
  drops an unused string only from a unit without a pooled constant section
  (`...rodata.0` in the relocations). In the merged unit three text getters
  used the pool and every other function addressed its strings one by one, so
  those getters and their tables are a file too (clMnPopupText.cpp).

So where a unit mixes pooled and single-string functions, or a `#align4` key
stands in tools/extab_user_renames.json, look for a wrong file boundary
before the source. Left with that key: csSceneCoinMilage, clCGameDemoDK,
clRsContinue, DbgMenu, GameMode_TitleSelect.

## clRsCard.cpp and CardPrintFlow.cpp joined (12-27, fable thread)

clRsContinue.cpp's .rodata and .data started at 4-byte boundaries
(0x803EFE3C, 0x804EEE84): the first name, base list and table there were
clRsCardT1's, whose functions sat in clRsCard.cpp and CardPrintFlow.cpp. The
three open points of the earlier tries go away with two changes:

- `-inline deferred,noauto -sym on` and the functions last address first. The
  type records, base lists and names, written by hand until now, come from
  the compiler, with real `dynamic_cast`s; the page pointers are ordinary
  dynamic initialisers. The hand-written copies were also what made the
  linker keep the weak list functions' extab.
- A deferred file writes one class before it generates any function: the last
  class whose key function it defines. Its names come in front of the
  function strings, everybody else's behind them. The target has only
  "clSceneInterface" there, so the original file ended with one more scene
  class, which the linker dropped with its name. A stand-in for it
  (clDroppedScene, FAKEMATCH) gives the order, and its use of 1.0f gives the
  literal pool's (that replaced the ASSUMED helper ShowFullSize).

The same sign elsewhere: a base class's name alone in front of the function
strings, its derived class's name behind them.

Not solved: clRsCardT1::Finish follows the static initialiser. As an inline of
its header it gets a .text section of its own (-sym on), which comes out in
front of the initialiser; that one joins the section of the function generated
last (a std::vector<KeyGroup> helper here). It stays in clRsContinue.cpp.

How to list such units: every section start in config/GNLJ82/splits.txt that
is not 8-aligned and does not follow an autodata file. That gave
PreloadItemResources.c + PreloadEffectResources.c too (one file since 12-27;
its DATA_ALIGN4_TUS entry in configure.py is gone) and main.cpp (the scene
table, main() and GameMode_TitleSelect.cpp: four files before 12-27). An 8-byte
.sbss slot no file defined, next to such a file, was main.cpp's as well.

### An array walked by an offset that is copied from the index (12-27)

clWCSnow::Update and clRBShootingStar::Update (and, by the look of it,
CoinSystem_Init and CourseEnvironment::Load) walk an array as
`li j,0; mr off,j; ... add p,base,off; ... addi off,off,size; addi j,j,1`.
Only a hand-written offset gives that so far (fakematch). About 17,000 forms
were compiled; what they show about GC/2.6:

- `p = &array[j]` makes the same loop. The compiler's own offset is newer than
  the function's variables and older than the locals of an inlined function,
  and newer variables get the better register. So the loop has to stand in the
  function itself, with p declared before j, to get the image's registers.
- There `j = 0` is folded into the offset (`li off,0`), when j is set by one
  constant only. A j that an earlier loop used too keeps the `mr`, but it then
  counts as a new variable, which swaps it with p.
- Nothing gave both. The best form is one instruction off in both functions;
  accessors, references, templates, nested inlines and other index types all
  fall into the groups above.

## Alignment options removed (2026-12-27, fable thread)

- `.comment` holds the linker's per-symbol attributes (alignment, weak,
  force_active) by symbol index. llvm-objcopy reorders the symbol table when
  a rename changes a binding, so the 8 of a pool double landed on an extab
  entry (csSceneCoinMilage: `@etb_8001B49C`) and the linker padded in front
  of it. `"#align4": "extab:syms"` hid that by hand and
  `"#preserve_comment"` (44 units) avoided it by hand.
  tools/postprocess_extab_user.py now reads the attributes by name before
  objcopy and writes them back after it, for every unit.
- With that, every other pin could go too (18 units in configure.py's
  `*_ALIGN4_TUS` lists, clCGameDemoDK's `.rodata`): since the unit merges
  their sections start 8-aligned, and the DOL is the same without them.
- So older notes here and in docs/notes that ask for one of these options are
  out of date. An own section that starts at 4 mod 8 now means that something
  in front of it belongs to the same file. The only list left is
  src/game/autodata/align4.txt (two data-only units).
- tools/own_pool.py no longer refuses padding inside a pool
  (`OWN_POOL_PADOK` is gone).
- The same day: the `@N -> @etb_/@eti_` keys (8428) went too, the script pairs
  the compiler's exception table symbols with the target's by function name.
  They never changed the DOL; the report's matched data went from 84.47 % to
  82.01 % without any names and to 84.52 % with the automatic ones (the hand
  keys had stale numbers). `global:` had 5 real users left of 541. Notes in
  this file that tell you to renumber extab keys are out of date;
  tools/extab_renumber.py only removes such keys now.
- Then the data keys (`@N -> lbl_...`, 2102): the script pairs a function's or
  table's relocations with the target's at the same offset, repeats that for
  the tables it has just named, and takes section and offset for the rest
  (not in .sdata2, where dropped weak constants shift the offsets). Matched
  data in the report: 85.20 %, no unit lower than with the hand keys.
  clEzMenu.cpp keeps one key because tools/data_order.json names the object.
  Notes in this file about fix_at_keys.py, rekey.py, helpers/remap or
  renumbering keys are history.

## 12-27: a unit reading its own static through an extern name

Before keeping such a trick, compile the plain form and compare with symbol
names normalised: the only difference left may be the symbol name, which the
rename step sets anyway. clWCBlossom's emitter table, TextRenderer_Draw's glyph
table and clEzMenu's two state tables were plain static tables all along.
ModelBank's destroyLog is not: as an external const it moves to .data.
Most `active:` keys were not needed either: 19 of 20 could go with the DOL
unchanged (try each one by itself).
- 2026-12-27 lane 2: when a rebase conflict in tools/extab_user_renames.json
  is settled by taking main's side, the data keys (`@N -> lbl_...`,
  `jumptable_...`) of files you edited keep main's old numbers. main.dol
  still matches, so only `python3 -I tools/data_key_check.py` shows it;
  `--write` fixes the `FIX` lines it prints.

## 12-27: class names in .rodata with no class in the binary

FAllDisp.cpp began with a hand-written block of nine class names. They were
the end of FaceEffect.cpp, the unit before it: clFaceNamidaITask and three
children stand at the top of that source, unused, so the linker dropped their
code, tables and records.
- Why the names stay: a unit whose functions reach .rodata through the pool
  base (`...rodata.0` in the object) keeps all of its .rodata. In a unit
  without a pool the linker drops a name that only a dropped record refers to
  (an object nothing refers to at all stays, for example the format strings of
  a static function the compiler left out). So look for the owner among the
  neighbours with a pool, in front of the names.
- The order of the names gives the source: tables are written last referred
  first, each with its own name and then those of the bases not named yet.
  Searching generated sources (members in the base or in the children, slots
  inline or not, factory function in front or behind) found it in about 6000
  compiles; one form in the first 300 already had 33 of the 36 pairs right.
- A unit deferred with `-inline deferred` puts classes at the top of the
  source behind everything else.

## A base's name ahead of the first helper class: a sibling's weak table was dropped (12-27 20:35Z, fable thread)

- Three probes and one helper in clFlowGpPlease.cpp went at once: the unit
  constructs clSpriteNode, whose virtuals are inline, so it writes a weak
  copy of the table that the linker drops. In a unit that reads neither
  .data nor .rodata through a section base the drop leaves no gap at all:
  table, base list, record and own name go, and only the base's name stays,
  at the place the dropped class had. So "there is no room for a dropped
  table in .data" is not an argument against one.
- When a base class's name stands ahead of the first derived class, or a
  constant stands ahead of its only user, first look for a class the unit
  constructs whose destructor is declared out of line in our header, and
  give it its inline destructor and virtuals.
- clCSSceneAttract.cpp: `delete g_pInputState` through the real class (not
  VObj) gives the place of clMenuInput's weak tables. The callees of a
  function are asked for from the last to the first, so the first statement
  of the constructor comes after the scenes it creates below.

## Constants nobody seems to use can name the inline function they came from (12-27 20:40Z, fable thread)

clCSSceneAttract.cpp had a FAKEMATCH that only placed seven constants (320,
100, 1000, 640, 480, 90, 16) between clCSPartsNamcam2::Draw and Update. What
the seven are was one search away: `python3 -I tools/const_users.py 320,100,...` lists, for every function of the game, the
.sdata2 floats it reads, and look for the function that has them all. Exactly
one did, FlashFadeOverlay_Draw, which clCSPartsNamcam2::Draw calls. So it was
an inline member of a shared header (NamCamCapture::Draw), too big to be
expanded: every unit that calls it writes a weak copy and the linker keeps
the first (CardCreate_Page.cpp's). The same member explains:

- the 36 bytes (0, 0, -300 and two zero vectors) in the .rodata of four units,
  which we had as `sSharedUnusedVecs`: a function's `Vec v = {...}` templates
  are written when the function is read, in every unit that includes the
  header, used or not;
- the angle and its guard at the head of BootDispatcher.cpp's .sbss: a static
  local of an inline function is written in every including unit too, and the
  linker keeps the first unit's. In an inline function CodeWarrior gives a
  float static a guard byte even when its value is a constant;
- the assumed `clFlowNamcam_ResetSprite` (240, 0, 1 between Draw's and
  Update's constants in clFlowNamcam.cpp), gone too.

A callee that stays a call although it is inline has an estimate over 512
(tools/inltrace.py). Here it was 507 without two things that leave no code:
`GXEnd()` after the vertices, and MSL's inline cosf / sinf, whose expansion is
the `(float)cos((float)x)` we had written out.

Where to look next with this: other small vectors or statics that "nothing
reads" at the place of a header (`sUnusedZero` behind the speed curves in
FaceEffect.cpp and clCSSceneAttract.cpp), and pool-order stand-ins. 17 units
have that one zero vector right before or behind the speed curves (the course
games clCGameDK / DN / MR, clRubStar, CoinMilage, TireSprite, clDNFlash and
others), so it is one more inline function with a `Vec v = {0, 0, 0}`; which
one is not known, no unit that expands it was recognised (12-27).

Checked the same way without a match (for each, every function the unit calls
and the constants it reads, in order): clCSPartsTARanking, clDKBirdB,
CourseEnvironment, KartEffectFadeTransit, Terrain, ef_speed, Draw2D, NokoNoko.

clMnYesNoWindow.cpp is one more case of "a one-line Create stays a call when the
constructor has 30 statements or fewer and an estimate over 512" (12-25 section
on `-inline noauto`): its constructor had 44 written out. With the buttons'
place as a member and the two button blocks as a step of the constructor it has
28, and the `auto_inline off` pragma around clMnYesNoWindow_Create went.
`MWCC_TRACE_STMT=<name> python3 -I tools/inltrace.py UNIT AUTO` lists the
statements by source line.
