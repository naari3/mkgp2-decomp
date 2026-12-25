#ifndef GAME_FLOWCARD_COIN_WAIT_HPP
#define GAME_FLOWCARD_COIN_WAIT_HPP

/* CoinWait: the "insert coins" step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

inline CoinWait::CoinWait()
    : panel(new ChoicePanel(1, 0, 4)), state(STATE_CHOICE), timeLeft(lbl_806D9AB8), coins(CreditMgr_GetCoinCount(0, -1)),
      errTex(lbl_806D9AB4), errCode(0), credit(new CoinCounter(2)), msg(new FlowPanel()) {
    msg->showBg = 1;
    msg.p->SetLayer(5);
    CreditMgr_SetActiveSlot(CREDIT_SLOT_CARD_BUY);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(2);
    if (ServiceValue_Get()) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = lbl_806D9AB0;
    } else if (Sci2Card_GetReceiptTestFlag() == 1) {
        msg->autoClose = 1;
        clFlowKart_SetupTextLayout(msg.p, FLOWMSG_NO_NEW_CARDS);
        state = STATE_NOTICE;
        timeLeft = lbl_806D9AB0;
    } else {
        msg->autoClose = 0;
        FlowGuide_Open(0x1AD5);
    }
    SetRumbleOutput(0, 1);
}

extern "C" inline void CoinWait_ShowReceiptTest(CoinWait *self) {
    self->state = CoinWait::STATE_NOTICE;
    self->timeLeft = lbl_806D9AB0;
    clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_NO_NEW_CARDS);
    self->msg->autoClose = 1;
    ChoicePanel_Choose(self->panel.p, 1, 0);
    ChoicePanel_Close(self->panel.p);
}

extern "C" inline void CoinWait_TickPanelOpen(CoinWait *self) {
    if (self->panel->state == 1) {
        if (Sci2Card_GetReceiptTestFlag() == 1) {
            CoinWait_ShowReceiptTest(self);
        } else {
            self->state = CoinWait::STATE_CHOICE;
        }
    }
}

/* `dir` is an InputStep local: a local of enum type stays a value of its
 * own, so its load is emitted ahead of the panel's (docs/thread_tips.md,
 * "An enum-typed local is not propagated"). */
extern "C" inline void CoinWait_TickChoice(CoinWait *self) {
    InputState *in = GetInput();
    InputMgr_GetPlayer(GetInputManager(), 0);
    bool press = in->Decided();
    InputStep dir = in->dir;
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
        if (CreditMgr_GetCreditCount(CREDIT_SLOT_CARD_BUY) > 0) {
            CoinCounter_Show(self->credit.p);
            self->state = CoinWait::STATE_CREDIT;
            self->panel->state = 1;
            if (GetInput()) {
                SetInput(1);
            }
        } else {
            card_save_trigger(0);
            self->state = CoinWait::STATE_SAVE;
            self->timeLeft = lbl_806D9AB0;
            FlowTimer_Set(lbl_806D9AB0);
            if (PlayerData_HasItem(&g_playerData, ITEM_GOLD_BANANA, 0) == 1 || PlayerData_HasItem(&g_playerData, ITEM_GOLD_TARAI, 0) == 1 ||
                PlayerData_HasItem(&g_playerData, ITEM_GOLD_KOURA, 0) == 1) {
                clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_GOLD_ITEM);
            } else {
                clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_BASIC_ITEM);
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

extern "C" inline void CoinWait_TickCardSave(CoinWait *self) {
    if (CardSave_Tick()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_OK:
            CoinWait_Finish(self);
            CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_BUY);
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
        case CARDRW_ERR_PRINTER:
            break;
        }
    }
}

extern "C" inline void CoinWait_Finish(CoinWait *self) {
    self->state = CoinWait::STATE_CLOSE;
    ChoicePanel_Close(self->panel.p);
    if (self->msg->state != 0) {
        self->msg.p->Close();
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
    case CoinWait::STATE_OPEN:
        CoinWait_TickPanelOpen(self);
        break;
    case CoinWait::STATE_CHOICE:
        CoinWait_TickChoice(self);
        break;
    case CoinWait::STATE_SAVE:
        CoinWait_TickCardSave(self);
        break;
    case CoinWait::STATE_FINISH:
        CoinWait_TickFinish(self);
        break;
    case CoinWait::STATE_CLOSE:
        if (self->panel->state == 6) {
            self->state = CoinWait::STATE_DONE;
        }
        break;
    case CoinWait::STATE_CREDIT:
        if (self->credit->done == 1) {
            self->state = CoinWait::STATE_CHOICE;
        }
        break;
    case CoinWait::STATE_NOTICE:
        if (self->msg->state == 0) {
            self->state = CoinWait::STATE_DONE;
        }
        break;
    case CoinWait::STATE_DONE:
    case CoinWait::STATE_ERROR:
        break;
    }
    if (self->state != CoinWait::STATE_CHOICE) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    self->msg.p->Update(0);
    CoinCounter_Draw(self->credit.p);
}

inline CoinWait::~CoinWait() {
    FlowTimer_Set(lbl_806D9AB0);
}

extern "C" inline void CoinWait_Draw(CoinWait *self) {
    if (self->state == CoinWait::STATE_ERROR) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        if (self->state != CoinWait::STATE_NOTICE) {
            ChoicePanel_Draw(self->panel.p);
        }
        self->msg.p->Draw();
        CoinCounter_Update(self->credit.p);
    }
}

#endif /* GAME_FLOWCARD_COIN_WAIT_HPP */
