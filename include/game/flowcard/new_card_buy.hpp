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
    state = NewCardBuy::STATE_NOTICE;
    timeLeft = -1.0f;
    msg->SetLayout(FLOWMSG_NO_NEW_CARDS);
    msg->autoClose = 1;
    panel->Choose(1, 0);
    panel->Close();
}

inline void NewCardBuy::TickPanelOpen() {
    if (panel->state == ChoicePanel::STATE_CHOOSING) {
        if (Sci2Card_IsDispenserEmpty() == 1) {
            ShowNoNewCards();
        } else {
            state = NewCardBuy::STATE_CHOICE;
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
    panel->Update(dir, press);
    if (press == 1) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) {
        timeLeft = 20.0f;
    }
    this->coins = coins;
    if (panel->Choice() == 1) {
        Finish();
    } else if (panel->Choice() == 0) {
        if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_BUY) > 0) {
            credit->Show();
            state = NewCardBuy::STATE_CREDIT;
            panel->state = ChoicePanel::STATE_CHOOSING;
            if (GetInput()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
        } else {
            card_save_trigger(0);
            state = NewCardBuy::STATE_SAVE;
            timeLeft = -1.0f;
            FlowTimer_Set(-1.0f);
            if (g_playerData.HasItem(ITEM_GOLD_BANANA, 0) == 1 || g_playerData.HasItem(ITEM_GOLD_TARAI, 0) == 1 ||
                g_playerData.HasItem(ITEM_GOLD_KOURA, 0) == 1) {
                msg->SetLayout(FLOWMSG_GOLD_ITEM);
            } else {
                msg->SetLayout(FLOWMSG_BASIC_ITEM);
            }
            return;
        }
    }
    timeLeft -= 1.0f / 60.0f;
    if (timeLeft < 0.0f) {
        timeLeft = -0.1f;
    }
    FlowTimer_Set(timeLeft);
    if (timeLeft <= 0.0f) {
        panel->Choose(1, 1);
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
        case CARDRW_ERR_PRINTER:
            break;
        }
    }
}

inline void NewCardBuy::Finish() {
    state = NewCardBuy::STATE_CLOSE;
    panel->Close();
    if (msg->state != FlowPanel::STATE_CLOSED) {
        msg->Close();
    }
    timeLeft = -1.0f;
    FlowGuide_Close();
    FlowTimer_Set(-1.0f);
    SetRumbleOutput(0, 0);
}

inline void NewCardBuy::TickFinish() {
    Finish();
}

inline void NewCardBuy::Update() {
    switch (state) {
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
        if (panel->state == ChoicePanel::STATE_CLOSED) {
            state = NewCardBuy::STATE_DONE;
        }
        break;
    case NewCardBuy::STATE_CREDIT:
        if (credit->done == 1) {
            state = NewCardBuy::STATE_CHOICE;
        }
        break;
    case NewCardBuy::STATE_NOTICE:
        if (msg->state == FlowPanel::STATE_CLOSED) {
            state = NewCardBuy::STATE_DONE;
        }
        break;
    case NewCardBuy::STATE_DONE:
    case NewCardBuy::STATE_ERROR:
        break;
    }
    if (state != NewCardBuy::STATE_CHOICE) {
        panel->Update(0, 0);
    }
    msg->Update(0);
    credit->Update();
}

inline NewCardBuy::~NewCardBuy() {
    FlowTimer_Set(-1.0f);
}

inline void NewCardBuy::Draw() {
    if (state == NewCardBuy::STATE_ERROR) {
        DRAW_CARD_ERROR(errTex, errCode, errCode != 0)
    } else {
        if (state != NewCardBuy::STATE_NOTICE) {
            panel->Draw();
        }
        msg->Draw();
        credit->Draw();
    }
}

#endif /* GAME_FLOWCARD_NEW_CARD_BUY_HPP */
