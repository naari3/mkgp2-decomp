#ifndef GAME_BYVALUE_MTX44_TRANSLATE_H
#define GAME_BYVALUE_MTX44_TRANSLATE_H
/*
 * Mtx44_Translate as its callers use it: the vector goes by value. The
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
void Mtx44_Translate(float dst[4][4], float src[4][4], const Vec *t);
#ifdef __cplusplus
}
#endif

static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t)
{
    Mtx44_Translate(dst, src, &t);
}

#define Mtx44_Translate Mtx44_Translate_ByValue

#endif
