#ifndef GAME_BYVALUE_MTX44_TRANSFORMVEC3_H
#define GAME_BYVALUE_MTX44_TRANSFORMVEC3_H
/*
 * Mtx44_TransformVec3 as its callers use it: the vector goes by value. The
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
void Mtx44_TransformVec3(Vec *out, float m[4][4], const Vec *v);
#ifdef __cplusplus
}
#endif

static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v)
{
    Mtx44_TransformVec3((Vec *)out, m, &v);
}

#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue

#endif
