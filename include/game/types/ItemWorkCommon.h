#ifndef GAME_TYPES_ITEMWORKCOMMON_H
#define GAME_TYPES_ITEMWORKCOMMON_H

#include "game/types/KartDriver.h"

/* The part of the item work area (ItemObject::work) that every item kind
 * shares: the generic item code (ItemCollision_Check, ItemHit_Dispatch, the
 * item spawners) reads and writes these slots whatever the kind. The
 * per-kind work types (GreenShellWork etc.) keep the same members at the
 * same offsets. */
typedef struct ItemWorkCommon ItemWorkCommon;
struct ItemWorkCommon {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ unsigned char pad_014[0x70];
    /* 0x084 */ int contactSlot;          /* race-context slot of the kart touched, -1 = none */
    /* 0x088 */ signed char contactState;  /* 0 = no contact */
    /* 0x089 */ unsigned char pad_089[0x3];
    /* 0x08C */ unsigned int hitCooldown;
    /* 0x090 */ signed char active;
    /* 0x091 */ unsigned char pad_091[0x3];
    /* 0x094 */ void *owner;
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;
    /* 0x0A1 */ unsigned char pad_0A1[0x4F];
    /* 0x0F0 */ signed char aliased;  /* hits as another kind */
    /* 0x0F1 */ unsigned char pad_0F1[0x3];
    /* 0x0F4 */ int aliasKind;  /* that kind, 0 or 0xFF = from the alias table */
};

#endif /* GAME_TYPES_ITEMWORKCOMMON_H */
