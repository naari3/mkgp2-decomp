#ifndef GAME_COINCONTINUEINLINE_H
#define GAME_COINCONTINUEINLINE_H
#include "game/SpriteAnimIds.h"
#include "game/TitleDisplay.h"

/*
 * CoinContinue (the coin continue panel of the time attack result scene;
 * class in game/clCSSceneAccoladeTA_types.h): its members, inline. The target
 * has their code in a group of its own behind the scene's (a header's
 * section under -sym on) and their exception tables behind the first user
 * of each: the destructor behind the scene's, Draw behind Draw, Update,
 * Select and the constructor behind Update.
 */
inline CoinContinue::CoinContinue()
    : state(STATE_OPENING), timer(20.0f), detail(new ChoicePanel(0, 1, 0xB)), prompt(new SpritePairOwner(SPR_ANI_PEDAL_A, SPR_ANI_HANDLE_ROT, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 5)) {
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    detail->SetRect(213.0f, 270.0f, 426.0f, 270.0f);
    TitleDisplay_GetOrCreate()->Start(0x1AE8);
    Prompt_PlaceAtBottom(prompt);
    prompt->Reset();
    prompt->FadeIn();
    FadeObj *o = new TextNode(320.0f, 92.0f, (const unsigned short *)GetLangText(LANG_SAVE_PASSWORD), 20);
    o->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
    ((TextNode *)o)->layer = 5;
    ((TextNode *)o)->scale = 0.9f;
    ((TextNode *)o)->SetSpacing(-3.0f);
    objs.push_back(o);
    o = new TextNode(320.0f, 120.0f, (const char *)TaPassword_GetText(), 20);
    o->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
    ((TextNode *)o)->layer = 5;
    ((TextNode *)o)->scale = 0.9f;
    ((TextNode *)o)->SetSpacing(-3.0f);
    objs.push_back(o);
    TextManager tmp;
    tmp.font = 1;
    tmp.SetTexture((const char *)GetLangText(LANG_SAVE_PASSWORD));
    TexMgr_Apply(&tmp);
    tmp.SetTexture((const char *)TaPassword_GetText());
    TexMgr_Apply(&tmp);
}

inline void CoinContinue::Select() {
    int dir = GetInput()->dir;
    clMenuInput *in = GetInput();
    detail->Update(dir, in->command == 1);
    timer -= 1.0f / 60.0f;
    if (timer < 0.0f) {
        timer = 0.0f;
    }
    if (timer <= 0.0f) {
        detail->Choose(1, 0);
        detail->Close();
        state = STATE_CLOSING;
    }
    if (detail->Choice() == 1) {
        TaPassword_ClearSavedText();
        state = STATE_CLOSING;
    } else if (detail->Choice() == 0) {
        StoreTaRun(g_playerData, g_taRaceRecord);
        state = STATE_CLOSING;
    }
    if (state == STATE_CLOSING) {
        prompt->FadeOut();
        timer = -1.0f;
    }
}

inline void CoinContinue::Update() {
    switch (state) {
    case STATE_OPENING:
        if (detail->IsOpen() == 1) {
            state = STATE_CHOOSING;
        }
        break;
    case STATE_CHOOSING:
        Select();
        break;
    case STATE_CLOSING:
        if (detail->state == ChoicePanel::STATE_CLOSED) {
            TitleDisplay_GetOrCreate()->Hide();
            FadeObj *o = objs.at(0);
            o->tracks[0].Set(1.0f, 0.0f, 1.0f / 15.0f);
            o = objs.at(1);
            o->tracks[0].Set(1.0f, 0.0f, 1.0f / 15.0f);
            state = STATE_DONE;
        }
        break;
    case STATE_DONE:
        break;
    }
    GetFader()->SetTime(timer);
    if (state != STATE_CHOOSING) {
        detail->Update(0, 0);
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
    detail->Draw();
}

inline CoinContinue::~CoinContinue() {
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    std::vector<FadeObj *> &list = objs;
    for (std::vector<FadeObj *>::iterator it = list.begin(); it != list.end(); it++) {
        delete *it;
    }
}
#endif
