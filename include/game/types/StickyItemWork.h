#ifndef GAME_TYPES_STICKYITEMWORK_H
#define GAME_TYPES_STICKYITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the laughing bag (Item_Tick_WaraiBukuro):
 * held and thrown (Item_WaraiBukuro_HeldThrown), then it clings to the kart it
 * hit and sways and laughs there (Item_WaraiBukuro_ClingToKart) until its time
 * is up or an item knocks it off; stopped by anything else it settles on the
 * ground (Item_WaraiBukuro_SettleOnGround). */
typedef struct StickyItemWork StickyItemWork;
struct StickyItemWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];  /* [0] life, [1] delay before it can jump off */
    /* 0x014 */ union {
        float groundY;  /* thrown or dropped: height above the ground */
        float angle;    /* clinging: sway angle */
        float tether;   /* being pulled into the kart hit */
    };
    /* 0x018 */ union {
        float amplitude;  /* clinging: sway amplitude */
        float tetherScale;
    };
    /* 0x01C */ float t;     /* clinging: move to the home offset, 0..1 */
    /* 0x020 */ float rate;  /* step of t per frame */
    /* 0x024 */ unsigned char pad_024[0x10];
    /* 0x034 */ Vec offset;  /* position relative to the kart */
    /* 0x040 */ Vec vel;
    /* 0x04C */ struct DrawEffect *fx;  /* laugh effect */
    /* 0x050 */ unsigned char pad_050[0x2C];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;  /* the kart it clings to */
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x4F];
    /* 0x0F0 */ signed char longLife;  /* cling 660 frames instead of 480 */
};

#endif /* GAME_TYPES_STICKYITEMWORK_H */
