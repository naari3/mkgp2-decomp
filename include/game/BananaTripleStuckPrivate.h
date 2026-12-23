#ifndef BANANA_TRIPLE_STUCK_PRIVATE_H
#define BANANA_TRIPLE_STUCK_PRIVATE_H
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
/* Work area used by the attached-driver movement callback. */
typedef struct BananaDriverState {
    unsigned char count, rebound, dispatchHit, pad3;
    unsigned int timer;
    unsigned char pad8[0x34 - 8];
    Vec delta;
    Vec offset;
    unsigned char pad4c[0x9c - 0x4c];
    void *driver;
} BananaDriverState;
#endif
