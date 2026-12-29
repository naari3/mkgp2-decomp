#ifndef GAME_CREDITMGR_H
#define GAME_CREDITMGR_H

/* Credit manager (CreditMgr.cpp): coins, credits and the coin banner. */

#include "game/CreditIds.h"

extern "C" {

extern bool g_creditReadyAtTitle;
extern bool g_testModeActive;

bool CreditMgr_AcceptorIsAbsent();
void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int joined);
/* player is not used; the callers pass -1 or their player number. */
int CreditMgr_GetCoinCount(bool noClamp, int player = -1);
int CreditMgr_GetCoinsNeeded(int slot);
int CreditMgr_GetCoinsPerCredit(int slot);
int CreditMgr_GetPlayState(int slot);
int CreditMgr_PollAcceptor();
void CreditMgr_PollInsertAndPlay(unsigned char silent);
/* initialized is not used; GameBoot_Init passes 1 when it had to write a fresh backup. */
int CreditMgr_ResetState(int initialized);
bool CreditMgr_SetActiveSlot(int slot);
bool CreditMgr_TryConfirmPlay(int slot);

}

/* A coin put in starts the screen's timer again. */
static inline void Menu_RestartTimerOnCoin(int &coins, int &timer, int start) {
    int now = CreditMgr_GetCoinCount(0);
    if (coins != now) {
        timer = start;
    }
    coins = now;
}

#endif /* GAME_CREDITMGR_H */
