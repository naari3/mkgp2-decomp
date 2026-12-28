#ifndef GAME_TYPES_ORBITITEMWORK_H
#define GAME_TYPES_ORBITITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the item with model 0x8F (Item_Tick_NezumiBakudan):
 * held, thrown, then circling a fixed point on the ground (Item_NezumiBakudan_CircleOnGround);
 * on a hit it orbits the kart it hit. */
typedef struct OrbitItemWork OrbitItemWork;
struct OrbitItemWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];  /* [0] life / hit registry id, [1] hit pause, [2] settle */
    /* 0x014 */ float yaw;     /* heading around the anchor */
    /* 0x018 */ float wobble;  /* phase of the heading wobble */
    /* 0x01C */ unsigned char pad_01C[0x18];
    /* 0x034 */ Vec anchor;  /* point it circles; offset from the kart it orbits */
    /* 0x040 */ unsigned char pad_040[0xC];
    /* 0x04C */ struct DrawEffect *fx;  /* DrawEffect following the item */
    /* 0x050 */ unsigned char pad_050[0x40];
    /* 0x090 */ signed char active;
    /* 0x091 */ unsigned char pad_091[0x3];
    /* 0x094 */ void *owner;
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_ORBITITEMWORK_H */
