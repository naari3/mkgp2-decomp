#ifndef GAME_TYPES_MOBJVIEW_H
#define GAME_TYPES_MOBJVIEW_H

#include "game/types/HSD_MObj.h"

/* An HSD_MObj with the one extra word this game's MObj subclasses add at
 * 0x20 (instance size 0x24): AdjustColorMObj keeps its TEV constant colour
 * there, the model MObj class (MObj_InitMember) the rgba of the MJObj it
 * was loaded for. */
struct MObjView {
    /* 0x00 */ HSD_MObj base;
    /* 0x20 */ union {
        unsigned char color[4];
        unsigned char *owner; /* MJObj::rgba of the loading model */
    } ext;
};

#endif /* GAME_TYPES_MOBJVIEW_H */
