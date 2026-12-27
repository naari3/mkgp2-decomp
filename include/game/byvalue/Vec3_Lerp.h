#ifndef GAME_BYVALUE_VEC3_LERP_H
#define GAME_BYVALUE_VEC3_LERP_H
/*
 * Vec3_Lerp as its callers use it: the two end points go by value. The
 * definition (MathLib.c) takes them by address (docs/notes/port_abi.md);
 * the helper copies the arguments and passes the copies on. Units whose
 * code loads the float argument where a true by-value call does use
 * MATHLIB_VEC3_LERP_BY_VALUE (game/MathLib.h) instead. Include this only
 * in units that call the function, never in the one that defines it.
 */
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif
void Vec3_Lerp(Vec *dst, const Vec *first, const Vec *second, float t);
#ifdef __cplusplus
}
#endif

static inline void Vec3_Lerp_ByValue(void *dst, Vec first, Vec second, float t)
{
    Vec3_Lerp((Vec *)dst, &first, &second, t);
}

#define Vec3_Lerp Vec3_Lerp_ByValue

#endif
