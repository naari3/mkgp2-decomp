#ifndef GAME_MNCARDRENEW_PRIVATE_H
#define GAME_MNCARDRENEW_PRIVATE_H

#include "game/clGame.h"
#include "game/types/clMnCardT01.h"
#include "game/CreditIds.h"
#include "game/types/clButtonLamp.h"
#include "game/types/clMnCardRenew.h"
#include "game/CreditMgr.h"
#include "game/types/operator_new.h"
#include "game/CardSave_Tick.h"
#include "game/clCardErrCheck.h"
#include "game/Sci2CardRW.h"

/* game/MnCardRenew.cpp: clMnCardRenew (types/clMnCardRenew.h) and the
 * card-renew flow it drives. */
extern "C" {
extern unsigned char g_cardRenewSaving;
extern int g_cardRenewWriteStep;
extern const int g_cardRenewFadeLength;
}
/* True when the game can start: free play, or enough coins are in
 * (CreditMgr_GetCoinsNeeded returns the coins still missing). */
inline bool clMnCardRenew::CreditReady() {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
        return 1;
    }
    if (CreditMgr_GetCoinsNeeded(this->slot) == 0) {
        return 1;
    }
    return 0;
}
#endif
