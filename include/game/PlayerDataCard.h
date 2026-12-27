#ifndef GAME_PLAYERDATACARD_H
#define GAME_PLAYERDATACARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PlayerData;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char PlayerData_IsCurrentCupStageCleared(struct PlayerData *p);
#ifdef PLAYERDATA_GETSTREAK_SCHAR
/* RankLog's title checks read the streak as a signed byte; with the
 * definition's int its code changes */
signed char PlayerData_GetStreak(struct PlayerData *p);
#else
int PlayerData_GetStreak(struct PlayerData *p);
#endif
unsigned char PlayerData_HasReachedRound(struct PlayerData *p, int cc, int cup, int round);
unsigned char RoundCupIsCompleted(struct PlayerData *p, int cc, int cup, int ura);
unsigned char RoundIsUnlocked(struct PlayerData *p, int round);
void* card_pack(void* source, void* destination, int mode);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYERDATACARD_H */
