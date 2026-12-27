#ifndef GAME_PLAYERDATACARD_H
#define GAME_PLAYERDATACARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PlayerData;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char PlayerData_IsCurrentCupStageCleared(struct PlayerData *p);
/* RankLog's title checks read the streak as a signed byte; with the
 * definition's int its code changes */
int PlayerData_GetStreak(struct PlayerData *p);
unsigned char PlayerData_HasReachedRound(struct PlayerData *pd, int cc, int cup, int round);
unsigned char RoundCupIsCompleted(struct PlayerData *p, int cc, int cup, int ura);
unsigned char RoundIsUnlocked(struct PlayerData *p, int round);
/* mode is never read; every caller passes 1 */
int card_pack(struct PlayerData *self, unsigned char *out, int mode);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYERDATACARD_H */
