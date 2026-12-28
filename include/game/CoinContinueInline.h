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
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    ChoicePanel *popup = detail.get();
    popup->SetRect(213.0f, 270.0f, 426.0f, 270.0f);
    ItemDisplay_GetOrCreate()->Start(0x1AE8);
    prompt->SetFrontPos(346.0f, 454.0f);
    prompt->SetFrontHandlePos(400.0f, 450.0f);
    prompt->SetBackPos(193.0f, 450.0f);
    prompt->SetBackHandlePos(244.0f, 450.0f);
    prompt->Reset();
    prompt->FadeIn();
    FadeObj *o = new TextNode(320.0f, 92.0f, (const unsigned short *)GetLangText(LANG_SAVE_PASSWORD, -1), 20);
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
    TextManager tmp;
    tmp.font = 1;
    tmp.SetTexture((const char *)GetLangText(LANG_SAVE_PASSWORD, -1));
    TexMgr_Apply(&tmp);
    tmp.SetTexture((const char *)TaPassword_GetText());
    TexMgr_Apply(&tmp);
}
inline void CoinContinue::Select() {
    int dir = GetInput()->dir;
    clMenuInput *in = GetInput();
    ChoicePanel_Update(detail.get(), dir, in->held == 1);
    timer -= 0.016666668f;
    if (timer < 0.0f) {
        timer = 0.0f;
    }
    if (timer <= 0.0f) {
        ChoicePanel_Choose(detail.get(), 1, 0);
        ChoicePanel_Close(detail.get());
        state = 2;
    }
    if (detail->Choice() == 1) {
        TaPassword_ClearSavedText();
        state = 2;
    } else if (detail->Choice() == 0) {
        StoreTaRun(g_playerData, g_taRaceRecord);
        state = 2;
    }
    if (state == 2) {
        prompt->FadeOut();
        timer = -1.0f;
    }
}
inline void CoinContinue::Update() {
    switch (state) {
    case 0:
        if (detail->IsOpen() == 1) {
            state = 1;
        }
        break;
    case 1:
        Select();
        break;
    case 2:
        if (detail->state == 6) {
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
        ChoicePanel_Update(detail.get(), 0, 0);
    }
    prompt->Tick();
    for (std::vector<FadeObj *>::iterator it = objs.begin(); it != objs.end(); it++) {
        (*it)->Tick();
    }
}
inline void CoinContinue::Draw() {
    for (std::vector<FadeObj *>::iterator it = objs.begin(); it != objs.end(); it++) {
        (*it)->Render();
    }
    prompt->Draw();
    ChoicePanel_Draw(detail.get());
}
inline CoinContinue::~CoinContinue() {
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    std::vector<FadeObj *> &list = objs;
    for (std::vector<FadeObj *>::iterator it = list.begin(); it != list.end(); it++) {
        delete *it;
    }
}
#endif
