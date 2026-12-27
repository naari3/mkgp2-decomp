#ifndef GAME_TYPES_SPRMGR_H
#define GAME_TYPES_SPRMGR_H

#include "game/types/ResCtrl.h"

/* The sprite slot state (g_sprSlotState, sprite/Sprite.cpp): the current
 * sprite's id, position, scale and colour, and the ResCtrl it draws with. */
typedef struct SprMgr {
    /* 0x00 */ int id;
    /* 0x04 */ int unused04; /* never used */
    /* 0x08 */ float x, y;
    /* 0x10 */ float scaleX, scaleY;
    /* 0x18 */ int unused18; /* never used */
    /* 0x1C */ float red, green, blue, alpha;
    /* 0x2C */ short redOffset, greenOffset, blueOffset, alphaOffset;
    /* 0x34 */ int unused34; /* never used */
    /* 0x38 */ ResCtrl rc;
} SprMgr;

#endif /* GAME_TYPES_SPRMGR_H */
