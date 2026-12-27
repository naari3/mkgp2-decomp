#ifndef GAME_BYVALUE_DRAWEFFECT_ITEMHITBURST_SPAWN_H
#define GAME_BYVALUE_DRAWEFFECT_ITEMHITBURST_SPAWN_H
/*
 * DrawEffect_ItemHitBurst_Spawn as its callers use it: the vectors go by
 * value. The definition (DrawEffectCallbacks.c) takes them by address
 * (docs/notes/port_abi.md); the helper copies the arguments and passes
 * the copies on. Include this only in units that call the function,
 * never in the one that defines it.
 */
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif
void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, signed char strength);
#ifdef __cplusplus
}
#endif

static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int strength)
{
    DrawEffect_ItemHitBurst_Spawn(&pos, &vel, strength);
}

#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue

#endif
