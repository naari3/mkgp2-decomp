#ifndef GAME_TYPES_SHELLHOLDWORK_H
#define GAME_TYPES_SHELLHOLDWORK_H

#include "game/types/KartDriver.h"

/* Work area (ItemObject::work) of the shells held on the kart, kinds
 * 1..0xB, 0x89, 0x8F (ItemObject_Tick_DispatchShellGroup). */
typedef struct ShellHoldWork ShellHoldWork;
struct ShellHoldWork {
    /* 0x000 */ unsigned char fired;  /* set through ItemObject_SetByteAt0xEC: pulse again */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ float grow;  /* 0 -> 1 while it pops in, pulsing the scale */
    /* 0x018 */ unsigned char pad_018[0x18];
    /* 0x030 */ int seCh;
    /* 0x034 */ unsigned char pad_034[0x18];
    /* 0x04C */ unsigned char *trail;  /* kind 8: DrawEffect trail */
    /* 0x050 */ unsigned char pad_050[0x48];
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ unsigned char pad_09C[0x4];
    /* 0x0A0 */ signed char release;  /* the hold flag */
};

#endif /* GAME_TYPES_SHELLHOLDWORK_H */
