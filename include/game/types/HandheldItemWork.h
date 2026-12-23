#ifndef GAME_TYPES_HANDHELDITEMWORK_H
#define GAME_TYPES_HANDHELDITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the hand-held item kinds 0x24..0x29
 * (ItemObject_Tick_Dispatch24To29): shown in the driver's hand, then
 * dropped, spun off or attached to the kart by the kind's own tick. */
typedef struct HandheldItemWork HandheldItemWork;
struct HandheldItemWork {
    /* 0x000 */ unsigned char applyTransform;  /* push position/rotation to the sprite */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float angle;
        float speed;
    } u14;
    /* 0x018 */ float angleStart;
    /* 0x01C */ unsigned char pad_01C[0x18];
    /* 0x034 */ Vec offset;  /* position in the kart's frame */
    /* 0x040 */ unsigned char pad_040[0xC];
    /* 0x04C */ struct DrawEffect *fx;  /* DrawEffect following the item */
    /* 0x050 */ unsigned char pad_050[0x48];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char launch;  /* 1 = drop, 2 = discard */
};

#endif /* GAME_TYPES_HANDHELDITEMWORK_H */
