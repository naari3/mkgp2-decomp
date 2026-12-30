#ifndef GAME_TYPES_COIN_H
#define GAME_TYPES_COIN_H

#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

/* A course coin (g_coinRows): CoinSystem_UpdateAll runs its state
 * machine, CoinSystem_RemoveCoins takes coins back from a kart. */
struct CoinSpark {
    float life;  /* 0x0: frames since spawn, < 0 = idle */
    Vec offset;  /* 0x4: from the coin's current position */
};

/* Coin::state, the step CoinSystem_UpdateAll runs. 8..10 have code there
 * (8/9 behave as 5/6, 10 homes with a shorter lead and catch radius) but
 * nothing in main.dol sets them. */
enum CoinState {
    COIN_RESPAWN_WAIT = 0, /* timer counts down, then the coin rises */
    COIN_RISE = 1,
    COIN_IDLE = 2,         /* spinning, can be picked up */
    COIN_COLLECT = 3,      /* counted for the owner, sparkles over the kart */
    COIN_HELD = 4,         /* hidden, held by the owner */
    COIN_DROP_WAIT = 5,    /* lost by the owner, staggered delay */
    COIN_DROP = 6,         /* flies off the kart, then respawn wait */
    COIN_HOMING = 7,       /* pulled to a kart that has the coin magnet */
    COIN_DROP_WAIT_2 = 8,
    COIN_DROP_2 = 9,
    COIN_HOMING_NEAR = 10
};

enum { COIN_SPARKS = 5 };

struct Coin {
    int mode;              /* 0x00: enum CoinKind (CoinSystem.h) */
    Vec pos;               /* 0x04 */
    KartDriver *owner;       /* 0x10 */
    int count;             /* 0x14 */
    int state;             /* 0x18: CoinState */
    float timer;           /* 0x1C */
    Vec cur;               /* 0x20 */
    float rot;             /* 0x2C */
    float spin;            /* 0x30 */
    float scale;           /* 0x34 */
    unsigned char visible; /* 0x38: set while the coin is drawn */
    float mtx[3][4];       /* 0x3C: draw matrix */
    int unused6C;           /* 0x6C: cleared by CoinSystem_Init, not read */
    CoinSpark sparks[COIN_SPARKS]; /* 0x70 */
    void WrapSpin();
    void StartHoming();
    void StartCollect();
    void Rise();
    void WaitRespawn();
    void WaitDrop();
    void CountForOwner();
    void AgeSparks();
    void ReturnToRow();
};

#endif /* GAME_TYPES_COIN_H */
