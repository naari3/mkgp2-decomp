#include "game/CardCreditFlowPrivate.h"
#include "game/ChoicePanelInline.h"
#include "game/shared_param_table.h"
#include "game/popup_tables.h"
/* The head of .rodata: the tables of those shared headers (nothing here reads
 * them), then twelve zero bytes before the RTTI names, a zero vector from yet
 * another header in the original (clFlowCard.cpp has the same twelve bytes in
 * front of its sSharedParamTable copy). */
static const float sZeroVec[3] = { 0.0f, 0.0f, 0.0f };
extern "C" {
unsigned char g_cardRenewSaving;
int g_cardRenewWriteStep;
}
clMnCardRenew::clMnCardRenew(int mode_,int id) : clMnCardT0Interface(id) {
    resumeState=5; mode=mode_; delay=0; coins=CreditMgr_GetCoinCount(0,-1);
    first=1; slot=3; changing=0; unavailable=0; inputDelay=0; choice=0; text=0; mark=0;
    state=0; subState=0; timer=1201;
    CreditMgr_SetActiveSlot(slot); CreditHud_SetActiveSlot(slot);
    prompt=new CoinCounter(slot); text=new FlowPanel; mark=new SpritePairOwner(0x74,0x4a,0x1874,0x1875,3);
    SpritePairOwner_SetFrontPos(mark,346.0f,454.0f); SpritePairOwner_SetFrontHandlePos(mark,400.0f,450.0f);
    SpritePairOwner_SetBackPos(mark,193.0f,450.0f); SpritePairOwner_SetBackHandlePos(mark,244.0f,450.0f); SpritePairOwner_Reset(mark);
}

clMnCardRenew::~clMnCardRenew() {
    CreditMgr_SetActiveSlot(0); CreditHud_SetActiveSlot(0); CoinCounter_dtor(prompt,1);
    if(text) FlowPanel_Destroy(text,1);
    if(choice) delete choice;
    if(mark) SpritePairOwner_dtor(mark,1);
}

void clMnCardRenew::Select() {
    InputState *in=GetInput();
    int oldCursor=this->cursor;
    this->cursor+=in->dir;
    int cursor=this->cursor;
    if(cursor<0) this->cursor=0;
    if(cursor>1) this->cursor=1;
    int coins=CreditMgr_GetCoinCount(0,-1);
    if(this->coins!=coins) this->timer=1201;
    this->coins=coins;
    bool noCredit=CreditUnavailable(this);
    if(noCredit && this->unavailable!=noCredit && this->changing==0 && this->cursor>0) {
        this->fader.p->Set(0,15,15); this->changing=1; this->state=6; this->resumeState=5;
    }
    if(in->held==1) {
        if(this->cursor==0) {
            UiSE_Decide2();
            if(CreditMgr_GetCreditCount(this->slot)<=0) {
                this->state=10; this->subState=4; this->timer=-1; SpritePairOwner_FadeOut(this->mark);
            } else {
                CoinCounter_Show(this->prompt); this->state=8;
                if(this->first) { this->first=0; this->timer=1201; }
            }
        } else {
            UiSE_Decide2(); clMnSetting_Destroy(); g_cardRenewSaving=0;
            if((int)g_playerData.cardState==2) { PlayerData_ResetForFlow(); this->state=this->mode==1 ? 9 : 11; }
            else this->state=11;
            this->subState=0; this->timer=-1; SpritePairOwner_FadeOut(this->mark);
        }
    }
    if(this->timer>0) --this->timer;
    clTimerDisp *message=g_flowCardFader ? g_flowCardFader : (g_flowCardFader=new clTimerDisp);
    clTimerDisp_SetTime(message,(float)this->timer/60.0f);
    UiSE_CountdownTick(this->timer);
    if(oldCursor!=this->cursor) UiSE_SelectChange();
    if(this->timer<=0 && this->state==5) {
        PlayerData_ResetForFlow(); clMnSetting_Destroy();
        if(this->cursor==0) { this->fader.p->Set(0,15,15); this->state=7; this->subState=0; }
        else {
            UiSE_Decide2();
            if((int)g_playerData.cardState==2) { this->state=this->mode==1 ? 9 : 11; this->subState=0; }
            else this->state=11;
        }
        g_cardRenewSaving=0;
        clTimerDisp *message=g_flowCardFader ? g_flowCardFader : (g_flowCardFader=new clTimerDisp);
        clTimerDisp_SetTime(message,-1.0f);
        SpritePairOwner_FadeOut(this->mark);
    }
    this->unavailable=noCredit;
}

void clMnCardRenew::SelectNo() {
    ChoicePanel_Choose(this->choice,0,0); this->fader.p->Step();
    if(this->fader.p->Done()) { this->cursor=0; UiSE_Decide2(); this->state=this->resumeState; }
}

void clMnCardRenew::SelectYes() {
    ChoicePanel_Choose(this->choice,1,0); this->fader.p->Step();
    if(this->fader.p->Done()) { this->cursor=1; UiSE_Decide2(); this->state=this->resumeState; }
}

void clMnCardRenew::Eject() {
    InputState *in=GetInput();
    switch(this->subState) {
    case 0:
        if((unsigned char)(this->text->state==0)==1) {
            this->text->autoClose=0; this->subState=1; this->fader.p->Set(0,g_cardRenewFadeLength,(short)g_cardRenewFadeLength);
            if(g_cardRenewSaving==1) clFlowKart_SetupTextLayout(this->text,3); else clFlowKart_SetupTextLayout(this->text,2);
            card_eject_init(); PlayerData_Reset(&g_playerData,1);
        } break;
    case 1:
        if(card_eject_state_machine()) {
            switch(CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
            case 0: this->fader.p->Set(0,g_cardRenewFadeLength,(short)g_cardRenewFadeLength); this->subState=2; FlowPanel_Close(this->text); break;
            case 6: case 7: FlowPanel_Close(this->text); ChoicePanel_Close(this->choice); this->state=-1; break;
            }
        } break;
    case 2: this->fader.p->Step(); if(in->held==1 || this->fader.p->Done()) this->subState=3; break;
    case 3: if(this->text->state==0) this->subState=7; break;
    case 7: this->state=11; this->subState=8; break;
    }
}

void clMnCardRenew::Create() {
    InputState *in=GetInput();
    switch(this->subState) {
    case 4:
        if(this->text->state==0) {
            card_save_trigger(1); FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,10);
            this->text->autoClose=0; this->subState=5; g_cardRenewSaving=1; g_cardRenewWriteStep=0;
        } break;
    case 5:
        if(CardSave_Tick()) {
            switch(CardErr_CheckSave(Sci2Card_GetPrintErrorCode())) {
            case 0: { this->subState=6; this->fader.p->Set(0,g_cardRenewFadeLength,(short)g_cardRenewFadeLength); CreditMgr_TryConfirmPlay(this->slot); break; }
            case 6: case 7: FlowPanel_Close(this->text); if(this->choice) ChoicePanel_Close(this->choice); this->state=-1; break;
            }
        } else if(card_rw_get_substate()==2 && this->mode==1) {
            if((unsigned char)(this->text->state==0)==1) clFlowKart_SetupTextLayout(this->text,3);
        } else if(card_rw_get_substate()==3) {
            if(this->text->layout!=2) { FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,2); }
        } else if(g_cardRenewWriteStep==0) {
            if(CardRW_GetSubState()==1) { FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,2); g_cardRenewWriteStep=1; }
        } else if(g_cardRenewWriteStep==1) {
            if(CardRW_GetSubState()==2) { FlowPanel_Close(this->text); g_cardRenewWriteStep=2; }
        } break;
    case 6:
        this->fader.p->Step();
        if(in->held==1 || this->fader.p->Done()) { FlowPanel_Close(this->text); this->subState=7; } break;
    case 7:
        if(this->text->state==0) { this->state=11; this->subState=8; } break;
    }
}

void clMnCardRenew::Update() {
    InputState *in=GetInput();
    bool pressed=in->held==1;
    int oldState=this->state;
    if(oldState!=1 && oldState!=9) {
        if(pressed) this->inputDelay=10;
        if(this->inputDelay>0) { --this->inputDelay; PcbLink_GetInstance()->SetLamp0(4); }
        else PcbLink_GetInstance()->SetLamp0(1);
    }
    switch(oldState) {
    case 0:
        if(this->mode==1) {
            if((unsigned char)g_playerData.legacyCard==0) { this->slot=3; FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,9); }
            else { this->slot=4; FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,12); }
        } else {
            if((unsigned char)g_playerData.legacyCard==0) { this->slot=3; FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,8); }
            else { this->slot=4; FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,12); }
        }
        ItemDisplay_Start(ItemDisplay_GetOrCreate(),0x1ad6); CreditMgr_SetActiveSlot(this->slot);
        this->fader.p->Set(0,g_cardRenewFadeLength,(short)g_cardRenewFadeLength); this->state=1; break;
    case 1:
        if(this->text->state==0) {
            if(pressed) PcbLink_GetInstance()->SetLamp0(0); else PcbLink_GetInstance()->SetLamp0(1);
            this->fader.p->Step();
            if(this->fader.p->Done() || pressed) {
                if(Sci2Card_GetReceiptTestFlag()) {
                    FlowPanel_Close(this->text); clFlowKart_SetupTextLayout(this->text,7);
                    this->fader.p->Set(0,g_cardRenewFadeLength,(short)g_cardRenewFadeLength); this->delay=180; this->state=2;
                } else { FlowPanel_Close(this->text); this->state=3; }
            }
        } break;
    case 2:
        if(this->text->state==0) {
            if(pressed) PcbLink_GetInstance()->SetLamp0(0); else PcbLink_GetInstance()->SetLamp0(1);
            this->fader.p->Step();
            if(this->delay!=0) --this->delay;
            else if(this->fader.p->Done() || pressed) {
                FlowPanel_Close(this->text); PlayerData_ResetForFlow(); clMnSetting_Destroy();
                g_cardRenewSaving=0; this->state=9; this->subState=0;
            }
        } break;
    case 3:
        if(this->text->state==0) {
            if(!this->choice) this->choice=new ChoicePanel(0,0,5);
            this->fader.p->Set(0,30,30); this->state=4;
        } break;
    case 4:
        this->fader.p->Step();
        if(this->fader.p->Done()) {
            int coins=CreditMgr_GetCoinCount(0,-1);
            if(this->coins!=coins) this->timer=1201;
            this->coins=coins;
            unsigned char noCredit;
            if(CreditMgr_GetPlayState(0)==3) noCredit=1;
            else if(CreditMgr_GetCreditCount(this->slot)==0) noCredit=1; else noCredit=0;
            this->unavailable=noCredit; this->state=5;
            if(!this->choice) this->choice=new ChoicePanel(0,0,5);
            SpritePairOwner_FadeIn(this->mark);
        }
        DebugPrintf("%s SCN_START\n","MnCardRenew.cpp"); break;
    case 5: DebugPrintf("%s SCN_MAIN\n","MnCardRenew.cpp"); Select(); break;
    case 6: SelectNo(); break;
    case 7: SelectYes(); break;
    case 8: if(this->prompt->done==1) this->state=5; break;
    case 9: DebugPrintf("%s SCN_EJECT\n","MnCardRenew.cpp"); PcbLink_GetInstance()->SetLamp0(0); Eject(); break;
    case 10: DebugPrintf("%s SCN_CREATE\n","MnCardRenew.cpp"); Create(); break;
    case 11:
        DebugPrintf("%s SCN_FINISH\n","MnCardRenew.cpp");
        if(this->choice) ChoicePanel_Close(this->choice); this->state=12; break;
    case 12: {
        unsigned char done=0;
        if(this->list.p->entries.count<=0) done=1;
        if(this->choice) {
            if(this->choice->Closed()==1 && done==1) done=1; else done=0;
        }
        if(done==1) { this->finishState=1; this->state=-1; }
        break;
    }
    }
    this->list.p->Update(); CoinCounter_Draw(this->prompt);
    if(this->text) { FlowPanel_Update(this->text,(oldState!=10 ? (unsigned char)pressed : 0) != 0); }
    if(this->choice) {
        if(this->state==5) ChoicePanel_Update(this->choice,in->dir,pressed);
        else ChoicePanel_Update(this->choice,0,0);
    }
    SpritePairOwner_Tick(this->mark);
}

void clMnCardRenew::Draw() {
    this->list.p->Draw();
    if(this->choice) ChoicePanel_Draw(this->choice);
    if(this->text) FlowPanel_Draw(this->text);
    CoinCounter_Update(this->prompt);
    SpritePairOwner_Draw(this->mark);
}

