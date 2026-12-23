#ifndef GAME_JOBJINLINE_H
#define GAME_JOBJINLINE_H
/*
 * The sysdolphin jobj.h inlines the game uses, under their HSD names. The
 * assert lines ("jobj.h", 0x25D / 0x47C) are the original header's, as
 * the game's copies of the strings show.
 * Include this only where they are used: every inline in a widely included
 * header shifts the @N extab names of the TUs that include it
 * (tools/extab_renumber.py).
 */
#include "game/types/HSD_JObj.h"

/* __assert and HSD_JObjSetupMatrixSub must be declared before this point:
 * the game's headers declare __assert with and without const, and the two
 * do not overload. */

static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned int flags;
    unsigned char dirty;
    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    flags = jobj->flags;
    dirty = 0;
    if (!(flags & JOBJ_USER_DEFINED_MTX) && (flags & JOBJ_MTX_DIRTY)) {
        dirty = 1;
    }
    return dirty;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (jobj != 0) {
        if (HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

#endif /* GAME_JOBJINLINE_H */
