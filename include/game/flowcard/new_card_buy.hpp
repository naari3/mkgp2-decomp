#ifndef GAME_FLOWCARD_NEW_CARD_BUY_HPP
#define GAME_FLOWCARD_NEW_CARD_BUY_HPP

/* NewCardBuy: the card flow step that sells a new card when none was read.
 * Members are inline: the target has them in a .text group of their own
 * behind clFlowCard's (a header's section under -sym on), each generated
 * behind its first user. Included by game/clFlowCard.cpp after the class
 * definitions. */

inline NewCardBuy::NewCardBuy()
    : panel(new ChoicePanel(1, 0, 4)), state(STATE_CHOICE), timeLeft(20.0f), coins(CreditMgr_GetCoinCount(0, -1)),
      errTex(""), errCode(0), credit(new CoinCounter(CREDIT_SLOT_CARD_BUY)), msg(new FlowPanel()) {
    msg->showBg = 1;
    msg->SetLayer(5);
    CreditMgr_SetActiveSlot(CREDIT_SLOT_CARD_BUY);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(CREDIT_SLOT_CARD_BUY);
    if (CardRwOff_Get()) {
        msg->autoClose = 1;
        msg->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
    } else if (Sci2Card_IsDispenserEmpty() == 1) {
        msg->autoClose = 1;
        msg->SetLayout(FLOWMSG_NO_NEW_CARDS);
        state = STATE_NOTICE;
        timeLeft = -1.0f;
    } else {
        msg->autoClose = 0;
        FlowGuide_Open(RES_TITLE_MAKE_CARD);
    }
    SetRumbleOutput(0, 1);
}

inline void NewCardBuy::ShowNoNewCards() {
    this->state = NewCardBuy::STATE_NOTICE;
    this->timeLeft = -1.0f;
    this->msg->SetLayout(FLOWMSG_NO_NEW_CARDS);
    this->msg->autoClose = 1;
    this->panel->Choose(1, 0);
    this->panel->Close();
}

inline void NewCardBuy::TickPanelOpen() {
    if (this->panel->state == ChoicePanel::STATE_CHOOSING) {
        if (Sci2Card_IsDispenserEmpty() == 1) {
            ShowNoNewCards();
        } else {
            this->state = NewCardBuy::STATE_CHOICE;
        }
    }
}

/* `dir` is an InputStep local: a local of enum type stays a value of its
 * own, so its load is emitted ahead of the panel's (docs/thread_tips.md,
 * "An enum-typed local is not propagated"). */
inline void NewCardBuy::TickChoice() {
    clMenuInput *in = GetInput();
    GetInputManager()->GetPlayer(0);
    bool press = in->Decided();
    InputStep dir = in->dir;
    this->panel->Update(dir, press);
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
            this->credit->Show();
            this->state = NewCardBuy::STATE_CREDIT;
            this->panel->state = ChoicePanel::STATE_CHOOSING;
            if (GetInput()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
        } else {
            card_save_trigger(0);
            this->state = NewCardBuy::STATE_SAVE;
            this->timeLeft = -1.0f;
            FlowTimer_Set(-1.0f);
            if (g_playerData.HasItem(ITEM_GOLD_BANANA, 0) == 1 || g_playerData.HasItem(ITEM_GOLD_TARAI, 0) == 1 ||
                g_playerData.HasItem(ITEM_GOLD_KOURA, 0) == 1) {
                this->msg->SetLayout(FLOWMSG_GOLD_ITEM);
            } else {
                this->msg->SetLayout(FLOWMSG_BASIC_ITEM);
            }
            return;
        }
    }
    this->timeLeft -= 1.0f / 60.0f;
    if (this->timeLeft < 0.0f) {
        this->timeLeft = -0.1f;
    }
    FlowTimer_Set(this->timeLeft);
    if (this->timeLeft <= 0.0f) {
        this->panel->Choose(1, 1);
        Finish();
    }
}

inline void NewCardBuy::TickCardSave() {
    if (CardSave_Tick()) {
        switch (Sci2Card_GetJobResult()) {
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

inline void NewCardBuy::Finish() {
    this->state = NewCardBuy::STATE_CLOSE;
    this->panel->Close();
    if (this->msg->state != FlowPanel::STATE_CLOSED) {
        this->msg->Close();
    }
    this->timeLeft = -1.0f;
    FlowGuide_Close();
    FlowTimer_Set(-1.0f);
    SetRumbleOutput(0, 0);
}

inline void NewCardBuy::TickFinish() {
    Finish();
}

inline void NewCardBuy::Update() {
    switch (this->state) {
    case NewCardBuy::STATE_OPEN:
        TickPanelOpen();
        break;
    case NewCardBuy::STATE_CHOICE:
        TickChoice();
        break;
    case NewCardBuy::STATE_SAVE:
        TickCardSave();
        break;
    case NewCardBuy::STATE_FINISH:
        TickFinish();
        break;
    case NewCardBuy::STATE_CLOSE:
        if (this->panel->state == ChoicePanel::STATE_CLOSED) {
            this->state = NewCardBuy::STATE_DONE;
        }
        break;
    case NewCardBuy::STATE_CREDIT:
        if (this->credit->done == 1) {
            this->state = NewCardBuy::STATE_CHOICE;
        }
        break;
    case NewCardBuy::STATE_NOTICE:
        if (this->msg->state == FlowPanel::STATE_CLOSED) {
            this->state = NewCardBuy::STATE_DONE;
        }
        break;
    case NewCardBuy::STATE_DONE:
    case NewCardBuy::STATE_ERROR:
        break;
    }
    if (this->state != NewCardBuy::STATE_CHOICE) {
        this->panel->Update(0, 0);
    }
    this->msg->Update(0);
    this->credit->Update();
}

inline NewCardBuy::~NewCardBuy() {
    FlowTimer_Set(-1.0f);
}

inline void NewCardBuy::Draw() {
    if (this->state == NewCardBuy::STATE_ERROR) {
        DRAW_CARD_ERROR(this->errTex, this->errCode, this->errCode != 0)
    } else {
        if (this->state != NewCardBuy::STATE_NOTICE) {
            this->panel->Draw();
        }
        this->msg->Draw();
        this->credit->Draw();
    }
}

#endif /* GAME_FLOWCARD_NEW_CARD_BUY_HPP */
