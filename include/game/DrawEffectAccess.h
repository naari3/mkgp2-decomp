#ifndef GAME_DRAWEFFECTACCESS_H
#define GAME_DRAWEFFECTACCESS_H

#include "game/Item.h"

/* Declarations for DrawEffect pool entries (see DrawEffectPool.h) and the
 * VfxSlot / Vec helpers their per-frame callbacks call. */
#include "game/types/DrawEffect.h"

#include "game/DrawEffectPool.h"
#include "game/KartItem.h"
#include "game/ItemTimer.h"

/* Counts the effect's four timers down, each to zero. */
inline void DrawEffect::TickTimers()
{
    Timers_Tick(work.timers);
}

#endif
