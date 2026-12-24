#ifndef GAME_MINIGAME_H
#define GAME_MINIGAME_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/CoinTable.h"
struct clCGame;

#ifdef __cplusplus
extern "C" {
#endif

int IsUraCourseFromSubMode(void);
const float *MiniGame_GetCourseData(void);
int MiniGame_GetTimerValue(void);
int NokoNokoChallenge_CalcResultText(struct clCGame *self, unsigned char goal, int text);
union CoinTable *NokoNokoChallenge_GetCoinDivisor(void);
#ifndef MINIGAME_OWNER /* the callers' view; MiniGame.c defines it as `unsigned char NokoNokoChallenge_HandleBrakeInput(struct clCGame *self, unsigned char brake)` */
unsigned char NokoNokoChallenge_HandleBrakeInput(struct clCGame *self, int brake);
#endif
void NokoNokoChallenge_SaveResult(struct clCGame *self, int coins, unsigned int won);
int NokoNokoChallenge_TransitionToResult(struct clCGame *self);
void __dt__7clCGameFv(void *, int);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern char MiniGame_data_8048E138[];
extern unsigned int __vt__7clCGame[];
#ifdef __cplusplus
}
#endif

#endif /* GAME_MINIGAME_H */
