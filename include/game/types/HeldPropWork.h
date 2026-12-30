#ifndef GAME_TYPES_HELDPROPWORK_H
#define GAME_TYPES_HELDPROPWORK_H

#include "game/types/KartDriver.h"

struct ItemObject;

/* Work area (ItemObject::work) of the handheld food, mushrooms and kart gear
 * (ITEM_CAKE..ITEM_HANSYA_SHIELD) (Item_Tick_Food, _Mushroom, _KartGear): held
 * by the character's hand or the kart's hand joint (KARTJOINT_HAND) until
 * `launch` is set. */
typedef struct HeldPropWork HeldPropWork;
struct HeldPropWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float fade;  /* the mushrooms: fade-in alpha, 0..1 */
        float spin;  /* ITEM_REIKONKA: yaw added to the hand pose */
    };
    /* 0x018 */ float phase;  /* ITEM_KYODAIKA_KINOKO: pulse frame, ITEM_TOUMEI_KINOKO: flicker angle */
    /* 0x01C */ unsigned char pad_01C[0x30];
    /* 0x04C */ struct DrawEffect *fx;  /* DrawEffect driven from a named joint */
    /* 0x050 */ unsigned char pad_050[0xC];
    /* 0x05C */ struct ItemObject *child;  /* ITEM_NURUNURU_KINOKO: second sprite */
    /* 0x060 */ unsigned char pad_060[0x38];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_HELDPROPWORK_H */
