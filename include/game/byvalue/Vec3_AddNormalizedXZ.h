#ifndef GAME_BYVALUE_VEC3_ADDNORMALIZEDXZ_H
#define GAME_BYVALUE_VEC3_ADDNORMALIZEDXZ_H
/*
 * Vec3_AddNormalizedXZ as its callers use it: the vector goes by value. The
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
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, const Vec *dir);
#ifdef __cplusplus
}
#endif

static inline void Vec3_AddNormalizedXZ_ByValue(void *owner, void *pos, Vec dir)
{
    Vec3_AddNormalizedXZ(owner, (Vec *)pos, &dir);
}

#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue

#endif
