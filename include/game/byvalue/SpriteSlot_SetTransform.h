#ifndef GAME_BYVALUE_SPRITESLOT_SETTRANSFORM_H
#define GAME_BYVALUE_SPRITESLOT_SETTRANSFORM_H
/*
 * SpriteSlot_SetTransform as its callers use it: the vector goes by value. The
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
void SpriteSlot_SetTransform(struct SpriteSlot *slot, const struct Vec *pos, const struct Vec *rot, float scale);
#ifdef __cplusplus
}
#endif

static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale)
{
    SpriteSlot_SetTransform((struct SpriteSlot *)slot, &pos, &rot, scale);
}

#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue

#endif
