#ifndef GAME_COINCONTINUEINLINE_H
#define GAME_COINCONTINUEINLINE_H

/*
 * CoinContinue (the coin continue panel of the time attack result scene;
 * class in game/anon_8021BC44Types.h): its members, inline. The target
 * has their code in a group of its own behind the scene's (a header's
 * section under -sym on) and their exception tables behind the first user
 * of each: the destructor behind the scene's, Draw behind Draw, Update,
 * Select and the constructor behind Update.
 */
inline CoinContinue::CoinContinue()
    : state(0), timer(lbl_806DB0FC), detail(new ChoicePanel(0, 1, 0xB)), prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 5)) {
    SetInput(1);
    ChoicePanel *popup = detail.p;
    popup->SetRect(lbl_806DB100, lbl_806DB104, lbl_806DB108, lbl_806DB104);
    ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AE8);
    SpritePairOwner_SetFrontPos(prompt.p, lbl_806DB110, lbl_806DB090);
    SpritePairOwner_SetFrontHandlePos(prompt.p, lbl_806DB0CC, lbl_806DB098);
    SpritePairOwner_SetBackPos(prompt.p, lbl_806DB114, lbl_806DB098);
    SpritePairOwner_SetBackHandlePos(prompt.p, lbl_806DB0C8, lbl_806DB098);
    SpritePairOwner_Reset(prompt.p);
    SpritePairOwner_FadeIn(prompt.p);
    FadeObj *o = new FadeText((const unsigned short *)GetTextureByIdAndLang(0x75, -1), lbl_806DB118);
    o->tracks[0].Set(lbl_806DB074, lbl_806DB07C, lbl_806DB0F4);
    ((FadeText *)o)->layer = 5;
    ((FadeText *)o)->scale = lbl_806DB11C;
    ((FadeText *)o)->SetSpacing(lbl_806DB120);
    objs.push_back(o);
    o = new FadeText((const char *)TaPassword_GetText(), lbl_806DB124);
    o->tracks[0].Set(lbl_806DB074, lbl_806DB07C, lbl_806DB0F4);
    ((FadeText *)o)->layer = 5;
    ((FadeText *)o)->scale = lbl_806DB11C;
    ((FadeText *)o)->SetSpacing(lbl_806DB120);
    objs.push_back(o);
    TextSprite tmp;
    tmp.font = 1;
    TexMgr_SetTexture(tmp.tm(), (const char *)GetTextureByIdAndLang(0x75, -1));
    TexMgr_Apply(&tmp);
    TexMgr_SetTexture(tmp.tm(), (const char *)TaPassword_GetText());
    TexMgr_Apply(&tmp);
}
inline void CoinContinue::Select() {
    int dir = GetInput()->dir;
    InputState *in = GetInput();
    ChoicePanel_Update(detail.p, dir, in->held == 1);
    timer -= 0.016666668f;
    if (timer < 0.0f) {
        timer = 0.0f;
    }
    if (timer <= 0.0f) {
        ChoicePanel_Choose(detail.p, 1, 0);
        ChoicePanel_Close(detail.p);
        state = 2;
    }
    if (detail.p->Choice() == 1) {
        TaPassword_ClearSavedText();
        state = 2;
    } else if (detail.p->Choice() == 0) {
        *(TaEntry *)&g_playerData.raceTime = g_taRaceRecord;
        state = 2;
    }
    if (state == 2) {
        SpritePairOwner_FadeOut(prompt.p);
        timer = -1.0f;
    }
}
inline void CoinContinue::Update() {
    switch (state) {
    case 0:
        if (detail.p->IsOpen() == 1) {
            state = 1;
        }
        break;
    case 1:
        Select();
        break;
    case 2:
        if (detail.p->state == 6) {
            ItemDisplay_Hide(ItemDisplay_GetOrCreate());
            FadeObj *o = objs.at(0);
            o->tracks[0].Set(lbl_806DB07C, lbl_806DB074, lbl_806DB0F4);
            o = objs.at(1);
            o->tracks[0].Set(lbl_806DB07C, lbl_806DB074, lbl_806DB0F4);
            state = 3;
        }
        break;
    case 3:
        break;
    }
    clTimerDisp_SetTime(ItemMsg_Get(), timer);
    if (state != 1) {
        ChoicePanel_Update(detail.p, 0, 0);
    }
    SpritePairOwner_Tick(prompt.p);
    for (std::vector<FadeObj *>::iterator it = objs.begin(); it != objs.end(); it++) {
        (*it)->Tick();
    }
}
inline void CoinContinue::Draw() {
    for (std::vector<FadeObj *>::iterator it = objs.begin(); it != objs.end(); it++) {
        (*it)->Render();
    }
    SpritePairOwner_Draw(prompt.p);
    ChoicePanel_Draw(detail.p);
}
inline CoinContinue::~CoinContinue() {
    SetInput(0);
    std::vector<FadeObj *> &list = objs;
    for (std::vector<FadeObj *>::iterator it = list.begin(); it != list.end(); it++) {
        delete *it;
    }
}
#endif
