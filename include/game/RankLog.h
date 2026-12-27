#ifndef GAME_RANKLOG_H
#define GAME_RANKLOG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clRankLog;

struct clRankLog;
#ifdef __cplusplus
extern "C" {
#endif

void RankLog_Reset(clRankLog *);
void RankLog_SetRaceResult(clRankLog *stats, int display, int pos, int time);
void TitleStats_ResetRaceStagingState(clRankLog *log);
void TitleTracker_ResetPerRound(clRankLog *stats, int display, int lap);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#ifdef __cplusplus
extern "C" {
#endif

void Empty_NokoNokoHook(int hook, int value, int text);
void RankLog_OnHit(clRankLog *, int);
void RankLog_OnMatchEnd(clRankLog *, int, struct KartDriver *, struct KartDriver *);
void RankLog_OnOpponentDefeated(struct clRankLog *log, int team, int flag);
void RankLog_OnPlayerDefeated(clRankLog *, int);
void RankLog_OnPlayerVictory(clRankLog *, int, int);
void RankLog_UpdateTechnicalFlag(struct clRankLog *, int);
void TitleStats_IncCurrentRaceScore(clRankLog *, int, int);
void TitleStats_IncPerfectCount(clRankLog *stats, int score, signed char flag);
void TitleStats_IncTotalRaces(clRankLog *stats, int score);
void TitleStats_MarkAllCoursesClearedIfDistance(clRankLog *, int, float dist);
void TitleStats_OnItemBoxHit(clRankLog *, int);
void TitleTracker_Empty_PreFinalizeHook(unsigned int tracker, int kartSlot);
struct clRankLog *TitleTracker_GetOrCreateSingleton(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#ifndef RANKLOG_NO_CLASS /* for units with their own teSingleton */
#include "game/types/clRankLog.h"
#endif
extern "C" {
#endif
/* Methods of clRankLog (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
void RankLog_OnRoundComplete(clRankLog *log);
void TitleStats_AccumDistanceCounter(struct clRankLog *self, int slot, unsigned char moving);
const char *get_title_name(clRankLog *mgr, int title, int count, int chara, int name);
char *get_title_name_global(clRankLog *);
void PlayerData_RefreshDerivedStats(clRankLog *self);
void RankLog_UpdatePerFrame(clRankLog *self);
void TitleTracker_OnAttract_Stub(clRankLog *self);
void TitleTracker_OnRaceStart_Stub(clRankLog *self);
void TitleStats_FinalizeRace_WithRankSnapshot(clRankLog *self);
void race_result_handler(clRankLog *self, int result, int running);
int get_title_result(struct clRankLog *self, int *title, int *param, int *name);
#ifdef __cplusplus
}
#endif

#endif /* GAME_RANKLOG_H */
