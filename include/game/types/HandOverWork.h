#ifndef GAME_TYPES_HANDOVERWORK_H
#define GAME_TYPES_HANDOVERWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the hand-over item, ITEM_MAGIC_HAND
 * (Item_Tick_HandOver, Item_HandOver_HandToHandTick): held out beside the
 * kart until a kart comes into its cone, then passed over to that kart. */
typedef struct HandOverWork HandOverWork;
struct HandOverWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];  /* [0] time left to find a taker */
    /* 0x014 */ union {
        float angle;  /* waiting: sway angle */
        float t;      /* passing over: progress, 0..1 */
    } u14;
    /* 0x018 */ float blend;  /* waiting: blend into the sway, 0..1 */
    /* 0x01C */ unsigned char pad_01C[0x8];
    /* 0x024 */ int takerState;  /* the taker item's state when it was reached */
    /* 0x028 */ unsigned char pad_028[0xC];
    /* 0x034 */ Vec offset;  /* position in the kart's frame */
    /* 0x040 */ unsigned char pad_040[0x58];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x4F];
    /* 0x0F0 */ signed char longLife;  /* wait 780 frames instead of 600 */
};

#endif /* GAME_TYPES_HANDOVERWORK_H */
