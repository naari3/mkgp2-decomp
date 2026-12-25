#ifndef GAME_FLOWCARD_CARD_READ_HPP
#define GAME_FLOWCARD_CARD_READ_HPP

/* CardRead: the card reading step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

inline CardRead::CardRead(unsigned char m)
    : mode(m), panel(new ChoicePanel(1, 0, 1)), state(STATE_OPEN), retries(g_gameMode == GAMEMODE_VS ? 2 : 3), timeLeft(lbl_806D9AB8),
      msg(new FlowPanel()) {
    newCard = 0;
    readOk = 0;
    prompted = 0;
    skip = 0;
    pinged = 0;
    errTex = lbl_806D9AB4;
    errCode = 0;
    pingFails = 0;
    msg->showBg = 1;
    msg.p->SetLayer(5);
    if (ServiceValue_Get() || !ServiceEnable_Get()) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = lbl_806D9AB0;
        next = STATE_DONE;
        skip = 1;
    } else {
        FlowGuide_Open(0x1AD4);
        if (Sci2Card_IsCardInReader() == 1) {
            card_send_read_cmd_init();
            ChoicePanel_Choose(panel.p, 0, 0);
            state = STATE_READ;
        } else {
            card_send_cleaning_cmd_init();
        }
    }
}

extern "C" inline void CardRead_TickCleaning(CardRead *self) {
    if (card_cleaning_state_machine() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_NO_CARD:
            card_send_cleaning_cmd_init();
            break;
        case CARDRW_ERR_EJECT_JAM:
            if (!CardRead_ConsumeRetry(self)) {
                card_send_cleaning_cmd_init();
                break;
            }
            return;
        case CARDRW_ERR_JAM:
            self->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            return;
        case CARDRW_ERR_LINK:
            self->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            return;
        case CARDRW_ERR_SYSTEM:
            self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            return;
        case CARDRW_ERR_PRINTER:
        default:
            if (Sci2Card_IsCardInReader() == 1) {
                ChoicePanel_Choose(self->panel.p, 0, 0);
                self->state = CardRead::STATE_READ;
                self->msg.p->Close();
                card_send_read_cmd_init();
            } else {
                card_send_cleaning_cmd_init();
            }
            break;
        }
    }
    InputState *in = GetInput();
    int dir = in->dir;
    bool press = in->Decided();
    if (Sci2Card_IsCardInReader() == 1) {
        dir = 0;
        press = 0;
        ChoicePanel_Choose(self->panel.p, 0, 0);
    }
    if (self->msg->state == 0) {
        ChoicePanel_Update(self->panel.p, dir, press);
        self->timeLeft -= lbl_806D9A78;
        if (self->timeLeft < lbl_806D9A74) {
            self->timeLeft = lbl_806D9AB0;
        }
        if (press == 1) {
            SetRumbleMode(0, 1, 1);
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    if (self->panel->Choice() == 1 || self->timeLeft <= lbl_806D9A74) {
        ChoicePanel_Choose(self->panel.p, 1, 1);
        self->state = CardRead::STATE_CLEAN_THEN_PING;
        return;
    }
    if (self->panel->Choice() == 0 && !Sci2Card_IsCardInReader()) {
        self->panel->state = 1;
        if (GetInput()) {
            SetInput(1);
        }
        if (self->timeLeft > lbl_806D9A74 && self->msg->state == 0) {
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_INSERT_CARD);
            SetInput(1);
            if (self->prompted == 0) {
                self->prompted = 1;
                self->timeLeft = lbl_806D9AB8;
            }
        }
    }
}

extern "C" inline void CardRead_TickRead(CardRead *self) {
    if (card_read_tick()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_OK:
        case CARDRW_CARD_USED_UP:
            switch (Sci2Card_GetUnpackStatusCode()) {
            case CARDREAD_NEW_CARD:
            case CARDREAD_VALID:
            case CARDREAD_REWRITTEN:
                if ((signed char)g_playerData.cardState != CARDVER_CURRENT) {
                    self->readOk = 1;
                }
                ChoicePanel_Choose(self->panel.p, 0, 0);
                CardRead_Finish(self);
                break;
            case CARDREAD_UPDATE_PENDING:
                PlayerData_ResetForFlow();
                self->Eject(FLOWMSG_CARD_USED_UP);
                break;
            case CARDREAD_NO_PLAYS:
                if ((signed char)g_playerData.cardState != CARDVER_CURRENT) {
                    self->readOk = 1;
                }
                CardRead_Finish(self);
                self->newCard = 1;
                self->state = CardRead::STATE_FINISH;
                break;
            default:
                self->Eject(FLOWMSG_CARD_INVALID);
                break;
            }
            break;
        case CARDRW_ERR_UNUSABLE_CARD:
            self->Eject(FLOWMSG_CHECK_CARD_SIDE);
            break;
        case CARDRW_CARD_UNREADABLE:
            self->Eject(FLOWMSG_TRY_OTHER_CARD);
            break;
        case CARDRW_CARD_UNUSABLE:
            self->Eject(FLOWMSG_DATA_CORRUPT);
            break;
        case CARDRW_CARD_EMPTY:
        default:
            self->Eject(FLOWMSG_READ_ERROR);
            break;
        }
    }
}

extern "C" inline void CardRead_TickPing(CardRead *self) {
    if (self->pinged == 0) {
        if (!card_ping_state_machine()) {
            return;
        }
    } else if (!Sci2Card_WaitPingStatus()) {
        return;
    }
    if (Sci2Card_GetPrintErrorCode() >= CARDRW_ERR_LINK) {
        if (!CardRead_ConsumeRetry(self)) {
            card_send_ping_cmd_init();
        }
        return;
    }
    switch (Sci2Card_GetPrintErrorCode()) {
    case CARDRW_NO_CARD:
    case CARDRW_ERR_EJECT_JAM:
        if (++self->pingFails >= 3) {
            self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
        } else {
            Sci2Card_ResetRetryAndStatus();
            card_send_cleaning_cmd_init();
            self->state = CardRead::STATE_CLEAN_THEN_PING;
        }
        break;
    case CARDRW_OK:
        if (Sci2Card_IsCardInReader() == 1 || Sci2Card_IsCardInside(Sci2Card_Singleton_Get()) == 1) {
            ChoicePanel_Choose(self->panel.p, 0, 0);
            self->state = CardRead::STATE_READ;
            Sci2Card_ResetRetryAndStatus();
            card_send_read_cmd_init();
        } else if (self->pinged == 0) {
            self->pinged = 1;
            Sci2Card_BeginSpace();
        } else {
            CardRead_Finish(self);
        }
        break;
    default:
        ChoicePanel_Choose(self->panel.p, 0, 0);
        Sci2Card_ResetRetryAndStatus();
        card_send_read_cmd_init();
        self->state = CardRead::STATE_READ;
        break;
    }
}

extern "C" inline void CardRead_TickCleanThenPing(CardRead *self) {
    if (card_cleaning_state_machine()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_NO_CARD:
        case CARDRW_ERR_EJECT_JAM:
            self->pinged = 0;
            card_send_ping_cmd_init();
            self->state = CardRead::STATE_PING;
            break;
        case CARDRW_ERR_JAM:
            self->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            self->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_ERR_SYSTEM:
            self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_PRINTER:
        default:
            if (Sci2Card_IsCardInReader() == 1) {
                ChoicePanel_Choose(self->panel.p, 0, 0);
                self->state = CardRead::STATE_READ;
                card_send_read_cmd_init();
            } else {
                self->pinged = 0;
                card_send_ping_cmd_init();
                self->state = CardRead::STATE_PING;
            }
            break;
        }
    }
}

extern "C" inline unsigned char CardRead_ConsumeRetry(CardRead *self) {
    self->retries--;
    Sci2Card_ResetRetryAndStatus();
    if (self->retries <= 0) {
        self->state = CardRead::STATE_RETRY_OUT;
        if (self->msg->state != 0) {
            self->msg.p->Close();
        }
        clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_START_WITHOUT_CARD);
        ChoicePanel_Choose(self->panel.p, 1, 0);
        return 1;
    }
    return 0;
}

extern "C" inline void CardRead_TickEject(CardRead *self) {
    if (self->msg->layout != FLOWMSG_TAKE_CARD && self->msg->state == 0) {
        clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_CARD);
        self->msg->autoClose = 0;
    }
    if (card_eject_state_machine()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_OK:
            if (!CardRead_ConsumeRetry(self)) {
                card_send_cleaning_cmd_init();
                self->msg.p->Close();
                self->msg->autoClose = 1;
                self->state = CardRead::STATE_CLEANING;
                self->timeLeft = lbl_806D9AB8;
            }
            break;
        case CARDRW_CARD_INSIDE:
            if (!CardRead_ConsumeRetry(self)) {
                card_eject_init();
            }
            break;
        case CARDRW_ERR_EJECT_JAM:
            self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            self->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        }
    }
}

extern "C" inline void CardRead_Finish(CardRead *self) {
    self->timeLeft = lbl_806D9AB0;
    FlowTimer_Set(lbl_806D9AB0);
    self->state = CardRead::STATE_FINISH;
    ChoicePanel_Close(self->panel.p);
    if (g_cardUse == 0) {
        FlowGuide_Close();
    }
    SetRumbleOutput(0, 0);
}

extern "C" inline void CardRead_TickRetryOut(CardRead *self) {
    if (self->msg->state == 0) {
        CardRead_Finish(self);
    }
}

extern "C" inline void CardRead_Update(CardRead *self) {
    switch (self->state) {
    case CardRead::STATE_OPEN:
        card_cleaning_state_machine();
        if (self->panel->state == 1) {
            self->state = CardRead::STATE_CLEANING;
            SetRumbleOutput(0, 1);
        }
        break;
    case CardRead::STATE_CLEANING:
        CardRead_TickCleaning(self);
        break;
    case CardRead::STATE_READ:
        CardRead_TickRead(self);
        break;
    case CardRead::STATE_PING:
        CardRead_TickPing(self);
        break;
    case CardRead::STATE_CLEAN_THEN_PING:
        CardRead_TickCleanThenPing(self);
        break;
    case CardRead::STATE_EJECT:
        CardRead_TickEject(self);
        break;
    case CardRead::STATE_FINISH:
        if (self->panel->state == 6) {
            self->state = CardRead::STATE_DONE;
        }
        break;
    case CardRead::STATE_RETRY_OUT:
        CardRead_TickRetryOut(self);
        break;
    case CardRead::STATE_NOTICE:
        if (self->msg->state == 0) {
            self->state = self->next;
        }
        break;
    case CardRead::STATE_DONE:
    case CardRead::STATE_ERROR:
        break;
    }
    if (self->skip == 0 && self->state != CardRead::STATE_CLEANING) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    self->msg.p->Update(GetInput()->held == 1);
    FlowTimer_Set(self->timeLeft);
}

inline CardRead::~CardRead() {
    FlowTimer_Set(lbl_806D9AB0);
}

extern "C" inline void CardRead_Draw(CardRead *self) {
    if (self->state == CardRead::STATE_ERROR) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, 1)
    } else {
        ChoicePanel_Draw(self->panel.p);
        self->msg.p->Draw();
    }
}

#endif /* GAME_FLOWCARD_CARD_READ_HPP */
