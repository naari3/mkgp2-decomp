#ifndef GAME_TYPES_HORNWORK_H
#define GAME_TYPES_HORNWORK_H

#include "game/types/KartDriver.h"

/* Work area (ItemObject::work) of the klaxon, ITEM_KLAXON
 * (ItemObject_Tick_Klaxon), and the conga, ITEM_CONGA
 * (ItemObject_Tick_Conga): both blast a ring around the kart. */
typedef struct HornWork HornWork;
struct HornWork {
    /* 0x000 */ unsigned char blast;  /* blow the horn this frame */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ unsigned char pad_014[0x1C];
    /* 0x030 */ int sePlaying;  /* the looping horn SE is on */
    /* 0x034 */ unsigned char pad_034[0x64];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x4F];
    /* 0x0F0 */ signed char aliased;  /* hits as another kind (ItemWorkCommon) */
};

#endif /* GAME_TYPES_HORNWORK_H */
