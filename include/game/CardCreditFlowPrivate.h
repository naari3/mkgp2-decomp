#ifndef GAME_CARDCREDITFLOW_PRIVATE_H
#define GAME_CARDCREDITFLOW_PRIVATE_H
#include "game/ItemDisplay.h"
#include "game/CreditIds.h"
/* game/CardCreditFlow.cpp: clMnCardRenew (types/clMnCardRenew.h) and the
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
extern int g_cardRenewWriteStep; extern const int g_cardRenewFadeLength;
#include "game/clFlowItem.h"
void CoinCounter_Draw(CoinCounter*);
void FlowPanel_SetLayout(FlowPanel*,int);
void UiSE_Decide2(); void clMnSetting_Destroy(); void UiSE_SelectChange(); void UiSE_CountdownTick(int);
void PlayerData_ResetForFlow();
int CreditMgr_GetPlayState(int); int CreditMgr_GetCoinsNeeded(int); void CreditMgr_TryConfirmPlay(int);
void CreditHud_SetActiveSlot(int); void CoinCounter_Update(CoinCounter*); void CoinCounter_Show(CoinCounter*); void SpritePairOwner_dtor(SpritePairOwner*,int);
#include "game/MemoryManager_Alloc.h"
void SpritePairOwner_Tick(SpritePairOwner*);
void SpritePairOwner_Reset(SpritePairOwner*);
void card_save_trigger(int); unsigned char CardSave_Tick(); int CardErr_CheckSave(int); int CardRW_GetSubState();
int CardErr_CheckEject(int);
#include "game/Sci2CardRW.h"
void DebugPrintf(const char*,...);
}
/* True when the game can start: free play, or enough coins are in
 * (CreditMgr_GetCoinsNeeded returns the coins still missing). */
static inline bool CreditReady(clMnCardRenew *s) {
 if(CreditMgr_GetPlayState(CREDIT_SLOT_GAME)==PLAYSTATE_FREE_PLAY) return 1;
 if(CreditMgr_GetCoinsNeeded(s->slot)==0) return 1;
 return 0;
}
#endif
