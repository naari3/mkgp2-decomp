/*
 * Round result record @ 0x8024F40C..0x8024F618.
 *
 * A single RoundResult lives in the static buffer g_roundResultBuffer (the
 * class's operator new returns it, operator delete clears it); g_roundResult
 * points at it while alive.
 */

#include "game/types/size_t.h"
extern "C" {
unsigned char g_roundResultBuffer[0x24]; /* the one RoundResult */
extern const char kRoundResultDtorLog[];
extern const char kRoundResultCtorLog[];
const char kRoundResultDtorLog[] = "clRsInfomation : _dt.\n";
const char kRoundResultCtorLog[] = "clRsInfomation : _ct.\n";
extern int g_finalRacePosition;
#include "game/types/PlayerData.h"
extern PlayerData g_playerData;
#include "game/Debug.h"
void *memset(void *dst, int c, unsigned long n);
unsigned char PlayerData_AllCupsCleared3rd(PlayerData *data, int cc);
unsigned char RoundCupIsCompleted(PlayerData *data, int cc, int cup, int mode);
}

#define ROUNDRESULT_IMPL
#include "game/types/RoundResult.h"
#include "game/clGame.h"

extern "C" { RoundResult *g_roundResult; int g_cc150RaceCount; }
/* The ending the next result screen plays, -1 for none (.sdata
 * 0x806D09C8). PlayerData.cpp sets it and KartChoiceFinish.cpp clears it;
 * its place between BattleContinueScene.cpp's and ItemBanner.cpp's small
 * data puts the definition in this file. */
extern "C" { int g_pendingEnding = -1; }

void RoundResult::operator delete(void *) {
    memset(g_roundResultBuffer, 0, 0x24);
}

static inline bool ShouldShowResult() {
    PlayerData *pd = &g_playerData;
    int mode = g_gameMode;
    int cup = g_cupId;
    int round = g_roundIndex;
    if (mode == 0) {
        if (cup >= 1 && cup <= 8) {
            if (round >= 0 && round <= 2 && g_finalRacePosition == 0) {
                return 1;
            }
        } else {
            int cc = g_ccClass;
            if (!RoundCupIsCompleted(pd, cc, cup, PlayerData_AllCupsCleared3rd(pd, cc)) && g_raceEnded) {
                return 1;
            }
        }
    } else if (mode == 2) {
        if (g_finalRacePosition == 0) {
            return 1;
        }
    }
    return 0;
}

void RoundResult::UpdateShowResult() {
    this->showResult = ShouldShowResult();
}

extern "C" void RoundResult_Destroy(void) {
    if (g_roundResult) {
        delete g_roundResult;
        g_roundResult = 0;
    }
}

extern "C" RoundResult *RoundResult_GetInstance(void) {
    if (g_roundResult == 0) {
        g_roundResult = new RoundResult;
    }
    return g_roundResult;
}
