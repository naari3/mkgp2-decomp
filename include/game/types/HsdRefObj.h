#ifndef GAME_TYPES_HSDREFOBJ_H
#define GAME_TYPES_HSDREFOBJ_H

#include "game/types/HSD_ClassInfo.h"

/* The header every sysdolphin object starts with (sysdolphin's HSD_Obj:
 * its class and reference count), as game code sees an HSD object when it
 * drops a reference to it (HsdRefInline.h). */
typedef struct HsdRefObj HsdRefObj;
struct HsdRefObj {
    /* 0x000 */ HSD_ClassInfo *klass;
    /* 0x004 */ unsigned short ref;
    /* 0x006 */ unsigned char pad_006[0x2];
};

#endif /* GAME_TYPES_HSDREFOBJ_H */
