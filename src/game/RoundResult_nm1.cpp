/*
 * Round result record @ 0x8024F43C..0x8024F618.
 *
 * A single RoundResult lives in the static buffer lbl_80679E00 (placement
 * through a class operator new); g_roundResult points at it while alive.
 */

#include "game/types/size_t.h"
extern "C" {
extern unsigned char lbl_80679E00[0x24];
extern const char lbl_803F0A40[];
extern const char lbl_803F0A58[];
#include "game/types/PlayerData.h"
void DebugPrintf(const char *fmt, ...);
}

/* The buffer's operator delete (RoundResult_Delete) clears it. */
#define ROUNDRESULT_IMPL \
    static void *operator new(size_t) { void *p = lbl_80679E00; return p; } \
    static void operator delete(void *);
#include "game/types/RoundResult.h"

extern "C" RoundResult *g_roundResult;

extern "C" RoundResult *RoundResult_GetInstance(void) {
    if (g_roundResult == 0) {
        g_roundResult = new RoundResult;
    }
    return g_roundResult;
}

