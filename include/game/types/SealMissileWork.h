#ifndef GAME_TYPES_SEALMISSILEWORK_H
#define GAME_TYPES_SEALMISSILEWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the seal missile, kinds 0x58 / 0x59
 * ("jump fuuin misile"): it rides on the thrower's kart, flies homing,
 * then clamps onto the kart it hits and drags along until it falls off. */
typedef struct SealMissileWork SealMissileWork;
struct SealMissileWork {
    /* 0x000 */ unsigned char sparkPoint;  /* which skid point sparks next */
    /* 0x001 */ unsigned char shaken;  /* the target shook it off */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float blend;  /* moving onto the kart */
        float pitchVel;  /* clamped on */
        float height;  /* flying: height above the ground */
        float groundY;  /* falling off */
        float tether;  /* pulled back to the kart */
    } u14;
    /* 0x018 */ union {
        float rollVel;  /* clamped on */
        float tetherScale;  /* pulled back to the kart */
    } u18;
    /* 0x01C */ unsigned char pad_01C[0x14];
    /* 0x030 */ int seCh;
    /* 0x034 */ Vec anchor;
    /* 0x040 */ Vec motion;
    /* 0x04C */ unsigned char pad_04C[0x30];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* 1 = throw, 2 = discard */
};

#endif /* GAME_TYPES_SEALMISSILEWORK_H */
