/* clMnCardRenew (0x80241C1C..0x80242DEC, with its __sinit): the prompt to renew a card that
 * has no plays left, paid with coins or free play, then the write or the
 * eject. The binary names this file "MnCardRenew.cpp". */
#include "game/ItemDisplay.h"
#include "game/GameIds.h"
#include "game/types/FlowPanel.h"
#include "game/FlowPanelMsg.h"
#include "game/CardRwResult.h"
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
#include "game/ChoicePanelInline.h"
#include "game/shared_param_table.h"
#include "game/popup_tables.h"
#include "game/unused_zero.h"
#include "game/clMnSetting.h"
extern "C" {
unsigned char g_cardRenewSaving;
int g_cardRenewWriteStep;
}
/* Frames of the message fade: copied from the shared constant by the static
 * initialiser, which stands behind the header functions (-sym on). */
extern const int g_cardRenewFadeLength = g_mnFadeFrames;
clMnCardRenew::clMnCardRenew(int mode_, int id) : clMnCardT0Interface(id) {
    resumeState = STATE_MAIN;
    mode = mode_;
    delay = 0;
    coins = CreditMgr_GetCoinCount(0);
    first = 1;
    slot = CREDIT_SLOT_CARD_RENEW;
    readyShown = 0;
    creditReady = 0;
    inputDelay = 0;
    choice = 0;
    text = 0;
    mark = 0;
    state = STATE_INTRO;
    subState = SUB_EJECT_START;
    timer = 1201;
    CreditMgr_SetActiveSlot(slot);
    CreditHud_SetActiveSlot(slot);
    prompt = new CoinCounter(slot);
    text = new FlowPanel;
    mark = new SpritePairOwner(0x74, 0x4a, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 3);
    Prompt_PlaceAtBottom(mark);
    mark->Reset();
}

clMnCardRenew::~clMnCardRenew() {
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    CreditHud_SetActiveSlot(0);
    delete prompt;
    if (text) {
        delete text;
    }
    if (choice) {
        delete choice;
    }
    if (mark) {
        delete mark;
    }
}

/* STATE_MAIN: renew (cursor 0) or not (cursor 1), with the 1200-frame
 * timer shown. Inserted coins restart the timer, and the first time the
 * credit is complete while the cursor is on not, the cursor moves to renew.
 * Proceed on renew with enough credit writes the card (STATE_CREATE);
 * without it, it shows the coin prompt (the first time also restarting the
 * timer). Not drops the settings, and for a current card the player data
 * too; the timer running out drops both. Then a current card is ejected in
 * mode 1, and otherwise the screen finishes. */
void clMnCardRenew::Select() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    int oldCursor = this->cursor;
    this->cursor += in->dir;
    int cursor = this->cursor;
    if (cursor < 0) {
        this->cursor = 0;
    }
    if (cursor > 1) {
        this->cursor = 1;
    }
    int coins = CreditMgr_GetCoinCount(0);
    if (this->coins != coins) {
        timer = 1201;
    }
    this->coins = coins;
    bool ready = CreditReady();
    if (ready && creditReady != ready && readyShown == 0 && this->cursor > 0) {
        fader->Set(0, 15, 15);
        readyShown = 1;
        state = STATE_CHOOSE_YES;
        resumeState = STATE_MAIN;
    }
    if (in->held == MENUCMD_DECIDE) {
        if (this->cursor == 0) {
            UiSE_Decide2();
            if (CreditMgr_GetCoinsNeeded(slot) <= 0) {
                state = STATE_CREATE;
                subState = SUB_SAVE_START;
                timer = -1;
                mark->FadeOut();
            } else {
                prompt->Show();
                state = STATE_WAIT_PROMPT;
                if (first) {
                    first = 0;
                    timer = 1201;
                }
            }
        } else {
            UiSE_Decide2();
            clMnSetting_Destroy();
            g_cardRenewSaving = 0;
            if (g_playerData.cardState == CARDVER_CURRENT) {
                PlayerData_ResetForFlow();
                state = mode == 1 ? STATE_EJECT : STATE_FINISH;
            } else {
                state = STATE_FINISH;
            }
            subState = SUB_EJECT_START;
            timer = -1;
            mark->FadeOut();
        }
    }
    if (timer > 0) {
        --timer;
    }
    clTimerDisp *message = g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
    message->SetTime((float)timer / 60.0f);
    UiSE_CountdownTick(timer);
    if (oldCursor != this->cursor) {
        UiSE_SelectChange();
    }
    if (timer <= 0 && state == STATE_MAIN) {
        PlayerData_ResetForFlow();
        clMnSetting_Destroy();
        if (this->cursor == 0) {
            fader->Set(0, 15, 15);
            state = STATE_CHOOSE_NO;
            subState = SUB_EJECT_START;
        } else {
            UiSE_Decide2();
            if (g_playerData.cardState == CARDVER_CURRENT) {
                state = mode == 1 ? STATE_EJECT : STATE_FINISH;
                subState = SUB_EJECT_START;
            } else {
                state = STATE_FINISH;
            }
        }
        g_cardRenewSaving = 0;
        clTimerDisp *message = g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
        message->SetTime(-1.0f);
        mark->FadeOut();
    }
    creditReady = ready;
}

/* The yes/no panel shows the choice of YES while the fader runs; then the
 * screen goes back to resumeState with the cursor on YES. ChooseNo is the
 * same for NO. */
void clMnCardRenew::ChooseYes() {
    choice->Choose(0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        UiSE_Decide2();
        state = resumeState;
    }
}

void clMnCardRenew::ChooseNo() {
    choice->Choose(1, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        UiSE_Decide2();
        state = resumeState;
    }
}

/* STATE_EJECT: "Take card." (or the old card's notice once a renew was
 * written), ejects the card and finishes when the proceed button or the
 * fade closes the message. A link or device error ends the menu. */
void clMnCardRenew::Eject() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    switch (subState) {
    case SUB_EJECT_START:
        if (text->IsClosed() == 1) {
            text->autoClose = 0;
            subState = SUB_EJECTING;
            fader->Set(0, g_cardRenewFadeLength, g_cardRenewFadeLength);
            if (g_cardRenewSaving == 1) {
                text->SetLayout(FLOWMSG_TAKE_OLD_CARD);
            } else {
                text->SetLayout(FLOWMSG_TAKE_CARD);
            }
            card_eject_init();
            g_playerData.Reset(1);
        }
        break;
    case SUB_EJECTING:
        if (card_eject_state_machine()) {
            switch (CardErr_CheckEject(Sci2Card_GetJobResult())) {
            case CARDACT_NONE:
                fader->Set(0, g_cardRenewFadeLength, g_cardRenewFadeLength);
                subState = SUB_EJECT_FADE;
                text->Close();
                break;
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                text->Close();
                choice->Close();
                state = STATE_DONE;
                break;
            }
        }
        break;
    case SUB_EJECT_FADE:
        fader->Step();
        if (in->held == MENUCMD_DECIDE || fader->Done()) {
            subState = SUB_EJECT_CLOSE;
        }
        break;
    case SUB_EJECT_CLOSE:
        if (text->state == FlowPanel::STATE_CLOSED) {
            subState = SUB_FINISH;
        }
        break;
    case SUB_FINISH:
        state = STATE_FINISH;
        subState = SUB_FINISHED;
        break;
    }
}

/* STATE_CREATE: rewrites the card with the renew message up and, when the
 * write succeeds, takes the play from the credit. While the write runs the
 * message follows the reader: the old card's notice at the start of the
 * eject in mode 1, "Take card." while ejecting. Finishes when the proceed
 * button or the fade closes the message; a link or device error ends the
 * menu. */
void clMnCardRenew::Create() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    switch (subState) {
    case SUB_SAVE_START:
        if (text->state == FlowPanel::STATE_CLOSED) {
            card_save_trigger(1);
            text->Close();
            text->SetLayout(FLOWMSG_RENEWED);
            text->autoClose = 0;
            subState = SUB_SAVING;
            g_cardRenewSaving = 1;
            g_cardRenewWriteStep = 0;
        }
        break;
    case SUB_SAVING:
        if (CardSave_Tick()) {
            switch (CardErr_CheckRewrite(Sci2Card_GetJobResult())) {
            case CARDACT_NONE: {
                subState = SUB_SAVE_FADE;
                fader->Set(0, g_cardRenewFadeLength, g_cardRenewFadeLength);
                CreditMgr_TryConfirmPlay(slot);
                break;
            }
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                text->Close();
                if (choice) {
                    choice->Close();
                }
                state = STATE_DONE;
                break;
            }
        } else if (CardCmd_GetSubStep() == CARDCMD_EJECT_START && mode == 1) {
            if (text->IsClosed() == 1) {
                text->SetLayout(FLOWMSG_TAKE_OLD_CARD);
            }
        } else if (CardCmd_GetSubStep() == CARDCMD_EJECT) {
            if (text->layout != FLOWMSG_TAKE_CARD) {
                text->Close();
                text->SetLayout(FLOWMSG_TAKE_CARD);
            }
        } else if (g_cardRenewWriteStep == 0) {
            if (CardRW_GetEjectState() == CARDRWSUB_EJECTING) {
                text->Close();
                text->SetLayout(FLOWMSG_TAKE_CARD);
                g_cardRenewWriteStep = 1;
            }
        } else if (g_cardRenewWriteStep == 1) {
            if (CardRW_GetEjectState() == CARDRWSUB_EJECTED) {
                text->Close();
                g_cardRenewWriteStep = 2;
            }
        }
        break;
    case SUB_SAVE_FADE:
        fader->Step();
        if (in->held == MENUCMD_DECIDE || fader->Done()) {
            text->Close();
            subState = SUB_FINISH;
        }
        break;
    case SUB_FINISH:
        if (text->state == FlowPanel::STATE_CLOSED) {
            state = STATE_FINISH;
            subState = SUB_FINISHED;
        }
        break;
    }
}

/* Lit while the proceed button is up. */
static void SetProceedLamp(int pressed) {
    if (pressed) {
        clButtonLamp::GetInstance()->SetLamp0(0);
    } else {
        clButtonLamp::GetInstance()->SetLamp0(1);
    }
}

/* The renew screen. The decide button lights the lamp for 10 frames. The
 * intro picks the message (a test card, a card not saved (mode 1) or one
 * due for renewal) and the credit slot, then waits for the fade or the
 * button; with no blank cards left it says so for at least 180 frames and
 * ejects the card. Otherwise the yes / no choice opens and runs Select,
 * ChooseYes or ChooseNo, then Eject or Create, and closes once the panels
 * are gone. */
void clMnCardRenew::Update() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    bool pressed = in->held == MENUCMD_DECIDE;
    int oldState = state;
    if (oldState != STATE_INTRO_WAIT && oldState != STATE_EJECT) {
        if (pressed) {
            inputDelay = 10;
        }
        if (inputDelay > 0) {
            --inputDelay;
            clButtonLamp::GetInstance()->SetLamp0(4);
        } else {
            clButtonLamp::GetInstance()->SetLamp0(1);
        }
    }
    switch (oldState) {
    case STATE_INTRO:
        if (mode == 1) {
            if (g_playerData.locTestCard == 0) {
                slot = CREDIT_SLOT_CARD_RENEW;
                text->Close();
                text->SetLayout(FLOWMSG_RENEW_NOT_SAVED);
            } else {
                slot = CREDIT_SLOT_CARD_REWRITE;
                text->Close();
                text->SetLayout(FLOWMSG_TEST_NOT_SAVED);
            }
        } else {
            if (g_playerData.locTestCard == 0) {
                slot = CREDIT_SLOT_CARD_RENEW;
                text->Close();
                text->SetLayout(FLOWMSG_RENEW_DUE);
            } else {
                slot = CREDIT_SLOT_CARD_REWRITE;
                text->Close();
                text->SetLayout(FLOWMSG_TEST_NOT_SAVED);
            }
        }
        ItemDisplay_GetOrCreate()->Start(RES_TITLE_RENEW_CARD);
        CreditMgr_SetActiveSlot(slot);
        fader->Set(0, g_cardRenewFadeLength, g_cardRenewFadeLength);
        state = STATE_INTRO_WAIT;
        break;
    case STATE_INTRO_WAIT:
        if (text->state == FlowPanel::STATE_CLOSED) {
            SetProceedLamp(pressed);
            fader->Step();
            if (fader->Done() || pressed) {
                if (Sci2Card_IsDispenserEmpty()) {
                    text->Close();
                    text->SetLayout(FLOWMSG_NO_NEW_CARDS);
                    fader->Set(0, g_cardRenewFadeLength, g_cardRenewFadeLength);
                    delay = 180;
                    state = STATE_NO_NEW_CARD;
                } else {
                    text->Close();
                    state = STATE_OPEN_CHOICE;
                }
            }
        }
        break;
    case STATE_NO_NEW_CARD:
        if (text->state == FlowPanel::STATE_CLOSED) {
            SetProceedLamp(pressed);
            fader->Step();
            if (delay != 0) {
                --delay;
            } else if (fader->Done() || pressed) {
                text->Close();
                PlayerData_ResetForFlow();
                clMnSetting_Destroy();
                g_cardRenewSaving = 0;
                state = STATE_EJECT;
                subState = SUB_EJECT_START;
            }
        }
        break;
    case STATE_OPEN_CHOICE:
        if (text->state == FlowPanel::STATE_CLOSED) {
            if (!choice) {
                choice = new ChoicePanel(0, 0, 5);
            }
            fader->Set(0, 30, 30);
            state = STATE_START;
        }
        break;
    case STATE_START:
        fader->Step();
        if (fader->Done()) {
            int coins = CreditMgr_GetCoinCount(0);
            if (this->coins != coins) {
                timer = 1201;
            }
            this->coins = coins;
            unsigned char ready = CreditReady();
            creditReady = ready;
            state = STATE_MAIN;
            if (!choice) {
                choice = new ChoicePanel(0, 0, 5);
            }
            mark->FadeIn();
        }
        DebugPrintf("%s SCN_START\n", __FILE__);
        break;
    case STATE_MAIN:
        DebugPrintf("%s SCN_MAIN\n", __FILE__);
        Select();
        break;
    case STATE_CHOOSE_YES:
        ChooseYes();
        break;
    case STATE_CHOOSE_NO:
        ChooseNo();
        break;
    case STATE_WAIT_PROMPT:
        if (prompt->done == 1) {
            state = STATE_MAIN;
        }
        break;
    case STATE_EJECT:
        DebugPrintf("%s SCN_EJECT\n", __FILE__);
        clButtonLamp::GetInstance()->SetLamp0(0);
        Eject();
        break;
    case STATE_CREATE:
        DebugPrintf("%s SCN_CREATE\n", __FILE__);
        Create();
        break;
    case STATE_FINISH:
        DebugPrintf("%s SCN_FINISH\n", __FILE__);
        if (choice) {
            choice->Close();
        }
        state = STATE_CLOSE;
        break;
    case STATE_CLOSE: {
        unsigned char done = 0;
        if (list->Count() <= 0) {
            done = 1;
        }
        if (choice) {
            if (choice->Closed() == 1 && done == 1) {
                done = 1;
            } else {
                done = 0;
            }
        }
        if (done == 1) {
            finishState = 1;
            state = STATE_DONE;
        }
        break;
    }
    }
    list->Update();
    prompt->Update();
    if (text) {
        text->Update((oldState != STATE_CREATE ? pressed : 0) != 0);
    }
    if (choice) {
        if (state == STATE_MAIN) {
            choice->Update(in->dir, pressed);
        } else {
            choice->Update(0, 0);
        }
    }
    mark->Tick();
}

/* The list, the choice, the text, the prompt and the mark. */
void clMnCardRenew::Draw() {
    list->Draw();
    if (choice) {
        choice->Draw();
    }
    if (text) {
        text->Draw();
    }
    prompt->Draw();
    mark->Draw();
}
