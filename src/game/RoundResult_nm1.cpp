/*
 * Round result record @ 0x8024F43C..0x8024F618.
 *
 * A single RoundResult lives in the static buffer lbl_80679E00 (placement
 * through a class operator new); g_roundResult points at it while alive.
 */

#include "game/types/size_t.h"
extern "C" {
extern unsigned char lbl_80679E00[0x24];
extern const char lbl_803F0A40[];
extern const char lbl_803F0A58[];
extern int g_gameMode;
extern int g_cupId;
extern int g_roundIndex;
extern int g_ccClass;
extern int g_finalRacePosition;
extern unsigned char g_raceEnded;
#include "game/types/PlayerData.h"
extern PlayerData g_playerData;
void DebugPrintf(const char *fmt, ...);
void *memset(void *dst, int c, unsigned long n);
unsigned char PlayerData_AllCupsCleared3rd(PlayerData *data, int cc);
unsigned char RoundCupIsCompleted(PlayerData *data, int cc, int cup, int mode);
}

struct RoundResult {
    unsigned char flag0;
    unsigned char flag1;
    unsigned char pending;
    int cup;
    int round;
    unsigned char flagC;
    unsigned char showResult;
    unsigned char flagE;
    unsigned char flagF;
    int award;
    unsigned char done;
    int coins;
    int coinGoal;
    RoundResult() {
        flag0 = 0;
        flag1 = 0;
        pending = 0;
        cup = -1;
        round = -1;
        flagC = 0;
        showResult = 0;
        flagE = 0;
        flagF = 0;
        award = -1;
        done = 0;
        coins = 0;
        coinGoal = 0;
        DebugPrintf(lbl_803F0A58);
    }
    ~RoundResult() { DebugPrintf(lbl_803F0A40); }
    static void *operator new(size_t) { void *p = lbl_80679E00; return p; }
    /* Clears the static buffer (dtor_8024F40C). */
    static void operator delete(void *);
};

extern "C" RoundResult *g_roundResult;

extern "C" RoundResult *RoundResult_GetInstance(void) {
    if (g_roundResult == 0) {
        g_roundResult = new RoundResult;
    }
    return g_roundResult;
}

