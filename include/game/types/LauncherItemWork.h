#ifndef GAME_TYPES_LAUNCHERITEMWORK_H
#define GAME_TYPES_LAUNCHERITEMWORK_H

#include "game/types/KartDriver.h"

struct ItemObject;

/* Work area (ItemObject::work) of the launcher item ticked by Item_Tick_Pump:
 * held in the hand (Item_Pump_Held), then mounted on the kart where it swings
 * left and right, aims at the nearest kart in its cone and fires item
 * 0x9E (Item_Pump_MountedAimFire). */
typedef struct LauncherItemWork LauncherItemWork;
struct LauncherItemWork {
    /* 0x000 */ unsigned char swingRight;  /* swing direction */
    /* 0x001 */ unsigned char fire;        /* spawn the projectile this frame */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ unsigned int timers[4];    /* [0] life, [1] aim delay, [2] status check delay */
    /* 0x014 */ float swing;  /* yaw offset of the barrel */
    /* 0x018 */ float mount;  /* blend from the hand to the kart mount, 0..1 */
    /* 0x01C */ float unk_01C; /* cleared by the pump shot; nothing reads it */
    /* 0x020 */ unsigned char pad_020[0x3C];
    /* 0x05C */ struct ItemObject *child;  /* second sprite following the mount */
    /* 0x060 */ unsigned char pad_060[0xC];
    /* 0x06C */ struct AnimState *animA;  /* AnimStatePool entries scaling two joints */
    /* 0x070 */ struct AnimState *animB;
    /* 0x074 */ unsigned char pad_074[0x20];
    /* 0x094 */ void *owner;
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
};

#endif /* GAME_TYPES_LAUNCHERITEMWORK_H */
