#ifndef GAME_RANKLOGINLINE_H
#define GAME_RANKLOGINLINE_H

/* Two steps between the rounds that several scenes take with the rank log,
 * where there is one. In their own header so that only their users carry
 * the inlines. */

#include "game/types/clRankLog.h"
#include "game/types/teSingleton.h"

/* Forgets what the race just run put aside. */
static inline void RankLog_DropRace()
{
    clRankLog *log = teSingleton<clRankLog>::GetInstance();
    if (log) {
        log->ResetRaceStagingState();
    }
}

/* Counts the round, then forgets the race. */
static inline void RankLog_FinishRound()
{
    clRankLog *log = teSingleton<clRankLog>::GetInstance();
    if (log) {
        log->OnRoundComplete();
        log->ResetRaceStagingState();
    }
}

#endif /* GAME_RANKLOGINLINE_H */
