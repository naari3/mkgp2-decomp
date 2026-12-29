---
name: extern_c_functions
description: Which functions defined in C++ files keep C linkage, and why (2026-12-29 sweep)
---
# Functions defined `extern "C"` in C++ files

On 2026-12-29 the 483 functions that a C++ file defined with an
`extern "C"` prefix were sorted by who uses them (lane 3). 429 are
ordinary C++ functions now: the prefix went, their declarations left the
`extern "C" { }` blocks they stood in, and symbols.txt names them by their
mangled names (the parameter types are in the name: a change of a parameter
type renames the symbol). The rest keep C linkage:

- Called from C units (4): `OSCheckHeap` (game/OSAlloc_Game.cpp), `OSCreateHeap` (game/OSAlloc_Game.cpp), `OSDestroyHeap` (game/OSAlloc_Game.cpp), `OSSetCurrentHeap` (game/OSAlloc_Game.cpp). The Dolphin SDK's heap
  API; initialize.c and GCN_mem_alloc.c are C.
- Named by mkgp2-pc (28; port code, its patches or its stub list call them by
  their C name): `AcLib_Shutdown` (game/acLib.cpp), `BackupBuffer_InitAsTexture` (game/BootDispatcher.cpp), `BootDispatcher` (game/BootDispatcher.cpp), `Collision_RegisterSpecialFaces` (game/clRom.cpp), `DVDFile_LoadSync` (game/clRom.cpp), `DestroyRumbleController` (game/Rumble.cpp), `DrawNamCamImage` (game/DrawNamCamImage.cpp), `FlowDispatcher_Create` (game/FlowDispatcher.cpp), `Frame_PostDrawOverlay` (game/BootDispatcher.cpp), `Frame_PostDraw_BackupBuffer` (game/BootDispatcher.cpp), `GameMode_DispatchSceneInit` (game/clGameMain.cpp), `Game_Shutdown` (game/BootDispatcher.cpp), `ItemObjectManager_Init` (game/ItemObjectManager.cpp), `PreloadResource` (game/SpriteHandle.cpp), `ReleaseResource` (game/SpriteHandle.cpp), `ServiceButton_Handler` (game/BootDispatcher.cpp), `SpriteHandlePool_GC` (game/SpriteHandle.cpp), `SpriteHandle_DrawSingleLayer` (game/SpriteHandle.cpp), `SpriteHandle_InitSystem` (game/SpriteHandle.cpp), `TextDraw_ReleaseLargeGlyphs` (game/TextRenderer_Draw.cpp), `TextDraw_ReleaseNormalGlyphs` (game/TextRenderer_Draw.cpp), `WrapInRange` (game/clJobRunner.cpp), `__dynamic_cast` (Runtime.PPCEABI.H/MWRTTI.cpp), `card_pack` (game/card2.cpp), `clAttract_Create` (game/clAttract.cpp), `isEnglishVersion` (game/BootDispatcher.cpp). Back to C++ only together with a change on the
  port's side.
- A `void *` parameter (11), whose type is a guess that would go into the
  mangled name: `AdjustColorMObj_Load` (game/miyazakishare/miyazakishare.cpp), `AdjustColorMObj_SetupTev` (game/miyazakishare/miyazakishare.cpp), `Collision_SetGlobalData` (game/Terrain.cpp), `DVDLoad_ReadChunkHandle` (game/DVDLoad.cpp), `JObjTree_SetMObjBuffers` (game/miyazakishare/miyazakishare.cpp), `JObj_SetMObjBuffers` (game/miyazakishare/miyazakishare.cpp), `MObj_SetBuffer` (game/miyazakishare/miyazakishare.cpp), `PlayerData_LoadFromCard` (game/card2.cpp), `PlayerData_ReadCardVersion` (game/card2.cpp), `ZlibInflate_BufferToBuffer` (game/ZlibInflate_BufferToBuffer.cpp), `card_unpack` (game/card2.cpp).
- Declared with C linkage in a way the sweep did not rewrite (13): a header
  included inside an `extern "C" {` block of a .cpp (CardSession.h,
  SpriteHandle.h, clRom.h, types/RoundResult.h ...), a local `extern`
  declaration, or prototypes that disagree on a parameter type
  (`TaRecord_InsertResult`: `wchar *` in Backup.cpp, `unsigned short *` in its
  callers): `CardSession_Step`, `RoundResult_GetInstance`, `SpriteHandle_Destroy`, `SpriteHandle_DrawAllLayersThunk2`, `SpriteHandle_RecomputeCull`, `SpriteHandle_ResetAll`, `SpriteHandle_SetActiveFlag`, `SpriteHandle_SetCornerAlpha`, `SpriteHandle_SetPos`, `TaPassword_Build`, `TaRecord_InsertResult`, `clModelM_Construct`, `clRom_PurgeAll`.

Functions defined inside an `extern "C" { }` block (no prefix of their own)
were not part of this sweep.
