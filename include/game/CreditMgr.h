#ifndef GAME_CREDITMGR_H
#define GAME_CREDITMGR_H

/* Credit manager (CreditMgr.cpp): coins, credits and the coin banner. */

#include "game/CreditIds.h"

#ifdef __cplusplus
extern "C" {
#endif

extern bool g_creditReadyAtTitle;
extern bool g_testModeActive;

bool CreditMgr_AcceptorIsAbsent(void);
void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int joined);
/* player is not used; the callers pass -1 or their player number. */
int CreditMgr_GetCoinCount(bool noClamp, int player);
int CreditMgr_GetCoinsNeeded(int slot);
int CreditMgr_GetCoinsPerCredit(int slot);
int CreditMgr_GetPlayState(int slot);
int CreditMgr_PollAcceptor(void);
void CreditMgr_PollInsertAndPlay(unsigned char silent);
/* initialized is not used; GameBoot_Init passes 1 when it had to write a fresh backup. */
int CreditMgr_ResetState(int initialized);
bool CreditMgr_SetActiveSlot(int slot);
bool CreditMgr_TryConfirmPlay(int slot);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CREDITMGR_H */
