#ifndef GAME_FLOWCARD_CARD_READ_HPP
#define GAME_FLOWCARD_CARD_READ_HPP

/* CardRead: the card reading step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

inline CardRead::CardRead(unsigned char m)
    : mode(m), panel(new ChoicePanel(1, 0, 1)), state(STATE_OPEN), retries(g_gameMode == GAMEMODE_VS ? 2 : 3), timeLeft(20.0f),
      msg(new FlowPanel()) {
    usedUp = 0;
    legacyCard = 0;
    prompted = 0;
    cardsOff = 0;
    statusAsked = 0;
    errTex = "";
    errCode = 0;
    cancelFails = 0;
    msg->showBg = 1;
    msg->SetLayer(5);
    if (CardRwOff_Get() || !CardRwAvailable_Get()) {
        msg->autoClose = 1;
        msg->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
        next = STATE_DONE;
        cardsOff = 1;
    } else {
        FlowGuide_Open(RES_TITLE_CARD_QUESTION);
        if (Sci2Card_IsCardInReader() == 1) {
            card_send_read_cmd_init();
            panel->Choose(0, 0);
            state = STATE_READ;
        } else {
            card_send_insert_cmd_init();
        }
    }
}

inline void CardRead::TickInsert() {
    if (card_insert_state_machine() == 1) {
        switch (Sci2Card_GetJobResult()) {
        case CARDRW_NO_CARD:
            card_send_insert_cmd_init();
            break;
        case CARDRW_ERR_EJECT_JAM:
            if (!ConsumeRetry()) {
                card_send_insert_cmd_init();
                break;
            }
            return;
        case CARDRW_ERR_JAM:
            SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            return;
        case CARDRW_ERR_LINK:
            SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            return;
        case CARDRW_ERR_SYSTEM:
            SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            return;
        case CARDRW_ERR_PRINTER:
        default:
            if (Sci2Card_IsCardInReader() == 1) {
                panel->Choose(0, 0);
                state = CardRead::STATE_READ;
                msg->Close();
                card_send_read_cmd_init();
            } else {
                card_send_insert_cmd_init();
            }
            break;
        }
    }
    clMenuInput *in = GetInput();
    int dir = in->dir;
    bool press = in->Decided();
    if (Sci2Card_IsCardInReader() == 1) {
        dir = 0;
        press = 0;
        panel->Choose(0, 0);
    }
    if (msg->state == FlowPanel::STATE_CLOSED) {
        panel->Update(dir, press);
        timeLeft -= 1.0f / 60.0f;
        if (timeLeft < 0.0f) {
            timeLeft = -1.0f;
        }
        if (press == 1) {
            SetRumbleMode(0, RUMBLE_FLASH, 1);
        }
    } else {
        panel->Update(0, 0);
    }
    if (panel->Choice() == 1 || timeLeft <= 0.0f) {
        panel->Choose(1, 1);
        state = CardRead::STATE_INSERT_THEN_CANCEL;
        return;
    }
    if (panel->Choice() == 0 && !Sci2Card_IsCardInReader()) {
        panel->state = ChoicePanel::STATE_CHOOSING;
        if (GetInput()) {
            teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
        }
        if (timeLeft > 0.0f && msg->state == FlowPanel::STATE_CLOSED) {
            msg->SetLayout(FLOWMSG_INSERT_CARD);
            teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            if (prompted == 0) {
                prompted = 1;
                timeLeft = 20.0f;
            }
        }
    }
}

inline void CardRead::TickRead() {
    if (card_read_tick()) {
        switch (Sci2Card_GetJobResult()) {
        case CARDRW_OK:
        case CARDRW_CARD_USED_UP:
            switch (Sci2Card_GetUnpackStatusCode()) {
            case CARDREAD_NEW_CARD:
            case CARDREAD_VALID:
            case CARDREAD_REWRITTEN:
                if ((signed char)g_playerData.cardState != CARDVER_CURRENT) {
                    legacyCard = 1;
                }
                panel->Choose(0, 0);
                Finish();
                break;
            case CARDREAD_UPDATE_PENDING:
                PlayerData_ResetForFlow();
                Eject(FLOWMSG_CARD_USED_UP);
                break;
            case CARDREAD_NO_PLAYS:
                if ((signed char)g_playerData.cardState != CARDVER_CURRENT) {
                    legacyCard = 1;
                }
                Finish();
                usedUp = 1;
                state = CardRead::STATE_FINISH;
                break;
            default:
                Eject(FLOWMSG_CARD_INVALID);
                break;
            }
            break;
        case CARDRW_ERR_UNUSABLE_CARD:
            Eject(FLOWMSG_CHECK_CARD_SIDE);
            break;
        case CARDRW_CARD_UNREADABLE:
            Eject(FLOWMSG_TRY_OTHER_CARD);
            break;
        case CARDRW_CARD_UNUSABLE:
            Eject(FLOWMSG_DATA_CORRUPT);
            break;
        case CARDRW_CARD_EMPTY:
        default:
            Eject(FLOWMSG_READ_ERROR);
            break;
        }
    }
}

inline void CardRead::TickCancel() {
    if (statusAsked == 0) {
        if (!card_cancel_state_machine()) {
            return;
        }
    } else if (!Sci2Card_WaitStatus()) {
        return;
    }
    if (Sci2Card_GetJobResult() >= CARDRW_ERR_LINK) {
        if (!ConsumeRetry()) {
            card_send_cancel_cmd_init();
        }
        return;
    }
    switch (Sci2Card_GetJobResult()) {
    case CARDRW_NO_CARD:
    case CARDRW_ERR_EJECT_JAM:
        if (++cancelFails >= 3) {
            SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
        } else {
            Sci2Card_ResetRetryAndStatus();
            card_send_insert_cmd_init();
            state = CardRead::STATE_INSERT_THEN_CANCEL;
        }
        break;
    case CARDRW_OK:
        if (Sci2Card_IsCardInReader() == 1 || Sci2Card_Singleton_Get()->IsCardInside() == 1) {
            panel->Choose(0, 0);
            state = CardRead::STATE_READ;
            Sci2Card_ResetRetryAndStatus();
            card_send_read_cmd_init();
        } else if (statusAsked == 0) {
            statusAsked = 1;
            Sci2Card_BeginStatus();
        } else {
            Finish();
        }
        break;
    default:
        panel->Choose(0, 0);
        Sci2Card_ResetRetryAndStatus();
        card_send_read_cmd_init();
        state = CardRead::STATE_READ;
        break;
    }
}

inline void CardRead::TickInsertThenCancel() {
    if (card_insert_state_machine()) {
        switch (Sci2Card_GetJobResult()) {
        case CARDRW_NO_CARD:
        case CARDRW_ERR_EJECT_JAM:
            statusAsked = 0;
            card_send_cancel_cmd_init();
            state = CardRead::STATE_CANCEL;
            break;
        case CARDRW_ERR_JAM:
            SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_ERR_SYSTEM:
            SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_PRINTER:
        default:
            if (Sci2Card_IsCardInReader() == 1) {
                panel->Choose(0, 0);
                state = CardRead::STATE_READ;
                card_send_read_cmd_init();
            } else {
                statusAsked = 0;
                card_send_cancel_cmd_init();
                state = CardRead::STATE_CANCEL;
            }
            break;
        }
    }
}

inline unsigned char CardRead::ConsumeRetry() {
    retries--;
    Sci2Card_ResetRetryAndStatus();
    if (retries <= 0) {
        state = CardRead::STATE_RETRY_OUT;
        if (msg->state != FlowPanel::STATE_CLOSED) {
            msg->Close();
        }
        msg->SetLayout(FLOWMSG_START_WITHOUT_CARD);
        panel->Choose(1, 0);
        return 1;
    }
    return 0;
}

inline void CardRead::TickEject() {
    if (msg->layout != FLOWMSG_TAKE_CARD && msg->state == FlowPanel::STATE_CLOSED) {
        msg->SetLayout(FLOWMSG_TAKE_CARD);
        msg->autoClose = 0;
    }
    if (card_eject_state_machine()) {
        switch (Sci2Card_GetJobResult()) {
        case CARDRW_OK:
            if (!ConsumeRetry()) {
                card_send_insert_cmd_init();
                msg->Close();
                msg->autoClose = 1;
                state = CardRead::STATE_INSERT;
                timeLeft = 20.0f;
            }
            break;
        case CARDRW_CARD_INSIDE:
            if (!ConsumeRetry()) {
                card_eject_init();
            }
            break;
        case CARDRW_ERR_EJECT_JAM:
            SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        }
    }
}

inline void CardRead::Finish() {
    timeLeft = -1.0f;
    FlowTimer_Set(-1.0f);
    state = CardRead::STATE_FINISH;
    panel->Close();
    if (g_cardUse == 0) {
        FlowGuide_Close();
    }
    SetRumbleOutput(0, 0);
}

inline void CardRead::TickRetryOut() {
    if (msg->state == FlowPanel::STATE_CLOSED) {
        Finish();
    }
}

inline void CardRead::Update() {
    switch (state) {
    case CardRead::STATE_OPEN:
        card_insert_state_machine();
        if (panel->state == ChoicePanel::STATE_CHOOSING) {
            state = CardRead::STATE_INSERT;
            SetRumbleOutput(0, 1);
        }
        break;
    case CardRead::STATE_INSERT:
        TickInsert();
        break;
    case CardRead::STATE_READ:
        TickRead();
        break;
    case CardRead::STATE_CANCEL:
        TickCancel();
        break;
    case CardRead::STATE_INSERT_THEN_CANCEL:
        TickInsertThenCancel();
        break;
    case CardRead::STATE_EJECT:
        TickEject();
        break;
    case CardRead::STATE_FINISH:
        if (panel->state == ChoicePanel::STATE_CLOSED) {
            state = CardRead::STATE_DONE;
        }
        break;
    case CardRead::STATE_RETRY_OUT:
        TickRetryOut();
        break;
    case CardRead::STATE_NOTICE:
        if (msg->state == FlowPanel::STATE_CLOSED) {
            state = next;
        }
        break;
    case CardRead::STATE_DONE:
    case CardRead::STATE_ERROR:
        break;
    }
    if (cardsOff == 0 && state != CardRead::STATE_INSERT) {
        panel->Update(0, 0);
    }
    msg->Update(GetInput()->command == 1);
    FlowTimer_Set(timeLeft);
}

inline CardRead::~CardRead() {
    FlowTimer_Set(-1.0f);
}

inline void CardRead::Draw() {
    if (state == CardRead::STATE_ERROR) {
        DRAW_CARD_ERROR(errTex, errCode, 1)
    } else {
        panel->Draw();
        msg->Draw();
    }
}

#endif /* GAME_FLOWCARD_CARD_READ_HPP */
