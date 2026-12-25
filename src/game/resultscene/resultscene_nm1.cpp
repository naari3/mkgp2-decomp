#include <vector>
/* This unit holds the choice panel's functions
 * (game/resultscene_gettitle_panel.h). */
struct Sprite;
struct TextManager;
#define CLSCENEINTERFACE_WEAK_TABLE
#define RESULTSCENE_INLINE_SPRITE_HOLDER
#include "game/resultscene_shared.h"
#include "game/resultscene_gettitle_panel.h"
#include "game/resultscene/resultscene_nm1.h"
#include "game/types/SpriteAnimSample.h"
#include "game/SpriteAnimHandle_private.h"
#include "src/game/resultscene/resultscene_gettitle_rodata.inc"
/* .sdata: the popup texts by language (Japanese first). */
PopupInfo *g_popupInfoByLang[2] = { (PopupInfo *)g_popupInfoJP, (PopupInfo *)g_popupInfoEN };

extern "C" {
int has_title_changed(void) {
    int a;
    int c;
    int b;
    clRankLog *t = RankLog_Get();
    if (!t || !get_title_result(t, &a, &b, &c)) return 0;
    if (a == 0) return 0;
    if (a == g_playerData.title && b == g_playerData.titleParam && c == g_playerData.titleName) return 0;
    return 1;
}
}

extern "C" {
clSceneInterface *clCSSceneGetTitle_Create(void) {
    return new clCSSceneGetTitle;
}
}

void clCSSceneGetTitle::Destroy() { delete this; }

clCSSceneGetTitle::~clCSSceneGetTitle() {
        if (sub) sub->Finish();
    }

void clCSSceneGetTitle::Update() {
        if (!started) started = 1;
        sub->Update();
        if (sub->state == clCSPartsGetTitle::STATE_DONE) done = 1;
    }

void clCSSceneGetTitle::Draw() {
        if (started) {
            sub->Draw();
            HSD_StateInvalidate(-1);
        }
    }

clCSPartsGetTitle::clCSPartsGetTitle(int mode, int id) : clCTaskInterface(id) {
    this->mode = mode;
    state = STATE_OPEN;
    timer = 0.0f;
    flag = Card_IsCardInReader();
    timer2 = 0.0f;
    hasTitle = 1;
    titleChanged = 0;
    resource = 0x1ad9;
    title = 0;
    rank = 0;
    character = 0;
    sprite = (void *)-1;
    scale = (-1.0f);
    alpha = 0.0f;
    detail = 0;
    if (!g_playerData.title) hasTitle = 0;
    clRankLog *tracker = RankLog_Get();
    if (tracker) get_title_result(tracker, &title, &rank, &character);
    InitRumbleController(1);
    PreloadResource(0x1ad9);
    PreloadResource(0x1ada);
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    SpriteGroup_CreateOrInit(&anims[0], g_titleResultGroup0Id, 0, 320.0f, 240.0f);
    SpriteGroup_CreateOrInit(&anims[1], g_titleResultGroup1Id, 0, 320.0f, 240.0f);
    SpriteGroup_CreateOrInit(&anims[2], g_titleResultGroup2Id, 0, (-26.0f), 45.0f);
    anims[2]->SetAnimParamCached(0x1ad4, 0x1ad9);
    anims[1]->sprite->alpha = 0.0f;
    anims[1]->sprite->SetFlag(1);
    texts[0] = new TextManager;
    int charId = g_characterId;
    texts[0]->SetTexture(get_title_name(RankLog_Get(), title, rank, charId, character));
    texts[0]->color = 0xFFFFFF00;
    texts[0]->font = 1;
    texts[0]->SetAlign(1);
    if (isJapanese() == 1) {
        texts[0]->SetScale(0.9f, 0.9f);
        texts[0]->advance = (-2.0f);
    }
    texts[0]->ApplyAlign();
    texts[1] = new TextManager;
    texts[1]->SetTexture(get_title_name_global(RankLog_Get()));
    texts[1]->color = 0xFFFFFF00;
    texts[1]->SetAlign(1);
    texts[1]->advance = (-1.0f);
    if (!isJapanese()) texts[1]->SetPos(355.0f, 191.0f);
    else texts[1]->SetPos(370.0f, 191.0f);
    texts[1]->ApplyAlign();
    PreloadResource(0x152c);
    ResCtrl r;
    r.resId = 0x152c;
    sprite = SpriteHandle_CreateDefault(&r, 1);
    SpriteHandle_SetActiveFlag(sprite, 0);
    SpriteHandle_SetPos(sprite, 320.0f, 191.0f);
    SpriteHandle_RecomputeCull(sprite);
    prompt = new SpritePairOwner(0x74, -1, 0x1872, -1, 5);
    prompt->SetFrontPos(286.0f, 454.0f);
    prompt->SetFrontHandlePos(345.0f, 450.0f);
    prompt->SetFrontHandleActive(0);
}

clCSPartsGetTitle::~clCSPartsGetTitle() {
    int i;
    if (prompt) delete prompt;
    if (detail) delete detail;
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            delete anims[i];
            anims[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (texts[i]) {
            delete texts[i];
            texts[i] = 0;
        }
    }
    SpriteHandle_Destroy(sprite);
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    ReleaseResource(0x971);
    ReleaseResource(0x972);
    ReleaseResource(0x1ad9);
    ReleaseResource(0x1ada);
    ReleaseResource(0x152c);
    TimerDisp_GetOrCreate()->SetTime(-1.0f);
}

void clCSPartsGetTitle::Update() {
    clCSPartsGetTitle *s = this;
    InputState *in = MenuInput_Get();
    bool pressed = RSInput_Pressed(in);
    int i;
    if (pressed == 1) SetRumbleMode(0, 1, 1);
    switch (s->state) {
    case STATE_OPEN:
        if (0.0f == s->timer) s->prompt->SetFrontHandleActive(1);
        {
            float a = s->timer / 15.0f;
            s->anims[1]->sprite->alpha = a;
            s->texts[0]->color = (0xFFFFFF00 | (unsigned char)((int)(255.0f * a)));
        }
        if (s->timer >= 15.0f) {
            s->anims[2]->Reload(0x1dd);
            s->anims[2]->SetAnimParamCached(0x1ad4, 0x1ad9);
            s->anims[0]->Reload(0x1c1);
            s->anims[1]->sprite->alpha = 1.0f;
            s->texts[0]->color = 0xFFFFFFFF;
            s->state = STATE_RUMBLE;
            s->timer = 0.0f;
        }
        break;
    case STATE_RUMBLE:
        SetRumbleOutput(0, 1);
        s->state = STATE_SHOWN;
        s->timer = 0.0f;
        break;
    case STATE_SHOWN:
        if (s->timer >= 300.0f || pressed) {
            RSSub_DeletePrompt(s);
            if (s->hasTitle) {
                s->state = STATE_ASK_IN;
                SpriteHandle_SetCornerAlpha(s->sprite, 0);
                SpriteHandle_SetActiveFlag(s->sprite, 1);
                s->anims[2]->Reload(0xc7);
                s->anims[2]->SetAnimParamCached(0x1ad4, 0x1ad9);
                s->prompt = new SpritePairOwner(0x74, 0x4a, 0x1874, 0x1875, 5);
                s->prompt->SetFrontPos(346.0f, 454.0f);
                s->prompt->SetFrontHandlePos(400.0f, 450.0f);
                s->prompt->SetBackPos(193.0f, 450.0f);
                s->prompt->SetBackHandlePos(244.0f, 450.0f);
            } else {
                s->state = STATE_FADE_OUT;
            }
            s->timer = 0.0f;
        }
        break;
    case STATE_FADE_OUT:
        s->alpha = s->timer / 20.0f;
        if (s->timer >= 20.0f) {
            s->state = STATE_SAVE;
            g_flashFx->Hide();
        }
        break;
    case STATE_SAVE:
        s->titleChanged = 1;
        s->state = STATE_DONE;
        s->timer = 0.0f;
        RSSub_SaveTitle(s);
        break;
    case STATE_ASK_IN:
        if (s->timer <= 10.0f) {
            float y = (-118.0f) * (s->timer / 10.0f) + 240.0f;
            s->anims[0]->sprite->y = y;
            s->anims[1]->sprite->y = y;
        }
        if (15.0f == s->timer) {
            s->anims[2]->Reload(0xc8);
            s->anims[2]->SetAnimParamCached(0x1ad4, 0x1ada);
        }
        if (s->timer >= 20.0f) {
            int v = (int)(255.0f * ((s->timer - 20.0f) / 10.0f));
            s->texts[1]->color = (0xFFFFFF00 | (unsigned char)(v));
            SpriteHandle_SetCornerAlpha(s->sprite, v);
        }
        if (s->timer >= 30.0f) {
            s->state = STATE_ASK;
            s->timer = 0.0f;
            s->anims[2]->Reload(0x1dd);
            s->anims[2]->SetAnimParamCached(0x1ad4, 0x1ada);
            s->detail = new ChoicePanel(0, 1, 0);
            RSDetail_SetPos(s->detail, 213.0f, 320.0f, 426.0f, 320.0f);
            s->scale = 10.0f;
        }
        break;
    case STATE_ASK:
        if (!s->detail) {
            s->detail = new ChoicePanel(0, 1, 0);
            RSDetail_SetPos(s->detail, 213.0f, 320.0f, 426.0f, 320.0f);
        }
        s->scale -= 0.016666668f;
        if (s->scale <= 0.0f) {
            s->scale = (-1.0f);
            ChoicePanel_Choose(s->detail, 1, 0);
            ChoicePanel_Close(s->detail);
        }
        if (RSDetail_Mode(s->detail) != 2 || s->scale <= 0.0f) {
            s->titleChanged = RSDetail_Accept(s->detail);
            s->state = STATE_ASK_CLOSE;
            s->timer = 0.0f;
            s->scale = (-1.0f);
            RSSub_SaveTitle(s);
        }
        break;
    case STATE_ASK_CLOSE:
        if (s->timer >= 50.0f && s->detail->Closed() == 1) {
            s->state = STATE_ASK_FADE_OUT;
            s->timer = 0.0f;
        }
        break;
    case STATE_ASK_FADE_OUT:
        s->alpha = s->timer / 20.0f;
        if (s->timer >= 20.0f) {
            SpriteHandle_SetActiveFlag(s->sprite, 0);
            s->state = STATE_DONE;
            s->timer = 0.0f;
            g_flashFx->Hide();
            RSSub_DeletePrompt(s);
            s->scale = (-1.0f);
        }
        break;
    }
    s->timer += 1.0f;
    for (i = 0; i < 3; i++) {
        if (s->anims[i]) s->anims[i]->sprite->AdvanceAnim(0.0165f);
    }
    if (s->prompt) SpritePairOwner_Tick(s->prompt);
    if (s->detail) {
        if (s->state == STATE_ASK) ChoicePanel_Update(s->detail, in->dir, RSInput_Pressed(in));
        else ChoicePanel_Update(s->detail, 0, 0);
    }
    SpriteHandle_RecomputeCull(s->sprite);
    RumbleUpdate();
    TimerDisp_GetOrCreate()->SetTime(s->scale);
}

/* The sprite groups of the three title-result animations. In .sdata they
 * follow the null pointer std::vector's fill constructor takes by default, and
 * the compiler makes that one where it reads Update(), the first function
 * that is not inline and builds a ChoicePanel. ASSUMED: that they are
 * defined here; nothing else is known to put them behind it. */
int g_titleResultGroup0Id[1] = { 155 };
int g_titleResultGroup1Id[1] = { 153 };
int g_titleResultGroup2Id[1] = { 200 };

void clCSPartsGetTitle::Draw() {
    int i;
    if (state == STATE_DONE) return;
    for (i = 0; i < 3; i++) {
        if (anims[i]) anims[i]->sprite->Draw();
    }
    if (prompt) prompt->Draw();
    if (anims[0]) {
        SpriteAnimSample pos;
        void *mgr;
        int j;
        anims[0]->sprite->Sample(0x23e5, &pos);
        texts[0]->SetPos(pos.x, 12.0f + pos.y);
        mgr = TextRenderer_GetInstance();
        for (j = 0; j < 2; j++) TextRenderer_Draw(mgr, texts[j], 6);
    }
    if (detail) ChoicePanel_Draw(detail);
    DrawScreenFill(7, 0.0f, 0.0f, 0.0f, alpha);
}
