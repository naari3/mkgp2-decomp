#ifndef GAME_DRAWEFFECTPOOLFNS_H
#define GAME_DRAWEFFECTPOOLFNS_H

/* The functions of DrawEffectPool.cpp that the scenes call, as that unit
 * defines them (game/DrawEffectPool.h holds the pool and its inline
 * allocator). */

struct DrawEffect;
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

void VfxSlotMgr_Init(void);
void DrawEffect_TickAndCull(void);
void VfxSlotMgr_Shutdown(void);
void VfxSlotMgr_Update(Vec position, Vec target);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTPOOLFNS_H */
