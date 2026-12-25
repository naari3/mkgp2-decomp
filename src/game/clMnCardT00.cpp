/* clMnCardT00 card read/print/cleaning task; RTTI and vtable emitted by C++. */
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/InputPlayer.h"
#include "game/types/clButtonLamp.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void operator delete(void *) throw();
#include "game/FlowScene.h"
#include "game/types/clMnSetting.h"
#include "game/types/clMnCardT00.h"
#include "game/clMnSetting.h"
extern "C" {
extern unsigned char g_yesNoHideButtonText;
#include "game/clMnYesNoWindow.h"
int CardErr_CheckCleaning(int, int);
void MsgPopup_Finish();
int CardErr_CheckPing();
unsigned char YesNo_IsOpen();
#include "game/UISeHelpers.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/Sci2CardRW.h"
void MsgPopup_Close(void);
#include "game/CardRegister_KickoffArm.h"
int CardErr_CheckRead(int code);
int CardErr_CheckEject(int code);
#include "game/clGame.h"
#include "game/clMnPopup.h"
}

clMnCardT00::~clMnCardT00() {}

extern "C" clMnCardT00 *clMnCardT00_Create(int id) { return new clMnCardT00(id); }

void clMnCardT00::Finish() { delete this; }

void clMnCardT00::CleanCard() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char busy = YesNo_GetPromptActive();
    int prev = this->cursor;
    unsigned char done;
    int retry;

    if (MsgPopup_GetCurrent() == -1) {
        this->cursor += MenuInput_GetDir(input);
    }
    if (this->cursor < 0) {
        this->cursor = 0;
    } else if (this->cursor > 1) {
        this->cursor = 1;
    }
    YesNo_SetChoice(this->cursor);
    done = card_cleaning_state_machine();
    if (input->IsPressed(g_mnProceedButtons[0])) {
        if (this->cursor == 1) {
            this->state = STATE_FINISH_CLEANING;
            done = 0;
        } else if (!busy) {
            if (this->retries < 1) {
                this->retries++;
                this->timer = g_cardMenuRetryTimeouts[0] + 1;
            }
            UiSE_Decide2();
            YesNo_SetPromptActive(1);
        }
    }
    if (done == 1) {
        retry = 1;
        if (this->timer <= 1) {
            retry = 0;
        }
        switch (CardErr_CheckCleaning(Sci2Card_GetPrintErrorCode(), retry)) {
        case CARDACT_NONE:
            MsgPopup_Close();
            YesNo_SetChoice(0);
            this->cursor = 0;
            UiSE_Decide2();
            this->state = STATE_START_READ;
            break;
        case CARDACT_ERROR_LINK:
        case CARDACT_ERROR_DEVICE:
            this->list->KillAll();
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = STATE_DONE;
            break;
        case CARDACT_RETRY:
            break;
        }
    }
    if (prev != this->cursor) {
        UiSE_SelectChange();
    }
    if (this->timer <= 0) {
        this->state = STATE_FINISH_CLEANING;
    }
}

void clMnCardT00::ReadCard() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int step = this->subState;
    /* Per error: the popup for the first tries, then the one after three. */
    int popups[8] = { POPUP_TRY_OTHER_CARD_C, POPUP_NO_CARD_C, POPUP_TRY_OTHER_CARD_D, POPUP_NO_CARD_D,
                      POPUP_CHECK_CARD_SIDE, POPUP_NO_CARD_A, POPUP_TRY_OTHER_CARD_B, POPUP_NO_CARD_B };
    int popup;
    int sel;

    if (step != READ_WAIT && step != READ_CHECK) {
        clButtonLamp *m = clButtonLamp_GetInstance();
        m->mode[0] = 0;
    } else {
        clButtonLamp *m = clButtonLamp_GetInstance();
        m->mode[0] = 4;
    }

    switch (step) {
    case READ_WAIT:
        if (card_read_tick()) {
            MsgPopup_Close();
            this->subState = READ_CHECK;
            CardRegister_KickoffArm();
        }
        break;
    case READ_CHECK:
        if (MsgPopup_GetCurrent() != -1) {
            break;
        }
        sel = -1;
        switch (CardErr_CheckRead(Sci2Card_GetPrintErrorCode())) {
        case CARDACT_NONE:
            (clMnSetting_GetInstance())->IncCardCheckCount();
            (clMnSetting_GetInstance())->Reset();
            this->subState = READ_OK;
            DebugPrintf("card read ok *************\n");
            break;
        case CARDACT_UNREADABLE:
            sel = 0;
            break;
        case CARDACT_UPDATE_PENDING:
            sel = 1;
            break;
        case CARDACT_UNUSABLE_STATUS:
            sel = 2;
            break;
        case CARDACT_UNUSABLE:
            sel = 3;
            break;
        case CARDACT_ERROR_LINK:
        case CARDACT_ERROR_DEVICE:
            this->list->KillAll();
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = STATE_DONE;
            break;
        case CARDACT_RETRY:
            this->subState = READ_WAIT;
            break;
        }
        if (sel == -1) {
            break;
        }
        (clMnSetting_GetInstance())->IncCardCheckCount();
        popup = popups[sel * 2];
        if (clMnSetting_GetInstance()->checkCount >= 3) {
            popup = popups[sel * 2 + 1];
        }
        PlayerData_ResetForFlow();
        (clMnSetting_GetInstance())->Reset();
        MsgPopup_Open(popup);
        this->fader->Set(0, 0x78, 0x78);
        this->subState = READ_SHOW_ERROR;
        break;
    case READ_SHOW_ERROR:
        this->fader->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || this->fader->Done()) {
            card_eject_init();
            g_playerData.Reset(1);
            MsgPopup_Open(POPUP_TAKE_CARD);
            this->subState = READ_EJECT;
        }
        break;
    case READ_EJECT:
        if (!card_eject_state_machine()) {
            break;
        }
        switch (CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
        case CARDACT_NONE:
            this->fader->Set(0, 0x78, 0x78);
            this->subState = READ_TAKE_CARD;
            break;
        case CARDACT_ERROR_LINK:
        case CARDACT_ERROR_DEVICE:
            this->list->KillAll();
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = STATE_DONE;
            this->subState = READ_END;
            break;
        case CARDACT_RETRY:
            this->subState = READ_EJECT;
            break;
        }
        break;
    case READ_TAKE_CARD:
        this->fader->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || this->fader->Done()) {
            MsgPopup_Close();
            Sci2Card_ResetRetryAndStatus();
            if (clMnSetting_GetInstance()->checkCount < 3 && this->timer > 1) {
                this->subState = READ_RETRY;
            } else {
                this->subState = READ_OK;
            }
        }
        break;
    case READ_RETRY:
        if (MsgPopup_GetCurrent() == -1) {
            this->timer = g_cardMenuRetryTimeouts[0] + 1;
            YesNo_ShowButtonText(1);
            card_send_cleaning_cmd_init();
            this->reading = 0;
            this->state = STATE_CLEAN;
            this->subState = READ_WAIT;
        }
        break;
    case READ_OK:
        if (MsgPopup_GetCurrent() == -1) {
            this->subState = READ_END;
            MsgPopup_Close();
            this->state = STATE_FINISH;
        }
        break;
    }
}

void clMnCardT00::Update() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int state = this->state;
    if (state != STATE_START_READ && state != STATE_READ) {
        if (input->IsPressed(g_mnProceedButtons[0])) this->flash = 10;
        if (this->flash > 0) {
            this->flash--;
            clButtonLamp *m = clButtonLamp_GetInstance();
            m->mode[0] = 4;
        } else { clButtonLamp *m = clButtonLamp_GetInstance(); m->mode[0] = 1; }
    }
    switch (state) {
    case -1: break;
    case STATE_OPEN:
        YesNo_Open(0, 1);
        if (g_yesNoHideButtonText) YesNo_ShowButtonText(0);
        card_send_cleaning_cmd_init();
        this->fader->Set(0, 30, 30);
        this->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        this->fader->Step();
        if (this->fader->frame >= this->fader->duration) this->state = STATE_CLEAN;
        break;
    case STATE_CLEAN: CleanCard(); break;
    case STATE_FINISH_CLEANING:
        if (card_cleaning_state_machine() == 1) {
            switch (CardErr_CheckCleaning(Sci2Card_GetPrintErrorCode(), 0)) {
            case CARDACT_NONE:
                MsgPopup_Close();
                YesNo_SetChoice(0);
                this->cursor = 0;
                UiSE_Decide2();
                this->state = STATE_START_READ;
                break;
            case CARDACT_ERROR_LINK: case CARDACT_ERROR_DEVICE:
                this->list->KillAll();
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = STATE_DONE;
                break;
            case CARDACT_RETRY:
                card_send_ping_cmd_init();
                this->state = STATE_PING;
                break;
            case 8: break;
            }
        }
        break;
    case STATE_PING:
        if (card_ping_state_machine()) {
            switch (CardErr_CheckPing()) {
            default:
                YesNo_SetChoice(0);
                this->cursor = 0;
                MsgPopup_Close();
                Sci2Card_ResetRetryAndStatus();
                this->state = STATE_READ;
                this->subState = READ_WAIT;
                break;
            case CARDACT_NONE:
                if (!Sci2Card_IsCardInReader()) {
                    if (this->cursor == 0) { YesNo_SetChoice(1); this->cursor = 1; }
                    UiSE_Decide2();
                    MsgPopup_Close();
                    this->state = STATE_FINISH;
                } else {
                    YesNo_SetChoice(0);
                    this->cursor = 0;
                    MsgPopup_Close();
                    this->state = STATE_START_READ;
                }
                break;
            case CARDACT_ERROR_LINK: case CARDACT_ERROR_DEVICE:
                this->list->KillAll();
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = STATE_DONE;
                break;
            }
        }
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
    case STATE_START_READ:
        if (MsgPopup_GetCurrent() == -1) { clButtonLamp *m = clButtonLamp_GetInstance(); m->mode[0] = 4; }
        else { clButtonLamp *m = clButtonLamp_GetInstance(); m->mode[0] = 0; }
        this->reading = 1;
        card_send_read_cmd_init();
        this->state = STATE_READ;
        this->subState = READ_WAIT;
        break;
    case STATE_READ: ReadCard(); break;
    case STATE_FINISH: YesNo_Close(); this->state = STATE_CLOSE; break;
    case STATE_CLOSE:
        if (this->list->Count() <= 0 && !YesNo_IsOpen()) { this->finishState = 1; this->state = STATE_DONE; }
        break;
    }
    if (this->state >= STATE_CLEAN && this->timer > 0 && !this->reading) this->timer--;
    if (this->timer <= 0 && Sci2Card_PollResponseStatusTri() == 2) this->timer = 1;
    UiSE_CountdownTick(this->timer);
    this->list->Update();
}

void clMnCardT00::Draw() { list->Draw(); }
