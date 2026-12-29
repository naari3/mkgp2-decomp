#ifndef GAME_TYPES_HSD_LOBJ_H
#define GAME_TYPES_HSD_LOBJ_H

#include "game/types/HSD_Obj.h"

struct HSD_WObj;

/* HSD_LObj::flags & LOBJ_TYPE_MASK, as sysdolphin names them. */
enum HSD_LObjType {
    LOBJ_AMBIENT = 0,
    LOBJ_INFINITE = 1,
    LOBJ_POINT = 2,
    LOBJ_SPOT = 3,
    LOBJ_TYPE_MASK = 3
};

/* sysdolphin light object: a reference-counted HSD object (HSD_Obj head);
 * flags at 0x08 are read by HSD_ShadowSetLObj, next and position by the
 * scene light pool (TransparentDraw.cpp). */
struct HSD_LObj : HSD_Obj {
    /* 0x08 */ unsigned short flags;
    /* 0x0A */ unsigned short priority;
    /* 0x0C */ struct HSD_LObj *next;
    /* 0x10 */ unsigned char color[4];
    /* 0x14 */ unsigned char hw_color[4];
    /* 0x18 */ struct HSD_WObj *position;
};

#endif /* GAME_TYPES_HSD_LOBJ_H */
