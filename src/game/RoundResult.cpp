/*
 * Round result record @ 0x8024F40C..0x8024F618.
 *
 * A single RoundResult lives in the static buffer g_roundResultBuffer (the
 * class's operator new returns it, operator delete clears it); g_roundResult
 * points at it while alive.
 */

#include "game/RoundResult.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
extern "C" {
unsigned char g_roundResultBuffer[0x24] __attribute__((aligned(32))); /* the one RoundResult */
#include "game/RaceClock.h"
#include "game/types/PlayerData.h"
#include "game/Debug.h"
#include "game/types/mem_fns.h"
#include "game/PlayerData_IsUraUnlocked.h"
unsigned char RoundCupIsCompleted(PlayerData *data, int cc, int cup, int ura);
}

#define ROUNDRESULT_IMPL
#include "game/types/RoundResult.h"
#include "game/clGame.h"

extern "C" { RoundResult *g_roundResult; int g_cc150RaceCount; }
/* The ending the next result screen plays, -1 for none (.sdata
 * 0x806D09C8). card2.cpp sets it and clGameOver.cpp clears it;
 * its place between RsContinueTaskBT.cpp's and clRubDisp.cpp's small
 * data puts the definition in this file. */
extern "C" { int g_pendingEnding = -1; }

extern "C" RoundResult *RoundResult_GetInstance(void) {
    if (g_roundResult == 0) {
        g_roundResult = new RoundResult;
    }
    return g_roundResult;
}

extern "C" void RoundResult_Destroy(void) {
    if (g_roundResult) {
        delete g_roundResult;
        g_roundResult = 0;
    }
}

/* Whether the round result screen follows: in GP after winning one of the
 * first three rounds of a cup, or for a challenge cup not yet completed once
 * its race is over; in versus after winning. */
static inline bool ShouldShowResult() {
    PlayerData *pd = &g_playerData;
    int mode = g_gameMode;
    int cup = g_cupId;
    int round = g_roundIndex;
    if (mode == GAMEMODE_GP) {
        if (cup >= CUP_MR && cup <= CUP_DN) {
            if (round >= 0 && round <= 2 && g_finalRacePosition == 0) {
                return 1;
            }
        } else {
            CcClass cc = g_ccClass;
            if (!RoundCupIsCompleted(pd, cc, cup, PlayerData_IsUraUnlocked(pd, cc)) && g_raceEnded) {
                return 1;
            }
        }
    } else if (mode == GAMEMODE_VS) {
        if (g_finalRacePosition == 0) {
            return 1;
        }
    }
    return 0;
}

void RoundResult::UpdateShowResult() { showResult = ShouldShowResult(); }

void RoundResult::operator delete(void *) { memset(g_roundResultBuffer, 0, sizeof(g_roundResultBuffer)); }
