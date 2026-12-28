#ifndef GAME_TYPES_HSD_WOBJ_H
#define GAME_TYPES_HSD_WOBJ_H

#include "game/types/HSD_Obj.h"

/* sysdolphin world object (a light's or camera's position or interest),
 * up to the position. */
struct HSD_WObj : HSD_Obj {
    /* 0x08 */ unsigned int flags;
    /* 0x0C */ float pos_x, pos_y, pos_z;
};

#endif /* GAME_TYPES_HSD_WOBJ_H */
