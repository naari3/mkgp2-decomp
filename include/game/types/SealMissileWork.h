#ifndef GAME_TYPES_SEALMISSILEWORK_H
#define GAME_TYPES_SEALMISSILEWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the jump seal missile
 * (ITEM_JUMP_FUUIN_MISILE) and the cans (Item_Tick_SealMissile): held,
 * thrown and homing, then clamped onto the kart it hit until it falls off. */
typedef struct SealMissileWork SealMissileWork;
struct SealMissileWork {
    /* 0x000 */ unsigned char sparkPoint;  /* which skid point sparks next */
    /* 0x001 */ unsigned char shaken;  /* the target shook it off */
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float blend;  /* moving onto the kart */
        float pitchVel;  /* clamped on */
        float height;  /* flying: height above the ground */
        float groundY;  /* falling off */
        float tether;  /* being pulled into the kart hit */
    };
    /* 0x018 */ union {
        float rollVel;  /* clamped on */
        float tetherScale;  /* being pulled into the kart hit */
    };
    /* 0x01C */ unsigned char pad_01C[0x14];
    /* 0x030 */ int seCh;
    /* 0x034 */ Vec anchor;
    /* 0x040 */ Vec motion;
    /* 0x04C */ unsigned char pad_04C[0x30];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_SEALMISSILEWORK_H */
