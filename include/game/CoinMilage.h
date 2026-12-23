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
int GetCoinCount(void);
void SetCoinCount(int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COINMILAGE_H */
