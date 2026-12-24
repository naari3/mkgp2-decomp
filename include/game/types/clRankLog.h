#ifndef GAME_TYPES_CLRANKLOG_H
#define GAME_TYPES_CLRANKLOG_H

/* The title tracker singleton (game/RankLog.cpp): per-race stat counters
 * that pick the player's title after a race. The including unit declares
 * teSingleton first (RankLog.cpp has its own variant that publishes the
 * instance to g_rankLog). */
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
    void IncCurrentRaceScore(int slot);
    void OnPlayerVictory(int slot, int kind);
    void OnOpponentDefeated(int slot, int kind);
    void IncPerfectCount(int slot);
    void OnHit(int slot);
    void OnMatchEnd(int slot, const KartDriver *a, const KartDriver *b);
    void OnPlayerDefeated(int slot);
    void UpdateTechnicalFlag(int v);
    void ResetPerRound(int slot, int newRound);
    void SetRaceResult(int slot, int result, int score);
};

#endif /* GAME_TYPES_CLRANKLOG_H */
