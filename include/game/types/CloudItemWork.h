#ifndef GAME_TYPES_CLOUDITEMWORK_H
#define GAME_TYPES_CLOUDITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the cloud missiles (Item_Tick_Kumo:
 * ITEM_RAI_UN thunder, ITEM_YUKI_GUMO snow, ITEM_AMA_GUMO rain): thrown, then
 * over the kart it hit with its weather until the timer runs out. */
typedef struct CloudItemWork CloudItemWork;
struct CloudItemWork {
    /* 0x000 */ unsigned char seLoop;  /* keep the cloud's SE playing */
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float grow;  /* over the kart: 0 -> 1 while it takes its place */
        float groundY;  /* thrown: height above the ground */
        float tether;  /* being pulled into the kart hit */
    };
    /* 0x018 */ float tetherScale;
    /* 0x01C */ unsigned char pad_01C[0x14];
    /* 0x030 */ int seCh;
    /* 0x034 */ Vec offset;
    /* 0x040 */ unsigned char pad_040[0xC];
    /* 0x04C */ struct DrawEffect *fx;  /* the cloud's effect */
    /* 0x050 */ unsigned char pad_050[0x2C];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_CLOUDITEMWORK_H */
