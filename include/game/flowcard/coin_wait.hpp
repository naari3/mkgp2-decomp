#ifndef GAME_FLOWCARD_COIN_WAIT_HPP
#define GAME_FLOWCARD_COIN_WAIT_HPP

/* CoinWait: the card flow step that sells a new card when none was read.
 * Members are inline: the target has them in a .text group of their own
 * behind clFlowCard's (a header's section under -sym on), each generated
 * behind its first user. Included by game/clFlowCard.cpp after the class
 * definitions. */

inline CoinWait::CoinWait()
    : panel(new ChoicePanel(1, 0, 4)), state(STATE_CHOICE), timeLeft(20.0f), coins(CreditMgr_GetCoinCount(0, -1)),
      errTex(""), errCode(0), credit(new CoinCounter(CREDIT_SLOT_CARD_BUY)), msg(new FlowPanel()) {
    msg->showBg = 1;
    msg.p->SetLayer(5);
    CreditMgr_SetActiveSlot(CREDIT_SLOT_CARD_BUY);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(CREDIT_SLOT_CARD_BUY);
    if (CardRwOff_Get()) {
        msg->autoClose = 1;
        msg.p->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
    } else if (Sci2Card_IsDispenserEmpty() == 1) {
        msg->autoClose = 1;
        msg.p->SetLayout(FLOWMSG_NO_NEW_CARDS);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
    } else {
        msg->autoClose = 0;
        FlowGuide_Open(0x1AD5);
    }
    SetRumbleOutput(0, 1);
}

inline void CoinWait::ShowNoNewCards() {
    this->state = CoinWait::STATE_NOTICE;
    this->timeLeft = -1.0f;
    this->msg.p->SetLayout(FLOWMSG_NO_NEW_CARDS);
    this->msg->autoClose = 1;
    ChoicePanel_Choose(this->panel.p, 1, 0);
    ChoicePanel_Close(this->panel.p);
}

inline void CoinWait::TickPanelOpen() {
    if (this->panel->state == 1) {
        if (Sci2Card_IsDispenserEmpty() == 1) {
            ShowNoNewCards();
        } else {
            this->state = CoinWait::STATE_CHOICE;
        }
    }
}

/* `dir` is an InputStep local: a local of enum type stays a value of its
 * own, so its load is emitted ahead of the panel's (docs/thread_tips.md,
 * "An enum-typed local is not propagated"). */
inline void CoinWait::TickChoice() {
    clMenuInput *in = GetInput();
    GetInputManager()->GetPlayer(0);
    bool press = in->Decided();
    InputStep dir = in->dir;
    ChoicePanel_Update(this->panel.p, dir, press);
    if (press == 1) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) {
        this->timeLeft = 20.0f;
    }
    this->coins = coins;
    if (this->panel->Choice() == 1) {
        Finish();
    } else if (this->panel->Choice() == 0) {
        if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_BUY) > 0) {
            this->credit.p->Show();
            this->state = CoinWait::STATE_CREDIT;
            this->panel->state = 1;
            if (GetInput()) {
                SetInput(1);
            }
        } else {
            card_save_trigger(0);
            this->state = CoinWait::STATE_SAVE;
            this->timeLeft = -1.0f;
            FlowTimer_Set(-1.0f);
            if (PlayerData_HasItem(&g_playerData, ITEM_GOLD_BANANA, 0) == 1 || PlayerData_HasItem(&g_playerData, ITEM_GOLD_TARAI, 0) == 1 ||
                PlayerData_HasItem(&g_playerData, ITEM_GOLD_KOURA, 0) == 1) {
                this->msg.p->SetLayout(FLOWMSG_GOLD_ITEM);
            } else {
                this->msg.p->SetLayout(FLOWMSG_BASIC_ITEM);
            }
            return;
        }
    }
    this->timeLeft -= 0.016666668f;
    if (this->timeLeft < 0.0f) {
        this->timeLeft = -0.1f;
    }
    FlowTimer_Set(this->timeLeft);
    if (this->timeLeft <= 0.0f) {
        ChoicePanel_Choose(this->panel.p, 1, 1);
        Finish();
    }
}

inline void CoinWait::TickCardSave() {
    if (CardSave_Tick()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case CARDRW_OK:
            Finish();
            CreditMgr_TryConfirmPlay(CREDIT_SLOT_CARD_BUY);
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
        case CARDRW_ERR_PRINTER:
            break;
        }
    }
}

inline void CoinWait::Finish() {
    this->state = CoinWait::STATE_CLOSE;
    ChoicePanel_Close(this->panel.p);
    if (this->msg->state != 0) {
        this->msg.p->Close();
    }
    this->timeLeft = -1.0f;
    FlowGuide_Close();
    FlowTimer_Set(-1.0f);
    SetRumbleOutput(0, 0);
}

inline void CoinWait::TickFinish() {
    Finish();
}

inline void CoinWait::Update() {
    switch (this->state) {
    case CoinWait::STATE_OPEN:
        TickPanelOpen();
        break;
    case CoinWait::STATE_CHOICE:
        TickChoice();
        break;
    case CoinWait::STATE_SAVE:
        TickCardSave();
        break;
    case CoinWait::STATE_FINISH:
        TickFinish();
        break;
    case CoinWait::STATE_CLOSE:
        if (this->panel->state == 6) {
            this->state = CoinWait::STATE_DONE;
        }
        break;
    case CoinWait::STATE_CREDIT:
        if (this->credit->done == 1) {
            this->state = CoinWait::STATE_CHOICE;
        }
        break;
    case CoinWait::STATE_NOTICE:
        if (this->msg->state == 0) {
            this->state = CoinWait::STATE_DONE;
        }
        break;
    case CoinWait::STATE_DONE:
    case CoinWait::STATE_ERROR:
        break;
    }
    if (this->state != CoinWait::STATE_CHOICE) {
        ChoicePanel_Update(this->panel.p, 0, 0);
    }
    this->msg.p->Update(0);
    this->credit.p->Update();
}

inline CoinWait::~CoinWait() {
    FlowTimer_Set(-1.0f);
}

inline void CoinWait::Draw() {
    if (this->state == CoinWait::STATE_ERROR) {
        DRAW_CARD_ERROR(this->errTex, this->errCode, this->errCode != 0)
    } else {
        if (this->state != CoinWait::STATE_NOTICE) {
            ChoicePanel_Draw(this->panel.p);
        }
        this->msg.p->Draw();
        this->credit.p->Draw();
    }
}

#endif /* GAME_FLOWCARD_COIN_WAIT_HPP */
