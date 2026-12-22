/* fakematch (inline size limit): the unit is compiled with
 * -pragma "inline_max_size(360)" (configure.py). The target calls
 * ChoicePanel_Draw and ~ChoicePanel out of line from their single callers
 * while it inlines the panel helpers of clCSPartsGetTitle::Update; with the
 * compiler's default limit of 512 our ChoicePanel_Draw (about 455) and
 * ~ChoicePanel (about 392) are inlined too, and any limit from 359 to 390
 * gives the target. natural: the default limit, with the original's list,
 * sprite-holder and draw-request classes, whose inline members are larger
 * before optimisation than our reconstructions and so put both functions
 * over it (each accessor layer added to ResultBuf raised the two by about
 * 20). */
#define CLSCENEINTERFACE_WEAK_TABLE
#define RESULTSCENE_INLINE_SPRITE_HOLDER
#define RESULTBUF_INLINE_DTORS
#include "game/resultscene_shared.h"
#include "game/resultscene_gettitle_panel.h"
#include "src/game/resultscene/resultscene_gettitle_rodata.inc"
/* .sdata: the popup texts by language (Japanese first), the null pointer
 * ResultBuf fills its vector with, and the sprite groups of the three
 * title-result animations. */
PopupInfo *g_popupInfoByLang[2] = { (PopupInfo *)g_popupInfoJP, (PopupInfo *)g_popupInfoEN };
#pragma explicit_zero_data on
void *g_resultBufFill = 0;
int g_titleResultGroup0Id[1] = { 155 };
int g_titleResultGroup1Id[1] = { 153 };
int g_titleResultGroup2Id[1] = { 200 };

extern "C" {
int has_title_changed(void) {
    int a;
    int c;
    int b;
    void *t = TitleTracker_Get();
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
        if (sub->state == 99) done = 1;
    }

void clCSSceneGetTitle::Draw() {
        if (started) {
            sub->Draw();
            HSD_StateInvalidate(-1);
        }
    }

clCSPartsGetTitle::clCSPartsGetTitle(int a, int b) : clCTaskInterface(b) {
    mode = a;
    state = 0;
    timer = lbl_806D87C8;
    flag = Card_IsCardInReader();
    timer2 = lbl_806D87C8;
    hasTitle = 1;
    titleChanged = 0;
    resource = 0x1ad9;
    title = 0;
    rank = 0;
    character = 0;
    sprite = (void *)-1;
    scale = lbl_806D8828;
    alpha = lbl_806D87C8;
    detail = 0;
    if (!g_playerData.title) hasTitle = 0;
    void *tracker = TitleTracker_Get();
    if (tracker) get_title_result(tracker, &title, &rank, &character);
    InitRumbleController(1);
    PreloadResource(0x1ad9);
    PreloadResource(0x1ada);
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    SpriteGroup_CreateOrInit(&anims[0], g_titleResultGroup0Id, 0, lbl_806D87D4, lbl_806D87D8);
    SpriteGroup_CreateOrInit(&anims[1], g_titleResultGroup1Id, 0, lbl_806D87D4, lbl_806D87D8);
    SpriteGroup_CreateOrInit(&anims[2], g_titleResultGroup2Id, 0, lbl_806D8858, lbl_806D885C);
    SpriteAnimParamBlock_SetAnimParamCached(anims[2], 0x1ad4, 0x1ad9);
    ((Sprite *)*(void **)anims[1])->alpha = lbl_806D87C8;
    SpriteAnim_SetFlag((Sprite *)(*(void **)anims[1]), 1);
    texts[0] = new ResultPopupText;
    int charId = g_characterId;
    TexMgr_SetTexture(texts[0], get_title_name(TitleTracker_Get(), title, rank, charId, character));
    texts[0]->color = 0xFFFFFF00;
    texts[0]->font = 1;
    TexMgr_SetAlign(texts[0], 1);
    if (isJapanese() == 1) {
        TexMgr_SetScale(texts[0], lbl_806D8860, lbl_806D8860);
        texts[0]->advance = lbl_806D8864;
    }
    TexMgr_ApplyAlign(texts[0]);
    texts[1] = new ResultPopupText;
    TexMgr_SetTexture(texts[1], get_title_name_global(TitleTracker_Get()));
    texts[1]->color = 0xFFFFFF00;
    TexMgr_SetAlign(texts[1], 1);
    texts[1]->advance = lbl_806D8828;
    if (!isJapanese()) TexMgr_SetPos(texts[1], lbl_806D8868, lbl_806D886C);
    else TexMgr_SetPos(texts[1], lbl_806D8870, lbl_806D886C);
    TexMgr_ApplyAlign(texts[1]);
    PreloadResource(0x152c);
    ResCtrl r;
    r.resId = 0x152c;
    sprite = SpriteHandle_CreateDefault(&r, 1);
    SpriteHandle_SetActiveFlag(sprite, 0);
    SpriteHandle_SetPos(sprite, lbl_806D87D4, lbl_806D886C);
    SpriteHandle_RecomputeCull(sprite);
    prompt = new SpritePairOwner(0x74, -1, 0x1872, -1, 5);
    SpritePairOwner_SetFrontPos(prompt, lbl_806D8874, lbl_806D8800);
    SpritePairOwner_SetFrontHandlePos(prompt, lbl_806D8878, lbl_806D87E8);
    SpritePairOwner_SetFrontHandleActive(prompt, 0);
}

clCSPartsGetTitle::~clCSPartsGetTitle() {
    int i;
    if (prompt) delete prompt;
    if (detail) delete detail;
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            SpriteAnimHandle_Destroy(anims[i], 1);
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
    clTimerDisp_SetTime(ItemMsg_Get(), -1.0f);
}

void clCSPartsGetTitle::Update() {
    clCSPartsGetTitle *s = this;
    InputState *in = PopupInput_Get();
    bool pressed = RSInput_Pressed(in);
    int i;
    if (pressed == 1) SetRumbleMode(0, 1, 1);
    switch (s->state) {
    case 0:
        if (lbl_806D87C8 == s->timer) SpritePairOwner_SetFrontHandleActive(s->prompt, 1);
        {
            float a = s->timer / lbl_806D87F0;
            ((Sprite *)*(void **)s->anims[1])->alpha = a;
            s->texts[0]->color = (0xFFFFFF00 | (unsigned char)((int)(lbl_806D87F4 * a)));
        }
        if (s->timer >= lbl_806D87F0) {
            SpriteAnimParamBlock_Reload(s->anims[2], 0x1dd);
            SpriteAnimParamBlock_SetAnimParamCached(s->anims[2], 0x1ad4, 0x1ad9);
            SpriteAnimParamBlock_Reload(s->anims[0], 0x1c1);
            ((Sprite *)*(void **)s->anims[1])->alpha = lbl_806D87DC;
            s->texts[0]->color = 0xFFFFFFFF;
            s->state = 1;
            s->timer = lbl_806D87C8;
        }
        break;
    case 1:
        SetRumbleOutput(0, 1);
        s->state = 2;
        s->timer = lbl_806D87C8;
        break;
    case 2:
        if (s->timer >= lbl_806D87F8 || pressed) {
            RSSub_DeletePrompt(s);
            if (s->hasTitle) {
                s->state = 5;
                SpriteHandle_SetCornerAlpha(s->sprite, 0);
                SpriteHandle_SetActiveFlag(s->sprite, 1);
                SpriteAnimParamBlock_Reload(s->anims[2], 0xc7);
                SpriteAnimParamBlock_SetAnimParamCached(s->anims[2], 0x1ad4, 0x1ad9);
                s->prompt = new SpritePairOwner(0x74, 0x4a, 0x1874, 0x1875, 5);
                SpritePairOwner_SetFrontPos(s->prompt, lbl_806D87FC, lbl_806D8800);
                SpritePairOwner_SetFrontHandlePos(s->prompt, lbl_806D87EC, lbl_806D87E8);
                SpritePairOwner_SetBackPos(s->prompt, lbl_806D8804, lbl_806D87E8);
                SpritePairOwner_SetBackHandlePos(s->prompt, lbl_806D87E4, lbl_806D87E8);
            } else {
                s->state = 3;
            }
            s->timer = lbl_806D87C8;
        }
        break;
    case 3:
        s->alpha = s->timer / lbl_806D8808;
        if (s->timer >= lbl_806D8808) {
            s->state = 4;
            FlashFx_Hide(g_flashFx);
        }
        break;
    case 4:
        s->titleChanged = 1;
        s->state = 99;
        s->timer = lbl_806D87C8;
        RSSub_SaveTitle(s);
        break;
    case 5:
        if (s->timer <= lbl_806D880C) {
            float y = lbl_806D8810 * (s->timer / lbl_806D880C) + lbl_806D87D8;
            ((Sprite *)*(void **)s->anims[0])->y = y;
            ((Sprite *)*(void **)s->anims[1])->y = y;
        }
        if (lbl_806D87F0 == s->timer) {
            SpriteAnimParamBlock_Reload(s->anims[2], 0xc8);
            SpriteAnimParamBlock_SetAnimParamCached(s->anims[2], 0x1ad4, 0x1ada);
        }
        if (s->timer >= lbl_806D8808) {
            int v = (int)(lbl_806D87F4 * ((s->timer - lbl_806D8808) / lbl_806D880C));
            s->texts[1]->color = (0xFFFFFF00 | (unsigned char)(v));
            SpriteHandle_SetCornerAlpha(s->sprite, v);
        }
        if (s->timer >= lbl_806D8814) {
            s->state = 6;
            s->timer = lbl_806D87C8;
            SpriteAnimParamBlock_Reload(s->anims[2], 0x1dd);
            SpriteAnimParamBlock_SetAnimParamCached(s->anims[2], 0x1ad4, 0x1ada);
            s->detail = new ChoicePanel(0, 1, 0);
            RSDetail_SetPos(s->detail, lbl_806D8818, lbl_806D87D4, lbl_806D881C, lbl_806D87D4);
            s->scale = lbl_806D880C;
        }
        break;
    case 6:
        if (!s->detail) {
            s->detail = new ChoicePanel(0, 1, 0);
            RSDetail_SetPos(s->detail, lbl_806D8818, lbl_806D87D4, lbl_806D881C, lbl_806D87D4);
        }
        s->scale -= lbl_806D8824;
        if (s->scale <= lbl_806D87C8) {
            s->scale = lbl_806D8828;
            ChoicePanel_Choose(s->detail, 1, 0);
            ChoicePanel_Close(s->detail);
        }
        if (RSDetail_Mode(s->detail) != 2 || s->scale <= lbl_806D87C8) {
            s->titleChanged = RSDetail_Accept(s->detail);
            s->state = 7;
            s->timer = lbl_806D87C8;
            s->scale = lbl_806D8828;
            RSSub_SaveTitle(s);
        }
        break;
    case 7:
        if (s->timer >= lbl_806D882C && RSDetail_Done(s->detail) == 1) {
            s->state = 8;
            s->timer = lbl_806D87C8;
        }
        break;
    case 8:
        s->alpha = s->timer / lbl_806D8808;
        if (s->timer >= lbl_806D8808) {
            SpriteHandle_SetActiveFlag(s->sprite, 0);
            s->state = 99;
            s->timer = lbl_806D87C8;
            FlashFx_Hide(g_flashFx);
            RSSub_DeletePrompt(s);
            s->scale = lbl_806D8828;
        }
        break;
    }
    s->timer += lbl_806D87DC;
    for (i = 0; i < 3; i++) {
        if (s->anims[i]) Sprite_AdvanceAnim((Sprite *)(*(void **)s->anims[i]), lbl_806D8830);
    }
    if (s->prompt) SpritePairOwner_Tick(s->prompt);
    if (s->detail) {
        if (s->state == 6) ChoicePanel_Update(s->detail, in->dir, RSInput_Pressed(in));
        else ChoicePanel_Update(s->detail, 0, 0);
    }
    SpriteHandle_RecomputeCull(s->sprite);
    RumbleUpdate();
    clTimerDisp_SetTime(ItemMsg_Get(), s->scale);
}

void clCSPartsGetTitle::Draw() {
    int i;
    if (state == 99) return;
    for (i = 0; i < 3; i++) {
        if (anims[i]) SpriteAnim_Draw((Sprite *)(*(void **)anims[i]));
    }
    if (prompt) SpritePairOwner_Draw(prompt);
    if (anims[0]) {
        float pos[14];
        void *mgr;
        int j;
        SpriteAnim_Sample((Sprite *)(*(void **)anims[0]), 0x23e5, (SpriteAnimSample *)pos);
        TexMgr_SetPos(texts[0], pos[0], 12.0f + pos[1]);
        mgr = TextRenderer_GetInstance();
        for (j = 0; j < 2; j++) TextRenderer_Draw(mgr, texts[j], 6);
    }
    if (detail) ChoicePanel_Draw(detail);
    DrawScreenFill(7, 0.0f, 0.0f, 0.0f, alpha);
}
