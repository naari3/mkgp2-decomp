#ifndef GAME_CREDITPLAYSTATE_H
#define GAME_CREDITPLAYSTATE_H

/* CreditMgr_GetPlayState: AmCoin_CanStart's answer, or FREE_PLAY when the
 * coin board has no credit string (free play is set). */
enum CreditPlayState {
    PLAYSTATE_NO_COIN = 0,   /* no credit and no coin in */
    PLAYSTATE_PARTIAL = 1,   /* some coins or credit, not enough to start */
    PLAYSTATE_CAN_START = 2, /* enough credit for the start cost */
    PLAYSTATE_FREE_PLAY = 3
};

#endif
