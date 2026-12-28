/* clMnCardRenew (0x80241C1C..0x80242DEC, with its __sinit): the prompt to renew a card that
 * has no plays left, paid with coins or free play, then the write or the
 * eject. The binary names this file "MnCardRenew.cpp". */
#include "game/ItemDisplay.h"
#include "game/GameIds.h"
#include "game/types/FlowPanel.h"
#include "game/FlowPanelMsg.h"
#include "game/CardRwResult.h"
#include "game/MnCardRenewPrivate.h"
#include "game/ChoicePanelInline.h"
#include "game/shared_param_table.h"
#include "game/popup_tables.h"
#include "game/unused_zero.h"
extern "C" {
unsigned char g_cardRenewSaving;
int g_cardRenewWriteStep;
#include "game/clMnSetting.h"
}
/* Frames of the message fade: copied from the shared constant by the static
 * initialiser, which stands behind the header functions (-sym on). */
extern const int g_cardRenewFadeLength = g_mnFadeFrames;
clMnCardRenew::clMnCardRenew(int mode_, int id) : clMnCardT0Interface(id) {
    resumeState = STATE_MAIN;
    mode = mode_;
    delay = 0;
    coins = CreditMgr_GetCoinCount(0, -1);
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
    mark->SetFrontPos(346.0f, 454.0f);
    mark->SetFrontHandlePos(400.0f, 450.0f);
    mark->SetBackPos(193.0f, 450.0f);
    mark->SetBackHandlePos(244.0f, 450.0f);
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
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) {
        this->timer = 1201;
    }
    this->coins = coins;
    bool ready = CreditReady();
    if (ready && this->creditReady != ready && this->readyShown == 0 && this->cursor > 0) {
        this->fader->Set(0, 15, 15);
        this->readyShown = 1;
        this->state = STATE_CHOOSE_YES;
        this->resumeState = STATE_MAIN;
    }
    if (in->held == 1) {
        if (this->cursor == 0) {
            UiSE_Decide2();
            if (CreditMgr_GetCoinsNeeded(this->slot) <= 0) {
                this->state = STATE_CREATE;
                this->subState = SUB_SAVE_START;
                this->timer = -1;
                this->mark->FadeOut();
            } else {
                this->prompt->Show();
                this->state = STATE_WAIT_PROMPT;
                if (this->first) {
                    this->first = 0;
                    this->timer = 1201;
                }
            }
        } else {
            UiSE_Decide2();
            clMnSetting_Destroy();
            g_cardRenewSaving = 0;
            if ((int)g_playerData.cardState == CARDVER_CURRENT) {
                PlayerData_ResetForFlow();
                this->state = this->mode == 1 ? STATE_EJECT : STATE_FINISH;
            } else {
                this->state = STATE_FINISH;
            }
            this->subState = SUB_EJECT_START;
            this->timer = -1;
            this->mark->FadeOut();
        }
    }
    if (this->timer > 0) {
        --this->timer;
    }
    clTimerDisp *message = g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
    message->SetTime((float)this->timer / 60.0f);
    UiSE_CountdownTick(this->timer);
    if (oldCursor != this->cursor) {
        UiSE_SelectChange();
    }
    if (this->timer <= 0 && this->state == STATE_MAIN) {
        PlayerData_ResetForFlow();
        clMnSetting_Destroy();
        if (this->cursor == 0) {
            this->fader->Set(0, 15, 15);
            this->state = STATE_CHOOSE_NO;
            this->subState = SUB_EJECT_START;
        } else {
            UiSE_Decide2();
            if ((int)g_playerData.cardState == CARDVER_CURRENT) {
                this->state = this->mode == 1 ? STATE_EJECT : STATE_FINISH;
                this->subState = SUB_EJECT_START;
            } else {
                this->state = STATE_FINISH;
            }
        }
        g_cardRenewSaving = 0;
        clTimerDisp *message = g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
        message->SetTime(-1.0f);
        this->mark->FadeOut();
    }
    this->creditReady = ready;
}

void clMnCardRenew::ChooseYes() {
    ChoicePanel_Choose(this->choice, 0, 0);
    this->fader->Step();
    if (this->fader->Done()) {
        this->cursor = 0;
        UiSE_Decide2();
        this->state = this->resumeState;
    }
}

void clMnCardRenew::ChooseNo() {
    ChoicePanel_Choose(this->choice, 1, 0);
    this->fader->Step();
    if (this->fader->Done()) {
        this->cursor = 1;
        UiSE_Decide2();
        this->state = this->resumeState;
    }
}

/* STATE_EJECT: "Take card." (or the old card's notice once a renew was
 * written), ejects the card and finishes when the proceed button or the
 * fade closes the message. A link or device error ends the menu. */
void clMnCardRenew::Eject() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    switch (this->subState) {
    case SUB_EJECT_START:
        if ((unsigned char)(this->text->state == FlowPanel::STATE_CLOSED) == 1) {
            this->text->autoClose = 0;
            this->subState = SUB_EJECTING;
            this->fader->Set(0, g_cardRenewFadeLength, (short)g_cardRenewFadeLength);
            if (g_cardRenewSaving == 1) {
                this->text->SetLayout(FLOWMSG_TAKE_OLD_CARD);
            } else {
                this->text->SetLayout(FLOWMSG_TAKE_CARD);
            }
            card_eject_init();
            g_playerData.Reset(1);
        }
        break;
    case SUB_EJECTING:
        if (card_eject_state_machine()) {
            switch (CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
            case CARDACT_NONE:
                this->fader->Set(0, g_cardRenewFadeLength, (short)g_cardRenewFadeLength);
                this->subState = SUB_EJECT_FADE;
                this->text->Close();
                break;
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                this->text->Close();
                ChoicePanel_Close(this->choice);
                this->state = STATE_DONE;
                break;
            }
        }
        break;
    case SUB_EJECT_FADE:
        this->fader->Step();
        if (in->held == 1 || this->fader->Done()) {
            this->subState = SUB_EJECT_CLOSE;
        }
        break;
    case SUB_EJECT_CLOSE:
        if (this->text->state == FlowPanel::STATE_CLOSED) {
            this->subState = SUB_FINISH;
        }
        break;
    case SUB_FINISH:
        this->state = STATE_FINISH;
        this->subState = SUB_FINISHED;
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
    switch (this->subState) {
    case SUB_SAVE_START:
        if (this->text->state == FlowPanel::STATE_CLOSED) {
            card_save_trigger(1);
            this->text->Close();
            this->text->SetLayout(FLOWMSG_RENEWED);
            this->text->autoClose = 0;
            this->subState = SUB_SAVING;
            g_cardRenewSaving = 1;
            g_cardRenewWriteStep = 0;
        }
        break;
    case SUB_SAVING:
        if (CardSave_Tick()) {
            switch (CardErr_CheckRewrite(Sci2Card_GetPrintErrorCode())) {
            case CARDACT_NONE: {
                this->subState = SUB_SAVE_FADE;
                this->fader->Set(0, g_cardRenewFadeLength, (short)g_cardRenewFadeLength);
                CreditMgr_TryConfirmPlay(this->slot);
                break;
            }
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                this->text->Close();
                if (this->choice) {
                    ChoicePanel_Close(this->choice);
                }
                this->state = STATE_DONE;
                break;
            }
        } else if (card_rw_get_substate() == CARDCMD_EJECT_START && this->mode == 1) {
            if ((unsigned char)(this->text->state == FlowPanel::STATE_CLOSED) == 1) {
                this->text->SetLayout(FLOWMSG_TAKE_OLD_CARD);
            }
        } else if (card_rw_get_substate() == CARDCMD_EJECT) {
            if (this->text->layout != FLOWMSG_TAKE_CARD) {
                this->text->Close();
                this->text->SetLayout(FLOWMSG_TAKE_CARD);
            }
        } else if (g_cardRenewWriteStep == 0) {
            if (CardRW_GetSubState() == CARDRWSUB_EJECTING) {
                this->text->Close();
                this->text->SetLayout(FLOWMSG_TAKE_CARD);
                g_cardRenewWriteStep = 1;
            }
        } else if (g_cardRenewWriteStep == 1) {
            if (CardRW_GetSubState() == CARDRWSUB_EJECTED) {
                this->text->Close();
                g_cardRenewWriteStep = 2;
            }
        }
        break;
    case SUB_SAVE_FADE:
        this->fader->Step();
        if (in->held == 1 || this->fader->Done()) {
            this->text->Close();
            this->subState = SUB_FINISH;
        }
        break;
    case SUB_FINISH:
        if (this->text->state == FlowPanel::STATE_CLOSED) {
            this->state = STATE_FINISH;
            this->subState = SUB_FINISHED;
        }
        break;
    }
}

void clMnCardRenew::Update() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    bool pressed = in->held == 1;
    int oldState = this->state;
    if (oldState != STATE_INTRO_WAIT && oldState != STATE_EJECT) {
        if (pressed) {
            this->inputDelay = 10;
        }
        if (this->inputDelay > 0) {
            --this->inputDelay;
            clButtonLamp::GetInstance()->SetLamp0(4);
        } else {
            clButtonLamp::GetInstance()->SetLamp0(1);
        }
    }
    switch (oldState) {
    case STATE_INTRO:
        if (this->mode == 1) {
            if (g_playerData.locTestCard == 0) {
                this->slot = CREDIT_SLOT_CARD_RENEW;
                this->text->Close();
                this->text->SetLayout(FLOWMSG_RENEW_NOT_SAVED);
            } else {
                this->slot = CREDIT_SLOT_CARD_REWRITE;
                this->text->Close();
                this->text->SetLayout(FLOWMSG_TEST_NOT_SAVED);
            }
        } else {
            if (g_playerData.locTestCard == 0) {
                this->slot = CREDIT_SLOT_CARD_RENEW;
                this->text->Close();
                this->text->SetLayout(FLOWMSG_RENEW_DUE);
            } else {
                this->slot = CREDIT_SLOT_CARD_REWRITE;
                this->text->Close();
                this->text->SetLayout(FLOWMSG_TEST_NOT_SAVED);
            }
        }
        ItemDisplay_GetOrCreate()->Start(0x1ad6);
        CreditMgr_SetActiveSlot(this->slot);
        this->fader->Set(0, g_cardRenewFadeLength, (short)g_cardRenewFadeLength);
        this->state = STATE_INTRO_WAIT;
        break;
    case STATE_INTRO_WAIT:
        if (this->text->state == FlowPanel::STATE_CLOSED) {
            if (pressed) {
                clButtonLamp::GetInstance()->SetLamp0(0);
            } else {
                clButtonLamp::GetInstance()->SetLamp0(1);
            }
            this->fader->Step();
            if (this->fader->Done() || pressed) {
                if (Sci2Card_IsDispenserEmpty()) {
                    this->text->Close();
                    this->text->SetLayout(FLOWMSG_NO_NEW_CARDS);
                    this->fader->Set(0, g_cardRenewFadeLength, (short)g_cardRenewFadeLength);
                    this->delay = 180;
                    this->state = STATE_NO_NEW_CARD;
                } else {
                    this->text->Close();
                    this->state = STATE_OPEN_CHOICE;
                }
            }
        }
        break;
    case STATE_NO_NEW_CARD:
        if (this->text->state == FlowPanel::STATE_CLOSED) {
            if (pressed) {
                clButtonLamp::GetInstance()->SetLamp0(0);
            } else {
                clButtonLamp::GetInstance()->SetLamp0(1);
            }
            this->fader->Step();
            if (this->delay != 0) {
                --this->delay;
            } else if (this->fader->Done() || pressed) {
                this->text->Close();
                PlayerData_ResetForFlow();
                clMnSetting_Destroy();
                g_cardRenewSaving = 0;
                this->state = STATE_EJECT;
                this->subState = SUB_EJECT_START;
            }
        }
        break;
    case STATE_OPEN_CHOICE:
        if (this->text->state == FlowPanel::STATE_CLOSED) {
            if (!this->choice) {
                this->choice = new ChoicePanel(0, 0, 5);
            }
            this->fader->Set(0, 30, 30);
            this->state = STATE_START;
        }
        break;
    case STATE_START:
        this->fader->Step();
        if (this->fader->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) {
                this->timer = 1201;
            }
            this->coins = coins;
            unsigned char ready;
            if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
                ready = 1;
            } else if (CreditMgr_GetCoinsNeeded(this->slot) == 0) {
                ready = 1;
            } else {
                ready = 0;
            }
            this->creditReady = ready;
            this->state = STATE_MAIN;
            if (!this->choice) {
                this->choice = new ChoicePanel(0, 0, 5);
            }
            this->mark->FadeIn();
        }
        DebugPrintf("%s SCN_START\n", "MnCardRenew.cpp");
        break;
    case STATE_MAIN:
        DebugPrintf("%s SCN_MAIN\n", "MnCardRenew.cpp");
        Select();
        break;
    case STATE_CHOOSE_YES:
        ChooseYes();
        break;
    case STATE_CHOOSE_NO:
        ChooseNo();
        break;
    case STATE_WAIT_PROMPT:
        if (this->prompt->done == 1) {
            this->state = STATE_MAIN;
        }
        break;
    case STATE_EJECT:
        DebugPrintf("%s SCN_EJECT\n", "MnCardRenew.cpp");
        clButtonLamp::GetInstance()->SetLamp0(0);
        Eject();
        break;
    case STATE_CREATE:
        DebugPrintf("%s SCN_CREATE\n", "MnCardRenew.cpp");
        Create();
        break;
    case STATE_FINISH:
        DebugPrintf("%s SCN_FINISH\n", "MnCardRenew.cpp");
        if (this->choice) {
            ChoicePanel_Close(this->choice);
        }
        this->state = STATE_CLOSE;
        break;
    case STATE_CLOSE: {
        unsigned char done = 0;
        if (this->list->Count() <= 0) {
            done = 1;
        }
        if (this->choice) {
            if (this->choice->Closed() == 1 && done == 1) {
                done = 1;
            } else {
                done = 0;
            }
        }
        if (done == 1) {
            this->finishState = 1;
            this->state = STATE_DONE;
        }
        break;
    }
    }
    this->list->Update();
    this->prompt->Update();
    if (this->text) {
        this->text->Update((oldState != STATE_CREATE ? (unsigned char)pressed : 0) != 0);
    }
    if (this->choice) {
        if (this->state == STATE_MAIN) {
            ChoicePanel_Update(this->choice, in->dir, pressed);
        } else {
            ChoicePanel_Update(this->choice, 0, 0);
        }
    }
    this->mark->Tick();
}

void clMnCardRenew::Draw() {
    this->list->Draw();
    if (this->choice) {
        ChoicePanel_Draw(this->choice);
    }
    if (this->text) {
        this->text->Draw();
    }
    this->prompt->Draw();
    this->mark->Draw();
}
