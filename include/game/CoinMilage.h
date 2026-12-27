#ifndef GAME_COINMILAGE_H
#define GAME_COINMILAGE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CoinMilestone;

#ifdef __cplusplus
extern "C" {
#endif

void CalcEarnedCoins(void);
int CoinMilestone_FindIndex(int);
struct CoinMilestone *CoinMilestone_Get(int);
int GetChallengeCoins(void);
void SetChallengeCoins(int);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/PlayerData.h"

#ifdef __cplusplus
extern "C" {
#endif

void AddChallengeCoins(void);
void CheckEarnedCoinMilestones(PlayerData *pd);
int CoinMilestone_GetChara(int id);
int CoinMilestone_GetTicket(int id);
int CoinMilestone_PopUnlocked(void);
short CoinTicket_GetAnimId(int i);
const char *CoinTicket_GetText(int id);
int GetBaseCoins(void);
int GetTaTimeBonus(void);
int GetCoinMilageBeforeRace(void);
int GetEarnedCoins(void);
int GetTaExtraBonus(void);
int GetPositionBonus(void);
int GetCoinGoalBonus(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COINMILAGE_H */
