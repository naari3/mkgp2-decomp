#ifndef GAME_CREDITMGR_H
#define GAME_CREDITMGR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#include "game/CreditIds.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CREDITMGR_OWNER /* the callers' view; CreditMgr.c defines it as `int CreditMgr_AcceptorIsAbsent(void)` */
unsigned char CreditMgr_AcceptorIsAbsent(void);
#endif
#ifndef CREDITMGR_OWNER /* the callers' view; CreditMgr.c defines it as `int CreditMgr_GetCoinCount(unsigned char noClamp)` */
int CreditMgr_GetCoinCount(int a, int b);
#endif
int CreditMgr_GetCoinsPerCredit(int);
int CreditMgr_GetCoinsNeeded(int slot);
int CreditMgr_GetPlayState(int slot);
int CreditMgr_PollAcceptor(void);
#ifndef CREDITMGR_OWNER /* the callers' view; CreditMgr.c defines it as `int CreditMgr_SetActiveSlot(int slot)` */
void CreditMgr_SetActiveSlot(int slot);
#endif
#ifndef CREDITMGR_OWNER /* the callers' view; CreditMgr.c defines it as `int CreditMgr_TryConfirmPlay(int slot)` */
unsigned char CreditMgr_TryConfirmPlay(int slot);
#endif

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
#ifndef CREDITMGR_OWNER /* the callers' view; CreditMgr.c is C, which has no bool, and defines an unsigned char */
extern bool g_creditReadyAtTitle;
#endif
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#ifdef __cplusplus
extern "C" {
#endif

void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int joined);
void CreditMgr_PollInsertAndPlay(unsigned char silent);
int CreditMgr_ResetState(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CREDITMGR_H */
