/* clMnCardT01 (0x801FB720..0x801FC614): the card menu's buy screen: asks
 * whether to buy a card and, once the coins are in, writes a new one. */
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
#include "game/clCardErrCheck.h"
#include "game/CreditMgr.h"
#include "game/clMnPopup.h"
#include "game/ContinueScene.h"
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
#include "game/FlowPanel.h"
}
/* 1 when the card can be bought now: free play, or enough coins are in. */
static inline unsigned char CardCreditReady() {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
        return 1;
    }
    if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_BUY) == 0) {
        return 1;
    }
    return 0;
}

clMnCardT01::clMnCardT01(int id)
    : clMnCardT0Interface(id), resumeState(STATE_MAIN), creditReady(0), retries(0), coins(CreditMgr_GetCoinCount(0, -1)),
      readyShown(0), lightTimer(0), counter(0), window(new FlowPanel),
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
    jp = isEnglishVersion() != 0;
    texts[0].SetTexture(g_noCardWarningText[jp][0]);
    texts[1].SetTexture(g_noCardWarningText[jp][1]);
    texts[2].SetTexture(g_noCardWarningText[jp][2]);
    if (jp == 1) {
        texts[0].advance = -2.0f;
        texts[1].advance = -2.0f;
        texts[2].advance = -2.0f;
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
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
    if (detail) {
        delete detail;
    }
    delete counter;
    delete[] texts;
    CreditMgr_SetActiveSlot(0);
    CreditHud_SetActiveSlot(0);
    ButtonLamp_SetMode(LAMP_OFF);
}

extern "C" clMnCardT01 *clMnCardT01_Create(int id) { return new clMnCardT01(id); }

void clMnCardT01::Finish() { delete this; }
void clMnCardT01::Select() {
    InputState *input;
    unsigned char creditReady;
    input = MenuInput_Get();
    int result = detail->Choice();
    bool ready = result == 0;
    int old = cursor;
    cursor += input->dir;
    int selection = cursor;
    if (selection < 0) {
        cursor = 0;
    }
    if (selection > 1) {
        cursor = 1;
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) {
        timer = g_cardMenuRetryTimeouts[1] + 1;
    }
    this->coins = coins;
    creditReady = CardCreditReady();
    if (creditReady && this->creditReady != creditReady && !readyShown && cursor > 0) {
        fader->Set(0, 15, 15);
        readyShown = 1;
        state = STATE_CHOOSE_YES;
        resumeState = STATE_MAIN;
    }
    if (input->held == 1) {
        if (cursor == 0) {
            if (creditReady) {
                if (CreditMgr_GetCoinsNeeded(2) <= 0) {
                    goto purchase;
                }
            } else {
                CoinCounter_Show(counter);
                state = STATE_WAIT_PROMPT;
                if (!creditReady && !ready) {
                    if (retries < 1) {
                        retries++;
                        timer = g_cardMenuRetryTimeouts[1] + 1;
                    }
                    ChoicePanel_Choose(detail, 0, 0);
                }
            }
        } else {
            state = STATE_FINISH;
            ChoicePanel_Close(detail);
        }
    }
    if (timer > 0) {
        timer--;
    }
    TimerDisp_GetOrCreate()->SetTime(timer / 60.0f);
    UiSE_CountdownTick(timer);
    if (old != cursor) {
        UiSE_SelectChange();
    }
    if (timer <= 0) {
        if (cursor == 0) {
            fader->Set(0, 15, 15);
            state = STATE_CHOOSE_NO;
            resumeState = STATE_FINISH;
            ChoicePanel_Close(detail);
        } else {
            UiSE_Decide2();
            state = STATE_FINISH;
            ChoicePanel_Close(detail);
        }
    }
    this->creditReady = creditReady;
    return;
purchase:
    ItemDisplay_GetOrCreate()->Hide();
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
    prompt.p->FadeOut();
    ChoicePanel_Close(detail);
    UiSE_Decide2();
    state = STATE_SAVE;
    subState = SAVE_WRITE;
    card_save_trigger(0);
    if (*(int *)window.get()) {
        window->Close();
    }
    if (g_playerData.HasExtraItem() == 1) {
        FlowPanel_SetLayout(window.get(), FLOWMSG_GOLD_ITEM);
    } else {
        FlowPanel_SetLayout(window.get(), FLOWMSG_BASIC_ITEM);
    }
}

void clMnCardT01::ChooseYes() {
    ChoicePanel_Choose(detail, 0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = resumeState;
    }
}
void clMnCardT01::ChooseNo() {
    ChoicePanel_Choose(detail, 1, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = resumeState;
    }
}

void clMnCardT01::Update() {
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    if (input->held == 1) {
        lightTimer = 10;
    }
    if (lightTimer > 0) {
        lightTimer--;
        ButtonLamp_SetMode(LAMP_FLICKER);
    } else {
        ButtonLamp_SetMode(LAMP_ON);
    }
    switch (state) {
    case STATE_CLOSED:
        break;
    case STATE_OPEN:
        detail = new ChoicePanel(0, 0, 4);
        detail->SetRect(213.0f, 270.0f, 426.0f, 270.0f);
        fader->Set(0, 30, 30);
        state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN: {
        clIntCounter *f = (clIntCounter *)fader.get();
        BuyFadeTick(f);
        if (((clIntCounter *)fader.get())->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) {
                timer = g_cardMenuRetryTimeouts[1] + 1;
            }
            this->coins = coins;
            unsigned char ready;
            if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
                ready = 1;
            } else if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_BUY) == 0) {
                ready = 1;
            } else {
                ready = 0;
            }
            creditReady = ready;
            state = STATE_MAIN;
        }
        break;
    }
    case STATE_MAIN:
        Select();
        break;
    case STATE_CHOOSE_YES:
        ChooseYes();
        break;
    case STATE_CHOOSE_NO:
        ChooseNo();
        break;
    case STATE_SAVE: {
        InputState *input = SINGLETON_INSTANCE(g_pInputState);
        switch (subState) {
        case SAVE_WRITE:
            if (CardSave_Tick()) {
                switch (CardErr_CheckSaveAlt(Sci2Card_GetPrintErrorCode())) {
                case CARDACT_NONE:
                    subState = SAVE_SHOW_ITEM;
                    fader->Set(0, g_mnFadeFrames, (short)g_mnFadeFrames);
                    CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_BUY);
                    break;
                case CARDACT_ERROR_LINK:
                case CARDACT_ERROR_DEVICE:
                    window->Close();
                    state = STATE_CLOSED;
                    break;
                }
            }
            break;
        case SAVE_SHOW_ITEM: {
            StepSaveFade(this, input);
            break;
        }
        case SAVE_WAIT_POPUP:
            if (MsgPopup_GetCurrent() == -1) {
                window->Close();
                state = STATE_FINISH;
            }
            break;
        }
        break;
    }
    case STATE_WAIT_PROMPT:
        if (counter->done == 1) {
            state = STATE_MAIN;
        }
        break;
    case STATE_FINISH:
        prompt.p->FadeOut();
        TimerDisp_GetOrCreate()->SetTime(-1.0f);
        if (detail->state == 6) {
            state = STATE_DONE;
        }
        break;
    case STATE_DONE:
        finishState = 1;
        state = STATE_CLOSED;
        break;
    }
    if (state >= STATE_FADE_IN && state < STATE_SAVE) {
        TextRenderer_Draw(TextRenderer_GetInstance(), texts, 4);
        TextRenderer_Draw(TextRenderer_GetInstance(), &texts[1], 4);
        TextRenderer_Draw(TextRenderer_GetInstance(), &texts[2], 4);
    }
    if (detail) {
        if (state == 5) {
            ChoicePanel_Update(detail, 0, 0);
        } else {
            ChoicePanel_Update(detail, SINGLETON_INSTANCE(g_pInputState)->dir, 0);
        }
    }
    CoinCounter_Update(counter);
    UpdateKart(window.get());
    SpritePairOwner_Tick(prompt.p);
}

void clMnCardT01::Draw() {
    if (detail) {
        ChoicePanel_Draw(detail);
    }
    if (counter) {
        CoinCounter_Draw(counter);
    }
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
