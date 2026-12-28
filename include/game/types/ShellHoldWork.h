#ifndef GAME_TYPES_SHELLHOLDWORK_H
#define GAME_TYPES_SHELLHOLDWORK_H

#include "game/types/KartDriver.h"

/* Work area (ItemObject::work) of the hammers and other swung items held
 * on the kart: ITEM_HAMMER_L..ITEM_BIYOYON_PUNCH, ITEM_SPANNER and
 * ITEM_DODEKA_ENPITU (ItemObject_Tick_Hammer). */
typedef struct ShellHoldWork ShellHoldWork;
struct ShellHoldWork {
    /* 0x000 */ unsigned char fired;  /* set through ItemObject_SetWorkByte: pulse again */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float grow;  /* 0 -> 1 while it pops in, pulsing the scale */
    /* 0x018 */ unsigned char pad_018[0x18];
    /* 0x030 */ int seCh;
    /* 0x034 */ unsigned char pad_034[0x18];
    /* 0x04C */ struct DrawEffect *trail;  /* kind 8 */
    /* 0x050 */ unsigned char pad_050[0x48];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char release;  /* the hold flag */
};

#endif /* GAME_TYPES_SHELLHOLDWORK_H */
