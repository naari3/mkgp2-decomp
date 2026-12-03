#ifndef GAME_TYPES_SPRMGR_H
#define GAME_TYPES_SPRMGR_H

#include "game/types/ResCtrl.h"

/* The sprite slot state (g_sprSlotState, SprMgr_global.cpp): the current
 * sprite's id, position, scale and colour, and the ResCtrl it draws with. */
typedef struct SprMgr {
    /* 0x00 */ int id;
    /* 0x04 */ int x4;
    /* 0x08 */ float x, y;
    /* 0x10 */ float scaleX, scaleY;
    /* 0x18 */ int x18;
    /* 0x1C */ float red, green, blue, alpha;
    /* 0x2C */ short redOffset, greenOffset, blueOffset, alphaOffset;
    /* 0x34 */ int x34;
    /* 0x38 */ ResCtrl rc;
} SprMgr;

#endif /* GAME_TYPES_SPRMGR_H */
