/* clMnCardT02 (0x801FC614..0x801FD320): the card menu's renew screen, the
 * same steps as clMnCardRenew with popups: renew or rewrite the card in the
 * reader, or eject it. */
#include "game/types/clMnCardT02.h"
#include "game/types/clButtonLamp.h"
#include "game/types/PlayerData.h"
#include "game/types/clInputInterface.h"
#include "game/clMnSetting.h"
#include "game/InputMgr.h"
#include "game/clGame.h"
#include "game/clMnPopup.h"
#include "game/Sci2CardRW.h"
#include "game/CardSave_Tick.h"
#include "game/clCardErrCheck.h"
#include "game/clMnYesNoWindow.h"
#include "game/CreditMgr.h"
#include "game/UISeHelpers.h"
extern "C" {
struct InputManager;

unsigned char g_cardT02PopupAlt;
int g_cardT02WaitStep;
}

/* 1 when the renewal is paid for: free play, or no coins still needed. */
inline unsigned char clMnCardT02::CardCreditReady() {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
        return 1;
    }
    if (CreditMgr_GetCoinsNeeded(slot) == 0) {
        return 1;
    }
    return 0;
}

clMnCardT02::clMnCardT02(int mode_, int id) : clMnCardT0Interface(id) {
    resumeState = STATE_MAIN;
    mode = mode_;
    waitTimer = 0;
    coins = CreditMgr_GetCoinCount(0);
    firstTry = 1;
    slot = CREDIT_SLOT_CARD_RENEW;
    readyShown = 0;
    creditReady = 0;
    lightTimer = 0;
    state = STATE_INTRO;
    subState = STEP_EJECT_START;
    timer = 1201;
    CreditMgr_SetActiveSlot(slot);
}

clMnCardT02::~clMnCardT02() {
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
}

/* Forgets the player and starts the settings anew. */
static inline void ResetPlayer() {
    PlayerData_ResetForFlow();
    clMnSetting_Destroy();
    clMnSetting_GetInstance();
}

/* STATE_MAIN: renew (cursor 0) or eject (cursor 1). Inserted coins restart
 * the 1200-frame timer, and the first time the credit is complete while the
 * cursor is on eject, the cursor moves to renew. Proceed on renew spends the
 * credit and renews the card (STATE_SAVE), or without enough credit lights
 * the prompt (the first time also restarting the timer). Eject, and the
 * timer running out, drop the player data and the settings and eject. */
void clMnCardT02::Select() {
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    unsigned char promptActive = YesNo_GetPromptActive();
    int previous = cursor;
    cursor += MenuInput_GetDir(input);
    int selected = cursor;
    if (selected < 0) {
        cursor = 0;
    }
    if (selected > 1) {
        cursor = 1;
    }
    YesNo_SetChoice(cursor);
    int coins = CreditMgr_GetCoinCount(0);
    if (this->coins != coins) {
        timer = 1201;
    }
    this->coins = coins;
    unsigned char ready = CardCreditReady();
    if (ready && creditReady != ready && !readyShown && cursor > 0) {
        fader->Set(0, 15, 15);
        readyShown = 1;
        state = STATE_CHOOSE_YES;
        resumeState = STATE_MAIN;
    }
    if (input->IsPressed(g_mnProceedButtons[0])) {
        if (cursor == 0) {
            UiSE_Decide2();
            if (CreditMgr_TryConfirmPlay(slot)) {
                state = STATE_SAVE;
                subState = STEP_SAVE_START;
            } else {
                if (firstTry) {
                    firstTry = 0;
                    timer = 1201;
                }
                if (!promptActive) {
                    YesNo_SetPromptActive(1);
                }
            }
        } else {
            UiSE_Decide2();
            ResetPlayer();
            g_cardT02PopupAlt = 0;
            state = STATE_EJECT;
            subState = STEP_EJECT_START;
        }
    }
    if (timer > 0) {
        --timer;
    }
    UiSE_CountdownTick(timer);
    if (previous != cursor) {
        UiSE_SelectChange();
    }
    if (timer <= 0) {
        ResetPlayer();
        if (cursor == 0) {
            fader->Set(0, 15, 15);
            state = STATE_CHOOSE_NO;
            resumeState = STATE_EJECT;
            subState = STEP_EJECT_START;
        } else {
            UiSE_Decide2();
            state = STATE_EJECT;
            subState = STEP_EJECT_START;
        }
        g_cardT02PopupAlt = 0;
    }
    creditReady = ready;
}

/* STATE_EJECT: "Take card." (or the renewed card's notice after a renew),
 * ejects the card and finishes once the popup is closed by the proceed
 * button or the fade. A link or device error closes the menu. */
void clMnCardT02::Eject() {
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    switch (subState) {
    case STEP_EJECT_START:
        if (MsgPopup_GetCurrent() == -1) {
            subState = STEP_EJECTING;
            fader->Set(0, g_cardFadeLength, g_cardFadeLength);
            if (g_cardT02PopupAlt == 1) {
                MsgPopup_Open(POPUP_RENEWED_CARD_OUT);
            } else {
                MsgPopup_Open(POPUP_TAKE_CARD);
            }
            card_eject_init();
            g_playerData.Reset(1);
        }
        break;
    case STEP_EJECTING:
        if (card_eject_state_machine()) {
            switch (CardErr_CheckEject(Sci2Card_GetJobResult())) {
            case CARDACT_NONE:
                fader->Set(0, g_cardFadeLength, g_cardFadeLength);
                subState = STEP_EJECTED;
                break;
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                MsgPopup_Finish();
                YesNo_Finish();
                state = STATE_CLOSED;
                break;
            }
        }
        break;
    case STEP_EJECTED:
        fader->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || fader->frame >= fader->duration) {
            MsgPopup_Close();
            subState = STEP_EJECT_POPUP;
        }
        break;
    case STEP_EJECT_POPUP:
        if (MsgPopup_GetCurrent() == -1) {
            subState = STEP_END;
        }
        break;
    case STEP_END:
        state = STATE_FINISH;
        subState = STEP_FINISHED;
        break;
    }
}

/* STATE_SAVE: rewrites the card with the renew notice up; while the write
 * runs, "Take card." shows from the eject until the card is out. Finishes
 * when the proceed button or the fade closes the popup. A link or device
 * error closes the menu. */
void clMnCardT02::Save() {
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    switch (subState) {
    case STEP_SAVE_START:
        if (MsgPopup_GetCurrent() == -1) {
            card_save_trigger(1);
            MsgPopup_Open(POPUP_RENEWED);
            subState = STEP_SAVING;
            g_cardT02PopupAlt = 1;
            g_cardT02WaitStep = 0;
        }
        break;
    case STEP_SAVING:
        if (CardSave_Tick()) {
            switch (CardErr_CheckRewrite(Sci2Card_GetJobResult())) {
            case CARDACT_NONE:
                subState = STEP_SAVED;
                fader->Set(0, g_cardFadeLength, g_cardFadeLength);
                break;
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                MsgPopup_Finish();
                YesNo_Finish();
                state = STATE_CLOSED;
                break;
            }
        } else {
            if (g_cardT02WaitStep == 0) {
                if (CardRW_GetEjectState() == CARDRWSUB_EJECTING) {
                    MsgPopup_Open(POPUP_TAKE_CARD);
                    g_cardT02WaitStep = 1;
                }
            } else if (g_cardT02WaitStep == 1) {
                if (CardRW_GetEjectState() == CARDRWSUB_EJECTED) {
                    MsgPopup_Finish();
                    g_cardT02WaitStep = 2;
                }
            }
        }
        break;
    case STEP_SAVED:
        fader->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || fader->frame >= fader->duration) {
            MsgPopup_Close();
            subState = STEP_END;
        }
        break;
    case STEP_END:
        if (MsgPopup_GetCurrent() == -1) {
            state = STATE_FINISH;
            subState = STEP_FINISHED;
        }
        break;
    }
}

/* Lit while the proceed button is up. */
static void UpdateProceedLamp(clInputInterface *input) {
    if (input->IsPressed(g_mnProceedButtons[0])) {
        ButtonLamp_SetMode(LAMP_OFF);
    } else {
        ButtonLamp_SetMode(LAMP_ON);
    }
}

/* clMnCardRenew::Update with popups in place of the message panel: the
 * intro picks the popup and the credit slot (a test card, a card not
 * saved, or one due), then the yes / no, the renew or rewrite, or the
 * eject. */
void clMnCardT02::Update() {
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    int state = this->state;
    if (state != STATE_INTRO_WAIT && state != STATE_EJECT) {
        if (input->IsPressed(g_mnProceedButtons[0])) {
            lightTimer = 10;
        }
        if (lightTimer > 0) {
            --lightTimer;
            ButtonLamp_SetMode(LAMP_FLICKER);
        } else {
            ButtonLamp_SetMode(LAMP_ON);
        }
    }
    switch (state) {
    case STATE_INTRO:
        if (mode == 1) {
            if (!g_playerData.locTestCard) {
                slot = CREDIT_SLOT_CARD_RENEW;
                MsgPopup_Open(POPUP_RENEW_NOT_SAVED);
            } else {
                slot = CREDIT_SLOT_CARD_REWRITE;
                MsgPopup_Open(POPUP_TEST_NOT_SAVED);
            }
        } else {
            if (!g_playerData.locTestCard) {
                slot = CREDIT_SLOT_CARD_RENEW;
                MsgPopup_Open(POPUP_RENEW_TIME);
            } else {
                slot = CREDIT_SLOT_CARD_REWRITE;
                MsgPopup_Open(POPUP_TEST_CARD);
            }
        }
        CreditMgr_SetActiveSlot(slot);
        fader->Set(0, g_cardFadeLength, g_cardFadeLength);
        this->state = STATE_INTRO_WAIT;
        break;
    case STATE_INTRO_WAIT:
        UpdateProceedLamp(input);
        fader->Step();
        if (fader->frame >= fader->duration || input->IsPressed(g_mnProceedButtons[0])) {
            if (Sci2Card_IsDispenserEmpty()) {
                MsgPopup_Open(POPUP_NO_NEW_CARDS);
                fader->Set(0, g_cardFadeLength, g_cardFadeLength);
                waitTimer = 180;
                this->state = STATE_NO_NEW_CARD;
            } else {
                MsgPopup_Close();
                this->state = STATE_OPEN_CHOICE;
            }
        }
        break;
    case STATE_NO_NEW_CARD:
        UpdateProceedLamp(input);
        fader->Step();
        if (waitTimer != 0) {
            --waitTimer;
        } else if (fader->frame >= fader->duration || input->IsPressed(g_mnProceedButtons[0])) {
            MsgPopup_Close();
            ResetPlayer();
            g_cardT02PopupAlt = 0;
            this->state = STATE_EJECT;
            subState = STEP_EJECT_START;
        }
        break;
    case STATE_OPEN_CHOICE:
        if (MsgPopup_GetCurrent() == -1) {
            if (g_currentSceneState < SYNC_RACE_RUN) {
                if (slot == CREDIT_SLOT_CARD_RENEW) {
                    YesNo_Open(YESNO_RENEW_CARD_START, 1);
                } else {
                    YesNo_Open(YESNO_REWRITE_CARD_START, 1);
                }
            } else {
                if (slot == CREDIT_SLOT_CARD_RENEW) {
                    YesNo_Open(YESNO_RENEW_CARD_END, 1);
                } else {
                    YesNo_Open(YESNO_REWRITE_CARD_END, 1);
                }
            }
            fader->Set(0, 30, 30);
            this->state = STATE_START;
        }
        break;
    case STATE_START:
        fader->Step();
        if (fader->frame >= fader->duration) {
            int coins = CreditMgr_GetCoinCount(0);
            if (this->coins != coins) {
                timer = 1201;
            }
            this->coins = coins;
            creditReady = CardCreditReady();
            this->state = STATE_MAIN;
        }
        break;
    case STATE_MAIN:
        Select();
        break;
    case STATE_CHOOSE_YES:
        YesNo_SetChoice(0);
        fader->Step();
        if (fader->frame >= fader->duration) {
            cursor = 0;
            UiSE_Decide2();
            this->state = resumeState;
        }
        break;
    case STATE_CHOOSE_NO:
        YesNo_SetChoice(1);
        fader->Step();
        if (fader->frame >= fader->duration) {
            cursor = 1;
            UiSE_Decide2();
            this->state = resumeState;
        }
        break;
    case STATE_EJECT:
        ButtonLamp_SetMode(LAMP_OFF);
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
            finishState = 1;
            this->state = STATE_CLOSED;
        }
        break;
    }
    list->Update();
}

void clMnCardT02::Draw() {
    list->Draw();
}

/* The message fade length of the card tasks. The loads above are kept across
 * stores, which only a const object allows; its value is copied from the
 * settings file's constant by this file's static initializer. */
extern const int g_cardFadeLength = g_mnFadeFrames;
