#ifndef GAME_DRAWEFFECTPOOLFNS_H
#define GAME_DRAWEFFECTPOOLFNS_H

/* The functions of DrawEffectPool.cpp that the scenes call, as that unit
 * defines them (game/DrawEffectPool.h holds the pool and its inline
 * allocator). */

struct DrawEffect;
#include "game/types/Vec.h"

extern "C" {

void VfxSlotMgr_Init(void);
void DrawEffect_TickAndCull(void);
void VfxSlotMgr_Shutdown(void);
void VfxSlotMgr_Update(Vec position, Vec target);

}

#endif /* GAME_DRAWEFFECTPOOLFNS_H */
