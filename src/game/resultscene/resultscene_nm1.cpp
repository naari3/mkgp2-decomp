/* 0x8015F0FC..0x801622C8: the get-title scene (clCSSceneGetTitle) and the
 * choice panel's functions (game/resultscene_gettitle_panel.h). */
#include <vector>
#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/types/clRankLog.h"
#include "game/types/ResCtrl.h"
#include "game/resultscene_shared.h"
#include "game/resultscene_gettitle_panel.h"
#include "game/resultscene/resultscene_nm1.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/SafeDelete.h"
struct TextManager;
extern "C" {
extern const PopupAnim g_titlePopupAnims[4] = {
    { SPR_ANI_SEL_CARD00_START, SPR_ANI_SEL_CARD00_LOOP, SPR_ANI_SEL_CARD00_END, SPR_ANI_SEL_CARD00_OK,
      SPR_ANI_NONSEL_CARD00_START, SPR_TAB_NONSEL_CARD00_LOOP, SPR_ANI_NONSEL_CARD00_END },
    { SPR_ANI_SEL_CARD01_START, SPR_ANI_SEL_CARD01_LOOP, SPR_ANI_SEL_CARD01_END, SPR_ANI_SEL_CARD01_OK,
      SPR_ANI_NONSEL_CARD01_START, SPR_TAB_NONSEL_CARD01_LOOP, SPR_ANI_NONSEL_CARD01_END },
    { SPR_ANI_SEL_CARD02_START, SPR_ANI_SEL_CARD02_LOOP, SPR_ANI_SEL_CARD02_END, SPR_ANI_SEL_CARD02_OK,
      SPR_ANI_NONSEL_CARD02_START, SPR_TAB_NONSEL_CARD02_LOOP, SPR_ANI_NONSEL_CARD02_END },
    { SPR_ANI_SEL_CARD03_START, SPR_ANI_SEL_CARD03_LOOP, SPR_ANI_SEL_CARD03_END, SPR_ANI_SEL_CARD03_OK,
      SPR_ANI_NONSEL_CARD03_START, SPR_TAB_NONSEL_CARD03_LOOP, SPR_ANI_NONSEL_CARD03_END },
};
extern const PopupInfo g_popupInfoJP[12] = {
    {0, RES_CARD_IMG_SHOW_CARD, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {2, RES_CARD_IMG_INSERT_CARD, "カードを", "入れてください", 1, RES_CARD_IMG_NO_THANKS, "持っていない", " "},
    {2, RES_CARD_IMG_INSERT_COIN, "コインを%d枚", "入れてください", 1, RES_CARD_IMG_NO_THANKS, "作らない", " "},
    {2, RES_CARD_IMG_INSERT_COIN, "%d00円", "入れてください", 1, RES_CARD_IMG_NO_THANKS, "作らない", " "},
    {1, RES_CARD_IMG_SHOW_CARD, "作る", " ", 1, RES_CARD_IMG_NO_THANKS, "作らない", " "},
    {1, RES_CARD_IMG_RENEW, "更新する", " ", 1, RES_CARD_IMG_NO_THANKS, "更新しない", " "},
    {1, RES_CARD_IMG_RENEW, "書きかえる", " ", 1, RES_CARD_IMG_NO_THANKS, "書きかえない", " "},
    {2, RES_CARD_IMG_CABINET, "コンティニュー", "する", 2, RES_CARD_IMG_NO_THANKS, "コンティニュー", "しない"},
    {1, RES_CARD_IMG_CABINET, "対戦する", " ", 1, RES_CARD_IMG_NO_THANKS, "対戦しない", " "},
    {0, RES_CARD_IMG_MARIO_KART, " ", " ", 0, RES_CARD_IMG_RACE, " ", " "},
    {1, RES_CARD_IMG_RENEW, "書きかえる", " ", 1, RES_CARD_IMG_NO_THANKS, "書きかえない", " "},
    {1, RES_CARD_IMG_WRITE, "記録する", " ", 1, RES_CARD_IMG_NO_THANKS, "記録しない", " "},
};
extern const PopupInfo g_popupInfoEN[12] = {
    {0, RES_CARD_IMG_SHOW_CARD, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {2, RES_CARD_IMG_INSERT_CARD, "Please", "insert card", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {2, RES_CARD_IMG_INSERT_COIN, "Please insert", "%d coin(s)", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {2, RES_CARD_IMG_INSERT_COIN, "Please insert", "%d coin(s)", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_SHOW_CARD, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_RENEW, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_RENEW, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_CABINET, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_CABINET, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_MARIO_KART, " ", " ", 0, RES_CARD_IMG_RACE, " ", " "},
    {0, RES_CARD_IMG_RENEW, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
    {0, RES_CARD_IMG_WRITE, " ", " ", 0, RES_CARD_IMG_NO_THANKS, " ", " "},
};
}
/* .sdata: the popup texts by language (Japanese first). */
PopupInfo *g_popupInfoByLang[2] = { (PopupInfo *)g_popupInfoJP, (PopupInfo *)g_popupInfoEN };

unsigned char has_title_changed(void) {
    int title;
    int titleName;
    int titleParam;
    clRankLog *t = teSingleton<clRankLog>::GetInstance();
    if (!t || !t->GetTitleResult(&title, &titleParam, &titleName)) return 0;
    if (title == 0) return 0;
    if (title == g_playerData.title && titleParam == g_playerData.titleParam && titleName == g_playerData.titleName) return 0;
    return 1;
}

clSceneInterface *clCSSceneGetTitle_Create(void) {
    return new clCSSceneGetTitle;
}

void clCSSceneGetTitle::Destroy() {
    delete this;
}

clCSSceneGetTitle::~clCSSceneGetTitle() {
    if (sub) {
        sub->Finish();
    }
}

void clCSSceneGetTitle::Update() {
    if (!started) {
        started = 1;
    }
    sub->run();
    if (sub->state == clCSPartsGetTitle::STATE_DONE) {
        done = 1;
    }
}

void clCSSceneGetTitle::Draw() {
    if (started) {
        sub->Draw();
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}

/* The "new title" window: the title, its param and name from clRankLog,
 * its name and the global title name as text, and the card sprites. */
clCSPartsGetTitle::clCSPartsGetTitle(int mode, int id) : clCTaskInterface(id) {
    this->mode = mode;
    state = STATE_OPEN;
    timer = 0.0f;
    cardInReader = Card_IsCardInReader();
    timer2 = 0.0f;
    hasTitle = 1;
    titleChanged = 0;
    resource = RES_TITLE_NEW_TITLE_WON;
    title = 0;
    titleParam = 0;
    titleName = 0;
    sprite = -1;
    countdown = -1.0f;
    alpha = 0.0f;
    detail = 0;
    if (!g_playerData.title) {
        hasTitle = 0;
    }
    clRankLog *tracker = teSingleton<clRankLog>::GetInstance();
    if (tracker) {
        tracker->GetTitleResult(&title, &titleParam, &titleName);
    }
    InitRumbleController(1);
    PreloadResource(RES_TITLE_NEW_TITLE_WON);
    PreloadResource(RES_TITLE_REPLACE_TITLE);
    for (int i = 0; i < 3; i++) {
        anims[i] = 0;
    }
    SpriteGroup_CreateOrInit(&anims[0], g_titleResultGroup0Id, 0, 320.0f, 240.0f);
    SpriteGroup_CreateOrInit(&anims[1], g_titleResultGroup1Id, 0, 320.0f, 240.0f);
    SpriteGroup_CreateOrInit(&anims[2], g_titleResultGroup2Id, 0, -26.0f, 45.0f);
    anims[2]->SetAnimParamCached(RES_TITLE_CARD_QUESTION, RES_TITLE_NEW_TITLE_WON);
    anims[1]->sprite->alpha = 0.0f;
    anims[1]->sprite->SetLoop(1);
    texts[0] = new TextManager;
    int charId = g_characterId;
    texts[0]->SetText(teSingleton<clRankLog>::GetInstance()->GetTitleName(title, titleParam, charId, titleName));
    texts[0]->color = 0xFFFFFF00;
    texts[0]->font = 1;
    texts[0]->SetAlign(1);
    if (isEnglishVersion() == 1) {
        texts[0]->SetScale(0.9f, 0.9f);
        texts[0]->advance = -2.0f;
    }
    texts[0]->ApplyAlign();
    texts[1] = new TextManager;
    texts[1]->SetText(teSingleton<clRankLog>::GetInstance()->GetTitleNameGlobal());
    texts[1]->color = 0xFFFFFF00;
    texts[1]->SetAlign(1);
    texts[1]->advance = -1.0f;
    if (!isEnglishVersion()) {
        texts[1]->SetPos(355.0f, 191.0f);
    } else {
        texts[1]->SetPos(370.0f, 191.0f);
    }
    texts[1]->ApplyAlign();
    PreloadResource(RES_TITLE_PLATE);
    ResCtrl r;
    r.resId = RES_TITLE_PLATE;
    sprite = r.CreateHandle(1);
    SpriteHandle_SetVisible(sprite, 0);
    SpriteHandle_SetPos(sprite, 320.0f, 191.0f);
    SpriteHandle_RecomputeCull(sprite);
    prompt = new SpritePairOwner(SPR_ANI_PEDAL_A, -1, RES_JOU_CAPTION_SKIP, -1, 5);
    prompt->SetFrontPos(286.0f, 454.0f);
    prompt->SetFrontHandlePos(345.0f, 450.0f);
    prompt->SetFrontHandleActive(0);
}

clCSPartsGetTitle::~clCSPartsGetTitle() {
    int i;
    if (prompt) {
        delete prompt;
    }
    if (detail) {
        delete detail;
    }
    for (i = 0; i < 3; i++) {
        SAFE_DELETE(anims[i]);
    }
    for (i = 0; i < 2; i++) {
        SAFE_DELETE(texts[i]);
    }
    SpriteHandle_Destroy(sprite);
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    ReleaseResource(RES_RESULT_PLATE);
    ReleaseResource(RES_RESULT_PLATE_THIN);
    ReleaseResource(RES_TITLE_NEW_TITLE_WON);
    ReleaseResource(RES_TITLE_REPLACE_TITLE);
    ReleaseResource(RES_TITLE_PLATE);
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
}

/* The new title screen: fades the panel in over 15 frames and shows "new
 * title won" for up to 300 frames or until pressed. Without an earlier
 * title it fades out and saves; with one it moves the panel up, asks
 * "replace the title?" with a 10 second countdown (time out keeps the
 * old one), saves the answer and fades out. */
void clCSPartsGetTitle::run() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    bool pressed = RSInput_Pressed(in);
    if (pressed == 1) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    switch (state) {
    case STATE_OPEN:
        if (timer == 0.0f) {
            prompt->SetFrontHandleActive(1);
        }
        {
            float a = timer / 15.0f;
            anims[1]->sprite->alpha = a;
            texts[0]->color = 0xFFFFFF00 | (unsigned char)((int)(255.0f * a));
        }
        if (timer >= 15.0f) {
            anims[2]->Reload(SPR_TAB_TITLE_FONT_LOOP);
            anims[2]->SetAnimParamCached(RES_TITLE_CARD_QUESTION, RES_TITLE_NEW_TITLE_WON);
            anims[0]->Reload(SPR_TAB_SGPLATE);
            anims[1]->sprite->alpha = 1.0f;
            texts[0]->color = 0xFFFFFFFF;
            state = STATE_RUMBLE;
            timer = 0.0f;
        }
        break;
    case STATE_RUMBLE:
        SetRumbleOutput(0, 1);
        state = STATE_SHOWN;
        timer = 0.0f;
        break;
    case STATE_SHOWN:
        if (timer >= 300.0f || pressed) {
            DeletePrompt();
            if (hasTitle) {
                state = STATE_ASK_IN;
                SpriteHandle_SetCornerAlpha(sprite, 0);
                SpriteHandle_SetVisible(sprite, 1);
                anims[2]->Reload(SPR_ANI_TITLE_FONT_END);
                anims[2]->SetAnimParamCached(RES_TITLE_CARD_QUESTION, RES_TITLE_NEW_TITLE_WON);
                prompt = new SpritePairOwner(SPR_ANI_PEDAL_A, SPR_ANI_HANDLE_ROT, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 5);
                Prompt_PlaceAtBottom(prompt);
            } else {
                state = STATE_FADE_OUT;
            }
            timer = 0.0f;
        }
        break;
    case STATE_FADE_OUT:
        alpha = timer / 20.0f;
        if (timer >= 20.0f) {
            state = STATE_SAVE;
            g_flashFx->Hide();
        }
        break;
    case STATE_SAVE:
        titleChanged = 1;
        state = STATE_DONE;
        timer = 0.0f;
        SaveTitle();
        break;
    case STATE_ASK_IN:
        if (timer <= 10.0f) {
            float y = -118.0f * (timer / 10.0f) + 240.0f;
            anims[0]->sprite->y = y;
            anims[1]->sprite->y = y;
        }
        if (timer == 15.0f) {
            anims[2]->Reload(SPR_ANI_TITLE_FONT_START);
            anims[2]->SetAnimParamCached(RES_TITLE_CARD_QUESTION, RES_TITLE_REPLACE_TITLE);
        }
        if (timer >= 20.0f) {
            unsigned char v = 255.0f * ((timer - 20.0f) / 10.0f);
            texts[1]->color = 0xFFFFFF00 | v;
            SpriteHandle_SetCornerAlpha(sprite, v);
        }
        if (timer >= 30.0f) {
            state = STATE_ASK;
            timer = 0.0f;
            anims[2]->Reload(SPR_TAB_TITLE_FONT_LOOP);
            anims[2]->SetAnimParamCached(RES_TITLE_CARD_QUESTION, RES_TITLE_REPLACE_TITLE);
            detail = new ChoicePanel(0, 1, 0);
            detail->SetRect(213.0f, 320.0f, 426.0f, 320.0f);
            countdown = 10.0f;
        }
        break;
    case STATE_ASK:
        if (!detail) {
            detail = new ChoicePanel(0, 1, 0);
            detail->SetRect(213.0f, 320.0f, 426.0f, 320.0f);
        }
        countdown -= 1.0f / 60.0f;
        if (countdown <= 0.0f) {
            countdown = -1.0f;
            detail->Choose(1, 0);
            detail->Close();
        }
        if (RSDetail_Mode(detail) != 2 || countdown <= 0.0f) {
            titleChanged = RSDetail_Accept(detail);
            state = STATE_ASK_CLOSE;
            timer = 0.0f;
            countdown = -1.0f;
            SaveTitle();
        }
        break;
    case STATE_ASK_CLOSE:
        if (timer >= 50.0f && detail->Closed() == 1) {
            state = STATE_ASK_FADE_OUT;
            timer = 0.0f;
        }
        break;
    case STATE_ASK_FADE_OUT:
        alpha = timer / 20.0f;
        if (timer >= 20.0f) {
            SpriteHandle_SetVisible(sprite, 0);
            state = STATE_DONE;
            timer = 0.0f;
            g_flashFx->Hide();
            DeletePrompt();
            countdown = -1.0f;
        }
        break;
    }
    timer += 1.0f;
    for (int i = 0; i < 3; i++) {
        if (anims[i]) {
            anims[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    if (prompt) {
        prompt->Tick();
    }
    if (detail) {
        if (state == STATE_ASK) {
            detail->Update(in->dir, RSInput_Pressed(in));
        } else {
            detail->Update(0, 0);
        }
    }
    SpriteHandle_RecomputeCull(sprite);
    RumbleUpdate();
    TimerDisp_GetOrCreate()->SetTime(countdown);
}

/* The sprite groups of the three title-result animations. In .sdata they
 * follow the null pointer std::vector's fill constructor takes by default, and
 * the compiler makes that one where it reads Update(), the first function
 * that is not inline and builds a ChoicePanel. ASSUMED: that they are
 * defined here; nothing else is known to put them behind it. */
int g_titleResultGroup0Id[1] = { 155 };
int g_titleResultGroup1Id[1] = { 153 };
int g_titleResultGroup2Id[1] = { 200 };

/* Draws the panels, the prompt, the title text at the panel's text place,
 * the choice and the fade to black. */
void clCSPartsGetTitle::Draw() {
    if (state == STATE_DONE) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        if (anims[i]) {
            anims[i]->sprite->Draw();
        }
    }
    if (prompt) {
        prompt->Draw();
    }
    if (anims[0]) {
        SpriteAnimSample pos;
        anims[0]->sprite->Sample(0x23e5, &pos);
        texts[0]->SetPos(pos.x, 12.0f + pos.y);
        TextRenderer *mgr = TextRenderer::GetInstance();
        for (int i = 0; i < 2; i++) {
            mgr->Draw(texts[i], 6);
        }
    }
    if (detail) {
        detail->Draw();
    }
    DrawScreenFill(7, 0.0f, 0.0f, 0.0f, alpha);
}
