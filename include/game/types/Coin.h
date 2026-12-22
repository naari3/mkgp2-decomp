#ifndef GAME_TYPES_COIN_H
#define GAME_TYPES_COIN_H

#include "game/types/Vec.h"

/* A course coin (g_coinRows): CoinSystem_UpdateAll runs its state
 * machine, CoinSystem_RemoveCoins takes coins back from a kart. */
typedef struct CoinSpark {
    float life;  /* 0x0: frames since spawn, < 0 = idle */
    Vec offset;  /* 0x4: from the coin's current position */
} CoinSpark;

#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

typedef struct Coin {
    int mode;              /* 0x00 */
    Vec pos;               /* 0x04 */
    KartDriver *owner;       /* 0x10 */
    int count;             /* 0x14 */
    int state;             /* 0x18 */
    float timer;           /* 0x1C */
    Vec cur;               /* 0x20 */
    float rot;             /* 0x2C */
    float spin;            /* 0x30 */
    float scale;           /* 0x34 */
    unsigned char visible; /* 0x38: set while the coin is drawn */
    unsigned char pad39[3];
    float mtx[3][4];       /* 0x3C: draw matrix */
    int unused6C;           /* 0x6C: cleared by CoinSystem_Init, not read */
    CoinSpark sparks[5];   /* 0x70 */
} Coin;

#endif /* GAME_TYPES_COIN_H */
