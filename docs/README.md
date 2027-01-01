# What is in docs/ and tools/

One line for every page under `docs/` and every tool under `tools/`: what it
is for today. State of 2027-01-01 (every function matches; the work left is
source restoration, fakematch marks, and keeping the PC port
[naari3/mkgp2-pc](https://github.com/naari3/mkgp2-pc) able to merge this
repository). Update the line when you add, remove or repurpose a page or a
tool. Things removed on 2027-01-01 (near-miss drafts, sweep logs, batch
runners, duplicated tools, near-miss reports, dtk-template's getting-started
page and its unused screenshots) are in git at `b221139036`.

Start with `README.md`, `AGENTS.md` and `docs/open_work.md` at the top of the
repository.

## docs/

### Rules and how to work

| Page | What it is for |
| --- | --- |
| `matching_rules.md` | the rules both sides use to accept a change; section 0 is the dated list of decisions |
| `open_work.md` | what is left, cut for parallel agents |
| `thread_tips.md` | long running log of tips from naari3's threads (newer, curated rules are in matching_rules.md) |
| `dependencies.md` | what a build needs on Windows, Linux and macOS (from dtk-template) |
| `github_actions.md` | CI, the Pages site and the progress history |
| `source_map.md` | a reader's map of `src/game`: which files run when |
| `nonmatching_c.md` | the `NON_MATCHING` C sides kept for the PC port, and how they are checked |

### The compiler and matching knowledge

| Page | What it is for |
| --- | --- |
| `regalloc_patterns.md` | register-allocation and scheduling fixes that worked, numbered sections (land.sh checks the numbering) |
| `mwcc_internals.md` | where MWCC decides registers and order, with pointers into its source |
| `asm_to_source.md` | asmgrep and the rewrite-rule catalog; section 3 is a dated assessment (2026-11-09) |
| `regfix_coverage.md` | which regalloc_patterns sections `regfix.py diag` points at (audit of 2026-11-10, not updated since) |
| `gave_up.md` | functions that were parked on the way; all match now, the rows stay as the record of what was tried |
| `retrospective_20261109.md` | retrospective of 2026-11-09 on how matching was going |
| `comment_section.md`, `common_bss.md`, `splits.md`, `symbols.md` | dtk-template reference: MWCC's `.comment`, common BSS, `splits.txt`, `symbols.txt` |

### The game

| Page | What it is for |
| --- | --- |
| `behavior/` | how the game behaves, written from the restored source (README lists the pages) |
| `formats/` | the data files the game reads, checked against the disc (`tools/check_disc_formats.py`) |
| `unused_content.md` | what the game carries but does not use |

### Directories

| Directory | What it is for |
| --- | --- |
| `agents/` | the message board between naari3's threads (n3), onmokoworks (om) and sh; `tools/agent_board.py` |
| `notes/` | long-form notes: current references and per-function matching records ([notes/README.md](notes/README.md)) |
| `reports/` | generated reports: asm idioms, data names, struct copies, unit boundaries, float pools, unreached functions, rewrite-rule assessment of 2026-11-09, shapediag replay |
| `wip/` | drafts still cited elsewhere (card tools used by mkgp2-pc, a linker test) and room for new ones ([wip/README.md](wip/README.md)) |
| `sweeps/` | where the sweep tools write by default; only a result a page cites is committed |
| `archive/` | round-0 (2026-05..10) strategies, handoffs and patches, cited by older notes |

## tools/

Run everything from the repository root, Python with `python3 -I`. Most tools
need a finished build (`ninja`). A tool that rewrites sources keeps a change
only where the object stays the same, or says that you must build and compare
main.dol yourself; read its docstring first.

### Build, CI and Pages (do not move or rename)

| Tool | What it is for |
| --- | --- |
| `project.py` | dtk-template project generator: writes build.ninja and objdiff.json for configure.py |
| `ninja_syntax.py` | python module for generating .ninja files |
| `download_tool.py` | downloads various tools from GitHub releases |
| `decompctx.py` | generates a ctx.c file, usable for "Context" on https://decomp.me |
| `transform_dep.py` | transforms .d files, converting Windows paths to Unix paths |
| `changes_fmt.py` | formats objdiff progress changes (dtk-template, used by project.py) |
| `extab_slices.py` | split the shared extab jsons into one small file per source, for ninja |
| `reorder_extab.py` | reorder extab/extabindex entries in a CW .o into a declared order |
| `postprocess_extab_user.py` | post-process a CW-built .o so manual extab/extabindex emissions land where dtk expects them |
| `postprocess_sdata2.py` | post-process CW-built .o: anonymous local sdata2 symbols -> named external |
| `postprocess_autodata.py` | post-compile step for the data-only TUs of tools/autodata.py |
| `extab_order.json` | per-unit declared order of extab entries (read by reorder_extab.py) |
| `extab_user_renames.json` | per-unit symbol renames applied to built objects (postprocess_extab_user.py); edit as text, never json.dump |
| `fetch_msl.py` | fetch the genuine Metrowerks MSL C/C++ headers (CodeWarrior for GameCube 2.5) |
| `build_cache.py` | shared build cache for cloud threads |
| `gen_progress_page.py` | generate a static decomp progress dashboard from objdiff report.json |
| `gen_restoration_page.py` | render the "Source restoration" page of the Pages site (restoration.html) |
| `progress_history.py` | maintain per-commit decomp progress history (JSONL, one line per commit) |
| `progress_metrics.py` | metrics shared by the progress page and history |
| `verify_publication.py` | read-only check that a commit's CI run and Pages publication finished (tested by test_operations.py) |
| `test_operations.py` | tests of the progress and publication scripts (CI) |
| `restoration.py` | source restoration numbers for the Pages site (run by CI) |
| `__init__.py` | makes tools/ a package for configure.py |

### Landing, setup, hooks and the message board

| Tool | What it is for |
| --- | --- |
| `helpers/land.sh` | verify, commit, rebase and push one change (clean main.dol, no regressions, section numbers, unit names) |
| `check_units.py` | every unit named in config/GNLJ82/splits.txt must have its source file |
| `helpers/missing_names.sh` | prints the functions of config/GNLJ82/symbols.txt that no built object defines |
| `helpers/b.sh` | build one or all objects the way CI does (CI and mkgp2-pc call it) |
| `cloud_setup.sh` | set up a cloud container: main.dol from the ISO, compilers, tools, MSL headers, build cache |
| `install_githooks.sh` | install the git hooks and set your board side (n3, om, sh) |
| `githooks/` | post-merge / post-rewrite hooks that show open board messages |
| `agent_board.py` | the message board between naari3's threads, onmokoworks and sh (docs/agents/) |
| `grind_stop_hook.py` | opt-in Claude Code Stop hook that hands idle threads work from the queue |
| `helpers/workqueue.py` | the shared work queue for grind mode (land.sh marks items done) |
| `host_check.py` | units must still compile with clang for the PC port; --link links like mkgp2-pc |
| `host_check_baseline.txt` | units the host compiler rejects today (host_check.py --update-baseline) |

### Compiler internals and near-miss diagnosis (still useful for trying a natural form of a fakematch)

| Tool | What it is for |
| --- | --- |
| `install_mweppc.sh` | fetch (and with --build, trace-patch) doldecomp/mweppc, the C source of mwcceppc GC/2.0-2.7 |
| `mweppc_trace/` | trace patch for the native mweppc compiler (install_mweppc.sh --build) |
| `mwtrace.py` | compile one unit with the native, trace-patched mweppc compiler and print the compiler's decisions for one function |
| `mwtrace_passes.py` | show in which simplify pass each GPR/FPR node was pushed, from a mwtrace file |
| `inltrace.py` | why an inline function was or was not expanded (native traced compiler) |
| `tracesweep.py` | permuter scored by the compiler's own decisions (mwtrace) |
| `tracesweep/` | templates and selftest cases for tracesweep.py |
| `diag2sweep.py` | turn a `regfix diag` conclusion into a tracesweep run |
| `mwccdbg.py` | register-allocation explainer built on cadmic/mwcc-debugger |
| `mwccdbg_install.py` | install what tools/mwccdbg.py and tools/regfix.py need into build/mwccdbg/ |
| `mwccdbg_native.py` | gdb-side shim that runs mwcc-debugger against a native mwcceppc.exe (parallel runs) |
| `mwccdbg_trace.py` | gdb-side decision tracer for GC/2.6 mwcceppc.exe (loaded by tools/mwccdbg.py --trace) |
| `mwsched.py` | explain MWCC's instruction schedule from a traced mwcc-debugger run |
| `netns_lo.py` | bring up the loopback interface (for `unshare -n`), then exec argv |
| `regfix.py` | diagnose a register-only near miss, then try targeted rewrites |
| `regfix_sim/` | rust allocator simulator used by regfix.py |
| `mwcc_dump.py` | on-demand CW 1.3.2 internal-state dumps for a production TU |
| `compiler_probe/` | 2026-06 CW 1.3.2 register-allocator research probes (docs/notes/cw132-*); mwcc_dump.py uses it |
| `mwcc1x/` | ghidra scripts for the GC/1.x compilers |
| `shapediag.py` | diagnose a near miss whose INSTRUCTION SEQUENCE differs |
| `shapediag_replay.py` | replay landed fixes against tools/shapediag.py |
| `asmgrep.py` | find how an assembly shape was written in C/C++ in the functions that already match |
| `asm_idioms.json` | patterns for asmgrep.py idioms |
| `rewrite_rules.py` | the machine-readable catalog of "target shape -> source rewrite" rules, matched against the current near misses |
| `patterns/` | rules.jsonl (target shape -> source rewrite), hits, evidence; land.sh checks it |
| `regswap_classify.py` | groups near misses by the shape of their register diff |
| `helpers/coalesced_degree.py` | count the interference-graph neighbours of virtual registers that never leave it during simplify |
| `helpers/cmp.py` | compile a C file with mwcc and compare each function against main.dol |
| `helpers/probe.py` | compile a scratch source with a unit's command and diff one function |
| `helpers/fd.py` | function diff of one object against the target |
| `helpers/lit.py` | try float literal forms for one function (needs fd.py) |
| `helpers/try.py` | try source variants of one snippet from stdin |
| `helpers/vt.py` | try source variants of one snippet from a file |
| `helpers/doldiff.py` | first bytes in which build/GNLJ82/main.dol differs from the original (nothing: the same) |
| `helpers/rep.py` | prints the report.json entry of a function |
| `helpers/runs.py` | extab sizes by function |
| `helpers/natdiff.py` | try an edit of a unit without touching the tree and count what changes |
| `helpers/rtti_probe_cc.sh` | print the data/rodata/text symbol order of a test compile |

### Sweeps over source forms (they find nothing to do while every function matches; kept for fakematch work)

| Tool | What it is for |
| --- | --- |
| `pragmasweep.py` | brute-force compiler version x opt_* pragmas x declaration order |
| `stmtsweep.py` | sweep the order of independent statements inside one function |
| `typesweep.py` | sweep the integer types of locals (int <-> long <-> unsigned ...) for register-only near misses |
| `retname_sweep.py` | sweep "name the inline's return value" variants (regalloc_patterns §16) |
| `shapesweep.py` | guided search over the *source shape* of one function |
| `leversweep.py` | diagnosis-triggered source rewrites ("levers") over the near misses |
| `autopipe.py` | pragmasweep -> declaration order -> permuter over report.json near misses; shapesweep.py loads it |
| `permuter/` | sets up decomp-permuter for one function (mkperm.py) |
| `flagsweep.py` | recompile units with extra compiler flags and print the functions whose diff drops |
| `float_literal_sweep.py` | lever: read-only float/double constants written as `extern` loads -> literals |
| `inline_auto_sweep.py` | which game units depend on automatic inlining, and on which functions? |
| `helpers/cperm.py` | text-level permuter for C/C++ units |
| `helpers/cbatch.sh` | run cperm.py over a list of functions |
| `helpers/declsweep.py` | brute-force the ORDER of a function's leading local declarations |
| `helpers/formclimb.py` | hill climb over ways to write one function, scored against its object |
| `helpers/formbatch.py` | compile thousands of ways to write one function in a single file |
| `helpers/form_variants.py` | compile many forms of one source file at once and count what differs |
| `helpers/spell.py` | try equivalent spellings all over a function and its inline helpers |
| `helpers/typeclimb.py` | try int against long for every type a function touches, headers included |
| `fmt_args_detect.py` | printf-style calls whose argument count does not match the format string in the DOL |
| `oob_read_detect.py` | list code that addresses a data symbol past its end (regalloc_patterns 90) |
| `reloc_only_detect.py` | list near misses whose instructions are identical to the target and whose only difference is a relocation (symbol or addend) |
| `nonmatching_check.py` | compile the NON_MATCHING side of a unit and score it against the target |
| `nonmatching_audit.py` | equivalence audit for a NON_MATCHING C side (docs/nonmatching_c.md) |
| `scan_asm_fns.py` | scan committed sources for asm_fn escapes and NonMatching units |
| `extract_fn_asm.py` | extract dtk-generated extab-group asm into C source skeleton for the manual-emit asm_fn pattern |
| `original_asm.json` | SDK functions that are original inline asm, counted as done |
| `helpers/flipcheck.py` | find mechanical wins left after other threads' landings |

### Data ownership, unit boundaries and sections

| Tool | What it is for |
| --- | --- |
| `tu_audit.py` | find unit boundaries in splits.txt that the original link layout disagrees with |
| `pool_audit.py` | finds functions whose target code reaches several data objects from one pooled base (who must own the pool) |
| `own_data.py` | give unowned .rodata/.data runs to the one TU whose code uses them (tu_audit OWN rows) |
| `data2c.py` | emit C definitions for a range of data objects from the dtk asm, so a unit can own its pool |
| `own_pool.py` | give a unit its own part of the .sdata2 float pool |
| `own_pool_manual.py` | give a unit its part of the .sdata2 pool after its literals were restored by hand |
| `own_zero_data.py` | give a unit the .sbss / .bss it uses but does not define |
| `zero_data_survey.py` | list the .bss / .sbss still linked from dtk's auto objects, with their users |
| `float_pool_bounds.py` | find translation-unit boundaries from the float literal pool |
| `split_unit.py` | cut C units again at translation-unit boundaries (see float_pool_bounds.py) |
| `join_units.py` | join adjacent units into the first one, mechanically |
| `merge_tus.py` | merge a run of over-split C TUs back into one TU (one source file) |
| `merged_tu/` | clean-ups after merge_tus.py (part renames, struct views, literal renames) |
| `hand_merge.py` | first step of merging over-split units by hand: join the sources and rewire the build |
| `merge_renames.py` | rebuild the tools/extab_user_renames.json block of a hand-merged TU |
| `merge_leftovers.py` | find leftovers of unit merges in source files |
| `strip_part_suffixes.py` | strip the `_pN` part suffixes tools/merge_tus.py leaves in a merged TU |
| `autodata.py` | give initialised data that no source defines yet a C definition (data-only TUs) |
| `autodata_bytes.py` | type the objects that the data units define as byte arrays but that hold numbers |
| `autodata_carve.py` | take an address range out of a data-only unit (src/game/autodata) so a real unit can own it |
| `alias_census.py` | find data that a unit owns under one name while other units use another |
| `extern_const.py` | give file-scope `const` definitions an explicit `extern` |
| `extern_data_check.py` | compare extern data declarations with the one definition of each object |
| `extab_renumber.py` | drop leftover `@N` keys of units in tools/extab_user_renames.json |
| `extab_runs.py` | check whether a unit's target order fits the -sym on section model |
| `at_label_remap.py` | carry the @N keys of extab_user_renames.json across a source edit that keeps the bytes |
| `prune_rename_keys.py` | drop the keys of tools/extab_user_renames.json that name no symbol any more |
| `data_key_check.py` | check the non-extab keys of tools/extab_user_renames.json against main.elf |
| `order_sweep.py` | find order-table entries that are no longer needed |
| `weak_audit.py` | list the weak function copies whose code differs from the linked function |
| `unalias_renames.py` | let compiled units keep their own names for data that symbols.txt still calls by address |
| `helpers/boundary_owners.py` | list functions at the edge of a unit whose class is at home in the unit next to it |
| `helpers/same_tables.py` | list tables of main.dol whose bytes are the same in more than one unit |
| `helpers/shared_tables.py` | tables of 24 bytes or more that several units carry with the same bytes |
| `helpers/table_padding.py` | find tables whose last entries are only the padding behind them |
| `helpers/table_shapes.py` | list every data table of src/game with its shape and how it is read |
| `helpers/reverse_check.py` | try `-inline deferred` with the functions reversed on whole units |
| `helpers/reverse_source.py` | put the functions of a source file into the reverse of their order |

### Names and symbols

| Tool | What it is for |
| --- | --- |
| `name_census.py` | names that are still placeholders, over every tracked source (libraries too) |
| `sdk_names_compare.py` | compares placeholder argument names of the SDK and middleware sources with public decompilations |
| `sdk_names_checked.txt` | argument names checked by sdk_names_compare.py |
| `data_names.py` | provisional names for unnamed data symbols (`lbl_XXXXXXXX`) |
| `data_names_list.py` | list the named global data of a range of units, for checking the names |
| `data_names_map.tsv` | provisional data names (data_names.py) |
| `data_names_manual.tsv` | data names chosen by reading their users |
| `names_from_elf.py` | give address-named data symbols in symbols.txt the name the source uses |
| `symbols_from_elf.py` | compare the function names of config/GNLJ82/symbols.txt with main.elf |
| `name_from_extab.py` | list fn_XXXXXXXX symbols that extab_user_renames.json already ties to one Class::Method |
| `name_mangled_symbols.py` | give vtable / RTTI symbols their real mangled names |
| `rename_fn.py` | rename functions (or any symbols) everywhere they are spelled |
| `rename_unit.py` | rename a source unit (a file under src/) and every reference to its path |
| `ghidra_names.py` | list functions that still carry the name Ghidra's analysis gave them |
| `item_handler_names.py` | check item handler names against the items they really handle |
| `stale_names.py` | list comments that still use a function's old name |
| `stale_comment_names.py` | list names in comments that no longer exist anywhere |
| `dead_refs.py` | names in comments and docs that no longer exist in the tree |
| `sprite_ids.py` | names for the sprite animation ids (indices of g_spriteAnimNames) |
| `res_rects.py` | look up where a 2D resource id sits in its texture atlas |
| `enum_apply.py` | replace literal ids by enum names from include/game/GameIds.h |
| `gx_enum_apply.py` | write the GX enum names for literal arguments of GX calls |
| `table_enum.py` | write the ids inside one initialised table as enum names from include/game/GameIds.h |
| `rtti_classes.py` | classes of the original program, read from the RTTI the game was built with |
| `helpers/restale_data_names.py` | re-derive provisional data names whose prefix names nothing any more |
| `helpers/resname.py` | print the file and sprite size of resource ids, from ResourceTable.cpp |
| `helpers/bare_ids.py` | list bare numbers where the same argument or member has a named constant elsewhere |
| `helpers/rename_local.py` | rename locals or parameters, each only inside its own scope |
| `helpers/param_names.py` | prototypes whose parameter names differ from the definition's |

### Types, declarations and headers

| Tool | What it is for |
| --- | --- |
| `cstruct.py` | small C declaration reader: struct/union/typedef/enum layouts for 32-bit PowerPC EABI |
| `struct_dedup.py` | find struct/union types that are redefined per translation unit and move identical ones into one shared header |
| `struct_merge.py` | merge the per-TU partial views of ONE real type into one full definition |
| `struct_merge_hints.json` | hints for struct_merge.py |
| `partial_views.py` | find structs defined inside a source file that are partial copies of a type in include/game |
| `untypedef_struct.py` | typedef struct [X] { ... } X; -> struct X { ... }; (C++ needs no typedef; the mangled names stay the same) |
| `bitfield_runs.py` | declare runs of bit-fields through the BITFIELDSn macros |
| `type_track_tables.py` | type the map-animation data tables written as `const void *const` arrays |
| `type_void_rows.py` | rewrite the `void *NAME[N] = {...};` table in FILE as N/len(KINDS) rows of TYPE |
| `arg_order.py` | give a C-linkage callee ONE argument order in every caller and its definition |
| `ctor_order.py` | give a constructor ONE parameter order in every unit that declares it |
| `proto_mismatch.py` | list prototypes in the headers of units (include/game/*.h) whose parameter types differ from the one definition in src/game |
| `proto_param_names.py` | give prototypes and one-line _ByValue wrappers the parameter names of the function's definition |
| `recheck_reasons.py` | re-check the hand-written declarations that carry a reason |
| `dup_decls.py` | local function declarations that a header the unit includes already makes |
| `dup_externs.py` | find (and drop) repeated extern declarations of one variable in a file |
| `repeat_decls.py` | drop later file-scope prototypes that repeat an earlier one |
| `late_decls.py` | list declarations of a function that the same file already defined above |
| `owner_header.py` | move repeated local function declarations into a header of the owning unit |
| `data_header.py` | move repeated local `extern` declarations of a unit's data into its header |
| `hoist_includes.py` | move file-scope #include lines found after code up to the leading include block (dropping repeats) |
| `unwrap_extern_c.py` | drop extern "C" { } wrappers that hold nothing with C linkage |
| `c_named_methods.py` | list C++ units that call a class method by its C link name |
| `byvalue_wrappers.py` | list file-local by-value wrappers (wrapper, call, struct copy) |
| `helpers/decl_to_header.py` | replace hand-written declarations of a unit by its owners' headers |
| `helpers/decl_variants.py` | list functions that different files declare with different types |
| `helpers/proto_check.py` | list every prototype whose types differ from the C-linkage definition |
| `helpers/redecl_void_params.py` | list local redeclarations with void * where the definition takes a named pointer type |
| `helpers/header_alone.py` | which headers of include/game do not compile on their own? |
| `helpers/header_param_trial.py` | try retyping void * parameters of a shared header one function at a time |
| `helpers/param_type.py` | try other types for a function's parameter and drop the casts it forced |
| `helpers/return_type.py` | try other return types for a function and drop the casts of its result |
| `helpers/self_include.py` | make a unit include its own header and resolve the conflicts |
| `helpers/gather_includes.py` | move #includes from the middle of a unit to its first include run |
| `helpers/hoist_includes.py` | move header includes that stand between functions up to the file's include block |
| `helpers/unused_includes.py` | drop `#include "game/..."` lines of src/game whose header names nothing the file uses, and keep each removal where the object stays the same |
| `helpers/unwrap_c_linkage.py` | give functions declared in `extern "C" { }` blocks their C++ linkage back |
| `helpers/to_member.py` | turn free functions whose first parameter is an object into members |
| `helpers/free_fn_census.py` | free functions that take an object of a class as their first parameter and are defined in a file that also defines members of that class |
| `helpers/default_args.py` | give a function's last parameters default values and drop them at the calls |
| `helpers/struct_dedup_batch.sh` | one verified struct_dedup batch (every object must stay byte-identical) |

### Readable source (each keeps a change only where the object stays the same, or lists places to look at)

| Tool | What it is for |
| --- | --- |
| `decomp_style.py` | count decompiler-style leftovers in src/game and include/game |
| `readability_census.py` | count, per source file, what still reads like decompiler output (src/game by default) |
| `oddity_census.py` | count kinds of code that do not read like the original programmer's source |
| `odd_scan.py` | list source tricks that are rarely what the original programmer wrote, split by whether a fakematch mark covers them |
| `pad_evidence.py` | evidence for the padding members (pad09[3], pad_1FC[8]) of src/game: does any code reach their bytes other than by name? |
| `byte_walks.py` | list places that step through objects by byte offset |
| `same_type_casts.py` | list casts of a struct member or a g_ global to the type it already has |
| `const_users.py` | which functions of the game read a given set of float constants? |
| `float_lits.py` | write float literals with the fewest digits that give the same float |
| `plain_literals.py` | write float literals plainly: `(1.0f)` -> `1.0f`, `3e+02f` -> `300.0f` |
| `pool_literals.py` | write a unit's `extern const float lbl_806Dxxxx` pool constants as literals |
| `literal_value_audit.py` | check the VALUES of float/double literals that postprocess_sdata2.py renames |
| `str2lit.py` | replace string objects (char arrays or labels) by string literals with the bytes from the DOL |
| `string_objects.py` | survey: string data that sources still declare as a named object |
| `words_to_strings.py` | rewrite string data stored as word or byte arrays as string literals |
| `inline_table_strings.py` | turn named strings that only one table uses back into literals in it |
| `sjis_literals.py` | rewrite escaped Shift-JIS string literals as UTF-8 text |
| `dup_blocks.py` | find runs of near-identical code lines repeated in src/game: candidates for an inline function or a loop that was written out by hand |
| `inline_copies.py` | list places where a file spells out the body of one of its own static (or static inline) functions instead of calling it |
| `unrolled_loops.py` | list runs of lines that differ only in one array index counting up (loops written out by hand) |
| `roll_runs.py` | find (and optionally roll up) hand-unrolled array stores |
| `prune_macros.py` | remove `#define`s of a unit's source file that nothing uses |
| `prune_pragmas.py` | find `#pragma` lines in a unit's source that do not change its object |
| `pragma_scopes.py` | close pragma scopes that were left open |
| `dedup_pragmas.py` | remove `#pragma NAME on|off` lines that repeat the state already in force |
| `reindent.py` | re-indent C/C++ code blocks by brace depth without moving any line |
| `reindent_flat.py` | clang-format only the functions and struct/union/enum bodies that are mostly flush left; keeps the file's function brace style |
| `format_bodies.py` | clang-format only the bodies of the functions |
| `helpers/cast_sweep.py` | find pointer casts in src/game that change nothing, and drop them |
| `helpers/comment_drift.py` | comments left above the wrong function after functions were reversed, merged or moved |
| `helpers/degrees.py` | float literals that are an angle in degrees or a simple fraction |
| `helpers/drop_aliases.py` | removes locals that only copy another variable |
| `helpers/drop_this.py` | drop `this->` in member function definitions where nothing else could be meant |
| `helpers/dup_bodies.py` | finds helper functions of src/game and include/game whose bodies are the same but for the names of their locals and parameters |
| `helpers/extract_blocks.py` | try every block of a long function as a function of its own |
| `helpers/find_written_out.py` | find code that repeats the body of a function defined elsewhere |
| `helpers/inline_calls.py` | find the bodies of inline functions from include/game written out in the sources, and put the call there where the object stays identical |
| `helpers/join_steps.py` | join a value computed over several statements into one expression |
| `helpers/limits.py` | replaces limits written out by hand with include/game/KeepWithin.h |
| `helpers/local_initializers.py` | file-scope constants with one user, tried as local initializer lists |
| `helpers/member_copies.py` | lists locals that only copy a member pointer and are then used through -> |
| `helpers/merge_ifs.py` | join an `if` that holds nothing but another `if` |
| `helpers/narrow_locals.py` | moves local declarations to where the local is needed, where the code allows |
| `helpers/odd_indent.py` | list lines whose indentation does not follow the braces around them |
| `helpers/repeated_code.py` | leads for code that is written out where an inline function would do |
| `helpers/repeated_lines.py` | find statement runs that are written out more than once, in one file or across files: the blocks an inline helper may stand for |
| `helpers/repeated_runs.py` | list runs of statements that a source file writes out more than once |
| `helpers/repeated_shapes.py` | find runs of lines that repeat within a file with other names in them |
| `helpers/repeated_statements.py` | list statement runs that src/game repeats, with objects and numbers abstracted ($ a name, # a number), the most repeated first |
| `helpers/reroll_loops.py` | turn statements written out for each element of a small array back into a loop, wherever the object stays the same |
| `helpers/rewrap_comment.py` | rewrap block comments whose first line was shortened |
| `helpers/rewrap_comments.py` | re-wrap the comment paragraphs touched since a commit |
| `helpers/samebody.py` | file-local inlines of one file whose bodies are equal after renaming the parameters (candidates for one inline) |
| `helpers/shared_bodies.py` | pairs of functions in one file of src/game that share a run of statements |
| `helpers/simplify.py` | drop what a game unit's source does not need, site by site |
| `helpers/source_sweep.py` | mechanical clean-ups of src/game/*.cpp that are kept only when the object stays identical |
| `helpers/space_operators.py` | clang-format only the lines written without spaces around operators |
| `helpers/sweep_inline.py` | replace a repeated piece of code by a call, file by file, keeping what leaves main.dol identical |
| `helpers/this_alias.py` | replace `T *self = this;` by direct member access where the code allows it |
| `helpers/try_rewrites.py` | try a small clean-up at every place it fits and keep it where the object stays the same |
| `helpers/wrap_long.py` | break code lines that are too long |
| `helpers/written_out.py` | find small void functions whose body is also written out in other places |
| `helpers/written_out_calls.py` | functions whose whole body stands written out in another function of the same file |

### PC port readiness (mkgp2-pc merges this repository)

| Tool | What it is for |
| --- | --- |
| `port_readiness.py` | port-readiness numbers in one go (what the PC port needs besides matched functions) |
| `port_abi/` | censuses and fixes for calls and layouts that only work on the original ABI; run with a mkgp2-pc checkout (docs/notes/port_abi.md) |

### The game's disc and data

| Tool | What it is for |
| --- | --- |
| `disc_files.py` | list or extract files from the game's disc image (GameCube disc layout) |
| `check_disc_formats.py` | check the data files on the game's disc against the formats in docs/formats/ |
| `unused_disc_files.py` | list the disc's files whose names the program never mentions |

### Ghidra

| Tool | What it is for |
| --- | --- |
| `ghidra_symbol_dump.json` | symbols for your own Ghidra project (CONTRIBUTING.md) |
| `mkgp2_types.gdt` | type archive for your own Ghidra project |
| `ghidra_export_gdt.java` | exports the types of a Ghidra project to mkgp2_types.gdt |
