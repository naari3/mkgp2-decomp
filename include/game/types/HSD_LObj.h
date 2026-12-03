#ifndef GAME_TYPES_HSD_LOBJ_H
#define GAME_TYPES_HSD_LOBJ_H

#include "game/types/HsdRefObj.h"

/* sysdolphin light object: a reference-counted HSD object (HSD_Obj head);
 * flags at 0x08 are read by HSD_ShadowSetLObj. */
struct HSD_LObj : HsdRefObj {
    /* 0x08 */ unsigned short flags;
};

#endif /* GAME_TYPES_HSD_LOBJ_H */
