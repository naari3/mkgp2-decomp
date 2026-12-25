#ifndef GAME_JOBJTREE_H
#define GAME_JOBJTREE_H

/* The joint tree accessors written with an early return, as several units
 * compile them. game/JObjNav.h has the same accessors written with `?:`
 * (HSD_JObjGetNext / HSD_JObjGetChild); the two spellings give different
 * code, so a unit uses the header that matches it. */

#include "game/types/HSD_JObj.h"

static inline HSD_JObj *JObjNext(HSD_JObj *jobj)
{
    if (jobj == 0) {
        return 0;
    }
    return jobj->next;
}

static inline HSD_JObj *JObjChild(HSD_JObj *jobj)
{
    if (jobj == 0) {
        return 0;
    }
    return jobj->child;
}

#endif /* GAME_JOBJTREE_H */
