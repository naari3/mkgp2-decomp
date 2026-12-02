#ifndef GAME_TYPES_HELDPROPWORK_H
#define GAME_TYPES_HELDPROPWORK_H

#include "game/types/KartDriver.h"

struct ItemObject;

/* Work area (ItemObject::work) of the handheld item kinds 0x16..0x1D
 * (ItemObject_Tick_Dispatch16To1d): held at the driver's hand joint until
 * `release` is set. */
typedef struct HeldPropWork HeldPropWork;
struct HeldPropWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float fade;   /* fade-in alpha, 0..1 */
    /* 0x018 */ float phase;  /* kind 0x19: pulse frame, kind 0x1C: flicker angle */
    /* 0x01C */ unsigned char pad_01C[0x30];
    /* 0x04C */ unsigned char *fx;  /* DrawEffect driven from a named joint */
    /* 0x050 */ unsigned char pad_050[0xC];
    /* 0x05C */ struct ItemObject *child;  /* kind 0x1B: second sprite */
    /* 0x060 */ unsigned char pad_060[0x38];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char release;
};

#endif /* GAME_TYPES_HELDPROPWORK_H */
