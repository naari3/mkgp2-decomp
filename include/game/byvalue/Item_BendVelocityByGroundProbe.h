#ifndef GAME_BYVALUE_ITEM_BENDVELOCITYBYGROUNDPROBE_H
#define GAME_BYVALUE_ITEM_BENDVELOCITYBYGROUNDPROBE_H
/*
 * Item_BendVelocityByGroundProbe as its callers use it: the vector goes by value. The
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
void Item_BendVelocityByGroundProbe(Vec *vel, const Vec *pos, float yaw, float speed, float pitch);
#ifdef __cplusplus
}
#endif

static inline void Item_BendVelocityByGroundProbe_ByValue(Vec *vel, Vec pos, float yaw, float speed, float pitch)
{
    Item_BendVelocityByGroundProbe(vel, &pos, yaw, speed, pitch);
}

#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue

#endif
