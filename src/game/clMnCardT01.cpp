/* clMnCardT01 (0x801FB720..0x801FC614): the card menu's buy screen: asks
 * whether to buy a card and, once the coins are in, writes a new one. */
#include "game/ItemDisplay.h"
#include "game/GameIds.h"
#include "game/FlowPanelMsg.h"
#include "game/CardRwResult.h"
#include "game/ChoicePanelClass.h"
#include "game/types/clMnCardT01.h"
#include "game/clMnCardT01.h"
#include "game/types/clButtonLamp.h"
#include "game/types/PlayerData.h"
#include "game/types/Sprite.h"
#include "game/singleton.h"
#include "game/TextRenderer.h"
#include "game/ChoicePanelInline.h"
extern "C" {
#include "game/clMnSetting.h"
#include "game/CardSave_Tick.h"
#include "game/Sci2CardRW.h"
#include "game/clCardErrCheck.h"
#include "game/CreditMgr.h"
#include "game/clMnPopup.h"
#include "game/ContinueScene.h"
}
inline void clIntCounter::TickFade() {
    Step();
}
/* The item the new card earned stays up until the fader ends or a button is
 * pressed; then the window closes. */
inline void clMnCardT01::StepSaveFade(clMenuInput *input) {
    clIntCounter *f = this->fader.get();
    f->TickFade();
    if (input->held == 1 || this->fader->Done()) {
        this->window->Close();
        this->subState = clMnCardT01::SAVE_WAIT_POPUP;
    }
}
static inline void UpdateKart(FlowPanel *kart) {
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    kart->Update(input->dir != 0);
}

extern "C" {
#include "game/UISeHelpers.h"
#include "game/types/FlowPanel.h"
#include "game/CreditReady.h"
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

clMnCardT01::clMnCardT01(int id) :
    clMnCardT0Interface(id), resumeState(STATE_MAIN), creditReady(0), retries(0),
    coins(CreditMgr_GetCoinCount(0, -1)), readyShown(0), lightTimer(0), counter(0), window(new FlowPanel),
    prompt(new SpritePairOwner(0x74, 0x4A, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 4)) {
    clMenuInput *in;
    int jp;
    in = teSingleton<clMenuInput>::GetInstance();
    in->SetEnabled(1);
    int initialTimer = g_cardMenuTimeouts[1];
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
    prompt->Reset();
    prompt->SetFrontPos(346.0f, 454.0f);
    prompt->SetFrontHandlePos(400.0f, 450.0f);
    prompt->SetBackPos(193.0f, 450.0f);
    prompt->SetBackHandlePos(244.0f, 450.0f);
    prompt->Tick();
    prompt->FadeIn();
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

void clMnCardT01::Finish() {
    delete this;
}
/* STATE_MAIN: the buy (cursor 0) / don't buy (cursor 1) choice. Inserted
 * coins restart the timer, and the first time the credit for a card is
 * complete while the cursor is on don't buy, the cursor moves to buy.
 * Proceed on buy with the credit complete starts writing the new card
 * (STATE_SAVE) and sets up the item window; without it, it shows the coin
 * counter and waits. Proceed on don't buy finishes. When the timer runs
 * out the cursor moves to don't buy and the screen finishes. */
void clMnCardT01::Select() {
    clMenuInput *input;
    unsigned char creditReady;
    input = teSingleton<clMenuInput>::GetInstance();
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
                counter->Show();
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
    prompt->FadeOut();
    ChoicePanel_Close(detail);
    UiSE_Decide2();
    state = STATE_SAVE;
    subState = SAVE_WRITE;
    card_save_trigger(0);
    if (window->state) {
        window->Close();
    }
    if (g_playerData.HasExtraItem() == 1) {
        window->SetLayout(FLOWMSG_GOLD_ITEM);
    } else {
        window->SetLayout(FLOWMSG_BASIC_ITEM);
    }
}

/* The yes/no panel shows the choice of YES while the fader runs; then the
 * screen goes back to resumeState with the cursor on YES. ChooseNo is the
 * same for NO. */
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
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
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
        clIntCounter *f = fader.get();
        f->TickFade();
        if (fader->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) {
                timer = g_cardMenuRetryTimeouts[1] + 1;
            }
            this->coins = coins;
            unsigned char ready;
            ready = CardCreditReady();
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
        clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
        switch (subState) {
        case SAVE_WRITE:
            if (CardSave_Tick()) {
                switch (CardErr_CheckNewCardSave(Sci2Card_GetJobResult())) {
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
            StepSaveFade(input);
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
        prompt->FadeOut();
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
            ChoicePanel_Update(detail, teSingleton<clMenuInput>::GetInstance()->dir, 0);
        }
    }
    counter->Update();
    UpdateKart(window.get());
    prompt->Tick();
}

void clMnCardT01::Draw() {
    if (detail) {
        ChoicePanel_Draw(detail);
    }
    if (counter) {
        counter->Draw();
    }
    window->Draw();
    prompt->Draw();
}

extern "C" {
/* 8-aligned in the original: probably the first object of a TU */
const char *g_noCardWarningText[2][3] = {
    "作らない場合、今回レースで獲得した", "マリオコインはすべてなくなります。", " ",
    "If you do not have a card,", "you will lose all MARIO COIN", "received in this race."
};
}
