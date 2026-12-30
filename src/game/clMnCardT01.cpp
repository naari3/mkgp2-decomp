/* clMnCardT01 (0x801FB720..0x801FC614): the card menu's buy screen: asks
 * whether to buy a card and, once the coins are in, writes a new one. */
#include "game/ItemDisplay.h"
#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/FlowPanelMsg.h"
#include "game/CardRwResult.h"
#include "game/clMnCardT01.h"
#include "game/types/clButtonLamp.h"
#include "game/PlayerData.h"
#include "game/sprite/Sprite.h"
#include "game/TextRenderer_Draw.h"
#include "game/ChoicePanelInline.h"
#include "game/clMnSetting.h"
#include "game/CardSave_Tick.h"
#include "game/Sci2CardRW.h"
#include "game/clCardErrCheck.h"
#include "game/CreditMgr.h"
#include "game/clMnPopup.h"
#include "game/UISeHelpers.h"
#include "game/types/FlowPanel.h"
#include "game/CreditReady.h"

inline void clIntCounter::TickFade() {
    Step();
}
/* The item the new card earned stays up until the fader ends or a button is
 * pressed; then the window closes. */
inline void clMnCardT01::StepSaveFade(clMenuInput *input) {
    fader->TickFade();
    if (input->held == MENUCMD_DECIDE || fader->Done()) {
        window->Close();
        subState = clMnCardT01::SAVE_WAIT_POPUP;
    }
}
static void UpdateKart(FlowPanel *kart) {
    kart->Update(teSingleton<clMenuInput>::GetInstance()->dir != 0);
}

/* 1 when the card can be bought now: free play, or enough coins are in. */
static unsigned char CardCreditReady() {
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
    coins(CreditMgr_GetCoinCount(0)), readyShown(0), lightTimer(0), counter(0), window(new FlowPanel),
    prompt(new SpritePairOwner(SPR_ANI_PEDAL_A, SPR_ANI_HANDLE_ROT, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 4)) {
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    int initialTimer = g_cardMenuTimeouts[1];
    subState = SAVE_WRITE;
    timer = initialTimer + 1;
    cursor = 0;
    state = STATE_OPEN;
    texts = new TextManager[3];
    for (int i = 0; i < 3; i++) {
        texts[i].font = 1;
    }
    texts[0].SetPos(116.0f, 92.0f);
    texts[1].SetPos(116.0f, 116.0f);
    texts[2].SetPos(116.0f, 140.0f);
    int jp = isEnglishVersion() != 0;
    texts[0].SetTexture(g_noCardWarningText[jp][0]);
    texts[1].SetTexture(g_noCardWarningText[jp][1]);
    texts[2].SetTexture(g_noCardWarningText[jp][2]);
    if (jp == 1) {
        for (int i = 0; i < 3; i++) {
            texts[i].advance = -2.0f;
        }
    }
    CreditMgr_SetActiveSlot(2);
    CreditHud_SetActiveSlot(2);
    counter = new CoinCounter(2);
    prompt->Reset();
    Prompt_PlaceAtBottom(prompt);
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

clMnCardT01 *clMnCardT01_Create(int id) { return new clMnCardT01(id); }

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
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    bool ready = detail->Choice() == 0;
    int old = cursor;
    cursor += input->dir;
    int selection = cursor;
    if (selection < 0) {
        cursor = 0;
    }
    if (selection > 1) {
        cursor = 1;
    }
    int coins = CreditMgr_GetCoinCount(0);
    if (this->coins != coins) {
        timer = g_cardMenuRetryTimeouts[1] + 1;
    }
    this->coins = coins;
    unsigned char creditReady = CardCreditReady();
    if (creditReady && this->creditReady != creditReady && !readyShown && cursor > 0) {
        fader->Set(0, 15, 15);
        readyShown = 1;
        state = STATE_CHOOSE_YES;
        resumeState = STATE_MAIN;
    }
    if (input->held == MENUCMD_DECIDE) {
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
                    detail->Choose(0, 0);
                }
            }
        } else {
            state = STATE_FINISH;
            detail->Close();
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
            detail->Close();
        } else {
            UiSE_Decide2();
            state = STATE_FINISH;
            detail->Close();
        }
    }
    this->creditReady = creditReady;
    return;
/* Paid: write the card.
 * fakematch (goto): the choice jumps behind the return. natural and tried
 * forms: see clRsContinueTask::Select (RsContinue00.cpp); none matches here
 * either (12-29). Lane 1, later 12-29: the block in place with a return is
 * 129 off. */
purchase:
    ItemDisplay_GetOrCreate()->Hide();
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
    prompt->FadeOut();
    detail->Close();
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
    detail->Choose(0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = resumeState;
    }
}
void clMnCardT01::ChooseNo() {
    detail->Choose(1, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = resumeState;
    }
}

/* The decide button flickers the lamp for 10 frames. Opens the choice,
 * then follows the coins and the yes / no until the card is bought and
 * written or the player leaves. */
void clMnCardT01::run() {
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    if (input->held == MENUCMD_DECIDE) {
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
        fader->TickFade();
        if (fader->Done()) {
            int coins = CreditMgr_GetCoinCount(0);
            if (this->coins != coins) {
                timer = g_cardMenuRetryTimeouts[1] + 1;
            }
            this->coins = coins;
            creditReady = CardCreditReady();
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
                    fader->Set(0, g_mnFadeFrames, g_mnFadeFrames);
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
        if (detail->state == ChoicePanel::STATE_CLOSED) {
            state = STATE_DONE;
        }
        break;
    case STATE_DONE:
        finishState = 1;
        state = STATE_CLOSED;
        break;
    }
    if (state >= STATE_FADE_IN && state < STATE_SAVE) {
        TextRenderer::GetInstance()->Draw(texts, 4);
        TextRenderer::GetInstance()->Draw(&texts[1], 4);
        TextRenderer::GetInstance()->Draw(&texts[2], 4);
    }
    if (detail) {
        if (state == STATE_WAIT_PROMPT) {
            detail->Update(0, 0);
        } else {
            detail->Update(teSingleton<clMenuInput>::GetInstance()->dir, 0);
        }
    }
    counter->Update();
    UpdateKart(window.get());
    prompt->Tick();
}

void clMnCardT01::Draw() {
    if (detail) {
        detail->Draw();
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
