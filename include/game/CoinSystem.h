#ifndef GAME_COINSYSTEM_H
#define GAME_COINSYSTEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

/* CoinSystem_Init's mode and Coin::mode: which coin the course shows. Only
 * Mario coins count for the card (g_coinsCollectedBySlot); without a valid
 * card the course gets item coins. */
enum CoinKind {
    COIN_KIND_NONE = 0,  /* CoinSystem_Init sets up no coins */
    COIN_KIND_ITEM = 1,  /* item_coin.dat */
    COIN_KIND_MARIO = 2  /* mario_coin.dat */
};

extern "C" {

void CoinRows_DrawTimed(void);
void CoinSystem_RespawnWaitingCoins(void);
struct SpawnRow;
int CoinSystem_Init(struct SpawnRow *table, int mode);
void CoinSystem_Shutdown(void);
void CoinSystem_TimedUpdate(void);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern unsigned char g_coinChallengeBonusPending[8];
extern int g_coinsCollectedBySlot[4];
}

#include "game/types/KartDriver.h"

extern "C" {

void CoinRows_CollectAll(void);
int CoinSystem_RemoveCoins(struct KartDriver *owner, int n);

}

#endif /* GAME_COINSYSTEM_H */
