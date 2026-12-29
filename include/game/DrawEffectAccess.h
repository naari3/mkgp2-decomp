#ifndef GAME_DRAWEFFECTACCESS_H
#define GAME_DRAWEFFECTACCESS_H

#include "game/Item.h"

/* Declarations for DrawEffect pool entries (see DrawEffectPool.h) and the
 * VfxSlot / Vec helpers their per-frame callbacks call. */
#include "game/types/DrawEffect.h"

#include "game/DrawEffectPool.h"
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

inline void DrawEffect::TickTimers()
{
    DrawEffect_TickTimers(work.timers);
}

#endif
