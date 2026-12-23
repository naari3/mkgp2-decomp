#ifndef GAME_FLOWCARD_CARD_ENTRY_HPP
#define GAME_FLOWCARD_CARD_ENTRY_HPP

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
    TexMgr_SetPos(&text, tracks[3].value, tracks[4].value);
    if (tracks[0].active == 1) {
        text.color = PackColor(red, green, blue, (int)(lbl_806D9A68 * tracks[0].value));
    }
    float sx = lbl_806D9A34;
    float sy = sx;
    if (tracks[1].active == 1) {
        sx = tracks[1].value;
    }
    if (tracks[2].active == 1) {
        sy = tracks[2].value;
    }
    TexMgr_SetScale(&text, sx * scale, sy * scale);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, layer);
}

inline CardEntry::CardEntry(unsigned char items)
    : state(0), timeLeft(lbl_806D9AB8), msg(new FlowPanel()), panel(new ChoicePanel(0, 0, 10)),
      credit(new CoinCounter(3)) {
    withItems = items;
    x2C = 0;
    ChoicePanel *p = panel.p;
    p->ax = lbl_806D9AC4;
    p->ay = lbl_806D9AD4;
    p->bx = lbl_806D9AC8;
    p->by = lbl_806D9AD4;
    float by, ay, bx;
    ay = p->ay;
    SetButtonPos(p, 0, p->ax, ay);
    by = p->by; bx = p->bx;
    SetButtonPos(p, 1, bx, by);
    TexMgr_SetPos(p->labels.at(0), p->ax + p->offs[0][0], p->ay + p->offs[0][1]);
    TexMgr_SetPos(p->labels.at(1), p->ax + p->offs[1][0], p->ay + p->offs[1][1]);
    TexMgr_SetPos(p->labels.at(2), p->bx + p->offs[2][0], p->by + p->offs[2][1]);
    TexMgr_SetPos(p->labels.at(3), p->bx + p->offs[3][0], p->by + p->offs[3][1]);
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
        ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AD6);
        clTimerDisp_SetTime(GetFader(), timeLeft);
    }
    SetInput(1);
    const float *pScale = &g_cardEntryCaptionScale[isJapanese()];
    const float *pX = &g_cardEntryCaptionX[isJapanese()];
    const float *pSp = &g_cardEntryCaptionSpacing[isJapanese()];
    TextNode *n;

    n = new TextNode(*pX, lbl_806D9ADC, GetTextureByIdAndLang(0x87, -1));
    n->layer = 4;
    n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    n = new TextNode(*pX, lbl_806D9AE0, GetTextureByIdAndLang(0x88, -1));
    n->layer = 4;
    n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    if (isJapanese() == 1) {
        static const char *quote = lbl_806D9AE4;
        n = new TextNode(*pX - lbl_806D9ACC, lbl_806D9AE8, quote);
        std::vector<FadeObj *> *list = &nodes;
        n->layer = 4;
        n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
        n->scale = *pScale;
        list->push_back(n);
    }

    n = new TextNode(*pX, lbl_806D9AEC, GetTextureByIdAndLang(0x89, -1));
    n->layer = 4;
    n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);
}

extern "C" inline void CardEntry_TickPanelOpen(CardEntry *self) {
    if (self->panel->IsOpen() == 1) {
        if (Sci2Card_GetReceiptTestFlag() == 1 && Sci2Card_GetUnpackStatusCode() == 5) {
            ChoicePanel_Choose(self->panel.p, 1, 0);
            self->msg->autoClose = 1;
            clFlowKart_SetupTextLayout(self->msg.p, 7);
            self->state = 6;
            self->timeLeft = lbl_806D9AB0;
            self->ok = 0;
        } else if (ServiceValue_Get()) {
            ChoicePanel_Choose(self->panel.p, 1, 0);
            self->msg->autoClose = 1;
            clFlowKart_SetupTextLayout(self->msg.p, 6);
            self->state = 6;
            self->timeLeft = lbl_806D9AB0;
            self->ok = 0;
        } else {
            self->state = 1;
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
        self->timeLeft -= lbl_806D9A78;
        if (self->timeLeft < lbl_806D9A74) {
            self->timeLeft = lbl_806D9AB0;
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    if (self->panel->Choice() == 1 || self->timeLeft <= lbl_806D9A74) {
        PlayerData_ResetForFlow();
        ChoicePanel_Choose(self->panel.p, 1, 1);
        self->state = 3;
        card_eject_init();
        clFlowKart_SetupTextLayout(self->msg.p, 2);
        self->msg->autoClose = 0;
        self->ok = 0;
    } else if (self->panel->Choice() == 0) {
        PlayStats_IncCardRewrite();
        self->state = 2;
        self->timeLeft = lbl_806D9AB0;
        clFlowKart_SetupTextLayout(self->msg.p, 0x18);
        self->msg->autoClose = 1;
        self->ok = 1;
        if (self->withItems == 0) {
            g_playerData.cardState = 2;
        }
    }
}

extern "C" inline void CardEntry_TickAccepted(CardEntry *self) {
    if (self->msg->state == 0) {
        CardEntry_Finish(self);
        self->state = 4;
    }
}

extern "C" inline void CardEntry_Finish(CardEntry *self) {
    ChoicePanel_Close(self->panel.p);
    FlowPanel_Close(self->msg.p);
    if (self->withItems == 0) {
        FlowGuide_Close();
    } else {
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
    }
    for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
        FadeObj *n = *it;
        n->tracks[0].Set(lbl_806D9A34, lbl_806D9A74, lbl_806D9AC0);
    }
    SetRumbleOutput(0, 0);
}

static inline bool CardEntry_EjectDone(CardEntry *self) {
    switch (Sci2Card_GetPrintErrorCode()) {
    case 0x69:
        DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
        break;
    case 2:
        self->errTex = GetTextureByIdAndLang(0x9F, -1);
        self->state = 7;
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
    case 1:
        return false;
    }
    return true;
}

extern "C" inline void CardEntry_TickEject(CardEntry *self) {
    if (card_eject_state_machine() == 1) {
        if (!CardEntry_EjectDone(self)) {
            CardEntry_Finish(self);
            self->state = 4;
        }
    }
}

extern "C" inline void CardEntry_Update(CardEntry *self) {
    switch (self->state) {
    case 0:
        CardEntry_TickPanelOpen(self);
        break;
    case 1:
        CardEntry_TickChoice(self);
        break;
    case 2:
        CardEntry_TickAccepted(self);
        break;
    case 3:
        CardEntry_TickEject(self);
        break;
    case 4:
        if (self->credit->done != 0 && self->panel->state == 6 && self->msg->state == 0) {
            self->state = 5;
        }
        break;
    case 7:
        break;
    case 6:
        if (self->msg->state == 0) {
            PlayerData_ResetForFlow();
            self->state = 3;
            card_eject_init();
            clFlowKart_SetupTextLayout(self->msg.p, 2);
            self->msg->autoClose = 0;
        }
        break;
    }
    if (self->state != 1) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    FlowPanel_Update(self->msg.p, GetInput()->held == 1);
    CoinCounter_Draw(self->credit.p);
    if (self->withItems == 0) {
        FlowTimer_Set(self->timeLeft);
    } else {
        clTimerDisp_SetTime(GetFader(), self->timeLeft);
        ItemDisplay_Update(ItemDisplay_GetOrCreate());
    }
    for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
        (*it)->Tick();
    }
}

inline CardEntry::~CardEntry() {
    if (withItems == 0) {
        FlowGuide_Close();
        FlowTimer_Set(lbl_806D9AB0);
    } else {
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
        clTimerDisp_SetTime(GetFader(), lbl_806D9AB0);
    }
    SetInput(0);
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    if (!Sci2Card_IsCardInReader()) {
        PlayerData_ResetForFlow();
        PlayerData_Reset(g_playerDataBackup, 1);
    }
}

extern "C" inline void CardEntry_Draw(CardEntry *self) {
    if (self->state == 7) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        ChoicePanel_Draw(self->panel.p);
        FlowPanel_Draw(self->msg.p);
        CoinCounter_Update(self->credit.p);
        for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
            (*it)->Render();
        }
        if (self->withItems == 1) {
            clTimerDisp_Draw(GetFader());
            ItemDisplay_Draw(ItemDisplay_GetOrCreate());
        }
    }
}

#endif /* GAME_FLOWCARD_CARD_ENTRY_HPP */
