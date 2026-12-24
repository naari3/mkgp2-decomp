#ifndef GAME_BYVALUE_ITEM_COMPUTEYAWRELATIVEAPPROACH_H
#define GAME_BYVALUE_ITEM_COMPUTEYAWRELATIVEAPPROACH_H
/*
 * Item_ComputeYawRelativeApproach as its callers use it: the vector goes by value. The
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
void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart, const Vec *position, const Vec *direction);
#ifdef __cplusplus
}
#endif

static inline void Item_ComputeYawRelativeApproach_ByValue(Vec *out, struct KartDriver *kart, Vec position, Vec direction)
{
    Item_ComputeYawRelativeApproach(out, kart, &position, &direction);
}

#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue

#endif
