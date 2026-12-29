#ifndef GAME_TYPES_HARISENBONWORK_H
#define GAME_TYPES_HARISENBONWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* HarisenbonWork::phase until it is bound to a kart. */
enum HarisenbonPhase {
    HARISENBON_PHASE_THROWN = 0,
    HARISENBON_PHASE_LUNGING = 1,
    HARISENBON_PHASE_FALLING = 2,
    HARISENBON_PHASE_PLANTED = 3
};

/* Work area (ItemObject::work) of the harisenbon, ITEM_HARISENBON
 * (Item_Tick_Harisenbon): thrown, it lunges at a kart,
 * falls and plants itself, or clamps onto the kart it hit and orbits. */
typedef struct HarisenbonWork HarisenbonWork;
struct HarisenbonWork {
    /* 0x000 */ unsigned char phase;  /* enum HarisenbonPhase; once bound: 1 to hit
                                       * the kart again on fade-out */
    /* 0x001 */ unsigned char rebound;  /* bound with a hit rebound */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float groundY;
    /* 0x018 */ union {
        float height;  /* flying: height above the ground */
        float tetherScale;  /* pulled back to the kart */
    } u18;
    /* 0x01C */ unsigned char pad_01C[0x18];
    /* 0x034 */ union {
        Vec anchor;  /* the hand joint / launch point, then the planted offset */
        Vec vel;  /* bound: rebound velocity */
    } u34;
    /* 0x040 */ Vec offset;  /* bound: position in the kart's frame */
    /* 0x04C */ struct DrawEffect *smoke;
    /* 0x050 */ unsigned char pad_050[0xC];
    /* 0x05C */ struct ItemObject *children[2];  /* the B and C parts */
    /* 0x064 */ unsigned char pad_064[0x18];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_HARISENBONWORK_H */
