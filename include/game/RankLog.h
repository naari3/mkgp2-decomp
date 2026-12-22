#ifndef GAME_RANKLOG_H
#define GAME_RANKLOG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct RankLog;

#ifdef __cplusplus
extern "C" {
#endif

void RankLog_OnRoundComplete(struct RankLog *log);
void RankLog_Reset(void *);
void RankLog_SetRaceResult(void *stats, int display, int pos, int time);
void TitleStats_AccumDistanceCounter(void *stats, int display, int reverse);
void TitleStats_ResetRaceStagingState(struct RankLog *log);
void TitleTracker_ResetPerRound(void *stats, int display, int lap);
const char *get_title_name(void *mgr, int a, int b, int chara, int c);
char *get_title_name_global(void *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RANKLOG_H */
