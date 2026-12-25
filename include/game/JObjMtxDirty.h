#ifndef GAME_JOBJMTXDIRTY_H
#define GAME_JOBJMTXDIRTY_H

/* Marking a joint's matrix dirty, in the two spellings units compile
 * (game/JObjInline.h's HSD_JObjSetMtxDirty also tests the pointer and gives
 * other code). Include it where the unit's own copy was: __assert and
 * HSD_JObjSetMtxDirtySub must already be declared, as the units declare
 * them differently. */

#include "game/types/HSD_JObj.h"

/* jobj.h's HSD_JObjSetMtxDirty with HSD_JObjMtxIsDirty written in: the
 * "jobj" assert (line 0x25D), then the dirty test. */
static inline void JObj_SetMtxDirtyAsserted(HSD_JObj *jobj)
{
    unsigned int flags;
    unsigned char clean;

    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    flags = jobj->flags;
    clean = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        clean = 1;
    }
    if (!clean) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

/* The same without the assert. */
static inline void JObj_SetMtxDirtyUnchecked(HSD_JObj *jobj)
{
    unsigned int flags;
    unsigned char clean;

    flags = jobj->flags;
    clean = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        clean = 1;
    }
    if (!clean) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

#endif /* GAME_JOBJMTXDIRTY_H */
