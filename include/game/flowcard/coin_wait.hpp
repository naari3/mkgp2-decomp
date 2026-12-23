#ifndef GAME_FLOWCARD_COIN_WAIT_HPP
#define GAME_FLOWCARD_COIN_WAIT_HPP

/* CoinWait: the "insert coins" step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

inline CoinWait::CoinWait()
    : panel(new ChoicePanel(1, 0, 4)), state(1), timeLeft(lbl_806D9AB8), coins(CreditMgr_GetCoinCount(0, -1)),
      errTex(lbl_806D9AB4), errCode(0), credit(new CoinCounter(2)), msg(new FlowPanel()) {
    msg->showBg = 1;
    FlowPanel_SetLayer(msg.p, 5);
    CreditMgr_SetActiveSlot(2);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(2);
    if (ServiceValue_Get()) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, 6);
        state = 7;
        timeLeft = lbl_806D9AB0;
    } else if (Sci2Card_GetReceiptTestFlag() == 1) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, 7);
        state = 7;
        timeLeft = lbl_806D9AB0;
    } else {
        msg->autoClose = 0;
        FlowGuide_Open(0x1AD5);
    }
    SetRumbleOutput(0, 1);
}

extern "C" inline void CoinWait_ShowReceiptTest(CoinWait *self) {
    self->state = 7;
    self->timeLeft = lbl_806D9AB0;
    clFlowKart_SetupTextLayout(self->msg.p, 7);
    self->msg->autoClose = 1;
    ChoicePanel_Choose(self->panel.p, 1, 0);
    ChoicePanel_Close(self->panel.p);
}

extern "C" inline void CoinWait_TickPanelOpen(CoinWait *self) {
    if (self->panel->state == 1) {
        if (Sci2Card_GetReceiptTestFlag() == 1) {
            CoinWait_ShowReceiptTest(self);
        } else {
            self->state = 1;
        }
    }
}

/* fakematch (hand): opt_propagation off keeps `dir` a local, so its load is
 * emitted before the panel load (the scheduler keeps block order for the two
 * equal-key loads). natural: no pragma, ChoicePanel_Update(self->panel.p, in->dir, press).
 * Tried 12-23 without the pragma: same size, the dir and panel loads swapped,
 * also with dir through an inline getter and the panel through operator->. */
#pragma push
#pragma opt_propagation off
extern "C" inline void CoinWait_TickChoice(CoinWait *self) {
    InputState *in = GetInput();
    InputMgr_GetPlayer(GetInputManager(), 0);
    /* fakematch: the (unsigned char) cast forces the extrwi truncation (with
     * the pragma above; without it in->Decided() gives the same code).
     * Natural code: bool press = in->Decided(); */
    bool press = (unsigned char)(in->held == 1);
    int dir = in->dir;
    ChoicePanel_Update(self->panel.p, dir, press);
    if (press == 1) {
        SetRumbleMode(0, 1, 1);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (self->coins != coins) {
        self->timeLeft = lbl_806D9AB8;
    }
    self->coins = coins;
    if (self->panel->Choice() == 1) {
        CoinWait_Finish(self);
    } else if (self->panel->Choice() == 0) {
        if (CreditMgr_GetCreditCount(2) > 0) {
            CoinCounter_Show(self->credit.p);
            self->state = 6;
            self->panel->state = 1;
            if (GetInput()) {
                SetInput(1);
            }
        } else {
            card_save_trigger(0);
            self->state = 2;
            self->timeLeft = lbl_806D9AB0;
            FlowTimer_Set(lbl_806D9AB0);
            if (PlayerData_HasItem(&g_playerData, 0x33, 0) == 1 || PlayerData_HasItem(&g_playerData, 0x3A, 0) == 1 ||
                PlayerData_HasItem(&g_playerData, 0x3F, 0) == 1) {
                clFlowKart_SetupTextLayout(self->msg.p, 1);
            } else {
                clFlowKart_SetupTextLayout(self->msg.p, 0);
            }
            return;
        }
    }
    self->timeLeft -= lbl_806D9A78;
    if (self->timeLeft < lbl_806D9A74) {
        self->timeLeft = lbl_806D9ABC;
    }
    FlowTimer_Set(self->timeLeft);
    if (self->timeLeft <= lbl_806D9A74) {
        ChoicePanel_Choose(self->panel.p, 1, 1);
        CoinWait_Finish(self);
    }
}
#pragma pop

extern "C" inline void CoinWait_TickCardSave(CoinWait *self) {
    if (CardSave_Tick()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 1:
            CoinWait_Finish(self);
            CreditMgr_TryConfirmPlay(2);
            break;
        case 2:
            self->SetError(0, 0x9F);
            break;
        case 0x64:
        case 0x6A:
            self->SetError(0x37, 0x9C);
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        case 0x65:
            self->SetError(0x33, 0x9B);
            break;
        case 0x69:
            break;
        }
    }
}

extern "C" inline void CoinWait_Finish(CoinWait *self) {
    self->state = 4;
    ChoicePanel_Close(self->panel.p);
    if (self->msg->state != 0) {
        FlowPanel_Close(self->msg.p);
    }
    self->timeLeft = lbl_806D9AB0;
    FlowGuide_Close();
    FlowTimer_Set(lbl_806D9AB0);
    SetRumbleOutput(0, 0);
}

extern "C" inline void CoinWait_TickFinish(CoinWait *self) {
    CoinWait_Finish(self);
}

extern "C" inline void CoinWait_Update(CoinWait *self) {
    switch (self->state) {
    case 0:
        CoinWait_TickPanelOpen(self);
        break;
    case 1:
        CoinWait_TickChoice(self);
        break;
    case 2:
        CoinWait_TickCardSave(self);
        break;
    case 3:
        CoinWait_TickFinish(self);
        break;
    case 4:
        if (self->panel->state == 6) {
            self->state = 5;
        }
        break;
    case 6:
        if (self->credit->done == 1) {
            self->state = 1;
        }
        break;
    case 7:
        if (self->msg->state == 0) {
            self->state = 5;
        }
        break;
    case 5:
    case 8:
        break;
    }
    if (self->state != 1) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    FlowPanel_Update(self->msg.p, 0);
    CoinCounter_Draw(self->credit.p);
}

inline CoinWait::~CoinWait() {
    FlowTimer_Set(lbl_806D9AB0);
}

extern "C" inline void CoinWait_Draw(CoinWait *self) {
    if (self->state == 8) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        if (self->state != 7) {
            ChoicePanel_Draw(self->panel.p);
        }
        FlowPanel_Draw(self->msg.p);
        CoinCounter_Update(self->credit.p);
    }
}

#endif /* GAME_FLOWCARD_COIN_WAIT_HPP */
