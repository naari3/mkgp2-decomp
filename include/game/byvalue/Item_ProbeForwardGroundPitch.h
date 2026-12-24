#ifndef GAME_BYVALUE_ITEM_PROBEFORWARDGROUNDPITCH_H
#define GAME_BYVALUE_ITEM_PROBEFORWARDGROUNDPITCH_H
/*
 * Item_ProbeForwardGroundPitch as its callers use it: the vector goes by value. The
 * definition takes it by address (docs/notes/port_abi.md); the helper
 * copies the argument and passes the copy on. Include this only in units
 * that call the function, never in the one that defines it.
 */
#include "game/types/Vec.h"

struct ItemObject;
struct KartDriver;
#ifdef __cplusplus
extern "C" {
#endif
float Item_ProbeForwardGroundPitch(const Vec *origin, float yaw, float distance, float heightAdjustment);
#ifdef __cplusplus
}
#endif

static inline float Item_ProbeForwardGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment)
{
    return Item_ProbeForwardGroundPitch(&origin, yaw, distance, heightAdjustment);
}

#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue

#endif
