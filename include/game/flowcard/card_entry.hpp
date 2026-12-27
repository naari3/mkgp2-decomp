#ifndef GAME_FLOWCARD_CARD_ENTRY_HPP
#define GAME_FLOWCARD_CARD_ENTRY_HPP
#include "game/ItemDisplay.h"

/* CardEntry: the first step of the card flow. Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

/* Defined here, at its first use, so that vector::at is instantiated in
 * the original order. */
static inline void SetButtonPos(ChoicePanel *p, int i, float x, float y) {
    Sprite *s = p->sprites.at(i);
    s->x = x;
    s->y = y;
}

/* ASSUMED place: the target has this function at the end of this header's
 * .text, behind CardEntry's constructor (see flowcard/string_node.hpp). */
inline void nsMenuUtil::clStringNode::Draw() {
    text.SetPos(tracks[3].value, tracks[4].value);
    if (tracks[0].active == 1) {
        text.color = PackColor(red, green, blue, (int)(255.0f * tracks[0].value));
    }
    float sx = 1.0f;
    float sy = sx;
    if (tracks[1].active == 1) {
        sx = tracks[1].value;
    }
    if (tracks[2].active == 1) {
        sy = tracks[2].value;
    }
    text.SetScale(sx * scale, sy * scale);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, layer);
}

inline CardEntry::CardEntry(unsigned char items)
    : state(STATE_OPEN), timeLeft(20.0f), msg(new FlowPanel()), panel(new ChoicePanel(0, 0, 10)),
      credit(new CoinCounter(3)) {
    withItems = items;
    x2C = 0;
    ChoicePanel *p = panel.p;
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
    Sprite *c = (Sprite *)p->cursor.s;
    c->x = cx;
    c->y = cy;
    msg->showBg = 1;
    if (withItems == 0) {
        FlowGuide_Open(0x1AD6);
        FlowTimer_Set(timeLeft);
    } else {
        ItemDisplay_GetOrCreate()->Start(0x1AD6);
        GetFader()->SetTime(timeLeft);
    }
    SetInput(1);
    const float *pScale = &g_cardEntryCaptionScale[isEnglishVersion()];
    const float *pX = &g_cardEntryCaptionX[isEnglishVersion()];
    const float *pSp = &g_cardEntryCaptionSpacing[isEnglishVersion()];
    TextNode *n;

    n = new TextNode(*pX, 100.0f, (const unsigned short *)GetTextureByIdAndLang(0x87, -1));
    n->layer = 4;
    n->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    n = new TextNode(*pX, 126.0f, (const unsigned short *)GetTextureByIdAndLang(0x88, -1));
    n->layer = 4;
    n->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    if (isEnglishVersion() == 1) {
        static const unsigned short *quote = (const unsigned short *)"'";
        n = new TextNode(*pX - 193.0f, 160.0f, quote);
        std::vector<FadeObj *> *list = &nodes;
        n->layer = 4;
        n->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
        n->scale = *pScale;
        list->push_back(n);
    }

    n = new TextNode(*pX, 152.0f, (const unsigned short *)GetTextureByIdAndLang(0x89, -1));
    n->layer = 4;
    n->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);
}

extern "C" inline void CardEntry_TickPanelOpen(CardEntry *self) {
    if (self->panel->IsOpen() == 1) {
        if (Sci2Card_GetReceiptTestFlag() == 1 && Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
            ChoicePanel_Choose(self->panel.p, 1, 0);
            self->msg->autoClose = 1;
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_NO_NEW_CARDS);
            self->state = CardEntry::STATE_NOTICE;
            self->timeLeft = -1.0f;
            self->ok = 0;
        } else if (ServiceValue_Get()) {
            ChoicePanel_Choose(self->panel.p, 1, 0);
            self->msg->autoClose = 1;
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_CARDS_UNAVAILABLE);
            self->state = CardEntry::STATE_NOTICE;
            self->timeLeft = -1.0f;
            self->ok = 0;
        } else {
            self->state = CardEntry::STATE_CHOICE;
            SetRumbleOutput(0, 1);
        }
    }
}

extern "C" inline void CardEntry_TickChoice(CardEntry *self) {
    int dir = GetInput()->dir;
    bool press = GetInput()->held == 1;
    if (press == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (self->credit->done == 1) {
        ChoicePanel_Update(self->panel.p, dir, press);
        self->timeLeft -= 0.016666668f;
        if (self->timeLeft < 0.0f) {
            self->timeLeft = -1.0f;
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    if (self->panel->Choice() == 1 || self->timeLeft <= 0.0f) {
        PlayerData_ResetForFlow();
        ChoicePanel_Choose(self->panel.p, 1, 1);
        self->state = CardEntry::STATE_EJECT;
        card_eject_init();
        clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_CARD);
        self->msg->autoClose = 0;
        self->ok = 0;
    } else if (self->panel->Choice() == 0) {
        PlayStats_IncCardRewrite();
        self->state = CardEntry::STATE_ACCEPTED;
        self->timeLeft = -1.0f;
        clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_DATA_TRANSFERRED);
        self->msg->autoClose = 1;
        self->ok = 1;
        if (self->withItems == 0) {
            g_playerData.cardState = CARDVER_CURRENT;
        }
    }
}

extern "C" inline void CardEntry_TickAccepted(CardEntry *self) {
    if (self->msg->state == 0) {
        CardEntry_Finish(self);
        self->state = CardEntry::STATE_CLOSE;
    }
}

extern "C" inline void CardEntry_Finish(CardEntry *self) {
    ChoicePanel_Close(self->panel.p);
    self->msg.p->Close();
    if (self->withItems == 0) {
        FlowGuide_Close();
    } else {
        ItemDisplay_GetOrCreate()->Hide();
    }
    for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
        FadeObj *n = *it;
        n->tracks[0].Set(1.0f, 0.0f, 0.06666667f);
    }
    SetRumbleOutput(0, 0);
}

static inline bool CardEntry_EjectDone(CardEntry *self) {
    switch (Sci2Card_GetPrintErrorCode()) {
    case CARDRW_ERR_PRINTER:
        DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
        break;
    case CARDRW_CARD_EMPTY:
        self->errTex = GetTextureByIdAndLang(CARDERRTEX_CARD_EMPTY, -1);
        self->state = CardEntry::STATE_ERROR;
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
        return false;
    }
    return true;
}

extern "C" inline void CardEntry_TickEject(CardEntry *self) {
    if (card_eject_state_machine() == 1) {
        if (!CardEntry_EjectDone(self)) {
            CardEntry_Finish(self);
            self->state = CardEntry::STATE_CLOSE;
        }
    }
}

extern "C" inline void CardEntry_Update(CardEntry *self) {
    switch (self->state) {
    case CardEntry::STATE_OPEN:
        CardEntry_TickPanelOpen(self);
        break;
    case CardEntry::STATE_CHOICE:
        CardEntry_TickChoice(self);
        break;
    case CardEntry::STATE_ACCEPTED:
        CardEntry_TickAccepted(self);
        break;
    case CardEntry::STATE_EJECT:
        CardEntry_TickEject(self);
        break;
    case CardEntry::STATE_CLOSE:
        if (self->credit->done != 0 && self->panel->state == 6 && self->msg->state == 0) {
            self->state = CardEntry::STATE_DONE;
        }
        break;
    case CardEntry::STATE_ERROR:
        break;
    case CardEntry::STATE_NOTICE:
        if (self->msg->state == 0) {
            PlayerData_ResetForFlow();
            self->state = CardEntry::STATE_EJECT;
            card_eject_init();
            clFlowKart_SetupTextLayout(self->msg.p, FLOWMSG_TAKE_CARD);
            self->msg->autoClose = 0;
        }
        break;
    }
    if (self->state != CardEntry::STATE_CHOICE) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    self->msg.p->Update(GetInput()->held == 1);
    CoinCounter_Update(self->credit.p);
    if (self->withItems == 0) {
        FlowTimer_Set(self->timeLeft);
    } else {
        GetFader()->SetTime(self->timeLeft);
        ItemDisplay_GetOrCreate()->Update();
    }
    for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
        (*it)->Tick();
    }
}

inline CardEntry::~CardEntry() {
    if (withItems == 0) {
        FlowGuide_Close();
        FlowTimer_Set(-1.0f);
    } else {
        ItemDisplay_GetOrCreate()->Hide();
        GetFader()->SetTime(-1.0f);
    }
    SetInput(0);
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    if (!Sci2Card_IsCardInReader()) {
        PlayerData_ResetForFlow();
        g_playerDataBackup.Reset(1);
    }
}

extern "C" inline void CardEntry_Draw(CardEntry *self) {
    if (self->state == CardEntry::STATE_ERROR) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        ChoicePanel_Draw(self->panel.p);
        self->msg.p->Draw();
        CoinCounter_Draw(self->credit.p);
        for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
            (*it)->Render();
        }
        if (self->withItems == 1) {
            GetFader()->Draw();
            ItemDisplay_GetOrCreate()->Draw();
        }
    }
}

#endif /* GAME_FLOWCARD_CARD_ENTRY_HPP */
