#ifndef GAME_BYVALUE_VFXSLOT_SETPOSITIONFROMVEC_H
#define GAME_BYVALUE_VFXSLOT_SETPOSITIONFROMVEC_H
/*
 * VfxSlot_SetPositionFromVec as its callers use it: the vector goes by value. The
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
void VfxSlot_SetPositionFromVec(struct VfxSlot *slot, const struct Vec *pos);
#ifdef __cplusplus
}
#endif

static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos)
{
    VfxSlot_SetPositionFromVec((struct VfxSlot *)slot, &pos);
}

#define VfxSlot_SetPositionFromVec VfxSlot_SetPositionFromVec_ByValue

#endif
