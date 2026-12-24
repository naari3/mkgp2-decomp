#ifndef GAME_BYVALUE_ITEM_BOUNCEOFFWALL_H
#define GAME_BYVALUE_ITEM_BOUNCEOFFWALL_H
/*
 * Item_BounceOffWall as its callers use it: the vector goes by value. The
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
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, struct ItemObject *self, const Vec *normal, unsigned int sound, signed char effect);
#ifdef __cplusplus
}
#endif

static inline void Item_BounceOffWall_ByValue(float horizontalScale, float verticalVelocity, struct ItemObject *self, Vec normal, int sound, int effect)
{
    Item_BounceOffWall(horizontalScale, verticalVelocity, self, &normal, sound, effect);
}

#define Item_BounceOffWall Item_BounceOffWall_ByValue

#endif
