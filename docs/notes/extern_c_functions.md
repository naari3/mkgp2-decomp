---
name: extern_c_functions
description: Which functions defined in C++ files keep C linkage, and why (2026-12-29 sweep)
---
# Functions defined `extern "C"` in C++ files

On 2026-12-29 the 483 functions that a C++ file defined with an
`extern "C"` prefix were sorted by who uses them (lane 3). 475 are
ordinary C++ functions now: the prefix went, their declarations left the
`extern "C" { }` blocks they stood in, and symbols.txt names them by their
mangled names (the parameter types are in the name: a change of a parameter
type renames the symbol). The rest keep C linkage:

- Called from C units (4): `OSCheckHeap` (game/OSAlloc_Game.cpp), `OSCreateHeap` (game/OSAlloc_Game.cpp), `OSDestroyHeap` (game/OSAlloc_Game.cpp), `OSSetCurrentHeap` (game/OSAlloc_Game.cpp). The Dolphin SDK's heap
  API; initialize.c and GCN_mem_alloc.c are C.
- Named by mkgp2-pc by C name (port code, patches, stub list): back to C++
  as well (mkgp2-pc follows symbols.txt with upstream_names.py at its next
  sync), except `__dynamic_cast` (the runtime's).
- A `void *` parameter whose real type nothing shows (3): `AdjustColorMObj_Load`
  and `AdjustColorMObj_SetupTev` (the HSD class slots they fill are typed
  that way), `Collision_SetGlobalData` (CollisionFile's field is untyped).

Typed on the way (from what the callers pass): `PlayerData_ReadCardVersion`
takes `PlayerData *` (card2.cpp passes its self), `card_unpack` a `Bitpack *`
(the `new Bitpack` of PlayerData_LoadFromCard); `TaPassword_Build` is
declared with the definition's unsigned int and bytes (the callers pass
bytes of PlayerData and 0/1), `TaRecord_InsertResult` takes
`unsigned short *` (PlayerData's name; Backup.cpp had `wchar_t *`, a type
of its own in C++) and is declared in Backup.h. `DVDLoad_ReadChunkHandle`,
`ZlibInflate_BufferToBuffer`, `PlayerData_LoadFromCard` and
`DrawNamCamImage` keep `void *`: raw memory (file data, a texture, a card
track). `MObj_SetBuffer`, `JObj_SetMObjBuffers` and
`JObjTree_SetMObjBuffers` take `HSD_PEDesc *` (game/types/HSD_MObj.h, melee's
layout; g_mobjBufferMode1 is one).

Headers included inside an `extern "C" {` block give their functions C
linkage: the sweep closed such blocks around SpriteHandle.h,
BootDispatcher.h and types/RoundResult.h where it had to (RankLog.cpp,
ChoicePanelInline.h, resultscene_shared.h).

Functions declared or defined inside an `extern "C" { }` block (no prefix of
their own) were not part of this sweep. `tools/helpers/unwrap_c_linkage.py
<headers or .cpp files>` does those: it drops the blocks, keeps what a C unit
uses, takes the mangled names from the objects into symbols.txt and checks
main.dol. Done so far (12-29, fakematch thread): the item, draw effect,
sprite and flow headers (227 functions). Blocks around data do nothing in
MWCC (a global's name is never mangled), so they only have to go.
