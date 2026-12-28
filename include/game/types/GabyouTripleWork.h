#ifndef GAME_TYPES_GABYOUTRIPLEWORK_H
#define GAME_TYPES_GABYOUTRIPLEWORK_H

#include "game/types/ItemObject.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* Work area of the triple-gabyou (thumbtack) items: the parent held over
 * the kart (GabyouTripleParent_Update) and the trio dragged behind it
 * (Item_Tick_BananaTrain). Shared slots agree with ItemWorkCommon. */
typedef struct GabyouTripleWork GabyouTripleWork;
/* Items held by one triple item (three tacks, three bananas). */
enum { TRIPLE_ITEMS = 3 };

struct GabyouTripleWork {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ unsigned int timers[4];  /* [0] trail life, [1] grace before the bus check */
    /* 0x014 */ unsigned char pad_014[0x48];
    /* 0x05C */ ItemObject *items[TRIPLE_ITEMS];  /* the three tacks */
    /* 0x068 */ ItemObject *held;      /* gabyou carried in the hand */
    /* 0x06C */ unsigned char pad_06C[0x28];
    /* 0x094 */ void *owner;
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *hitKart;  /* kart the trio hit */
    /* 0x0A0 */ signed char launch;   /* 1 = throw, 2 = drop */
    /* 0x0A1 */ unsigned char pad_0A1[0x3];
    /* 0x0A4 */ Vec launchDir;
    /* 0x0B0 */ unsigned char pad_0B0[0x40];
    /* 0x0F0 */ signed char aliased;
    /* 0x0F1 */ unsigned char pad_0F1[0x3];
    /* 0x0F4 */ int aliasKind;
};

#endif /* GAME_TYPES_GABYOUTRIPLEWORK_H */
