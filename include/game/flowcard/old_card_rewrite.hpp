#ifndef GAME_FLOWCARD_OLD_CARD_REWRITE_HPP
#define GAME_FLOWCARD_OLD_CARD_REWRITE_HPP
#include "game/TitleDisplay.h"

/* OldCardRewrite, the offer to rewrite a GP 1 card. Members are inline: the
 * target has them in a .text group of their own behind clFlowCard's (a
 * header's section under -sym on), each generated behind its first user.
 * Included by game/clFlowCard.cpp after the class definitions. */

/* Defined here, at its first use, so that vector::at is instantiated in
 * the original order. */
static inline void SetButtonPos(ChoicePanel *p, int i, float x, float y) {
    Sprite *s = p->sprites.at(i);
    s->x = x;
    s->y = y;
}

inline OldCardRewrite::OldCardRewrite(unsigned char items)
    : state(STATE_OPEN), timeLeft(20.0f), msg(new FlowPanel()), panel(new ChoicePanel(0, 0, 10)),
      credit(new CoinCounter(CREDIT_SLOT_CARD_RENEW)) {
    withItems = items;
    unused2C = 0;
    ChoicePanel *p = panel.get();
    p->ax = 213.0f;
    p->ay = 290.0f;
    p->bx = 426.0f;
    p->by = 290.0f;
    float by, ay, bx;
    ay = p->ay;
    SetButtonPos(p, 0, p->ax, ay);
    by = p->by; bx = p->bx;
    SetButtonPos(p, 1, bx, by);
    (p->labels.at(0))->SetPos(p->ax + p->offs[0][0], p->ay + p->offs[0][1]);
    (p->labels.at(1))->SetPos(p->ax + p->offs[1][0], p->ay + p->offs[1][1]);
    (p->labels.at(2))->SetPos(p->bx + p->offs[2][0], p->by + p->offs[2][1]);
    (p->labels.at(3))->SetPos(p->bx + p->offs[3][0], p->by + p->offs[3][1]);
    float cx = p->ax + 0.5f * (p->bx - p->ax);
    float cy = p->ay + 0.5f * (p->by - p->ay);
    Sprite *c = p->cursor.get();
    c->x = cx;
    c->y = cy;
    msg->showBg = 1;
    if (withItems == 0) {
        FlowGuide_Open(RES_TITLE_RENEW_CARD);
        FlowTimer_Set(timeLeft);
    } else {
        TitleDisplay_GetOrCreate()->Start(RES_TITLE_RENEW_CARD);
        GetFader()->SetTime(timeLeft);
    }
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    const float *pScale = &g_cardEntryCaptionScale[isEnglishVersion()];
    const float *pX = &g_cardEntryCaptionX[isEnglishVersion()];
    const float *pSp = &g_cardEntryCaptionSpacing[isEnglishVersion()];
    TextNode *n;

    n = new TextNode(*pX, 100.0f, (const unsigned short *)GetLangText(LANG_OLD_CARD, -1));
    n->layer = 4;
    n->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    n = new TextNode(*pX, 126.0f, (const unsigned short *)GetLangText(LANG_OLD_CARD_REWRITE, -1));
    n->layer = 4;
    n->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    if (isEnglishVersion() == 1) {
        static const unsigned short *quote = (const unsigned short *)"'";
        n = new TextNode(*pX - 193.0f, 160.0f, quote);
        std::vector<FadeObj *> *list = &nodes;
        n->layer = 4;
        n->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
        n->scale = *pScale;
        list->push_back(n);
    }

    n = new TextNode(*pX, 152.0f, (const unsigned short *)GetLangText(LANG_OLD_CARD_WARNING, -1));
    n->layer = 4;
    n->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);
}

inline void OldCardRewrite::TickPanelOpen() {
    if (panel->IsOpen() == 1) {
        if (Sci2Card_IsDispenserEmpty() == 1 && Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
            panel->Choose(1, 0);
            msg->autoClose = 1;
            msg->SetLayout(FLOWMSG_NO_NEW_CARDS);
            state = OldCardRewrite::STATE_NOTICE;
            timeLeft = -1.0f;
            ok = 0;
        } else if (CardRwOff_Get()) {
            panel->Choose(1, 0);
            msg->autoClose = 1;
            msg->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
            state = OldCardRewrite::STATE_NOTICE;
            timeLeft = -1.0f;
            ok = 0;
        } else {
            state = OldCardRewrite::STATE_CHOICE;
            SetRumbleOutput(0, 1);
        }
    }
}

inline void OldCardRewrite::TickChoice() {
    int dir = GetInput()->dir;
    bool press = GetInput()->command == 1;
    if (press == 1) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    if (credit->done == 1) {
        panel->Update(dir, press);
        timeLeft -= 1.0f / 60.0f;
        if (timeLeft < 0.0f) {
            timeLeft = -1.0f;
        }
    } else {
        panel->Update(0, 0);
    }
    if (panel->Choice() == 1 || timeLeft <= 0.0f) {
        PlayerData_ResetForFlow();
        panel->Choose(1, 1);
        state = OldCardRewrite::STATE_EJECT;
        card_eject_init();
        msg->SetLayout(FLOWMSG_TAKE_CARD);
        msg->autoClose = 0;
        ok = 0;
    } else if (panel->Choice() == 0) {
        PlayStats_IncCardRewrite();
        state = OldCardRewrite::STATE_ACCEPTED;
        timeLeft = -1.0f;
        msg->SetLayout(FLOWMSG_DATA_TRANSFERRED);
        msg->autoClose = 1;
        ok = 1;
        if (withItems == 0) {
            g_playerData.cardState = CARDVER_CURRENT;
        }
    }
}

inline void OldCardRewrite::TickAccepted() {
    if (msg->state == FlowPanel::STATE_CLOSED) {
        Finish();
        state = OldCardRewrite::STATE_CLOSE;
    }
}

inline void OldCardRewrite::Finish() {
    panel->Close();
    msg->Close();
    if (withItems == 0) {
        FlowGuide_Close();
    } else {
        TitleDisplay_GetOrCreate()->Hide();
    }
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        FadeObj *n = *it;
        n->tracks[0].Set(1.0f, 0.0f, 1.0f / 15.0f);
    }
    SetRumbleOutput(0, 0);
}

/* Shows the error of the eject, if any: true on an error. Original slip:
 * the empty-dispenser case sets only the text, and the constructor never
 * sets errCode, so the "E" line shows whatever the allocation held
 * (original_bugs.md). */
inline bool OldCardRewrite::EjectFailed() {
    switch (Sci2Card_GetJobResult()) {
    case CARDRW_ERR_PRINTER:
        DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
        break;
    case CARDRW_CARD_EMPTY:
        errTex = GetLangText(CARDERRTEX_CARD_EMPTY, -1);
        state = STATE_ERROR;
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
        return false;
    }
    return true;
}

inline void OldCardRewrite::TickEject() {
    if (card_eject_state_machine() == 1) {
        if (!EjectFailed()) {
            Finish();
            state = OldCardRewrite::STATE_CLOSE;
        }
    }
}

inline void OldCardRewrite::Update() {
    switch (state) {
    case OldCardRewrite::STATE_OPEN:
        TickPanelOpen();
        break;
    case OldCardRewrite::STATE_CHOICE:
        TickChoice();
        break;
    case OldCardRewrite::STATE_ACCEPTED:
        TickAccepted();
        break;
    case OldCardRewrite::STATE_EJECT:
        TickEject();
        break;
    case OldCardRewrite::STATE_CLOSE:
        if (credit->done != 0 && panel->state == ChoicePanel::STATE_CLOSED && msg->state == FlowPanel::STATE_CLOSED) {
            state = OldCardRewrite::STATE_DONE;
        }
        break;
    case OldCardRewrite::STATE_ERROR:
        break;
    case OldCardRewrite::STATE_NOTICE:
        if (msg->state == FlowPanel::STATE_CLOSED) {
            PlayerData_ResetForFlow();
            state = OldCardRewrite::STATE_EJECT;
            card_eject_init();
            msg->SetLayout(FLOWMSG_TAKE_CARD);
            msg->autoClose = 0;
        }
        break;
    }
    if (state != OldCardRewrite::STATE_CHOICE) {
        panel->Update(0, 0);
    }
    msg->Update(GetInput()->command == 1);
    credit->Update();
    if (withItems == 0) {
        FlowTimer_Set(timeLeft);
    } else {
        GetFader()->SetTime(timeLeft);
        TitleDisplay_GetOrCreate()->Update();
    }
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Tick();
    }
}

inline OldCardRewrite::~OldCardRewrite() {
    if (withItems == 0) {
        FlowGuide_Close();
        FlowTimer_Set(-1.0f);
    } else {
        TitleDisplay_GetOrCreate()->Hide();
        GetFader()->SetTime(-1.0f);
    }
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    if (!Sci2Card_IsCardInReader()) {
        PlayerData_ResetForFlow();
        g_playerDataBackup.Reset(1);
    }
}

inline void OldCardRewrite::Draw() {
    if (state == OldCardRewrite::STATE_ERROR) {
        DRAW_CARD_ERROR(errTex, errCode, errCode != 0)
    } else {
        panel->Draw();
        msg->Draw();
        credit->Draw();
        for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
            (*it)->Render();
        }
        if (withItems == 1) {
            GetFader()->Draw();
            TitleDisplay_GetOrCreate()->Draw();
        }
    }
}

#endif /* GAME_FLOWCARD_OLD_CARD_REWRITE_HPP */
