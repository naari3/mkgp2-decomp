/* clMnCardT00 (0x801FAB58..0x801FB720): the card menu's read task: the reader
 * takes in a card while a yes/no lets the player stop, then the card read; an
 * unreadable or unusable card gets its message and is ejected, and the read
 * is tried again. */
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/InputPlayer.h"
#include "game/types/clButtonLamp.h"
#include "game/types/operator_new.h"
#include "game/types/clMnSetting.h"
#include "game/types/clMnCardT00.h"
#include "game/clMnCardT00.h"
#include "game/clMnSetting.h"
#include "game/main.h"
#include "game/clMnYesNoWindow.h"
#include "game/clCardErrCheck.h"
#include "game/UISeHelpers.h"
#include "game/InputMgr.h"
#include "game/Sci2CardRW.h"
#include "game/clGame.h"
#include "game/clMnPopup.h"
extern "C" {
struct InputManager;
}

clMnCardT00::~clMnCardT00() {}

extern "C" clMnCardT00 *clMnCardT00_Create(int id) { return new clMnCardT00(id); }

void clMnCardT00::Finish() {
    delete this;
}

/* STATE_INSERT: the yes / no choice while the reader waits for a card.
 * The proceed button on no ends the wait (STATE_FINISH_INSERT); on yes it
 * lights the prompt and, the first time only, restarts the timer. Once the
 * insert command ends, no error starts the read and a link or device error
 * closes the menu. Running out of time also ends the wait. */
void clMnCardT00::InsertCard() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    unsigned char busy = YesNo_GetPromptActive();
    int prev = cursor;
    unsigned char retry;

    if (MsgPopup_GetCurrent() == -1) {
        cursor += MenuInput_GetDir(input);
    }
    if (cursor < 0) {
        cursor = 0;
    } else if (cursor > 1) {
        cursor = 1;
    }
    YesNo_SetChoice(cursor);
    unsigned char done = card_insert_state_machine();
    if (input->IsPressed(g_mnProceedButtons[0])) {
        if (cursor == 1) {
            state = STATE_FINISH_INSERT;
            done = 0;
        } else if (!busy) {
            if (retries < 1) {
                retries++;
                timer = g_cardMenuRetryTimeouts[0] + 1;
            }
            UiSE_Decide2();
            YesNo_SetPromptActive(1);
        }
    }
    if (done == 1) {
        retry = 1;
        if (timer <= 1) {
            retry = 0;
        }
        switch (CardErr_CheckInsert(Sci2Card_GetJobResult(), retry)) {
        case CARDACT_NONE:
            MsgPopup_Close();
            YesNo_SetChoice(0);
            cursor = 0;
            UiSE_Decide2();
            state = STATE_START_READ;
            break;
        case CARDACT_ERROR_LINK:
        case CARDACT_ERROR_DEVICE:
            list->KillAll();
            MsgPopup_Finish();
            YesNo_Finish();
            state = STATE_DONE;
            break;
        case CARDACT_RETRY:
            break;
        }
    }
    if (prev != cursor) {
        UiSE_SelectChange();
    }
    if (timer <= 0) {
        state = STATE_FINISH_INSERT;
    }
}

/* STATE_READ: reads the card. On a read error it counts the check, shows
 * that error's popup (another one from the third failed check on), resets
 * the player data and ejects the card; after "Take card." it waits for a
 * card again while fewer than three checks failed and time is left, and
 * otherwise finishes with the reset data (READ_OK). A link or device error
 * closes the menu at once. */
void clMnCardT00::ReadCard() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    int step = subState;
    /* Per error: the popup for the first tries, then the one after three. */
    int popups[8] = { POPUP_TRY_OTHER_CARD_C, POPUP_NO_CARD_C, POPUP_TRY_OTHER_CARD_D, POPUP_NO_CARD_D,
                      POPUP_CHECK_CARD_SIDE,  POPUP_NO_CARD_A, POPUP_TRY_OTHER_CARD_B, POPUP_NO_CARD_B };
    int popup;
    int sel;

    if (step != READ_WAIT && step != READ_CHECK) {
        ButtonLamp_SetMode(LAMP_OFF);
    } else {
        ButtonLamp_SetMode(LAMP_FLICKER);
    }

    switch (step) {
    case READ_WAIT:
        if (card_read_tick()) {
            MsgPopup_Close();
            subState = READ_CHECK;
            CardPrint_QueueName();
        }
        break;
    case READ_CHECK:
        if (MsgPopup_GetCurrent() != -1) {
            break;
        }
        sel = -1;
        switch (CardErr_CheckRead(Sci2Card_GetJobResult())) {
        case CARDACT_NONE:
            clMnSetting_GetInstance()->IncCardCheckCount();
            clMnSetting_GetInstance()->Reset();
            subState = READ_OK;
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
            list->KillAll();
            MsgPopup_Finish();
            YesNo_Finish();
            state = STATE_DONE;
            break;
        case CARDACT_RETRY:
            subState = READ_WAIT;
            break;
        }
        if (sel == -1) {
            break;
        }
        clMnSetting_GetInstance()->IncCardCheckCount();
        popup = popups[sel * 2];
        if (clMnSetting_GetInstance()->checkCount >= 3) {
            popup = popups[sel * 2 + 1];
        }
        PlayerData_ResetForFlow();
        clMnSetting_GetInstance()->Reset();
        MsgPopup_Open(popup);
        fader->Set(0, 0x78, 0x78);
        subState = READ_SHOW_ERROR;
        break;
    case READ_SHOW_ERROR:
        fader->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || fader->Done()) {
            card_eject_init();
            g_playerData.Reset(1);
            MsgPopup_Open(POPUP_TAKE_CARD);
            subState = READ_EJECT;
        }
        break;
    case READ_EJECT:
        if (!card_eject_state_machine()) {
            break;
        }
        switch (CardErr_CheckEject(Sci2Card_GetJobResult())) {
        case CARDACT_NONE:
            fader->Set(0, 0x78, 0x78);
            subState = READ_TAKE_CARD;
            break;
        case CARDACT_ERROR_LINK:
        case CARDACT_ERROR_DEVICE:
            list->KillAll();
            MsgPopup_Finish();
            YesNo_Finish();
            state = STATE_DONE;
            subState = READ_END;
            break;
        case CARDACT_RETRY:
            subState = READ_EJECT;
            break;
        }
        break;
    case READ_TAKE_CARD:
        fader->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || fader->Done()) {
            MsgPopup_Close();
            Sci2Card_ResetRetryAndStatus();
            if (clMnSetting_GetInstance()->checkCount < 3 && timer > 1) {
                subState = READ_RETRY;
            } else {
                subState = READ_OK;
            }
        }
        break;
    case READ_RETRY:
        if (MsgPopup_GetCurrent() == -1) {
            timer = g_cardMenuRetryTimeouts[0] + 1;
            YesNo_ShowButtonText(1);
            card_send_insert_cmd_init();
            reading = 0;
            state = STATE_INSERT;
            subState = READ_WAIT;
        }
        break;
    case READ_OK:
        if (MsgPopup_GetCurrent() == -1) {
            subState = READ_END;
            MsgPopup_Close();
            state = STATE_FINISH;
        }
        break;
    }
}

/* Outside the read, the proceed button flickers the lamp for 10 frames.
 * Opens "do you have a card?" and starts the insert; an inserted card is
 * read, a failed insert is cancelled and, with no card in the reader, ends
 * as "no". A link or device error ends the task. The countdown stops while
 * reading and never runs out during a card command. */
void clMnCardT00::Update() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    int state = this->state;
    if (state != STATE_START_READ && state != STATE_READ) {
        if (input->IsPressed(g_mnProceedButtons[0])) {
            flash = 10;
        }
        if (flash > 0) {
            flash--;
            ButtonLamp_SetMode(LAMP_FLICKER);
        } else {
            ButtonLamp_SetMode(LAMP_ON);
        }
    }
    switch (state) {
    case -1:
        break;
    case STATE_OPEN:
        YesNo_Open(YESNO_HAVE_CARD, 1);
        if (g_yesNoHideButtonText) {
            YesNo_ShowButtonText(0);
        }
        card_send_insert_cmd_init();
        fader->Set(0, 30, 30);
        this->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        fader->Step();
        if (fader->frame >= fader->duration) {
            this->state = STATE_INSERT;
        }
        break;
    case STATE_INSERT:
        InsertCard();
        break;
    case STATE_FINISH_INSERT:
        if (card_insert_state_machine() == 1) {
            switch (CardErr_CheckInsert(Sci2Card_GetJobResult(), 0)) {
            case CARDACT_NONE:
                MsgPopup_Close();
                YesNo_SetChoice(0);
                cursor = 0;
                UiSE_Decide2();
                this->state = STATE_START_READ;
                break;
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                list->KillAll();
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = STATE_DONE;
                break;
            case CARDACT_RETRY:
                card_send_cancel_cmd_init();
                this->state = STATE_CANCEL;
                break;
            case 8: /* no CardErr_Check* function returns 8 */
                break;
            }
        }
        break;
    case STATE_CANCEL:
        if (card_cancel_state_machine()) {
            switch (CardErr_CheckCancel()) {
            default:
                YesNo_SetChoice(0);
                cursor = 0;
                MsgPopup_Close();
                Sci2Card_ResetRetryAndStatus();
                this->state = STATE_READ;
                subState = READ_WAIT;
                break;
            case CARDACT_NONE:
                if (!Sci2Card_IsCardInReader()) {
                    if (cursor == 0) {
                        YesNo_SetChoice(1);
                        cursor = 1;
                    }
                    UiSE_Decide2();
                    MsgPopup_Close();
                    this->state = STATE_FINISH;
                } else {
                    YesNo_SetChoice(0);
                    cursor = 0;
                    MsgPopup_Close();
                    this->state = STATE_START_READ;
                }
                break;
            case CARDACT_ERROR_LINK:
            case CARDACT_ERROR_DEVICE:
                list->KillAll();
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = STATE_DONE;
                break;
            }
        }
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
    case STATE_START_READ:
        if (MsgPopup_GetCurrent() == -1) {
            ButtonLamp_SetMode(LAMP_FLICKER);
        } else {
            ButtonLamp_SetMode(LAMP_OFF);
        }
        reading = 1;
        card_send_read_cmd_init();
        this->state = STATE_READ;
        subState = READ_WAIT;
        break;
    case STATE_READ:
        ReadCard();
        break;
    case STATE_FINISH:
        YesNo_Close();
        this->state = STATE_CLOSE;
        break;
    case STATE_CLOSE:
        if (list->Count() <= 0 && !YesNo_IsOpen()) {
            finishState = 1;
            this->state = STATE_DONE;
        }
        break;
    }
    if (this->state >= STATE_INSERT && timer > 0 && !reading) {
        timer--;
    }
    /* the countdown does not run out while a card command is under way */
    if (timer <= 0 && Sci2Card_GetCommandRunning() == 2) {
        timer = 1;
    }
    UiSE_CountdownTick(timer);
    list->Update();
}

void clMnCardT00::Draw() {
    list->Draw();
}
