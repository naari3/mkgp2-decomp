/*
 * DMAChannelManager_Init @ 0x800662B4 size 0x9C - real C++ retrofit
 * (2026-07-19, docs/notes/cpp-ctor-retrofit-mangled-bridge.md recipe).
 *
 * Init routine for the 32-entry transparent-draw slot pool at g_transparentDrawSlots
 * (stride 0x14). The per-slot allocation is a genuine new-expression:
 * `slot->entry = new TDrawEntry;` with operator new = Alloc(0x84) and the
 * ctor = TransparentDraw_ResetEntry. The DELETEPOINTER(r27 ->
 * operator delete) extab action over the ctor call site is auto-emitted by
 * -Cpp_exceptions on, replacing the previous asm_fn + manual emit.
 *
 * Mangled references bridged via tools/extab_user_renames.json:
 *   __ct__10TDrawEntryFv -> TransparentDraw_ResetEntry
 *   __nw__FUl            -> Alloc                   (shared mapping)
 *   __dl__FPv            -> MemoryManager_TimedFree (shared mapping)
 */

struct TDrawEntry {
    char _opaque[0x84];
    TDrawEntry();
};

#include "game/types/TDrawSlot.h"
 /* stride 0x14 */

extern "C" {
extern TDrawSlot g_transparentDrawSlots[0x20];
extern unsigned int DMAChannelManager_Init_data_806CEF20;
extern unsigned char g_transparentDrawActive;
extern unsigned int g_sceneDrawListNextId;
extern unsigned int g_transparentDrawHead;
}


extern "C" void DMAChannelManager_Init(void) {
    int i;

    if (g_transparentDrawActive == 1) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        if (g_transparentDrawSlots[i].owner != -1) {
            g_transparentDrawSlots[i].owner = -1;
            g_transparentDrawSlots[i].state = 5;
        }
        g_transparentDrawSlots[i].entry = new TDrawEntry;
    }
    DMAChannelManager_Init_data_806CEF20 = 8;
    g_sceneDrawListNextId = 0;
    g_transparentDrawHead = 0;
    g_transparentDrawActive = 1;
}

