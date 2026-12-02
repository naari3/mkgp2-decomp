#ifndef GAME_TYPES_DEBRISARRAY_H
#define GAME_TYPES_DEBRISARRAY_H

#include "game/types/DebrisVec.h"
#include "game/types/VfxSlot.h"

struct DebrisResponder;

/* DrawEffect pool entry used by the item-box debris callbacks. */
typedef struct DebrisArray DebrisArray;
struct DebrisArray {
    /* 0x000 */ signed char active;
    /* 0x001 */ unsigned char pad_001[3];
    /* 0x004 */ void (*callback)(DebrisArray *);
    /* 0x008 */ int type;
    /* 0x00C */ unsigned char pad_00C[4];
    /* 0x010 */ int variant;
    /* 0x014 */ VfxSlot slot;
    /* 0x08C */ DebrisVec position;
    /* 0x098 */ DebrisVec rotation;
    /* 0x0A4 */ DebrisVec velocity;
    /* 0x0B0 */ float scale;
    /* 0x0B4 */ signed char state;
    /* 0x0B5 */ unsigned char pad_0B5[0x14];
    /* 0x0C9 */ signed char cleanup;
    /* 0x0CA */ unsigned char pad_0CA[0x2];
    /* 0x0CC */ struct DebrisResponder *responder;
};

#endif /* GAME_TYPES_DEBRISARRAY_H */
