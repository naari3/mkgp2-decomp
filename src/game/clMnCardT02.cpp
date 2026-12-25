#include "game/types/clMnCardT02.h"
#include "game/types/clButtonLamp.h"
#include "game/types/PlayerData.h"
#include "game/types/clInputInterface.h"
extern "C" {
extern const int g_mnProceedButtons;
struct InputManager;
#include "game/InputMgr.h"
void MsgPopup_Close();
}
extern "C" {
unsigned char g_cardT02PopupAlt;
int g_cardT02WaitStep;
#include "game/clGame.h"
#include "game/clMnPopup.h"
#include "game/card_save_trigger.h"
unsigned char CardSave_Tick();
#include "game/Sci2CardRW.h"
int CardErr_CheckSave(int);
int CardErr_CheckEject(int);
void MsgPopup_Finish();
int YesNo_Finish(void);
#include "game/CardRW_GetSubState.h"
int MenuInput_GetDir(clInputInterface *);
#include "game/clMnYesNoWindow.h"
#include "game/CreditMgr.h"
#include "game/UISeHelpers.h"
void clMnSetting_Destroy();
struct clMnSetting *clMnSetting_GetInstance();
int YesNo_Close(void);
unsigned char YesNo_IsOpen();
}

static inline unsigned char CardCreditUnavailable(clMnCardT02 *self) {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) return 1;
    if (CreditMgr_GetCreditCount(self->slot) == 0) return 1;
    return 0;
}

clMnCardT02::clMnCardT02(int mode_, int id) : clMnCardT0Interface(id) {
    resumeState = STATE_MAIN;
    mode = mode_;
    waitTimer = 0;
    coins = CreditMgr_GetCoinCount(0, -1);
    firstTry = 1;
    slot = CREDIT_SLOT_CARD_RENEW;
    unavailableShown = 0;
    creditUnavailable = 0;
    lightTimer = 0;
    state = STATE_INTRO;
    subState = STEP_EJECT_START;
    timer = 0x4B1;
    CreditMgr_SetActiveSlot(slot);
}

clMnCardT02::~clMnCardT02() {
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
}

void clMnCardT02::Select() {
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char promptActive = YesNo_GetPromptActive();
    int previous = this->cursor;
    this->cursor += MenuInput_GetDir(input);
    int selected = this->cursor;
    if (selected < 0) this->cursor = 0;
    if (selected > 1) this->cursor = 1;
    YesNo_SetChoice(this->cursor);
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) this->timer = 1201;
    this->coins = coins;
    unsigned char unavailable = CardCreditUnavailable(this);
    if (unavailable && this->creditUnavailable != unavailable && !this->unavailableShown && this->cursor > 0) {
        this->fader->Set(0, 15, 15);
        this->unavailableShown = 1;
        this->state = STATE_CHOOSE_YES;
        this->resumeState = STATE_MAIN;
    }
    if (input->IsPressed(g_mnProceedButtons)) {
        if (this->cursor == 0) {
            UiSE_Decide2();
            if (CreditMgr_TryConfirmPlay(this->slot)) {
                this->state = STATE_SAVE;
                this->subState = STEP_SAVE_START;
            } else {
                if (this->firstTry) {
                    this->firstTry = 0;
                    this->timer = 1201;
                }
                if (!promptActive) YesNo_SetPromptActive(1);
            }
        } else {
            UiSE_Decide2();
            PlayerData_ResetForFlow();
            clMnSetting_Destroy();
            clMnSetting_GetInstance();
            g_cardT02PopupAlt = 0;
            this->state = STATE_EJECT;
            this->subState = STEP_EJECT_START;
        }
    }
    if (this->timer > 0) --this->timer;
    UiSE_CountdownTick(this->timer);
    if (previous != this->cursor) UiSE_SelectChange();
    if (this->timer <= 0) {
        PlayerData_ResetForFlow();
        clMnSetting_Destroy();
        clMnSetting_GetInstance();
        if (this->cursor == 0) {
            this->fader->Set(0, 15, 15);
            this->state = STATE_CHOOSE_NO;
            this->resumeState = STATE_EJECT;
            this->subState = STEP_EJECT_START;
        } else {
            UiSE_Decide2();
            this->state = STATE_EJECT;
            this->subState = STEP_EJECT_START;
        }
        g_cardT02PopupAlt = 0;
    }
    this->creditUnavailable = unavailable;
}

void clMnCardT02::Eject() {
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (this->subState) {
    case STEP_EJECT_START:
        if (MsgPopup_GetCurrent() == -1) {
            this->subState = STEP_EJECTING;
            this->fader->Set(0, g_cardFadeLength, (short)g_cardFadeLength);
            if (g_cardT02PopupAlt == 1) MsgPopup_Open(POPUP_RENEWED_CARD_OUT);
            else MsgPopup_Open(POPUP_TAKE_CARD);
            card_eject_init();
            g_playerData.Reset(1);
        }
        break;
    case STEP_EJECTING:
        if (card_eject_state_machine()) {
            switch (CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
            case CARDACT_NONE:
                this->fader->Set(0, g_cardFadeLength, (short)g_cardFadeLength);
                this->subState = STEP_EJECTED;
                break;
            case CARDACT_ERROR_LINK: case CARDACT_ERROR_DEVICE:
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = STATE_CLOSED;
                break;
            }
        }
        break;
    case STEP_EJECTED:
        this->fader->Step();
        if (input->IsPressed(g_mnProceedButtons) || this->fader->frame >= this->fader->duration) {
            MsgPopup_Close();
            this->subState = STEP_EJECT_POPUP;
        }
        break;
    case STEP_EJECT_POPUP:
        if (MsgPopup_GetCurrent() == -1) this->subState = STEP_END;
        break;
    case STEP_END:
        this->state = STATE_FINISH;
        this->subState = STEP_FINISHED;
        break;
    }
}

void clMnCardT02::Save() {
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (this->subState) {
    case STEP_SAVE_START:
        if (MsgPopup_GetCurrent() == -1) {
            card_save_trigger(1);
            MsgPopup_Open(POPUP_RENEWED);
            this->subState = STEP_SAVING;
            g_cardT02PopupAlt = 1;
            g_cardT02WaitStep = 0;
        }
        break;
    case STEP_SAVING:
        if (CardSave_Tick()) {
            switch (CardErr_CheckSave(Sci2Card_GetPrintErrorCode())) {
            case CARDACT_NONE:
                this->subState = STEP_SAVED;
                this->fader->Set(0, g_cardFadeLength, (short)g_cardFadeLength);
                break;
            case CARDACT_ERROR_LINK: case CARDACT_ERROR_DEVICE:
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = STATE_CLOSED;
                break;
            }
        } else {
            if (g_cardT02WaitStep == 0) {
                if (CardRW_GetSubState() == CARDRWSUB_EJECTING) {
                    MsgPopup_Open(POPUP_TAKE_CARD);
                    g_cardT02WaitStep = 1;
                }
            } else if (g_cardT02WaitStep == 1) {
                if (CardRW_GetSubState() == CARDRWSUB_EJECTED) {
                    MsgPopup_Finish();
                    g_cardT02WaitStep = 2;
                }
            }
        }
        break;
    case STEP_SAVED:
        this->fader->Step();
        if (input->IsPressed(g_mnProceedButtons) || this->fader->frame >= this->fader->duration) {
            MsgPopup_Close();
            this->subState = STEP_END;
        }
        break;
    case STEP_END:
        if (MsgPopup_GetCurrent() == -1) {
            this->state = STATE_FINISH;
            this->subState = STEP_FINISHED;
        }
        break;
    }
}

void clMnCardT02::Update() {
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int state = this->state;
    if (state != 1 && state != 8) {
        if (input->IsPressed(g_mnProceedButtons)) this->lightTimer = 10;
        if (this->lightTimer > 0) {
            --this->lightTimer;
            { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 4; }
        } else {
            { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 1; }
        }
    }
    switch (state) {
    case STATE_INTRO:
        if (this->mode == 1) {
            if (!g_playerData.locTestCard) {
                this->slot = CREDIT_SLOT_CARD_RENEW;
                MsgPopup_Open(POPUP_RENEW_NOT_SAVED);
            } else {
                this->slot = CREDIT_SLOT_CARD_REWRITE;
                MsgPopup_Open(POPUP_TEST_NOT_SAVED);
            }
        } else {
            if (!g_playerData.locTestCard) {
                this->slot = CREDIT_SLOT_CARD_RENEW;
                MsgPopup_Open(POPUP_RENEW_TIME);
            } else {
                this->slot = CREDIT_SLOT_CARD_REWRITE;
                MsgPopup_Open(POPUP_TEST_CARD);
            }
        }
        CreditMgr_SetActiveSlot(this->slot);
        this->fader->Set(0, g_cardFadeLength, (short)g_cardFadeLength);
        this->state = STATE_INTRO_WAIT;
        break;
    case STATE_INTRO_WAIT:
        if (input->IsPressed(g_mnProceedButtons)) { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 0; }
        else { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 1; }
        this->fader->Step();
        if (this->fader->frame >= this->fader->duration || input->IsPressed(g_mnProceedButtons)) {
            if (Sci2Card_GetReceiptTestFlag()) {
                MsgPopup_Open(POPUP_NO_NEW_CARDS);
                this->fader->Set(0, g_cardFadeLength, (short)g_cardFadeLength);
                this->waitTimer = 180;
                this->state = STATE_RECEIPT_NOTICE;
            } else {
                MsgPopup_Close();
                this->state = STATE_OPEN_CHOICE;
            }
        }
        break;
    case STATE_RECEIPT_NOTICE:
        if (input->IsPressed(g_mnProceedButtons)) { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 0; }
        else { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 1; }
        this->fader->Step();
        if (this->waitTimer != 0) --this->waitTimer;
        else if (this->fader->frame >= this->fader->duration || input->IsPressed(g_mnProceedButtons)) {
            MsgPopup_Close();
            PlayerData_ResetForFlow();
            clMnSetting_Destroy();
            clMnSetting_GetInstance();
            g_cardT02PopupAlt = 0;
            this->state = STATE_EJECT;
            this->subState = STEP_EJECT_START;
        }
        break;
    case STATE_OPEN_CHOICE:
        if (MsgPopup_GetCurrent() == -1) {
            if (g_currentSceneState < 44) {
                if (this->slot == 3) YesNo_Open(10, 1);
                else YesNo_Open(12, 1);
            } else {
                if (this->slot == 3) YesNo_Open(2, 1);
                else YesNo_Open(11, 1);
            }
            this->fader->Set(0, 30, 30);
            this->state = STATE_START;
        }
        break;
    case STATE_START:
        this->fader->Step();
        if (this->fader->frame >= this->fader->duration) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) this->timer = 1201;
            this->coins = coins;
            this->creditUnavailable = CardCreditUnavailable(this);
            this->state = STATE_MAIN;
        }
        break;
    case STATE_MAIN:
        Select();
        break;
    case STATE_CHOOSE_YES:
        YesNo_SetChoice(0);
        this->fader->Step();
        if (this->fader->frame >= this->fader->duration) {
            this->cursor = 0;
            UiSE_Decide2();
            this->state = this->resumeState;
        }
        break;
    case STATE_CHOOSE_NO:
        YesNo_SetChoice(1);
        this->fader->Step();
        if (this->fader->frame >= this->fader->duration) {
            this->cursor = 1;
            UiSE_Decide2();
            this->state = this->resumeState;
        }
        break;
    case STATE_EJECT:
        { clButtonLamp *lamp = clButtonLamp_GetInstance(); lamp->mode[0] = 0; }
        Eject();
        break;
    case STATE_SAVE:
        Save();
        break;
    case STATE_FINISH:
        YesNo_Close();
        this->state = STATE_CLOSE;
        break;
    case STATE_CLOSE:
        if (list->Count() <= 0 && !YesNo_IsOpen()) {
            this->finishState = 1;
            this->state = STATE_CLOSED;
        }
        break;
    }
    list->Update();
}

void clMnCardT02::Draw() {
    list->Draw();
}
