#ifndef GAME_CREDITIDS_H
#define GAME_CREDITIDS_H

/* The credit enums, apart from CreditMgr.h so that units with their own
 * CreditMgr declarations (MnCardRenew.cpp) can use them. */

/* Credit slots: what a credit is spent on (each has its own start cost;
 * the test menu can make the card slots free). Our names; the card ones
 * follow the test menu's BUY A CARD and RENEW A CARD lines. Seen in the
 * running game (docs/notes/guessed_names.md): 0 paid at the title, 1 on the
 * continue screen, 2 for a new card, 3 for the renewal of an old card; 4
 * only for a location test card, which no play makes (PlayerData.h,
 * locTestCard). */
enum CreditSlot {
    CREDIT_SLOT_ACTIVE = -1,      /* the slot CreditMgr_SetActiveSlot chose */
    CREDIT_SLOT_GAME = 0,
    CREDIT_SLOT_NEXT_RACE = 1,    /* one more race (clCSSceneGetRace, clCSSceneNextRace) */
    CREDIT_SLOT_CARD_BUY = 2,     /* BUY A CARD (g_backupData.freeCard.buy) */
    CREDIT_SLOT_CARD_RENEW = 3,   /* RENEW A CARD (freeCardRenew) */
    CREDIT_SLOT_CARD_REWRITE = 4  /* a card rewrite (freeCardRewrite) */
};

/* CreditMgr_GetPlayState: AmCoin_CanStart's answer, or FREE_PLAY when the
 * coin board has no credit string (free play is set). Our names, from
 * that use. */
enum CreditPlayState {
    PLAYSTATE_NO_COIN = 0,   /* no credit and no coin in */
    PLAYSTATE_PARTIAL = 1,   /* some coins or credit, not enough to start */
    PLAYSTATE_CAN_START = 2, /* enough credit for the start cost */
    PLAYSTATE_FREE_PLAY = 3
};

#endif /* GAME_CREDITIDS_H */
