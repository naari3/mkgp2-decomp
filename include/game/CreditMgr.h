#ifndef GAME_CREDITMGR_H
#define GAME_CREDITMGR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


/* Credit slots: what a credit is spent on (each has its own start cost;
 * the test menu can make the card slots free). */
#include "game/CreditPlayState.h"

enum CreditSlot {
    CREDIT_SLOT_ACTIVE = -1,      /* the slot CreditMgr_SetActiveSlot chose */
    CREDIT_SLOT_GAME = 0,
    CREDIT_SLOT_NEXT_RACE = 1,    /* one more race (clCSSceneGetRace, clCSSceneNextRace) */
    CREDIT_SLOT_CARD_BUY = 2,     /* BUY A CARD (g_backupData.freeCardBuy) */
    CREDIT_SLOT_CARD_RENEW = 3,   /* RENEW A CARD (freeCardRenew) */
    CREDIT_SLOT_CARD_REWRITE = 4  /* a card rewrite (freeCardRewrite) */
};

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
int CreditMgr_GetCreditCount(int slot);
int CreditMgr_GetPlayState(int slot);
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
extern unsigned char g_noCreditAtTitle;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CREDITMGR_H */
