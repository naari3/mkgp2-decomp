#ifndef GAME_COINSYSTEM_H
#define GAME_COINSYSTEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CoinRows_DrawTimed(void);
void CourseObjects_Activate(void);
struct CoinSpawn;
int CoinSystem_Init(struct CoinSpawn *table, int mode);
void CoinSystem_Shutdown(void);
void CoinSystem_TimedUpdate(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_coinChallengeBonusPending[8];
extern int g_coinsCollectedBySlot[4];
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartDriver.h"

#ifdef __cplusplus
extern "C" {
#endif

void CoinRows_CollectAll(void);
int CoinSystem_RemoveCoins(struct KartDriver *owner, int n);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COINSYSTEM_H */
