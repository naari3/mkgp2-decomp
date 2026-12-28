#ifndef GAME_TYPES_KUPPASHELLWORK_H
#define GAME_TYPES_KUPPASHELLWORK_H

#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the Koopa shell
 * (ItemObject_KuppaShell.cpp); the shared slots are those of ItemWorkCommon. */
typedef struct KuppaShellWork KuppaShellWork;
struct KuppaShellWork {
    /* 0x000 */ unsigned char bounces;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float tether;
    /* 0x018 */ float tetherScale;
    /* 0x01C */ unsigned char pad_01C[0x14];
    /* 0x030 */ int seCh;
    /* 0x034 */ Vec launchPos;
    /* 0x040 */ unsigned char pad_040[0x58];
    /* 0x098 */ struct KartDriver *driver;
    /* 0x09C */ struct KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x3];
    void StopRollSE();
};

#endif /* GAME_TYPES_KUPPASHELLWORK_H */
