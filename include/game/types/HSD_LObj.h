#ifndef GAME_TYPES_HSD_LOBJ_H
#define GAME_TYPES_HSD_LOBJ_H

#include "game/types/HsdRefObj.h"

struct HSD_WObj;

/* sysdolphin light object: a reference-counted HSD object (HSD_Obj head);
 * flags at 0x08 are read by HSD_ShadowSetLObj, next and position by the
 * scene light pool (TransparentDraw.cpp). */
struct HSD_LObj : HsdRefObj {
    /* 0x08 */ unsigned short flags;
    /* 0x0A */ unsigned short priority;
    /* 0x0C */ struct HSD_LObj *next;
    /* 0x10 */ unsigned char color[4];
    /* 0x14 */ unsigned char hw_color[4];
    /* 0x18 */ struct HSD_WObj *position;
};

#endif /* GAME_TYPES_HSD_LOBJ_H */
