#ifndef GAME_CREDITREADY_H
#define GAME_CREDITREADY_H

/* Whether the player can go on: free play, or no more coins needed for the
 * slot. The card and continue screens test it every frame. ASSUMED name. */

#include "game/CreditMgr.h"

static inline bool CreditMgr_IsReady(int slot) {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
        return 1;
    }
    if (CreditMgr_GetCoinsNeeded(slot) == 0) {
        return 1;
    }
    return 0;
}

#endif /* GAME_CREDITREADY_H */
