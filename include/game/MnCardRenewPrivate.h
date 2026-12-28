#ifndef GAME_MNCARDRENEW_PRIVATE_H
#define GAME_MNCARDRENEW_PRIVATE_H
#include "game/ItemDisplay.h"
#include "game/CreditIds.h"
/* game/MnCardRenew.cpp: clMnCardRenew (types/clMnCardRenew.h) and the
 * card-renew flow it drives. */
#include "game/ChoicePanelClass.h"
#include "game/types/clButtonLamp.h"
#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"
#include "game/types/ChoicePanel.h"
#include "game/types/FlowPanel.h"
#include "game/types/CoinCounter.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clTimerDisp.h"
#include "game/types/clMnCardRenew.h"
extern "C" {
extern unsigned char g_cardRenewSaving;
extern int g_cardRenewWriteStep;
extern const int g_cardRenewFadeLength;
#include "game/clFlowItem.h"
#include "game/UISeHelpers.h"
#include "game/clMnSetting.h"
#include "game/CreditMgr.h"
void PlayerData_ResetForFlow(void); /* clGame.cpp's */
void CreditHud_SetActiveSlot(int slot); /* CreditHud.cpp's; CreditHud.h is the class's */
#include "game/MemoryManager_Alloc.h"
#include "game/CardSave_Tick.h"
#include "game/clCardErrCheck.h"
#include "game/Sci2CardRW.h"
#include "game/Debug.h"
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
