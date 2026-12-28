#ifndef GAME_DRAWEFFECTACCESS_H
#define GAME_DRAWEFFECTACCESS_H

/* Declarations for DrawEffect pool entries (see DrawEffectPool.h) and the
 * VfxSlot / Vec helpers their per-frame callbacks call. */
#include "game/types/Vec.h"
#include "game/types/DrawEffect.h"

#include "game/DrawEffectSpawn.h"
extern void DrawEffect_Free(struct DrawEffect *self);
#include "game/VfxSlot.h"
#include "game/MathLib.h"
struct KartDriver;
extern unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *driver);
#include "game/KartItem.h"

static inline void DrawEffect_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

/* Counts an effect's four timers down, each to zero. */
static inline void DrawEffect_TickTimers(unsigned int *timers)
{
    DrawEffect_TickTimer(&timers[0]);
    DrawEffect_TickTimer(&timers[1]);
    DrawEffect_TickTimer(&timers[2]);
    DrawEffect_TickTimer(&timers[3]);
}

#endif
