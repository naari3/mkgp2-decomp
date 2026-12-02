#ifndef GAME_TYPES_CLMNCARDRENEW_H
#define GAME_TYPES_CLMNCARDRENEW_H
#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"
#pragma auto_inline off
struct CardChoice {
    char pad0[0x10]; int state; char tail[0x78];
    CardChoice(int,int,int);
};
struct CardText {
    int state,layout; char pad8[0x19]; unsigned char flag21; char tail[0x46];
    CardText();
};
struct CreditPrompt { char pad0[8]; unsigned char done; char tail[7]; CreditPrompt(int); };
struct CreditMark { char opaque[0x20]; CreditMark(int,int,int,int,int); };
struct CreditMessage { char opaque[0x5c]; CreditMessage(); };
struct clMnCardRenew : clMnCardT0Interface {
    int resumeState,mode,delay,coins;
    unsigned char first; char pad39[3]; int slot;
    unsigned char changing,unavailable; char pad42[2]; int inputDelay;
    CreditPrompt *prompt; CardChoice *choice; CardText *text; CreditMark *mark;
    clMnCardRenew(int mode,int id);
    virtual ~clMnCardRenew();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void Create();
    void Eject();
    void SelectYes();
    void SelectNo();
    void Select();
};
struct CreditDisplay { char pad[8]; int mode; void SetMode(int v) { mode=v; } };
extern "C" {
extern PlayerData g_playerData;
extern unsigned char g_cardRenewSaving;
extern int g_cardRenewWriteStep; extern const int lbl_806D1A98;
extern CreditMessage *g_flowCardFader;
extern char CardCreditFlow_rodata_803EEF00[];
extern void *CardCreditFlow_vtable_804EE714[];
extern const float lbl_806DBE34,lbl_806DBE38,lbl_806DBE3C,lbl_806DBE48,lbl_806DBE4C,lbl_806DBE50,lbl_806DBE54,lbl_806DBE58;
void ChoicePanel_Draw(CardChoice*); void FlowPanel_Draw(CardText*); void CoinCounter_Update(CreditPrompt*); void SpritePairOwner_Draw(CreditMark*);
void FlowPanel_Update(CardText*,int); void FlowPanel_Close(CardText*); void clFlowKart_SetupTextLayout(CardText*,int);
void ChoicePanel_Close(CardChoice*); void ChoicePanel_Choose(CardChoice*,int,int); void ChoicePanel_Update(CardChoice*,int,bool);
void UiSE_Decide2(); void clMnSetting_Destroy(); void UiSE_SelectChange(); void UiSE_CountdownTick(int);
void PlayerData_ResetForFlow(); void PlayerData_Reset(PlayerData *,int);
CreditDisplay *PcbLink_GetInstance();
int CreditMgr_GetPlayState(int); int CreditMgr_GetCreditCount(int); void CreditMgr_TryConfirmPlay(int);
void CreditHud_SetActiveSlot(int); void CoinCounter_Draw(CreditPrompt*); void CoinCounter_Show(CreditPrompt*);
void CoinCounter_dtor(CreditPrompt*,int); void FlowPanel_Destroy(CardText*,int); void ChoicePanel_dtor(CardChoice*,int); void SpritePairOwner_dtor(CreditMark*,int);
void MemoryManager_TimedFree(void*);
void SpritePairOwner_FadeOut(CreditMark*); void SpritePairOwner_FadeIn(CreditMark*); void SpritePairOwner_Tick(CreditMark*);
void SpritePairOwner_SetFrontPos(CreditMark*,float,float); void SpritePairOwner_SetFrontHandlePos(CreditMark*,float,float); void SpritePairOwner_SetBackPos(CreditMark*,float,float); void SpritePairOwner_SetBackHandlePos(CreditMark*,float,float); void SpritePairOwner_Reset(CreditMark*);
void clTimerDisp_SetTime(CreditMessage*,float);
unsigned char Sci2Card_GetReceiptTestFlag(); void card_save_trigger(int); unsigned char CardSave_Tick(); int Sci2Card_GetPrintErrorCode(); int CardErr_CheckSave(int); int card_rw_get_substate(); int CardRW_GetSubState();
void card_eject_init(); unsigned char card_eject_state_machine(); int CardErr_CheckEject(int);
void *ItemDisplay_GetOrCreate(); void ItemDisplay_Start(void*,int); void DebugPrintf(const char*,...);
void Draw__13clMnCardRenewFv(clMnCardRenew*); void Update__13clMnCardRenewFv(clMnCardRenew*); void Create__13clMnCardRenewFv(clMnCardRenew*); void Eject__13clMnCardRenewFv(clMnCardRenew*); void SelectYes__13clMnCardRenewFv(clMnCardRenew*); void SelectNo__13clMnCardRenewFv(clMnCardRenew*); void Select__13clMnCardRenewFv(clMnCardRenew*);
}
static inline bool CreditUnavailable(clMnCardRenew *s) {
 if(CreditMgr_GetPlayState(0)==3) return 1;
 if(CreditMgr_GetCreditCount(s->slot)==0) return 1;
 return 0;
}
#endif
