#ifndef GAME_TYPES_CLRANKLOG_H
#define GAME_TYPES_CLRANKLOG_H

/* The title tracker singleton (game/RankLog.cpp): per-race stat counters
 * that pick the player's title after a race. */
#include "game/types/teSingleton.h"
struct KartDriver;
class clRankLog : public teSingleton<clRankLog> {
public:
    virtual ~clRankLog();
    /* RankLog.cpp */
    void initStartRace();
    void Reset();
    void ResetRaceStagingState();
    void CaptureRoundContext(int v, float f);
    void IncJumpCount(int slot);
    void OnDriftEnd(int slot, float seconds);
    void OnItemBoxHit(int slot);
    void OnBoxItem(int slot, int unused); /* callers pass 0 */
    void OnItemUsed(int slot, int kind);
    void OnItemHitKart(int slot, int kind);
    void OnShieldBlock(int slot, int kind); /* the item's category; unused */
    void OnHit(int slot);
    void OnKartBump(int slot, const KartDriver *a, const KartDriver *b);
    void OnWallHit(int slot);
    void SetCourseCoinCount(int coins);
    void ResetPerRound(int slot, int newRound);
    void SetRaceResult(int slot, int result, int score);
    bool GetTitleResult(int *title, int *param, int *name);
    const char *GetTitleNameGlobal();
    const char *GetTitleName(int title, unsigned char count, int unused, int name);
    void PreFinalizeHook(int kartSlot); /* empty; car calls it each frame */
    void FinalizeRaceWithRankSnapshot();
    void FinalizeRacePlayCountThenTitle();
    void HandleRaceResult(int result, int running);
    void NokoNokoHook(int value, int text); /* empty; clCGame calls it at the cup's end */
    void RefreshDerivedStats();
    void OnRoundComplete();
    void TickWrongWay(int slot, unsigned char reversing);
    void OnAttract();
    void OnRaceStart();
    void UpdatePerFrame();
};

#endif /* GAME_TYPES_CLRANKLOG_H */
