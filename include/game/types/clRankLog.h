#ifndef GAME_TYPES_CLRANKLOG_H
#define GAME_TYPES_CLRANKLOG_H

/* The title tracker singleton (game/RankLog.cpp): per-race stat counters
 * that pick the player's title after a race. */
#include "game/types/teSingleton.h"
struct KartDriver;
class clRankLog : public teSingleton<clRankLog> {
public:
    virtual ~clRankLog();
    /* RankLog.cpp; the symbols keep the old C names (RankLog_*, TitleStats_*,
     * TitleTracker_*), which C units and callers without the class still use. */
    void initStartRace();
    void Reset();
    void ResetRaceStagingState();
    void CaptureRoundContext(int v, float f);
    void IncTotalRaces(int slot);
    void MarkAllCoursesClearedIfDistance(int slot, float dist);
    void OnItemBoxHit(int slot);
    void IncCurrentRaceScore(int slot, int unused); /* callers pass 0 */
    void OnPlayerVictory(int slot, int kind);
    void OnOpponentDefeated(int slot, int kind);
    void IncPerfectCount(int slot, int kind); /* the item's category; unused */
    void OnHit(int slot);
    void OnMatchEnd(int slot, const KartDriver *a, const KartDriver *b);
    void OnPlayerDefeated(int slot);
    void UpdateTechnicalFlag(int v);
    void ResetPerRound(int slot, int newRound);
    void SetRaceResult(int slot, int result, int score);
    bool GetTitleResult(int *title, int *param, int *name);
    char *GetTitleNameGlobal();
    char *GetTitleName(int title, unsigned char count, int unused, int name);
    void FinalizeRaceWithRankSnapshot();
    void FinalizeRacePlayCountThenTitle();
    void HandleRaceResult(int result, int running);
    void RefreshDerivedStats();
    void OnRoundComplete();
    void AccumDistanceCounter(int slot, unsigned char moving);
    void OnAttract();
    void OnRaceStart();
    void UpdatePerFrame();
};

#endif /* GAME_TYPES_CLRANKLOG_H */
