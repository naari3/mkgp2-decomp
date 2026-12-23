#ifndef GAME_FLOWCARD_CARD_READ_HPP
#define GAME_FLOWCARD_CARD_READ_HPP

/* CardRead: the card reading step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

inline CardRead::CardRead(unsigned char m)
    : mode(m), panel(new ChoicePanel(1, 0, 1)), state(0), retries(g_gameMode == 2 ? 2 : 3), timeLeft(lbl_806D9AB8),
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
    FlowPanel_SetLayer(msg.p, 5);
    if (ServiceValue_Get() || !ServiceEnable_Get()) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, 6);
        state = 9;
        timeLeft = lbl_806D9AB0;
        next = 7;
        skip = 1;
    } else {
        FlowGuide_Open(0x1AD4);
        if (Sci2Card_IsCardInReader() == 1) {
            card_send_read_cmd_init();
            ChoicePanel_Choose(panel.p, 0, 0);
            state = 2;
        } else {
            card_send_cleaning_cmd_init();
        }
    }
}

extern "C" inline void CardRead_TickCleaning(CardRead *self) {
    if (card_cleaning_state_machine() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 6:
            card_send_cleaning_cmd_init();
            break;
        case 0x64:
            if (!CardRead_ConsumeRetry(self)) {
                card_send_cleaning_cmd_init();
                break;
            }
            return;
        case 0x68:
            self->SetError(0x35, 0x9A);
            return;
        case 0x65:
            self->SetError(0x33, 0x9B);
            return;
        case 0x6A:
            self->SetError(0x37, 0x9C);
            return;
        case 0x69:
        default:
            if (Sci2Card_IsCardInReader() == 1) {
                ChoicePanel_Choose(self->panel.p, 0, 0);
                self->state = 2;
                FlowPanel_Close(self->msg.p);
                card_send_read_cmd_init();
            } else {
                card_send_cleaning_cmd_init();
            }
            break;
        }
    }
    InputState *in = GetInput();
    int dir = in->dir;
    /* fakematch: the (unsigned char) cast forces the extrwi truncation. Natural code: bool press = in->held == 1; */
    bool press = (unsigned char)(in->held == 1);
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
        self->state = 3;
        return;
    }
    if (self->panel->Choice() == 0 && !Sci2Card_IsCardInReader()) {
        self->panel->state = 1;
        if (GetInput()) {
            SetInput(1);
        }
        if (self->timeLeft > lbl_806D9A74 && self->msg->state == 0) {
            clFlowKart_SetupTextLayout(self->msg.p, 4);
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
        case 1:
        case 3:
            switch (Sci2Card_GetUnpackStatusCode()) {
            case 1:
            case 2:
            case 4:
                if ((signed char)g_playerData.cardState != 2) {
                    self->readOk = 1;
                }
                ChoicePanel_Choose(self->panel.p, 0, 0);
                CardRead_Finish(self);
                break;
            case 6:
                PlayerData_ResetForFlow();
                self->Eject(0x11);
                break;
            case 5:
                if ((signed char)g_playerData.cardState != 2) {
                    self->readOk = 1;
                }
                CardRead_Finish(self);
                self->newCard = 1;
                self->state = 6;
                break;
            default:
                self->Eject(0x12);
                break;
            }
            break;
        case 0x67:
            self->Eject(0x15);
            break;
        case 4:
            self->Eject(0x10);
            break;
        case 5:
            self->Eject(0x13);
            break;
        case 2:
        default:
            self->Eject(0x14);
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
    if (Sci2Card_GetPrintErrorCode() >= 0x65) {
        if (!CardRead_ConsumeRetry(self)) {
            card_send_ping_cmd_init();
        }
        return;
    }
    switch (Sci2Card_GetPrintErrorCode()) {
    case 6:
    case 0x64:
        if (++self->pingFails >= 3) {
            self->SetError(0x37, 0x9C);
        } else {
            Sci2Card_ResetRetryAndStatus();
            card_send_cleaning_cmd_init();
            self->state = 3;
        }
        break;
    case 1:
        if (Sci2Card_IsCardInReader() == 1 || Sci2Card_IsStatus1OneTwoThree(Sci2Card_Singleton_Get()) == 1) {
            ChoicePanel_Choose(self->panel.p, 0, 0);
            self->state = 2;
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
        self->state = 2;
        break;
    }
}

extern "C" inline void CardRead_TickCleanThenPing(CardRead *self) {
    if (card_cleaning_state_machine()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 6:
        case 0x64:
            self->pinged = 0;
            card_send_ping_cmd_init();
            self->state = 4;
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        case 0x65:
            self->SetError(0x33, 0x9B);
            break;
        case 0x6A:
            self->SetError(0x37, 0x9C);
            break;
        case 0x69:
        default:
            if (Sci2Card_IsCardInReader() == 1) {
                ChoicePanel_Choose(self->panel.p, 0, 0);
                self->state = 2;
                card_send_read_cmd_init();
            } else {
                self->pinged = 0;
                card_send_ping_cmd_init();
                self->state = 4;
            }
            break;
        }
    }
}

extern "C" inline unsigned char CardRead_ConsumeRetry(CardRead *self) {
    self->retries--;
    Sci2Card_ResetRetryAndStatus();
    if (self->retries <= 0) {
        self->state = 8;
        if (self->msg->state != 0) {
            FlowPanel_Close(self->msg.p);
        }
        clFlowKart_SetupTextLayout(self->msg.p, 0x19);
        ChoicePanel_Choose(self->panel.p, 1, 0);
        return 1;
    }
    return 0;
}

extern "C" inline void CardRead_TickEject(CardRead *self) {
    if (self->msg->layout != 2 && self->msg->state == 0) {
        clFlowKart_SetupTextLayout(self->msg.p, 2);
        self->msg->autoClose = 0;
    }
    if (card_eject_state_machine()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 1:
            if (!CardRead_ConsumeRetry(self)) {
                card_send_cleaning_cmd_init();
                FlowPanel_Close(self->msg.p);
                self->msg->autoClose = 1;
                self->state = 1;
                self->timeLeft = lbl_806D9AB8;
            }
            break;
        case 7:
            if (!CardRead_ConsumeRetry(self)) {
                card_eject_init();
            }
            break;
        case 0x64:
            self->SetError(0x37, 0x9C);
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        }
    }
}

extern "C" inline void CardRead_Finish(CardRead *self) {
    self->timeLeft = lbl_806D9AB0;
    FlowTimer_Set(lbl_806D9AB0);
    self->state = 6;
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
    case 0:
        card_cleaning_state_machine();
        if (self->panel->state == 1) {
            self->state = 1;
            SetRumbleOutput(0, 1);
        }
        break;
    case 1:
        CardRead_TickCleaning(self);
        break;
    case 2:
        CardRead_TickRead(self);
        break;
    case 4:
        CardRead_TickPing(self);
        break;
    case 3:
        CardRead_TickCleanThenPing(self);
        break;
    case 5:
        CardRead_TickEject(self);
        break;
    case 6:
        if (self->panel->state == 6) {
            self->state = 7;
        }
        break;
    case 8:
        CardRead_TickRetryOut(self);
        break;
    case 9:
        if (self->msg->state == 0) {
            self->state = self->next;
        }
        break;
    case 7:
    case 10:
        break;
    }
    if (self->skip == 0 && self->state != 1) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    FlowPanel_Update(self->msg.p, GetInput()->held == 1);
    FlowTimer_Set(self->timeLeft);
}

inline CardRead::~CardRead() {
    FlowTimer_Set(lbl_806D9AB0);
}

extern "C" inline void CardRead_Draw(CardRead *self) {
    if (self->state == 10) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, 1)
    } else {
        ChoicePanel_Draw(self->panel.p);
        FlowPanel_Draw(self->msg.p);
    }
}

#endif /* GAME_FLOWCARD_CARD_READ_HPP */
