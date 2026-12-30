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
        msg->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
        noticeOnly = 1;
    } else if (Sci2Card_IsDispenserEmpty() == 1) {
        msg->autoClose = 1;
        msg->SetLayout(FLOWMSG_NO_NEW_CARDS);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
        noticeOnly = 1;
    } else {
        FlowGuide_Open(RES_TITLE_RENEW_CARD);
        FlowTimer_Set(20.0f);
    }
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
}

inline void CardRenew::TickChoice() {
    int dir = GetInput()->dir;
    bool press = GetInput()->command == 1;
    if (press == 1) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    if (credit->done == 1) {
        panel->Update(dir, press);
        timeLeft -= 1.0f / 60.0f;
        if (timeLeft < 0.0f) {
            timeLeft = 0.0f;
        }
    } else {
        panel->Update(0, 0);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) {
        timeLeft = 20.0f;
    }
    this->coins = coins;
    if (panel->Choice() == 1 || timeLeft <= 0.0f) {
        panel->Choose(1, 1);
        SetRumbleOutput(0, 0);
        msg->autoClose = 0;
        if (rewrite == 1) {
            state = CardRenew::STATE_REWRITE;
            msg->SetLayout(FLOWMSG_SAVING);
        } else {
            PlayerData_ResetForFlow();
            state = CardRenew::STATE_EJECT;
            card_eject_init();
            msg->SetLayout(FLOWMSG_TAKE_CARD);
        }
    } else if (panel->Choice() == 0) {
        if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_RENEW) > 0) {
            credit->Show();
            panel->state = ChoicePanel::STATE_CHOOSING;
            if (GetInput()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
        } else {
            state = CardRenew::STATE_CREATE;
            timeLeft = -1.0f;
            card_save_trigger(1);
            msg->SetLayout(FLOWMSG_RENEWED);
            msg->autoClose = 0;
            SetRumbleOutput(0, 0);
        }
    }
}

inline void CardRenew::TickCreate() {
    if (CardSave_Tick() == 1) {
        switch (Sci2Card_GetJobResult()) {
        case CARDRW_ERR_WRITE:
            DebugPrintf("flow_card_renew - create - ERR_WRITE\n");
            break;
        case CARDRW_ERR_PRINTER:
            DebugPrintf("flow_card_renew - create - ERR_PRINT\n");
            break;
        case CARDRW_CARD_EMPTY:
            SetError(CARDERRNO_NONE, CARDERRTEX_CARD_EMPTY);
            break;
        case CARDRW_ERR_EJECT_JAM:
        case CARDRW_ERR_SYSTEM:
            SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_OK:
            DebugPrintf("flow_card_renew - create - ERR_NOTHING\n");
            Finish();
            CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_RENEW);
            state = CardRenew::STATE_CLOSE;
            break;
        }
    } else if (CardRW_GetEjectState() == CARDRWSUB_EJECTING) {
        if (msg->layout != FLOWMSG_TAKE_OLD_CARD) {
            msg->Close();
            msg->SetLayout(FLOWMSG_TAKE_OLD_CARD);
            msg->autoClose = 0;
        }
    } else if (CardRW_GetEjectState() == CARDRWSUB_EJECTED) {
        if (msg->state != FlowPanel::STATE_CLOSED) {
            msg->Close();
        }
    }
}

inline void CardRenew::TickRewrite() {
    switch (CardCmd_GetSubStep()) {
    case CARDCMD_WRITE:
    case CARDCMD_PRINT:
        if (msg->layout != FLOWMSG_SAVING) {
            msg->Close();
            msg->SetLayout(FLOWMSG_SAVING);
        }
        break;
    case CARDCMD_EJECT_START:
    case CARDCMD_EJECT:
        if (msg->layout != FLOWMSG_TAKE_CARD) {
            msg->Close();
            msg->SetLayout(FLOWMSG_TAKE_CARD);
        }
        break;
    }
    if (kicked == 0) {
        if (!card_rw_kick_state_machine()) {
            return;
        }
        kicked = 1;
    }
    if (card_rw_state_machine()) {
        if (!RWError()) {
            PlayerData_ResetForFlow();
            Finish();
            state = CardRenew::STATE_CLOSE;
        }
    }
}

inline void CardRenew::Finish() {
    panel->Close();
    msg->Close();
    FlowGuide_Close();
}

inline void CardRenew::TickEject() {
    if (card_eject_state_machine() == 1) {
        switch (Sci2Card_GetJobResult()) {
        case CARDRW_ERR_PRINTER:
            DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
            break;
        case CARDRW_CARD_EMPTY:
            DebugPrintf("flow_card_renew - eject - ERR_EMPTY_DISPENSER\n");
            break;
        case CARDRW_ERR_EJECT_JAM:
        case CARDRW_ERR_SYSTEM:
            SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
            break;
        case CARDRW_ERR_JAM:
            SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
            break;
        case CARDRW_ERR_LINK:
            SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
            break;
        case CARDRW_OK:
            DebugPrintf("flow_card_renew - eject - ERR_NOTHING\n");
            Finish();
            state = CardRenew::STATE_CLOSE;
            break;
        }
    }
}

inline void CardRenew::Update() {
    switch (state) {
    case CardRenew::STATE_OPEN:
        if (panel->IsOpen() == 1) {
            state = CardRenew::STATE_CHOICE;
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
        if (noticeOnly != 0 || (credit->done != 0 && panel->state == ChoicePanel::STATE_CLOSED)) {
            if (msg->state == FlowPanel::STATE_CLOSED) {
                state = CardRenew::STATE_DONE;
            }
        }
        break;
    case CardRenew::STATE_DONE:
        break;
    case CardRenew::STATE_NOTICE:
        if (msg->state == FlowPanel::STATE_CLOSED) {
            PlayerData_ResetForFlow();
            msg->autoClose = 0;
            if (rewrite == 1) {
                state = CardRenew::STATE_REWRITE;
                card_rw_kick_state_machine();
            } else {
                state = CardRenew::STATE_EJECT;
                card_eject_init();
                msg->SetLayout(FLOWMSG_TAKE_CARD);
            }
        }
        break;
    case CardRenew::STATE_ERROR:
        g_flowHintFade = -1;
        return;
    }
    msg->Update(GetInput()->command == 1);
    if (noticeOnly == 0) {
        if (state != CardRenew::STATE_CHOICE) {
            panel->Update(0, 0);
        }
        credit->Update();
    }
    FlowTimer_Set(timeLeft);
}

inline CardRenew::~CardRenew() {
    FlowGuide_Close();
    FlowTimer_Set(-1.0f);
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
}

inline void CardRenew::Draw() {
    if (state == CardRenew::STATE_ERROR) {
        DRAW_CARD_ERROR(errTex, errCode, errCode != 0)
    } else {
        if (noticeOnly == 0) {
            panel->Draw();
        }
        msg->Draw();
        credit->Draw();
    }
}

#endif /* GAME_FLOWCARD_CARD_RENEW_HPP */
