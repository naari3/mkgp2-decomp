#define CLSCENEINTERFACE_WEAK_TABLE
#define RESULTSCENE_INLINE_SPRITE_HOLDER
#include "game/resultscene_shared.h"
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

/* The two buffer destructors are inlined into the detail destructor although
 * nothing declares them inline; the rest of the file is not auto-inlined. */
#pragma auto_inline on
ResultBuf2::~ResultBuf2() {}

ResultBuf1::~ResultBuf1() {}
#pragma auto_inline reset

ChoicePanel::~ChoicePanel() {
    void **it;
    for (it = sprites.data; it != sprites.data + sprites.b; ++it) Sprite_Destroy((Sprite *)(*it), 1);
    for (it = labels.data; it != labels.data + labels.b; ++it) {
        if (*it) delete (char *)*it;
    }
}

ChoicePanel::ChoicePanel(int initialMode, int enabled, int index)
    : active(enabled), sprites(2), state(0), shownMode(2), mode(initialMode),
      ax(lbl_806D8818), ay(lbl_806D8850), bx(lbl_806D881C), by(lbl_806D8850),
      idxA(index), idxB(index), credits(-1), creditOn(0), showFrame(0), showPrompts(0),
      nextIdx(0), fadeAlpha(0), fadeFrame(0), creditMgr(-1), changed(1), labels(4),
      frame(new Sprite(0x12, 1, 0)),
      cursor(new Sprite(0x9d, 1, 0)),
      prompt0(new Sprite(0x4a, 1, 0)),
      prompt1(new Sprite(0x74, 1, 0)) {
    if (idxA == 4 || idxA == 5 || idxA == 7 || idxA == 8) {
        creditOn = 1;
        nextIdx = idxA;
        int idx = 3;
        if (!g_backupData[0x27]) idx = 2;
        idxA = idx;
        switch (nextIdx) {
        case 4: creditMgr = 2; break;
        case 5: creditMgr = 3; break;
        case 7: creditMgr = 1; break;
        case 8: creditMgr = 1; break;
        }
    }
    void **it;
    for (it = sprites.data; it != sprites.data + sprites.b; ++it) *it = 0;
    for (it = labels.data; it != labels.data + labels.b; ++it) *it = 0;
    *PtrVec_At(&sprites, 0) = new Sprite(
        mode == 0 ? g_titlePopupAnims[PopupInfo_Get(idxA)->a].pad0 : g_titlePopupAnims[PopupInfo_Get(idxA)->a].anim10,
        1, 0);
    *PtrVec_At(&sprites, 1) = new Sprite(
        mode == 1 ? g_titlePopupAnims[PopupInfo_Get(idxB)->b].pad0 : g_titlePopupAnims[PopupInfo_Get(idxB)->b].anim10,
        1, 0);
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&sprites, 0)), 0x23e7, 0x1ecd);
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&sprites, 1)), 0x23e7, 0x1ecd);
    for (it = labels.data; it != labels.data + labels.b; ++it) {
        *it = new ResultPopupText;
        TexMgr_SetTexture(*it, lbl_806D884C);
        ((ResultPopupText *)*it)->font = 1;
        TexMgr_SetAlign(*it, 1);
        ((ResultPopupText *)*it)->advance = lbl_806D8854;
    }
    {
        PopupInfo *info = PopupInfo_Get(idxA);
        TexMgr_SetTexture(*PtrVec_At(&labels, 0), info->textA);
    }
    {
        PopupInfo *info = PopupInfo_Get(idxA);
        TexMgr_SetTexture(*PtrVec_At(&labels, 1), info->textB);
    }
    {
        PopupInfo *info = PopupInfo_Get(idxB);
        TexMgr_SetTexture(*PtrVec_At(&labels, 2), info->textC);
    }
    {
        PopupInfo *info = PopupInfo_Get(idxB);
        TexMgr_SetTexture(*PtrVec_At(&labels, 3), info->textD);
    }
    for (it = labels.data; it != labels.data + labels.b; ++it) TexMgr_ApplyAlign(*it);
    ChoicePanel_UpdateCredits(this);
    PopupSprite_SetPos((Sprite *)frame.s, lbl_806D87D4, lbl_806D8850);
    PopupSprite_SetPos((Sprite *)cursor.s, lbl_806D87D4, lbl_806D8850);
    ((Sprite *)cursor.s)->rot = mode == 0 ? lbl_806D87C8 : lbl_806D8838;
    PopupSprite_SetPos((Sprite *)prompt0.s, lbl_806D8804, lbl_806D87E8);
    SpriteAnim_SetFlag((Sprite *)prompt0.s, 1);
    PopupSprite_SetPos((Sprite *)prompt1.s, lbl_806D87FC, lbl_806D8800);
    SpriteAnim_SetFlag((Sprite *)prompt1.s, 1);
    ChoicePanel_RefreshLayout(this);
}

extern "C" {
int ChoicePanel_Choose(ChoicePanel *o, int v, bool unused) {
    if (o->state == 0) return 0;
    o->mode = v;
    o->shownMode = -1;
    ChoicePanel_Update(o, 0, unused);
    return 1;
}
}

extern "C" {
void ChoicePanel_Close(ChoicePanel *o) {
    o->active = 1;
    ChoicePanel_Choose(o, o->mode, 1);
    ChoicePanel_StartConfirm(o);
}
}

extern "C" {
void ChoicePanel_StartConfirm(ChoicePanel *o) {
    int anim;
    if (o->mode == 0) {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].animC;
    } else {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim14;
    }
    Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 0)), anim, 1, 0);
    if (o->mode == 1) {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].animC;
    } else {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim14;
    }
    Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 1)), anim, 1, 0);
    ChoicePanel_RefreshLayout(o);
    o->state = 3;
}
}

extern "C" {
void ChoicePanel_TickConfirm(ChoicePanel *o) {
    if (o->active) {
        UiSE_Decide2();
        if (o->mode == 0) {
            Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 1)), g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim18, 1, 0);
            TexMgr_SetTexture(*PtrVec_At(&o->labels, 2), lbl_806D884C);
            TexMgr_SetTexture(*PtrVec_At(&o->labels, 3), lbl_806D884C);
        } else {
            Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 0)), g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim18, 1, 0);
            TexMgr_SetTexture(*PtrVec_At(&o->labels, 0), lbl_806D884C);
            TexMgr_SetTexture(*PtrVec_At(&o->labels, 1), lbl_806D884C);
        }
        SpriteAnim_Release((Sprite *)o->cursor.s);
        ChoicePanel_RefreshLayout(o);
        o->state = 4;
    }
}
}

extern "C" {
void ChoicePanel_TickHide(ChoicePanel *o) {
    int cnt = 0;
    void **it;
    for (it = o->sprites.data; it != o->sprites.data + o->sprites.b; ++it) {
        if (!SpriteAnim_IsPlaying2((Sprite *)(*it))) cnt++;
    }
    if (cnt == 2) {
        if (o->mode == 0) {
            Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 0)), g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim8, 1, 0);
        } else {
            Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 1)), g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim8, 1, 0);
        }
        ChoicePanel_RefreshLayout(o);
        o->fadeAlpha = 0x80;
        o->fadeFrame = 0;
        o->state = 5;
        o->showPrompts = 0;
        Sprite_SetupAnim((Sprite *)o->frame.s, 0x11, 1, 0);
    }
}
}

extern "C" {
void ChoicePanel_RefreshLayout(ChoicePanel *o) {
    PopupSprite_SetPos(POPUP_SPR(o, 0), o->ax, o->ay);
    PopupSprite_SetPos(POPUP_SPR(o, 1), o->bx, o->by);
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 0)), 0x23e7, 0x1ecd);
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x23e7, 0x1ecd);
    {
        PopupInfo *inf = PopupInfo_Get(o->idxA);
        Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 0)), 0x1cfb, inf->a4);
    }
    {
        PopupInfo *inf = PopupInfo_Get(o->idxB);
        Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x1cfb, inf->b14);
    }
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x1565, 0x1566);
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x1cf5, 0x1cf6);
    Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x1563, 0x1564);
    if ((signed char)g_backupData[0x20] == 2) {
        Sprite_SetAnimParam((Sprite *)(*PtrVec_At(&o->sprites, 0)), 0x1cfb, 0x1d01);
    }
    if (o->mode == 0) {
        PopupSprite_SetScale(POPUP_SPR(o, 0), 1.0f);
        PopupSprite_SetScale(POPUP_SPR(o, 1), 0.8f);
        PopupText_SetCol(POPUP_TXT(o, 0), 0xFFFFFFFF);
        PopupText_SetCol(POPUP_TXT(o, 1), 0xFFFFFFFF);
        PopupText_SetCol(POPUP_TXT(o, 2), 0xC3D7F5FF);
        PopupText_SetCol(POPUP_TXT(o, 3), 0xC3D7F5FF);
    } else {
        PopupSprite_SetScale(POPUP_SPR(o, 0), 0.8f);
        PopupSprite_SetScale(POPUP_SPR(o, 1), 1.0f);
        PopupText_SetCol(POPUP_TXT(o, 0), 0xC3D7F5FF);
        PopupText_SetCol(POPUP_TXT(o, 1), 0xC3D7F5FF);
        PopupText_SetCol(POPUP_TXT(o, 2), 0xFFFFFFFF);
        PopupText_SetCol(POPUP_TXT(o, 3), 0xFFFFFFFF);
    }
    ChoicePanel_PlaceTexts(o);
}
}

extern "C" {
void ChoicePanel_UpdateCredits(ChoicePanel *o) {
    if (o->state < 2 && o->creditOn == 1) {
        bool unavailable;
        int credits = CreditMgr_GetCreditCount(o->creditMgr);
        unavailable = credits <= 0 || CreditMgr_GetCoinsPerCredit(o->creditMgr) == -1;
        if (!unavailable && o->credits != credits) {
            o->credits = credits;
            if (!isJapanese()) {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                void **text = PtrVec_At(&o->labels, 0);
                TexMgr_SetTexture(*text, info->textA, CreditMgr_GetCreditCount(o->creditMgr));
                TexMgr_ApplyAlign(*PtrVec_At(&o->labels, 0));
            } else {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                void **text = PtrVec_At(&o->labels, 1);
                TexMgr_SetTexture(*text, info->textB, CreditMgr_GetCreditCount(o->creditMgr));
                TexMgr_ApplyAlign(*PtrVec_At(&o->labels, 1));
            }
        } else if (unavailable == 1) {
            o->creditOn = 0;
            o->idxA = o->nextIdx;
            o->nextIdx = 0;
            o->mode = 0;
            {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                TexMgr_SetTexture(*PtrVec_At(&o->labels, 0), info->textA);
            }
            {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                TexMgr_SetTexture(*PtrVec_At(&o->labels, 1), info->textB);
            }
            TexMgr_ApplyAlign(*PtrVec_At(&o->labels, 0));
            TexMgr_ApplyAlign(*PtrVec_At(&o->labels, 1));
            if (o->state == 0) {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 0)), g_titlePopupAnims[info->a].pad0, 1, 0);
            } else {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 0)), g_titlePopupAnims[info->a].pad4, 1, 0);
                SpriteAnim_SetFlag((Sprite *)(*PtrVec_At(&o->sprites, 0)), 1);
            }
            if (PopupInput_Peek()) {
                InputState *input = PopupInput_Get();
                input->enabled = 1;
                input->held = 0;
                input->edge = 0;
            }
            o->changed = 1;
            ChoicePanel_RefreshLayout(o);
        }
    }
}
}

extern "C" {
void ChoicePanel_PlaceTexts(ChoicePanel *o) {
    float offset = lbl_806D87C8;
    float scale = lbl_806D87DC;
    float pos[12];
    if (isJapanese()) {
        offset = lbl_806D87C4;
        scale = lbl_806D8848;
    }
    SpriteAnim_Sample((Sprite *)(*PtrVec_At(&o->sprites, 0)), 0x23e5, (SpriteAnimSample *)pos);
    TexMgr_SetPos(*PtrVec_At(&o->labels, 0), (12.0f + pos[0]) + offset, 12.0f + pos[1]);
    TexMgr_SetScale(*PtrVec_At(&o->labels, 0), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(*PtrVec_At(&o->labels, 0), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 0)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 0)->color = c;
    }
    SpriteAnim_Sample((Sprite *)(*PtrVec_At(&o->sprites, 0)), 0x1ecd, (SpriteAnimSample *)pos);
    TexMgr_SetPos(*PtrVec_At(&o->labels, 1), pos[0] + offset, pos[1]);
    TexMgr_SetScale(*PtrVec_At(&o->labels, 1), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(*PtrVec_At(&o->labels, 1), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 1)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 1)->color = c;
    }
    SpriteAnim_Sample((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x23e5, (SpriteAnimSample *)pos);
    TexMgr_SetPos(*PtrVec_At(&o->labels, 2), (12.0f + pos[0]) + offset, 12.0f + pos[1]);
    TexMgr_SetScale(*PtrVec_At(&o->labels, 2), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(*PtrVec_At(&o->labels, 2), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 2)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 2)->color = c;
    }
    SpriteAnim_Sample((Sprite *)(*PtrVec_At(&o->sprites, 1)), 0x1ecd, (SpriteAnimSample *)pos);
    TexMgr_SetPos(*PtrVec_At(&o->labels, 3), pos[0] + offset, pos[1]);
    TexMgr_SetScale(*PtrVec_At(&o->labels, 3), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(*PtrVec_At(&o->labels, 3), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 3)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 3)->color = c;
    }
}
}

extern "C" {
void ChoicePanel_Update(void *self, int step, bool confirm) {
    ChoicePanel *o = (ChoicePanel *)self;
    if (o->state == 0) {
        if (o->fadeFrame <= 10) {
            o->fadeAlpha = (int)(lbl_806D8834 * ((float)o->fadeFrame / lbl_806D880C));
            o->fadeFrame++;
        }
        int cnt = Popup_CountIdle(o);
        if (cnt == 2 && SpriteAnim_IsPlaying2((Sprite *)o->cursor.s) != 1) {
            Sprite_SetupAnim((Sprite *)o->cursor.s, 0x9c, 1, 0);
            SpriteAnim_SetFlag((Sprite *)o->cursor.s, 1);
            o->state = 1;
            if (PopupInput_Peek()) {
                InputState *input = PopupInput_Get();
                input->enabled = 1;
                input->held = 0;
                input->edge = 0;
            }
            o->showPrompts = 1;
            o->shownMode = -1;
        }
    } else if (o->state == 1) {
        if (!confirm) o->changed = 0;
        if (confirm == 1 && !o->changed) {
            o->state = 2;
            if (PopupInput_Peek()) {
                InputState *input = PopupInput_Get();
                input->enabled = 0;
                input->held = 0;
                input->edge = 0;
            }
        } else {
            int old = o->mode;
            o->mode = Clamp_Int(old + step, 0, 1);
            if (old != o->mode) UiSE_SelectChange();
        }
    } else if (o->state == 2) {
        ChoicePanel_StartConfirm(o);
    } else if (o->state == 3) {
        ChoicePanel_TickConfirm(o);
    } else if (o->state == 4) {
        ChoicePanel_TickHide(o);
    } else if (o->state == 5) {
        if (o->fadeFrame <= 15) {
            o->fadeAlpha = (int)(lbl_806D8834 * (lbl_806D87DC - (float)o->fadeFrame / lbl_806D87F0));
            o->fadeFrame++;
        }
        int cnt = Popup_CountIdle(o);
        if (cnt == 2) o->state = 6;
    }
    if (o->shownMode != o->mode && o->state < 3 && o->state > 0) {
        int anim;
        if (o->mode == 0) anim = g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].pad4;
        else anim = g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim14;
        Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 0)), anim, 1, 0);
        if (o->mode == 1) anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].pad4;
        else anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim14;
        Sprite_SetupAnim((Sprite *)(*PtrVec_At(&o->sprites, 1)), anim, 1, 0);
        SpriteAnim_SetFlag((Sprite *)(*PtrVec_At(&o->sprites, 0)), 1);
        SpriteAnim_SetFlag((Sprite *)(*PtrVec_At(&o->sprites, 1)), 1);
        ((Sprite *)o->cursor.s)->rot = o->mode == 0 ? lbl_806D87C8 : lbl_806D8838;
        ChoicePanel_RefreshLayout(o);
        o->shownMode = o->mode;
    }
    void **it;
    for (it = o->sprites.data; it != o->sprites.data + o->sprites.b; ++it) {
        Sprite_AdvanceAnim((Sprite *)(*it), lbl_806D8830);
    }
    Sprite_AdvanceAnim((Sprite *)o->frame.s, lbl_806D8830);
    Sprite_AdvanceAnim((Sprite *)o->cursor.s, lbl_806D8830);
    Sprite_AdvanceAnim((Sprite *)o->prompt0.s, lbl_806D8830);
    Sprite_AdvanceAnim((Sprite *)o->prompt1.s, lbl_806D8830);
    ChoicePanel_UpdateCredits(o);
    ChoicePanel_PlaceTexts(o);
}
}

extern "C" {
void ChoicePanel_Draw(ChoicePanel *o) {
    void **it;
    void *mgr;
    if (o->showFrame) {
        ResCtrl r;
        r.mode = 2;
        r.width = lbl_806D87CC;
        r.height = lbl_806D87D0;
        r.flag = 1;
        r.x = lbl_806D87D4;
        r.y = lbl_806D87D8;
        r.z = lbl_806D87DC;
        r.colors[0] = 0x80;
        r.colors[1] = 0x80;
        r.colors[2] = 0x80;
        r.colors[3] = 0x80;
        SpriteHandle_DrawOnce_r(&r, 4);
        SpriteAnim_Draw((Sprite *)o->frame.s);
        if (o->showPrompts) {
            ResCtrl_Clear(&r);
            r.resId = 0x1aea;
            r.flag = 1;
            r.x = lbl_806D87D4;
            r.y = lbl_806D87E0;
            r.z = lbl_806D87DC;
            SpriteHandle_DrawOnce_r(&r, 4);
            SpriteAnim_Draw((Sprite *)o->prompt0.s);
            ResCtrl_Clear(&r);
            r.resId = 0x1875;
            r.flag = 1;
            r.x = lbl_806D87E4;
            r.y = lbl_806D87E8;
            r.z = lbl_806D87DC;
            SpriteHandle_DrawOnce_r(&r, 4);
            SpriteAnim_Draw((Sprite *)o->prompt1.s);
            ResCtrl_Clear(&r);
            r.resId = 0x1874;
            r.flag = 1;
            r.x = lbl_806D87EC;
            r.y = lbl_806D87E8;
            r.z = lbl_806D87DC;
            SpriteHandle_DrawOnce_r(&r, 4);
        }
    }
    for (it = o->sprites.data; it != o->sprites.data + o->sprites.b; ++it) SpriteAnim_Draw((Sprite *)(*it));
    mgr = TextRenderer_GetInstance();
    {
        void **jt;
        for (jt = o->labels.data; jt != o->labels.data + o->labels.b; ++jt) TextRenderer_Draw(mgr, *jt, 5);
    }
    SpriteAnim_Draw((Sprite *)o->cursor.s);
}
}

void clCSPartsGetTitle::Finish() { delete this; }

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
