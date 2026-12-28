#ifndef GAME_TYPES_TERESAWORK_H
#define GAME_TYPES_TERESAWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the Teresa (Boo) item, ITEM_TERESA
 * (ItemObject_Tick_Teresa and its _GrabAndArc / _TrackToKart subs). */
typedef struct TeresaWork TeresaWork;
struct TeresaWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];  /* [0] life, [1] laugh/settle, [2] steal delay */
    /* 0x014 */ union {
        float groundY;  /* thrown: height above the ground */
        float blend;    /* tracking: approach to the target joint, 0..1 */
        float tether;   /* returning to the owner */
    } u14;
    /* 0x018 */ float tetherScale;
    /* 0x01C */ unsigned char pad_01C[0x18];
    /* 0x034 */ Vec anchor;  /* launch point / offset from the orbited item */
    /* 0x040 */ unsigned char pad_040[0x3C];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_TERESAWORK_H */
