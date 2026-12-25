#ifndef GAME_RANKLOG_H
#define GAME_RANKLOG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clRankLog;

struct clRankLog;
#ifdef __cplusplus
extern "C" {
#endif

#ifndef RANKLOG_OWNER /* the callers' view; RankLog.cpp defines it as `void RankLog_OnRoundComplete(void)` */
void RankLog_OnRoundComplete(clRankLog *log);
#endif
void RankLog_Reset(clRankLog *);
void RankLog_SetRaceResult(clRankLog *stats, int display, int pos, int time);
#ifndef RANKLOG_OWNER /* the callers' view; RankLog.cpp defines it as `void TitleStats_AccumDistanceCounter(clRankLog *self, int slot, unsigned char moving)` */
void TitleStats_AccumDistanceCounter(struct clRankLog *self, int slot, unsigned char moving);
#endif
void TitleStats_ResetRaceStagingState(clRankLog *log);
void TitleTracker_ResetPerRound(clRankLog *stats, int display, int lap);
#ifndef RANKLOG_OWNER /* the callers' view; RankLog.cpp defines it as `char *get_title_name(clRankLog *self, int title, unsigned char count, int unused, int name)` */
const char *get_title_name(clRankLog *mgr, int title, int count, int chara, int name);
#endif
char *get_title_name_global(clRankLog *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RANKLOG_H */
