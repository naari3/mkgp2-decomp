#ifndef GAME_FLOWCARD_CARD_BUY_HPP
#define GAME_FLOWCARD_CARD_BUY_HPP

/* CardBuy: the card purchase / rewrite step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

inline CardBuy::CardBuy(unsigned char rw)
    : coins(CreditMgr_GetCoinCount(0, -1)), state(STATE_OPEN), timeLeft(lbl_806D9AB8), msg(new FlowPanel()),
      panel(new ChoicePanel(0, 0, 5)), credit(new CoinCounter(3)), errTex(lbl_806D9AB4), errCode(0) {
    skip = 0;
    rewrite = rw;
    kicked = 0;
    msg->showBg = 1;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_CARD_RENEW);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(3);
    if (ServiceValue_Get()) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = lbl_806D9AB0;
        skip = 1;
    } else if (Sci2Card_GetReceiptTestFlag() == 1) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, FLOWMSG_NO_NEW_CARDS);
        state = STATE_NOTICE;
        timeLeft = lbl_806D9AB0;
        skip = 1;
    } else {
        FlowGuide_Open(0x1AD6);
        FlowTimer_Set(lbl_806D9AB8);
    }
    SetInput(1);
}

extern "C" inline void CardBuy_TickChoice(CardBuy *self) {
    int dir = GetInput()->dir;
    bool press = GetInput()->held == 1;
    if (press == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (self->credit->done == 1) {
        ChoicePanel_Update(self->panel.p, dir, press);
        self->timeLeft -= 0.016666668f;
        if (self->timeLeft < 0.0f) {
            self->timeLeft = 0.0f;
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (self->coins != coins) {
        self->timeLeft = 20.0f;
    }
    self->coins = coins;
    if (self->panel->Choice() == 1 || self->timeLeft <= 0.0f) {
        ChoicePanel_Choose(self->panel.p, 1, 1);
        SetRumbleOutput(0, 0);
        self->msg->autoClose = 0;
        if (self->rewrite == 1) {
            self->state = CardBuy::STATE_REWRITE;
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_SAVING);
        } else {
            PlayerData_ResetForFlow();
            self->state = CardBuy::STATE_EJECT;
            card_eject_init();
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_CARD);
        }
    } else if (self->panel->Choice() == 0) {
        if (CreditMgr_GetCreditCount(CREDIT_SLOT_CARD_RENEW) > 0) {
            CoinCounter_Show(self->credit.p);
            self->panel->state = 1;
            if (GetInput()) {
                SetInput(1);
            }
        } else {
            self->state = CardBuy::STATE_CREATE;
            self->timeLeft = -1.0f;
            card_save_trigger(1);
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_RENEWED);
            self->msg->autoClose = 0;
            SetRumbleOutput(0, 0);
        }
    }
}

extern "C" inline void CardBuy_TickCreate(CardBuy *self) {
    if (CardSave_Tick() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_ERR_WRITE:
            DebugPrintf("flow_card_renew - create - ERR_WRITE\n");
            break;
        case CARDRW_ERR_PRINTER:
            DebugPrintf("flow_card_renew - create - ERR_PRINT\n");
            break;
        case CARDRW_CARD_EMPTY:
            self->SetError(CARDERRNO_NONE, CARDERRTEX_CARD_EMPTY);
            break;
        case CARDRW_ERR_EJECT_JAM:
        case CARDRW_ERR_SYSTEM:
            self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            self->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            self->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_OK:
            DebugPrintf("flow_card_renew - create - ERR_NOTHING\n");
            CardBuy_Finish(self);
            CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_RENEW);
            self->state = CardBuy::STATE_CLOSE;
            break;
        }
    } else if (CardRW_GetSubState() == CARDRWSUB_EJECTING) {
        if (self->msg->layout != FLOWMSG_TAKE_OLD_CARD) {
            self->msg.p->Close();
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_OLD_CARD);
            self->msg->autoClose = 0;
        }
    } else if (CardRW_GetSubState() == CARDRWSUB_EJECTED) {
        if (self->msg->state != 0) {
            self->msg.p->Close();
        }
    }
}

extern "C" inline void CardBuy_TickRewrite(CardBuy *self) {
    switch (card_rw_get_substate()) {
    case CARDCMD_WRITE:
    case CARDCMD_PRINT:
        if (self->msg->layout != FLOWMSG_SAVING) {
            self->msg.p->Close();
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_SAVING);
        }
        break;
    case CARDCMD_EJECT_START:
    case CARDCMD_EJECT:
        if (self->msg->layout != FLOWMSG_TAKE_CARD) {
            self->msg.p->Close();
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_CARD);
        }
        break;
    }
    if (self->kicked == 0) {
        if (!card_rw_kick_state_machine()) {
            return;
        }
        self->kicked = 1;
    }
    if (card_rw_state_machine()) {
        if (!CardBuy_RWError(self)) {
            PlayerData_ResetForFlow();
            CardBuy_Finish(self);
            self->state = CardBuy::STATE_CLOSE;
        }
    }
}

extern "C" inline void CardBuy_Finish(CardBuy *self) {
    ChoicePanel_Close(self->panel.p);
    self->msg.p->Close();
    FlowGuide_Close();
}

extern "C" inline void CardBuy_TickEject(CardBuy *self) {
    if (card_eject_state_machine() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_ERR_PRINTER:
            DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
            break;
        case CARDRW_CARD_EMPTY:
            DebugPrintf("flow_card_renew - eject - ERR_EMPTY_DISPENSER\n");
            break;
        case CARDRW_ERR_EJECT_JAM:
        case CARDRW_ERR_SYSTEM:
            self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            self->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            self->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_OK:
            DebugPrintf("flow_card_renew - eject - ERR_NOTHING\n");
            CardBuy_Finish(self);
            self->state = CardBuy::STATE_CLOSE;
            break;
        }
    }
}

extern "C" inline void CardBuy_Update(CardBuy *self) {
    switch (self->state) {
    case CardBuy::STATE_OPEN:
        if (self->panel->IsOpen() == 1) {
            self->state = CardBuy::STATE_CHOICE;
            SetRumbleOutput(0, 1);
        }
        break;
    case CardBuy::STATE_CHOICE:
        CardBuy_TickChoice(self);
        break;
    case CardBuy::STATE_CREATE:
        CardBuy_TickCreate(self);
        break;
    case CardBuy::STATE_REWRITE:
        CardBuy_TickRewrite(self);
        break;
    case CardBuy::STATE_EJECT:
        CardBuy_TickEject(self);
        break;
    case CardBuy::STATE_CLOSE:
        if (self->skip != 0 || (self->credit->done != 0 && self->panel->state == 6)) {
            if (self->msg->state == 0) {
                self->state = CardBuy::STATE_DONE;
            }
        }
        break;
    case CardBuy::STATE_DONE:
        break;
    case CardBuy::STATE_NOTICE:
        if (self->msg->state == 0) {
            PlayerData_ResetForFlow();
            self->msg->autoClose = 0;
            if (self->rewrite == 1) {
                self->state = CardBuy::STATE_REWRITE;
                card_rw_kick_state_machine();
            } else {
                self->state = CardBuy::STATE_EJECT;
                card_eject_init();
                clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_CARD);
            }
        }
        break;
    case CardBuy::STATE_ERROR:
        g_flowHintFade = -1;
        return;
    }
    self->msg.p->Update(GetInput()->held == 1);
    if (self->skip == 0) {
        if (self->state != CardBuy::STATE_CHOICE) {
            ChoicePanel_Update(self->panel.p, 0, 0);
        }
        CoinCounter_Draw(self->credit.p);
    }
    FlowTimer_Set(self->timeLeft);
}

inline CardBuy::~CardBuy() {
    FlowGuide_Close();
    FlowTimer_Set(lbl_806D9AB0);
    SetInput(0);
}

extern "C" inline void CardBuy_Draw(CardBuy *self) {
    if (self->state == CardBuy::STATE_ERROR) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        if (self->skip == 0) {
            ChoicePanel_Draw(self->panel.p);
        }
        self->msg.p->Draw();
        CoinCounter_Update(self->credit.p);
    }
}

#endif /* GAME_FLOWCARD_CARD_BUY_HPP */
