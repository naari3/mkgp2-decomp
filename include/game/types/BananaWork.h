#ifndef GAME_TYPES_BANANAWORK_H
#define GAME_TYPES_BANANAWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

struct ItemObject;

/* BananaWork::variant. */
enum BananaVariant {
    BANANAKIND_BANANA,
    BANANAKIND_GOLD_BANANA,
    BANANAKIND_JUMBO_BANANA,
    BANANAKIND_BANANA_HOU_2_HIT,
    BANANAKIND_DOKU_BANANA_HOU_2_HIT
};

/* Work area (ItemObject::work) of the banana kinds 0x32..0x36
 * (Item_Tick_BananaTriple and its state ticks). */
typedef struct BananaWork BananaWork;
struct BananaWork {
    /* 0x000 */ unsigned char applyTransform;  /* push position/rotation to the sprite */
    /* 0x001 */ union {
        unsigned char landed;   /* lying on the ground */
        unsigned char rebound;  /* stuck on a kart: bounce off it first */
    };
    /* 0x002 */ unsigned char directHit;
    /* 0x003 */ unsigned char variant;         /* enum BananaVariant */
    /* 0x004 */ unsigned int timers[4];        /* [0] life / hit registry id, [1] settle, [2] tracking */
    /* 0x014 */ float height;
    /* 0x018 */ union {
        float groundY;
        float lift;
    } u18;
    /* 0x01C */ unsigned char pad_01C[0x18];
    /* 0x034 */ Vec delta;   /* offset from the kart it orbits or sticks to */
    /* 0x040 */ Vec offset;  /* stuck on a kart: rebound offset */
    /* 0x04C */ struct DrawEffect *chained;  /* the gold banana's spark effect */
    /* 0x050 */ unsigned char pad_050[0x2C];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x10];
    /* 0x090 */ unsigned char active;
    /* 0x091 */ unsigned char pad_091[0x7];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;  /* stuck on a kart: that kart */
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_BANANAWORK_H */
