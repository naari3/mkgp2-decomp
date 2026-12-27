#ifndef GAME_COINCONTINUEINLINE_H
#define GAME_COINCONTINUEINLINE_H
#include "game/ItemDisplay.h"

/*
 * CoinContinue (the coin continue panel of the time attack result scene;
 * class in game/clCSSceneAccoladeTA_types.h): its members, inline. The target
 * has their code in a group of its own behind the scene's (a header's
 * section under -sym on) and their exception tables behind the first user
 * of each: the destructor behind the scene's, Draw behind Draw, Update,
 * Select and the constructor behind Update.
 */
inline CoinContinue::CoinContinue()
    : state(0), timer(20.0f), detail(new ChoicePanel(0, 1, 0xB)), prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 5)) {
    SetInput(1);
    ChoicePanel *popup = detail.p;
    popup->SetRect(213.0f, 270.0f, 426.0f, 270.0f);
    ItemDisplay_GetOrCreate()->Start(0x1AE8);
    prompt.p->SetFrontPos(346.0f, 454.0f);
    prompt.p->SetFrontHandlePos(400.0f, 450.0f);
    prompt.p->SetBackPos(193.0f, 450.0f);
    prompt.p->SetBackHandlePos(244.0f, 450.0f);
    SpritePairOwner_Reset(prompt.p);
    prompt.p->FadeIn();
    FadeObj *o = new TextNode(320.0f, 92.0f, (const unsigned short *)GetTextureByIdAndLang(0x75, -1), 20);
    o->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
    ((TextNode *)o)->layer = 5;
    ((TextNode *)o)->scale = 0.9f;
    ((TextNode *)o)->SetSpacing(-3.0f);
    objs.push_back(o);
    o = new TextNode(320.0f, 120.0f, (const char *)TaPassword_GetText(), 20);
    o->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
    ((TextNode *)o)->layer = 5;
    ((TextNode *)o)->scale = 0.9f;
    ((TextNode *)o)->SetSpacing(-3.0f);
    objs.push_back(o);
    TextSprite tmp;
    tmp.font = 1;
    (tmp.tm())->SetTexture((const char *)GetTextureByIdAndLang(0x75, -1));
    TexMgr_Apply(&tmp);
    (tmp.tm())->SetTexture((const char *)TaPassword_GetText());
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
        /* fakematch (cast): see clCSSceneAccoladeTA.cpp (the same TaEntry store). */
        *(TaEntry *)&g_playerData.raceTime = g_taRaceRecord;
        state = 2;
    }
    if (state == 2) {
        prompt.p->FadeOut();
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
            ItemDisplay_GetOrCreate()->Hide();
            FadeObj *o = objs.at(0);
            o->tracks[0].Set(1.0f, 0.0f, 0.06666667f);
            o = objs.at(1);
            o->tracks[0].Set(1.0f, 0.0f, 0.06666667f);
            state = 3;
        }
        break;
    case 3:
        break;
    }
    GetFader()->SetTime(timer);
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
    prompt.p->Draw();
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
