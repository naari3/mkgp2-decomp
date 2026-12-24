#ifndef GAME_BYVALUE_ITEMOBJECT_GETGROUNDTYPEAT_H
#define GAME_BYVALUE_ITEMOBJECT_GETGROUNDTYPEAT_H
/*
 * ItemObject_GetGroundTypeAt as its callers use it: the vector goes by value. The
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
signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outGroundY, int mode);
#ifdef __cplusplus
}
#endif

static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode)
{
    return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode);
}

#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue

#endif
