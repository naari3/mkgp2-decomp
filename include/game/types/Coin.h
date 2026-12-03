#ifndef GAME_TYPES_COIN_H
#define GAME_TYPES_COIN_H

#include "game/types/Vec.h"

/* A course coin (g_coinRows): CoinSystem_UpdateAll runs its state
 * machine, CoinSystem_RemoveCoins takes coins back from a kart. */
typedef struct CoinSpark {
    float life;  /* 0x0: frames since spawn, < 0 = idle */
    Vec offset;  /* 0x4: from the coin's current position */
} CoinSpark;

typedef struct CoinFlags {
    unsigned char pad00[0x10];
    unsigned long long bits; /* 0x10 */
} CoinFlags;

typedef struct CoinKart {
    unsigned char pad000[0x1F4];
    int slot;              /* 0x1F4 */
    unsigned char pad1F8[0x2CC - 0x1F8];
    int coins;             /* 0x2CC */
    unsigned char human;   /* 0x2D0 */
    unsigned char pad2D1[0x304 - 0x2D1];
    CoinFlags *flags;      /* 0x304 */
} CoinKart;

typedef struct Coin {
    int mode;              /* 0x00 */
    Vec pos;               /* 0x04 */
    CoinKart *owner;       /* 0x10 */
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
    int field6C;           /* 0x6C: cleared by CoinSystem_Init, not read */
    CoinSpark sparks[5];   /* 0x70 */
} Coin;

#endif /* GAME_TYPES_COIN_H */
