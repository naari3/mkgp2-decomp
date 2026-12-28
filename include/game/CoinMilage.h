#ifndef GAME_COINMILAGE_H
#define GAME_COINMILAGE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CoinMilestone;

extern "C" {

int CalcEarnedCoins(void);
int CoinMilestone_FindIndex(int mileage);
struct CoinMilestone *CoinMilestone_Get(int index); /* 0 outside 0..92 */
int GetChallengeCoins(void);
void SetChallengeCoins(int coins);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/PlayerData.h"

extern "C" {

void AddChallengeCoins(void);
void CheckEarnedCoinMilestones(PlayerData *pd);
int CoinMilestone_GetChara(int id);
int CoinMilestone_GetTicket(int id);
int CoinMilestone_PopUnlocked(void);
int CoinTicket_GetAnimId(int i);
const char *CoinTicket_GetText(int id);
int GetBaseCoins(void);
int GetTaTimeBonus(void);
int GetCoinMilageBeforeRace(void);
int GetEarnedCoins(void);
int GetTaExtraBonus(void);
int GetPositionBonus(void);
int GetCoinGoalBonus(void);

}

#endif /* GAME_COINMILAGE_H */
