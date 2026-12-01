# PCBComm_BuildBroadcastSlot (game/PCBCommBroadcast.c, GC/1.3.2): parked at 12 register-only instructions

Thread of 2026-12-01 (unit-claim #6383). Main keeps the 89.29 % setter version;
nothing in the source was changed.

## Best draft

`PCBComm_BuildBroadcastSlot_12insn.patch` (against main 8c52c5b): same length as
the target, everything after `bl GetDisplayBufferIndex` identical (as before),
the first half of the header block identical, 12 of the 105 header instructions
differ, all in the register only. What got it there:

- `flag5` is `unsigned char flag5:1` (the target truncates with `clrlwi`, not `extsb`).
- direct field assignments instead of the inline setters;
- two hoisted named locals: `unsigned char scratch = lbl_806D11A4;` and
  `int scratchNext = lbl_806D11A8;`;
- statement order after the scene store: flag7, raceEnded, card, scratch,
  confirmed, scratchNext, flag0, display, flag2, host, displayLow (all `state`
  statements before `status.display`).
- The union with a word overlay for `scene` has to stay: a single struct cannot
  hold the 8-bit field that straddles bytes 1-2 (MWCC starts a new word).

## What is still different

Target loads `g_raceEnded` (r10), `lbl_806D11A4` (r7) and `lbl_80598A60[0x23]`
(r0) earlier than we do, so their live ranges are longer and they get higher
registers; ours get r3/r3 and the scene word r0 instead of r9. Target register
map: see `TGT` in `scripts/an.py`.

## Tried, no gain (compiler rule in brackets)

- 4950 statement interleavings x hoist sets x int/u8 local type x declaration
  orders (`scripts/sweep10.py` and friends, about 300k real GC/1.3.2 compiles),
  local search and annealing on top: plateau at 12. [pre-RA scheduler picks by
  critical > uncovering > height > opcode rank > source order; named locals
  number low so they colour late]
- GC/1.3 instead of 1.3.2: different, not better.
- Declaring the slot as a 1-byte object to force whole-object aliasing:
  wrong code (cross-byte forwarding).
- Hypothesis "the header byte stores are serialized in one chain" (would raise
  the heights of the early loads): tested with a what-if hook in the native
  mweppc trace build, `mweppc_whatif_chain.patch` (`MWCC_WHATIF_CHAIN=1` chains
  all stores with the same base register, `=2` only displacements 2 and 3).
  With the hook off the native 2.6 build reproduces the real 1.3.2 output for
  the best draft, so the experiment is faithful here. Result over 5280 variants
  (`scripts/wsweep.py`): best 25 differing instructions, worse than 12.
  The hypothesis is refuted; extra store-to-store edges are not the mechanism.

## Second round, same day (helper inlines, regalloc_patterns 105/106 style)

Correction to the above: "12" is the count of header instructions that have no
exact twin in the target (multiset). Line by line the draft still differs in
order too (about 60 diff lines): the target issues the loads of `lbl_806D11A4`,
`g_raceEnded` and `lbl_80598A60[0x23]` several slots earlier.

- `scripts/hs.py`: random local search (4 workers, 25 min, real GC/1.3.2) over
  up to two helper inlines taking the slot by pointer or reference; each value
  is a parameter (u8 or int), a local of the helper, a local of the function or
  read in place; parameter order, local declaration order, statement order in
  and around the helpers all mutate. Best: 12, same as without helpers.
- `scripts/hs2.py`: the same plus function locals declared in the middle of the
  block (C++ style, any distance ahead of their use), 20 min. Best: 12.
- Reading the values before the `card`/`confirmed` code is not possible: the
  target loads them inside the header block, after `g_confirmFlag`.

So helper-inline locals and early reads do not give the target schedule.

## Scripts

`scripts/` are the scratch tools as they were (paths point at `/tmp/w`, edit
before use): `gen.py` compiles a variant with the real compiler and scores it
(`score2` = multiset of exact instructions in the header block), `an.py`
scores a native trace against the target colouring, `nat.py`/`wsweep.py` drive
the what-if build.
