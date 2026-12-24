#ifndef GAME_BYVALUE_ITEM_PROBELATERALGROUNDPITCH_H
#define GAME_BYVALUE_ITEM_PROBELATERALGROUNDPITCH_H
/*
 * Item_ProbeLateralGroundPitch as its callers use it: the vector goes by value. The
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
float Item_ProbeLateralGroundPitch(const Vec *origin, float yaw, float distance, float heightAdjustment);
#ifdef __cplusplus
}
#endif

static inline float Item_ProbeLateralGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment)
{
    return Item_ProbeLateralGroundPitch(&origin, yaw, distance, heightAdjustment);
}

#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue

#endif
