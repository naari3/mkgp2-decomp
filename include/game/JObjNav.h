#ifndef GAME_JOBJNAV_H
#define GAME_JOBJNAV_H
/* The jobj.h tree accessors (null-safe next / child / parent), apart from
 * JObjInline.h so that units without an __assert declaration can use them. */
#include "game/types/HSD_JObj.h"

static inline HSD_JObj *HSD_JObjGetNext(HSD_JObj *jobj)
{
    return jobj == 0 ? 0 : jobj->next;
}

static inline HSD_JObj *HSD_JObjGetChild(HSD_JObj *jobj)
{
    return jobj == 0 ? 0 : jobj->child;
}

static inline HSD_JObj *HSD_JObjGetParent(HSD_JObj *jobj)
{
    return jobj == 0 ? 0 : jobj->parent;
}

#endif /* GAME_JOBJNAV_H */
