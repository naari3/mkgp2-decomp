#ifndef GAME_PLAYERDATACARD_H
#define GAME_PLAYERDATACARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PlayerData;

extern "C" {

/* The round tests below read PlayerData::cupRank (types/PlayerData.h):
 * round r of a cup counts as cleared once cupRank reaches r + 1 (r + 2 for
 * the URA rounds 4-7), which RecordRoundClear sets when the round is won.
 * Each returns 1 or 0, and 0 for a class or cup out of range. */
/* The current cup's (g_ccClass, g_cupId) last round of the side being
 * played, round 3 or (g_roundIndex 4 or more) round 7, is cleared. */
unsigned char PlayerData_IsCurrentCupStageCleared(struct PlayerData *p);
/* RankLog's title checks read the streak as a signed byte; with the
 * definition's int its code changes */
int PlayerData_GetStreak(struct PlayerData *p);
/* round of cup in class cc is cleared. */
unsigned char PlayerData_HasReachedRound(struct PlayerData *pd, int cc, int cup, int round);
/* The cup itself is cleared (CUPRANK_CLEARED, or CUPRANK_URA_CLEARED with
 * ura set), which PlayerData_RecordCupClear sets. */
unsigned char RoundCupIsCompleted(struct PlayerData *p, int cc, int cup, int ura);
/* round of the current cup and class is cleared: the round screens offer
 * the cleared rounds and the first one after them. */
unsigned char RoundIsUnlocked(struct PlayerData *p, int round);
/* mode is never read; every caller passes 1 */
int card_pack(struct PlayerData *self, unsigned char *out, int mode);
/* Unpacks a card's track data (raw, CARD_TRACK_BYTES) into self: the current
 * format directly, a version 0/1 card through LegacyCardData. With publish 1
 * a good card also turns card use on. Returns 1 on success, 0 when the data
 * is missing, of an unknown version or does not unpack. */
unsigned char PlayerData_LoadFromCard(struct PlayerData *self, const void *raw, unsigned char publish);

}

#endif /* GAME_PLAYERDATACARD_H */
