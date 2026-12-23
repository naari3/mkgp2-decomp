#ifndef GAME_CREDITMGR_H
#define GAME_CREDITMGR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char CreditMgr_AcceptorIsAbsent(void);
int CreditMgr_GetCoinCount(int a, int b);
int CreditMgr_GetCoinsPerCredit(int);
int CreditMgr_GetCreditCount(int slot);
int CreditMgr_GetPlayState(int slot);
void CreditMgr_SetActiveSlot(int slot);
unsigned char CreditMgr_TryConfirmPlay(int);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_noCreditAtTitle;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CREDITMGR_H */
