# card-force-backup-unlock

Source: Codex worker c17_u18_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

c17_u18: card_force_backup_now 80098E50/904B remains singleton NonMatching. Canonical CardLoadShadowPrivate.h plus synthesized C++ player assignment and inline_max_size(1000) emits byte-identical original 824B text/8B EH/12B index, replacing the long scalar draft. Direct objdiff baseline/end57.123894 (assignment report57.76); extab100/index91.66667. Target retains backup r31 across __copy79/69, spills full head+58..A4, frameB0; source rematerializes backup and splits at+78, frame80. CapturePlayer inline owner helper is invariant. Nested four-byte unlockIdx type from CardSetupFlowResult slightly regresses57.079647 and was reverted. Three approaches exhausted; no split possible, no flag flip, no native gain, no full-link request. Original-vs-compact all owned sections100; fallback main.elf edge verified.

## c19_u188_20261107
Source: Codex worker c19_u188_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 1 fn / 1012 B.

c19_u188 unlock: CardSavedata_LoadShadow_TriggerUnused800930B4/1012B reaches100% native. Old global-member assignment93.972336/1020B; player-subobject pointer source=&lbl_80598A60.player gives98.35968/1012B and stable r31 (unlike prior backup-owner pointer). On that base, named4B unlockIdx object resolves tail r16/r17 =>99.011856. Explicit destination pointer and reference inline copy invariant. First12B as three-word PlayerName subobject resolves head destination/word0 r28/r27 =>100. PCBCommBroadcast observes same name as unsigned short[6]. New TU-private header, canonical shared snapshot untouched. EH8/index12 all100; existing split unchanged; Matching source input, final ELF800930B4/1012, full coordinator DOL SHA1ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65. +1 native/1012B. Type composition, not blind register permutation.

## Write and print state machines (2026-12-02)

Both write machines keep the backup base across the receipt counter update
at +0x26C, the publish call, and the snapshot. In the guarded capture path
the compiler also retains the player base used to update the inventory.
A restricted input for the first 0x40 bytes of statistics gives the four
spills through player offset 0x64. Extending that input through 0x44 adds
a spill of the word at 0x68. The two following statistics ranges and the
inventory use ordinary member assignment. The independent 904-byte
`card_force_backup_now` still matches with the same member boundaries.

The print header is a C++ bool. An unsigned-byte parameter exchanges the
registers holding the header and the mode around the service-latch call.
Putting the three reply bytes in the inline that reads printer status
gives that read stack slots 0xB through 0xD, between the two error reads.
