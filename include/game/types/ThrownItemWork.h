#ifndef GAME_TYPES_THROWNITEMWORK_H
#define GAME_TYPES_THROWNITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the thrown kart parts
 * (Item_Tick_KartPart) and the fire balls (Item_Tick_FireBall). */
typedef struct ThrownItemWork ThrownItemWork;
struct ThrownItemWork {
    /* 0x000 */ unsigned char applyTransform;  /* push position/rotation to the sprite */
    /* 0x001 */ union {
        unsigned char bounces;    /* fire ball in flight: bounces left off walls */
        unsigned char directHit;  /* after a kart hit: it struck, and was not blocked */
    };
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float frame;  /* animation / pulse frame */
    /* 0x018 */ union {
        float groundY;
        float tether;
    };
    /* 0x01C */ float tetherScale;
    /* 0x020 */ unsigned char pad_020[0x14];
    /* 0x034 */ Vec anchor;  /* launch point; rebound direction */
    /* 0x040 */ Vec offset;  /* position relative to the hit kart */
    /* 0x04C */ struct DrawEffect *fx;   /* DrawEffect following the item */
    /* 0x050 */ struct DrawEffect *fx2;
    /* 0x054 */ unsigned char pad_054[0x28];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_THROWNITEMWORK_H */
