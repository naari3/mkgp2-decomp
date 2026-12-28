#ifndef GAME_FLOWCARD_CARD_RENEW_HPP
#define GAME_FLOWCARD_CARD_RENEW_HPP

/* CardRenew: the card flow step that renews a used-up card. Members are
 * inline: the target has them in a .text group of their own behind
 * clFlowCard's (a header's section under -sym on), each generated behind its
 * first user. Included by game/clFlowCard.cpp after the class definitions. */

inline CardRenew::CardRenew(unsigned char rw)
    : coins(CreditMgr_GetCoinCount(0, -1)), state(STATE_OPEN), timeLeft(20.0f), msg(new FlowPanel()),
      panel(new ChoicePanel(0, 0, 5)), credit(new CoinCounter(CREDIT_SLOT_CARD_RENEW)), errTex(""), errCode(0) {
    noticeOnly = 0;
    rewrite = rw;
    kicked = 0;
    msg->showBg = 1;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_CARD_RENEW);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(CREDIT_SLOT_CARD_RENEW);
    if (CardRwOff_Get()) {
        msg->autoClose = 1;
        msg.p->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
        noticeOnly = 1;
    } else if (Sci2Card_IsDispenserEmpty() == 1) {
        msg->autoClose = 1;
        msg.p->SetLayout(FLOWMSG_NO_NEW_CARDS);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
        noticeOnly = 1;
    } else {
        FlowGuide_Open(0x1AD6);
        FlowTimer_Set(20.0f);
    }
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
}

inline void CardRenew::TickChoice() {
    int dir = GetInput()->dir;
    bool press = GetInput()->held == 1;
    if (press == 1) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    if (this->credit->done == 1) {
        ChoicePanel_Update(this->panel.p, dir, press);
        this->timeLeft -= 0.016666668f;
        if (this->timeLeft < 0.0f) {
            this->timeLeft = 0.0f;
        }
    } else {
        ChoicePanel_Update(this->panel.p, 0, 0);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) {
        this->timeLeft = 20.0f;
    }
    this->coins = coins;
    if (this->panel->Choice() == 1 || this->timeLeft <= 0.0f) {
        ChoicePanel_Choose(this->panel.p, 1, 1);
        SetRumbleOutput(0, 0);
        this->msg->autoClose = 0;
        if (this->rewrite == 1) {
            this->state = CardRenew::STATE_REWRITE;
            this->msg.p->SetLayout(FLOWMSG_SAVING);
        } else {
            PlayerData_ResetForFlow();
            this->state = CardRenew::STATE_EJECT;
            card_eject_init();
            this->msg.p->SetLayout(FLOWMSG_TAKE_CARD);
        }
    } else if (this->panel->Choice() == 0) {
        if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_RENEW) > 0) {
            this->credit.p->Show();
            this->panel->state = 1;
            if (GetInput()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
        } else {
            this->state = CardRenew::STATE_CREATE;
            this->timeLeft = -1.0f;
            card_save_trigger(1);
            this->msg.p->SetLayout(FLOWMSG_RENEWED);
            this->msg->autoClose = 0;
            SetRumbleOutput(0, 0);
        }
    }
}

inline void CardRenew::TickCreate() {
    if (CardSave_Tick() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_ERR_WRITE:
            DebugPrintf("flow_card_renew - create - ERR_WRITE\n");
            break;
        case CARDRW_ERR_PRINTER:
            DebugPrintf("flow_card_renew - create - ERR_PRINT\n");
            break;
        case CARDRW_CARD_EMPTY:
            this->SetError(CARDERRNO_NONE, CARDERRTEX_CARD_EMPTY);
            break;
        case CARDRW_ERR_EJECT_JAM:
        case CARDRW_ERR_SYSTEM:
            this->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            this->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            this->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_OK:
            DebugPrintf("flow_card_renew - create - ERR_NOTHING\n");
            Finish();
            CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_RENEW);
            this->state = CardRenew::STATE_CLOSE;
            break;
        }
    } else if (CardRW_GetSubState() == CARDRWSUB_EJECTING) {
        if (this->msg->layout != FLOWMSG_TAKE_OLD_CARD) {
            this->msg.p->Close();
            this->msg.p->SetLayout(FLOWMSG_TAKE_OLD_CARD);
            this->msg->autoClose = 0;
        }
    } else if (CardRW_GetSubState() == CARDRWSUB_EJECTED) {
        if (this->msg->state != 0) {
            this->msg.p->Close();
        }
    }
}

inline void CardRenew::TickRewrite() {
    switch (card_rw_get_substate()) {
    case CARDCMD_WRITE:
    case CARDCMD_PRINT:
        if (this->msg->layout != FLOWMSG_SAVING) {
            this->msg.p->Close();
            this->msg.p->SetLayout(FLOWMSG_SAVING);
        }
        break;
    case CARDCMD_EJECT_START:
    case CARDCMD_EJECT:
        if (this->msg->layout != FLOWMSG_TAKE_CARD) {
            this->msg.p->Close();
            this->msg.p->SetLayout(FLOWMSG_TAKE_CARD);
        }
        break;
    }
    if (this->kicked == 0) {
        if (!card_rw_kick_state_machine()) {
            return;
        }
        this->kicked = 1;
    }
    if (card_rw_state_machine()) {
        if (!RWError()) {
            PlayerData_ResetForFlow();
            Finish();
            this->state = CardRenew::STATE_CLOSE;
        }
    }
}

inline void CardRenew::Finish() {
    ChoicePanel_Close(this->panel.p);
    this->msg.p->Close();
    FlowGuide_Close();
}

inline void CardRenew::TickEject() {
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
            this->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            this->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            this->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_OK:
            DebugPrintf("flow_card_renew - eject - ERR_NOTHING\n");
            Finish();
            this->state = CardRenew::STATE_CLOSE;
            break;
        }
    }
}

inline void CardRenew::Update() {
    switch (this->state) {
    case CardRenew::STATE_OPEN:
        if (this->panel->IsOpen() == 1) {
            this->state = CardRenew::STATE_CHOICE;
            SetRumbleOutput(0, 1);
        }
        break;
    case CardRenew::STATE_CHOICE:
        TickChoice();
        break;
    case CardRenew::STATE_CREATE:
        TickCreate();
        break;
    case CardRenew::STATE_REWRITE:
        TickRewrite();
        break;
    case CardRenew::STATE_EJECT:
        TickEject();
        break;
    case CardRenew::STATE_CLOSE:
        if (this->noticeOnly != 0 || (this->credit->done != 0 && this->panel->state == 6)) {
            if (this->msg->state == 0) {
                this->state = CardRenew::STATE_DONE;
            }
        }
        break;
    case CardRenew::STATE_DONE:
        break;
    case CardRenew::STATE_NOTICE:
        if (this->msg->state == 0) {
            PlayerData_ResetForFlow();
            this->msg->autoClose = 0;
            if (this->rewrite == 1) {
                this->state = CardRenew::STATE_REWRITE;
                card_rw_kick_state_machine();
            } else {
                this->state = CardRenew::STATE_EJECT;
                card_eject_init();
                this->msg.p->SetLayout(FLOWMSG_TAKE_CARD);
            }
        }
        break;
    case CardRenew::STATE_ERROR:
        g_flowHintFade = -1;
        return;
    }
    this->msg.p->Update(GetInput()->held == 1);
    if (this->noticeOnly == 0) {
        if (this->state != CardRenew::STATE_CHOICE) {
            ChoicePanel_Update(this->panel.p, 0, 0);
        }
        this->credit.p->Update();
    }
    FlowTimer_Set(this->timeLeft);
}

inline CardRenew::~CardRenew() {
    FlowGuide_Close();
    FlowTimer_Set(-1.0f);
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
}

inline void CardRenew::Draw() {
    if (this->state == CardRenew::STATE_ERROR) {
        DRAW_CARD_ERROR(this->errTex, this->errCode, this->errCode != 0)
    } else {
        if (this->noticeOnly == 0) {
            ChoicePanel_Draw(this->panel.p);
        }
        this->msg.p->Draw();
        this->credit.p->Draw();
    }
}

#endif /* GAME_FLOWCARD_CARD_RENEW_HPP */
