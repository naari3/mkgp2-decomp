#ifndef GAME_BYVALUE_DRAWEFFECT_ITEMHITORIENTED_SPAWN_H
#define GAME_BYVALUE_DRAWEFFECT_ITEMHITORIENTED_SPAWN_H
/*
 * DrawEffect_ItemHitOriented_Spawn as its callers use it: the vector goes by value. The
 * definition takes it by address (docs/notes/port_abi.md); the helper
 * copies the argument and passes the copy on. Include this only in units
 * that call the function, never in the one that defines it.
 */
#include "game/types/Vec.h"

struct ItemObject;
struct KartDriver;
struct SpriteSlot;
struct VfxSlot;
#ifdef __cplusplus
extern "C" {
#endif
void DrawEffect_ItemHitOriented_Spawn(struct Vec *, struct Vec *, int);
#ifdef __cplusplus
}
#endif

static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec pos, Vec vel, int mode)
{
    DrawEffect_ItemHitOriented_Spawn(&pos, &vel, mode);
}

#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue

#endif
