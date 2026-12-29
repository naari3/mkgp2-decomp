---
name: extern_c_functions
description: Which functions defined in C++ files keep C linkage, and why (2026-12-29 sweep)
---
# Functions defined `extern "C"` in C++ files

On 2026-12-29 the 483 functions that a C++ file defined with an
`extern "C"` prefix were sorted by who uses them (lane 3). 464 are
ordinary C++ functions now: the prefix went, their declarations left the
`extern "C" { }` blocks they stood in, and symbols.txt names them by their
mangled names (the parameter types are in the name: a change of a parameter
type renames the symbol). The rest keep C linkage:

- Called from C units (4): `OSCheckHeap` (game/OSAlloc_Game.cpp), `OSCreateHeap` (game/OSAlloc_Game.cpp), `OSDestroyHeap` (game/OSAlloc_Game.cpp), `OSSetCurrentHeap` (game/OSAlloc_Game.cpp). The Dolphin SDK's heap
  API; initialize.c and GCN_mem_alloc.c are C.
- Named by mkgp2-pc by C name (port code, patches, stub list): back to C++
  as well (mkgp2-pc follows symbols.txt with upstream_names.py at its next
  sync), except `__dynamic_cast` (the runtime's) and `DrawNamCamImage`
  (`void *` parameters).
- A `void *` parameter (11), whose type is a guess that would go into the
  mangled name: `AdjustColorMObj_Load` (game/miyazakishare/miyazakishare.cpp), `AdjustColorMObj_SetupTev` (game/miyazakishare/miyazakishare.cpp), `Collision_SetGlobalData` (game/Terrain.cpp), `DVDLoad_ReadChunkHandle` (game/DVDLoad.cpp), `JObjTree_SetMObjBuffers` (game/miyazakishare/miyazakishare.cpp), `JObj_SetMObjBuffers` (game/miyazakishare/miyazakishare.cpp), `MObj_SetBuffer` (game/miyazakishare/miyazakishare.cpp), `PlayerData_LoadFromCard` (game/card2.cpp), `PlayerData_ReadCardVersion` (game/card2.cpp), `ZlibInflate_BufferToBuffer` (game/ZlibInflate_BufferToBuffer.cpp), `card_unpack` (game/card2.cpp).
- Parameter types that differ between the definition and its callers, so a
  C++ name would not link: `TaPassword_Build` (TaPassword.h declares coins
  and the four flags int, the definition unsigned int and bytes) and
  `TaRecord_InsertResult` (Backup.cpp takes `wchar_t *`, a type of its own in
  C++; the callers declare and pass `unsigned short *`).

Headers included inside an `extern "C" {` block give their functions C
linkage: the sweep closed such blocks around SpriteHandle.h,
BootDispatcher.h and types/RoundResult.h where it had to (RankLog.cpp,
ChoicePanelInline.h, resultscene_shared.h).

Functions defined inside an `extern "C" { }` block (no prefix of their own)
were not part of this sweep.
