#ifndef GAME_TYPES_BOUNCEITEMWORK_H
#define GAME_TYPES_BOUNCEITEMWORK_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area (ItemObject::work) of the item with model 0x92 (Item_Tick_GunyaGummi):
 * held with a squash-and-stretch anim (Item_GunyaGummi_Held), thrown (Item_GunyaGummi_Thrown),
 * squashed on landing (Item_GunyaGummi_SquashOnLanding), bouncing in place (Item_GunyaGummi_BounceInPlace) and
 * rebounding off the kart it hit (Item_GunyaGummi_ReboundOffKart). */
typedef struct BounceItemWork BounceItemWork;
struct BounceItemWork {
    /* 0x000 */ unsigned char directHit;  /* hits again when the rebound ends */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float groundY;  /* thrown: height above the ground */
        float squash;   /* landing: squash amount, 0..0.99 */
        float angle;    /* bouncing: bounce phase */
    } u14;
    /* 0x018 */ unsigned char pad_018[0x1C];
    /* 0x034 */ Vec anchor;  /* launch point; rebound direction */
    /* 0x040 */ Vec offset;  /* position relative to the hit kart */
    /* 0x04C */ unsigned char pad_04C[0x20];
    /* 0x06C */ struct AnimState *anim;  /* AnimStatePool entry while held */
    /* 0x070 */ unsigned char pad_070[0xC];
    /* 0x07C */ struct KartDriver *homing;  /* ItemWorkCommon::homing: kart homed on, cleared when deflected */
    /* 0x080 */ unsigned char pad_080[0x18];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_BOUNCEITEMWORK_H */
