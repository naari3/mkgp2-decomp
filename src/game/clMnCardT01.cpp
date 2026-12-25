/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
#include "game/ItemDisplay.h"
#include "game/FlowPanelMsg.h"
#include "game/CardRwResult.h"
#include "game/ChoicePanelClass.h"
#include "game/types/clMnCardT01.h"
#include "game/clMnCardT01.h"
#include "game/types/clButtonLamp.h"
#include "game/types/PlayerData.h"
#include "game/types/Sprite.h"

#include "game/singleton.h"
extern "C" {
#include "game/clMnSetting.h"

#include "game/CardSave_Tick.h"
#include "game/Sci2CardRW.h"
int CardErr_CheckSaveAlt(int);
#include "game/CreditMgr.h"
int MsgPopup_GetCurrent();
void CoinCounter_Draw(void *);
}
#include "game/TextRenderer.h"
#include "game/ChoicePanelInline.h"
static inline void BuyFadeTick(clIntCounter *f) { f->Step(); }
static inline void StepSaveFade(clMnCardT01 *self, InputState *input) {
    clIntCounter *f = (clIntCounter *)self->fader.get();
    BuyFadeTick(f);
    if (input->held == 1 || ((clIntCounter *)self->fader.get())->Done()) {
        self->window->Close();
        self->subState = clMnCardT01::SAVE_WAIT_POPUP;
    }
}
static inline void UpdateKart(FlowPanel *kart) {
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    kart->Update(input->dir != 0);
}

extern "C" {
#include "game/UISeHelpers.h"

void CoinCounter_Show(void *);

#include "game/card_save_trigger.h"
#include "game/FlowPanel.h"
}
static inline unsigned char IsCreditOnly() {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) return 1;
    if (CreditMgr_GetCreditCount(CREDIT_SLOT_CARD_BUY) == 0) return 1;
    return 0;
}

clMnCardT01::clMnCardT01(int id)
    : clMnCardT0Interface(id), resumeState(STATE_MAIN), creditOnly(0), retries(0), coins(CreditMgr_GetCoinCount(0, -1)),
      creditOnlyShown(0), lightTimer(0), counter(0), window(new FlowPanel),
      prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 4)) {
    InputState *in;
    int jp;
    in = MenuInput_Get();
    in->enabled = 1;
    in->held = 0;
    int initialTimer = g_cardMenuTimeouts[1];
    in->edge = 0;
    subState = SAVE_WRITE;
    timer = initialTimer + 1;
    cursor = 0;
    state = STATE_OPEN;
    texts = new TextManager[3];
    texts[0].font = 1;
    texts[1].font = 1;
    texts[2].font = 1;
    texts[0].SetPos(116.0f, 92.0f);
    texts[1].SetPos(116.0f, 116.0f);
    texts[2].SetPos(116.0f, 140.0f);
    jp = isJapanese() != 0;
    texts[0].SetTexture(g_noCardWarningText[jp][0]);
    texts[1].SetTexture(g_noCardWarningText[jp][1]);
    texts[2].SetTexture(g_noCardWarningText[jp][2]);
    if (jp == 1) {
        texts[0].advance = (-2.0f);
        texts[1].advance = (-2.0f);
        texts[2].advance = (-2.0f);
    }
    CreditMgr_SetActiveSlot(2);
    CreditHud_SetActiveSlot(2);
    counter = new CoinCounter(2);
    SpritePairOwner_Reset(prompt.p);
    prompt.p->SetFrontPos(346.0f, 454.0f);
    prompt.p->SetFrontHandlePos(400.0f, 450.0f);
    prompt.p->SetBackPos(193.0f, 450.0f);
    prompt.p->SetBackHandlePos(244.0f, 450.0f);
    SpritePairOwner_Tick(prompt.p);
    prompt.p->FadeIn();
    window->showBg = 1;
}

clMnCardT01::~clMnCardT01() {
    ItemMsg_Get()->SetTime(-1.0f);
    if (detail) {
        delete detail;
    }
    delete counter;
    delete[] texts;
    CreditMgr_SetActiveSlot(0);
    CreditHud_SetActiveSlot(0);
    {
        clButtonLamp *mgr = clButtonLamp_GetInstance();
        mgr->mode[0] = 0;
    }
}

extern "C" clMnCardT01 *clMnCardT01_Create(int id) {
    return new clMnCardT01(id);
}

void clMnCardT01::Finish() { delete this; }
void clMnCardT01::Select() {
    InputState *input;
    unsigned char creditOnly;
    input = MenuInput_Get();
    int result = this->detail->Choice();
    bool ready = result == 0;
    int old = this->cursor;
    this->cursor += input->dir;
    int selection = this->cursor;
    if (selection < 0) this->cursor = 0;
    if (selection > 1) this->cursor = 1;
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) this->timer = g_cardMenuRetryTimeouts[1] + 1;
    this->coins = coins;
    creditOnly = IsCreditOnly();
    if (creditOnly && this->creditOnly != creditOnly && !this->creditOnlyShown && this->cursor > 0) {
        this->fader->Set(0, 15, 15);
        this->creditOnlyShown = 1;
        this->state = STATE_CHOOSE_YES;
        this->resumeState = STATE_MAIN;
    }
    if (input->held == 1) {
        if (this->cursor == 0) {
            if (creditOnly) {
                if (CreditMgr_GetCreditCount(2) <= 0) goto purchase;
            } else {
                CoinCounter_Show(this->counter);
                this->state = STATE_WAIT_PROMPT;
                if (!creditOnly && !ready) {
                    if (this->retries < 1) {
                        this->retries++;
                        this->timer = g_cardMenuRetryTimeouts[1] + 1;
                    }
                    ChoicePanel_Choose(this->detail, 0, 0);
                }
            }
        } else {
            this->state = STATE_FINISH;
            ChoicePanel_Close(this->detail);
        }
    }
    if (this->timer > 0) this->timer--;
    ItemMsg_Get()->SetTime(this->timer / 60.0f);
    UiSE_CountdownTick(this->timer);
    if (old != this->cursor) UiSE_SelectChange();
    if (this->timer <= 0) {
        if (this->cursor == 0) {
            this->fader->Set(0, 15, 15);
            this->state = STATE_CHOOSE_NO;
            this->resumeState = STATE_FINISH;
            ChoicePanel_Close(this->detail);
        } else { UiSE_Decide2(); this->state = STATE_FINISH; ChoicePanel_Close(this->detail); }
    }
    this->creditOnly = creditOnly;
    return;
purchase:
    ItemDisplay_GetOrCreate()->Hide();
    ItemMsg_Get()->SetTime(-1.0f);
    this->prompt.p->FadeOut();
    ChoicePanel_Close(this->detail);
    UiSE_Decide2();
    this->state = STATE_SAVE;
    this->subState = SAVE_WRITE;
    card_save_trigger(0);
    if (*(int *)this->window.get()) this->window->Close();
    if (g_playerData.HasExtraItem() == 1) clFlowKart_SetupTextLayout(this->window.get(), FLOWMSG_GOLD_ITEM);
    else clFlowKart_SetupTextLayout(this->window.get(), FLOWMSG_BASIC_ITEM);
}

void clMnCardT01::ChooseYes() {
    ChoicePanel_Choose(detail, 0, 0);
    fader->Step();
    if (fader->Done()) { cursor = 0; state = resumeState; }
}
void clMnCardT01::ChooseNo() {
    ChoicePanel_Choose(detail, 1, 0);
    fader->Step();
    if (fader->Done()) { cursor = 1; state = resumeState; }
}

void clMnCardT01::Update() {
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    if (input->held == 1) this->lightTimer = 10;
    if (this->lightTimer > 0) {
        this->lightTimer--;
        clButtonLamp *m = clButtonLamp_GetInstance();
        m->mode[0] = 4;
    } else { clButtonLamp *m = clButtonLamp_GetInstance(); m->mode[0] = 1; }
    switch (this->state) {
    case STATE_CLOSED: break;
    case STATE_OPEN:
        this->detail = new ChoicePanel(0, 0, 4);
        this->detail->SetRect(213.0f, 270.0f, 426.0f, 270.0f);
        this->fader->Set(0, 30, 30);
        this->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN: {
        clIntCounter *f = (clIntCounter *)this->fader.get();
        BuyFadeTick(f);
        if (((clIntCounter *)this->fader.get())->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) this->timer = g_cardMenuRetryTimeouts[1] + 1;
            this->coins = coins;
            unsigned char credit;
            if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) credit = 1;
            else if (CreditMgr_GetCreditCount(CREDIT_SLOT_CARD_BUY) == 0) credit = 1;
            else credit = 0;
            this->creditOnly = credit;
            this->state = STATE_MAIN;
        }
        break;
    }
    case STATE_MAIN: Select(); break;
    case STATE_CHOOSE_YES: ChooseYes(); break;
    case STATE_CHOOSE_NO: ChooseNo(); break;
    case STATE_SAVE: {
        InputState *input = SINGLETON_INSTANCE(g_pInputState);
        switch (this->subState) {
        case SAVE_WRITE:
            if (CardSave_Tick()) {
                switch (CardErr_CheckSaveAlt(Sci2Card_GetPrintErrorCode())) {
                case CARDACT_NONE:
                    this->subState = SAVE_SHOW_ITEM;
                    this->fader->Set(0, g_mnFadeFrames, (short)g_mnFadeFrames);
                    CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_BUY);
                    break;
                case CARDACT_ERROR_LINK: case CARDACT_ERROR_DEVICE: this->window->Close(); this->state = STATE_CLOSED; break;
                }
            }
            break;
        case SAVE_SHOW_ITEM: {
            StepSaveFade(this, input);
            break;
        }
        case SAVE_WAIT_POPUP:
            if (MsgPopup_GetCurrent() == -1) { this->window->Close(); this->state = STATE_FINISH; }
            break;
        }
        break;
    }
    case STATE_WAIT_PROMPT:
        if (*((unsigned char *)this->counter + 8) == 1) this->state = STATE_MAIN;
        break;
    case STATE_FINISH:
        this->prompt.p->FadeOut();
        ItemMsg_Get()->SetTime(-1.0f);
        if (this->detail->state == 6) this->state = STATE_DONE;
        break;
    case STATE_DONE: this->finishState = 1; this->state = STATE_CLOSED; break;
    }
    if (this->state >= STATE_FADE_IN && this->state < STATE_SAVE) {
        TextRenderer_Draw(TextRenderer_GetInstance(), this->texts, 4);
        TextRenderer_Draw(TextRenderer_GetInstance(), &this->texts[1], 4);
        TextRenderer_Draw(TextRenderer_GetInstance(), &this->texts[2], 4);
    }
    if (this->detail) {
        if (this->state == 5) ChoicePanel_Update(this->detail, 0, 0);
        else ChoicePanel_Update(this->detail, SINGLETON_INSTANCE(g_pInputState)->dir, 0);
    }
    CoinCounter_Draw(this->counter);
    UpdateKart(this->window.get());
    SpritePairOwner_Tick(this->prompt.p);
}

extern "C" { void CoinCounter_Update(void *); }
void clMnCardT01::Draw() {
    if (detail) ChoicePanel_Draw(detail);
    if (counter) CoinCounter_Update(counter);
    window->Draw();
    prompt.p->Draw();
}

extern "C" {
/* 8-aligned in the original: probably the first object of a TU */
extern const char kMsgNoCardLoseCoinsJa1[36] = "作らない場合、今回レースで獲得した";
extern const char kMsgNoCardLoseCoinsJa2[36] = "マリオコインはすべてなくなります。";
const char *g_noCardWarningText[2][3] = {
    kMsgNoCardLoseCoinsJa1, kMsgNoCardLoseCoinsJa2, " ",
    "If you do not have a card,", "you will lose all MARIO COIN", "received in this race."
};
}
