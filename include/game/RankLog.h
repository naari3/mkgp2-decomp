#ifndef GAME_RANKLOG_H
#define GAME_RANKLOG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clRankLog;

struct clRankLog;
#ifdef __cplusplus
extern "C" {
#endif

void TitleStats_ResetRaceStagingState(clRankLog *log);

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
#ifndef TESINGLETON_OWN /* for units with their own teSingleton */
#include "game/types/clRankLog.h"
#endif
extern "C" {
#endif
/* Methods of clRankLog (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
#ifdef __cplusplus
}
#endif

#endif /* GAME_RANKLOG_H */
