#ifndef GAME_CHOICEPANELINLINE_H
#define GAME_CHOICEPANELINLINE_H

/*
 * The yes/no panel's functions (the class is game/types/ChoicePanel.h). The
 * original kept them in a header that every user of the panel included:
 * each is generated behind its first user in the unit and none is expanded,
 * because their estimates are above the inline limit
 * (docs/thread_tips.md, "Why a header function is generated behind its user
 * and not expanded"). The linker keeps the copy of the first unit,
 * game/resultscene/resultscene_nm1.cpp.
 */

#ifndef GAME_RESULTSCENE_SHARED_H
/* What the bodies name, for the units that do not include
 * game/resultscene_shared.h (which declares the same things). */
#include "game/sprite/Sprite.h"
#include "game/resultscene_private.h"
#include "game/TexMgr.h"
#include "game/TextRenderer.h"
#include "game/types/PopupInfo.h"
#include "game/types/InputState.h"
#include "game/types/ResCtrl.h"
#include "game/types/SpriteHolder.h"
#include "game/types/ChoicePanel.h"
#include "game/types/BackupData.h"
#include "game/singleton.h"

extern "C" {
extern const PopupAnim g_titlePopupAnims[];
extern PopupInfo *g_popupInfoByLang[2];
extern InputState *g_pInputState;
extern BackupData g_backupData;
extern const char lbl_806D884C[4];
extern const float lbl_806D87C4, lbl_806D87C8, lbl_806D87CC, lbl_806D87D0, lbl_806D87D4, lbl_806D87D8;
extern const float lbl_806D87DC, lbl_806D87E0, lbl_806D87E4, lbl_806D87E8, lbl_806D87EC, lbl_806D87F0;
extern const float lbl_806D87F4, lbl_806D87FC, lbl_806D8800, lbl_806D8804, lbl_806D880C, lbl_806D8818;
extern const float lbl_806D881C, lbl_806D8830, lbl_806D8834, lbl_806D8838, lbl_806D8848, lbl_806D8850;
extern const float lbl_806D8854;
extern int isJapanese(void);
extern void **PtrVec_At(void *v, int i);
extern void UiSE_Decide2(void);
extern void UiSE_SelectChange(void);
extern int Clamp_Int(int v, int lo, int hi);
extern int CreditMgr_GetCreditCount(int slot);
extern int CreditMgr_GetCoinsPerCredit(int slot);
extern void ResCtrl_Clear(ResCtrl *r);
extern void SpriteHandle_DrawOnce_r(ResCtrl *r, int n);
void ChoicePanel_Update(ChoicePanel *o, int step, bool confirm);
void ChoicePanel_StartConfirm(ChoicePanel *o);
int ChoicePanel_Choose(ChoicePanel *o, int v, bool unused);
void ChoicePanel_Close(ChoicePanel *o);
void ChoicePanel_Draw(ChoicePanel *o);
void ChoicePanel_RefreshLayout(ChoicePanel *o);
void ChoicePanel_TickHide(ChoicePanel *o);
void ChoicePanel_TickConfirm(ChoicePanel *o);
void ChoicePanel_PlaceTexts(ChoicePanel *o);
void ChoicePanel_UpdateCredits(ChoicePanel *o);

}
inline SpriteHolder::~SpriteHolder() throw() {
    Sprite_Destroy((Sprite *)s, 1);
}
extern "C" {
static inline PopupInfo *PopupInfo_Get(int k) {
    return &g_popupInfoByLang[isJapanese()][k];
}
static inline void PopupSprite_SetPos(Sprite *s, float x, float y) {
    s->x = x;
    s->y = y;
}
static inline void PopupSprite_SetScale(Sprite *s, float k) {
    s->scaleX = k;
    s->scaleY = k;
}
static inline void PopupText_SetCol(TextManager *t, unsigned int c) {
    t->color = c;
}
#define POPUP_SPR(o, i) ((Sprite *)*PtrVec_At(&(o)->sprites, (i)))
#define POPUP_TXT(o, i) ((TextManager *)*PtrVec_At(&(o)->labels, (i)))
static inline InputState *PopupInput_Get() {
    return SINGLETON_INSTANCE(g_pInputState);
}
static inline InputState *PopupInput_Peek() {
    return SINGLETON_INSTANCE(g_pInputState);
}
static inline int Popup_CountIdle(ChoicePanel *o) {
    int cnt = 0;
    void **it;
    for (it = (void **)o->sprites.begin(); it != (void **)o->sprites.end(); ++it) {
        if (!SpriteAnim_IsPlaying2((struct Sprite *)*it)) cnt++;
    }
    return cnt;
}
}
#endif

/* Move both buttons, their labels and the cursor. */
inline void ChoicePanel::SetRect(float x0, float y0, float x1, float y1) {
    ax = x0;
    ay = y0;
    bx = x1;
    by = y1;
    PopupSprite_SetPos(sprites.at(0), ax, ay);
    PopupSprite_SetPos(sprites.at(1), bx, by);
    TexMgr_SetPos(labels.at(0), ax + offs[0][0], ay + offs[0][1]);
    TexMgr_SetPos(labels.at(1), ax + offs[1][0], ay + offs[1][1]);
    TexMgr_SetPos(labels.at(2), bx + offs[2][0], by + offs[2][1]);
    TexMgr_SetPos(labels.at(3), bx + offs[3][0], by + offs[3][1]);
    PopupSprite_SetPos((Sprite *)cursor.s, 0.5f * (bx - ax) + ax, 0.5f * (by - ay) + ay);
}

inline ChoicePanel::~ChoicePanel() {
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) Sprite_Destroy(*it, 1);
    for (std::vector<TextManager *>::iterator jt = labels.begin(); jt != labels.end(); ++jt) {
        delete *jt;
    }
}

inline ChoicePanel::ChoicePanel(int initialMode, int enabled, int index)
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
        if (!g_backupData.coin) idx = 2;
        idxA = idx;
        switch (nextIdx) {
        case 4: creditMgr = 2; break;
        case 5: creditMgr = 3; break;
        case 7: creditMgr = 1; break;
        case 8: creditMgr = 1; break;
        }
    }
    void **it;
    for (it = (void **)sprites.begin(); it != (void **)sprites.end(); ++it) *it = 0;
    for (it = (void **)labels.begin(); it != (void **)labels.end(); ++it) *it = 0;
    sprites.at(0) = new Sprite(
        mode == 0 ? g_titlePopupAnims[PopupInfo_Get(idxA)->a].pad0 : g_titlePopupAnims[PopupInfo_Get(idxA)->a].anim10,
        1, 0);
    sprites.at(1) = new Sprite(
        mode == 1 ? g_titlePopupAnims[PopupInfo_Get(idxB)->b].pad0 : g_titlePopupAnims[PopupInfo_Get(idxB)->b].anim10,
        1, 0);
    Sprite_SetAnimParam(sprites.at(0), 0x23e7, 0x1ecd);
    Sprite_SetAnimParam(sprites.at(1), 0x23e7, 0x1ecd);
    for (it = (void **)labels.begin(); it != (void **)labels.end(); ++it) {
        *it = new TextManager;
        TexMgr_SetTexture((TextManager *)*it, lbl_806D884C);
        ((TextManager *)*it)->font = 1;
        TexMgr_SetAlign((TextManager *)*it, 1);
        ((TextManager *)*it)->advance = lbl_806D8854;
    }
    {
        PopupInfo *info = PopupInfo_Get(idxA);
        TexMgr_SetTexture(labels.at(0), info->textA);
    }
    {
        PopupInfo *info = PopupInfo_Get(idxA);
        TexMgr_SetTexture(labels.at(1), info->textB);
    }
    {
        PopupInfo *info = PopupInfo_Get(idxB);
        TexMgr_SetTexture(labels.at(2), info->textC);
    }
    {
        PopupInfo *info = PopupInfo_Get(idxB);
        TexMgr_SetTexture(labels.at(3), info->textD);
    }
    for (it = (void **)labels.begin(); it != (void **)labels.end(); ++it) TexMgr_ApplyAlign((TextManager *)*it);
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

extern "C" inline int ChoicePanel_Choose(ChoicePanel *o, int v, bool unused) {
    if (o->state == 0) return 0;
    o->mode = v;
    o->shownMode = -1;
    ChoicePanel_Update(o, 0, unused);
    return 1;
}

extern "C" inline void ChoicePanel_Close(ChoicePanel *o) {
    o->active = 1;
    ChoicePanel_Choose(o, o->mode, 1);
    ChoicePanel_StartConfirm(o);
}

extern "C" inline void ChoicePanel_StartConfirm(ChoicePanel *o) {
    int anim;
    if (o->mode == 0) {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].animC;
    } else {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim14;
    }
    Sprite_SetupAnim(o->sprites.at(0), anim, 1, 0);
    if (o->mode == 1) {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].animC;
    } else {
        anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim14;
    }
    Sprite_SetupAnim(o->sprites.at(1), anim, 1, 0);
    ChoicePanel_RefreshLayout(o);
    o->state = 3;
}

extern "C" inline void ChoicePanel_TickConfirm(ChoicePanel *o) {
    if (o->active) {
        UiSE_Decide2();
        if (o->mode == 0) {
            Sprite_SetupAnim(o->sprites.at(1), g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim18, 1, 0);
            TexMgr_SetTexture(o->labels.at(2), lbl_806D884C);
            TexMgr_SetTexture(o->labels.at(3), lbl_806D884C);
        } else {
            Sprite_SetupAnim(o->sprites.at(0), g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim18, 1, 0);
            TexMgr_SetTexture(o->labels.at(0), lbl_806D884C);
            TexMgr_SetTexture(o->labels.at(1), lbl_806D884C);
        }
        SpriteAnim_Release((Sprite *)o->cursor.s);
        ChoicePanel_RefreshLayout(o);
        o->state = 4;
    }
}

extern "C" inline void ChoicePanel_TickHide(ChoicePanel *o) {
    int cnt = 0;
    void **it;
    for (it = (void **)o->sprites.begin(); it != (void **)o->sprites.end(); ++it) {
        if (!SpriteAnim_IsPlaying2((Sprite *)(*it))) cnt++;
    }
    if (cnt == 2) {
        if (o->mode == 0) {
            Sprite_SetupAnim(o->sprites.at(0), g_titlePopupAnims[PopupInfo_Get(o->idxA)->a].anim8, 1, 0);
        } else {
            Sprite_SetupAnim(o->sprites.at(1), g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim8, 1, 0);
        }
        ChoicePanel_RefreshLayout(o);
        o->fadeAlpha = 0x80;
        o->fadeFrame = 0;
        o->state = 5;
        o->showPrompts = 0;
        Sprite_SetupAnim((Sprite *)o->frame.s, 0x11, 1, 0);
    }
}

extern "C" inline void ChoicePanel_RefreshLayout(ChoicePanel *o) {
    PopupSprite_SetPos(POPUP_SPR(o, 0), o->ax, o->ay);
    PopupSprite_SetPos(POPUP_SPR(o, 1), o->bx, o->by);
    Sprite_SetAnimParam(o->sprites.at(0), 0x23e7, 0x1ecd);
    Sprite_SetAnimParam(o->sprites.at(1), 0x23e7, 0x1ecd);
    {
        PopupInfo *inf = PopupInfo_Get(o->idxA);
        Sprite_SetAnimParam(o->sprites.at(0), 0x1cfb, inf->a4);
    }
    {
        PopupInfo *inf = PopupInfo_Get(o->idxB);
        Sprite_SetAnimParam(o->sprites.at(1), 0x1cfb, inf->b14);
    }
    Sprite_SetAnimParam(o->sprites.at(1), 0x1565, 0x1566);
    Sprite_SetAnimParam(o->sprites.at(1), 0x1cf5, 0x1cf6);
    Sprite_SetAnimParam(o->sprites.at(1), 0x1563, 0x1564);
    if (g_backupData.region == 2) {
        Sprite_SetAnimParam(o->sprites.at(0), 0x1cfb, 0x1d01);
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

extern "C" inline void ChoicePanel_UpdateCredits(ChoicePanel *o) {
    if (o->state < 2 && o->creditOn == 1) {
        bool unavailable;
        int credits = CreditMgr_GetCreditCount(o->creditMgr);
        unavailable = credits <= 0 || CreditMgr_GetCoinsPerCredit(o->creditMgr) == -1;
        if (!unavailable && o->credits != credits) {
            o->credits = credits;
            if (!isJapanese()) {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                void **text = (void **)&o->labels.at(0);
                TexMgr_SetTexture((TextManager *)*text, info->textA, CreditMgr_GetCreditCount(o->creditMgr));
                TexMgr_ApplyAlign(o->labels.at(0));
            } else {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                void **text = (void **)&o->labels.at(1);
                TexMgr_SetTexture((TextManager *)*text, info->textB, CreditMgr_GetCreditCount(o->creditMgr));
                TexMgr_ApplyAlign(o->labels.at(1));
            }
        } else if (unavailable == 1) {
            o->creditOn = 0;
            o->idxA = o->nextIdx;
            o->nextIdx = 0;
            o->mode = 0;
            {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                TexMgr_SetTexture(o->labels.at(0), info->textA);
            }
            {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                TexMgr_SetTexture(o->labels.at(1), info->textB);
            }
            TexMgr_ApplyAlign(o->labels.at(0));
            TexMgr_ApplyAlign(o->labels.at(1));
            if (o->state == 0) {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                Sprite_SetupAnim(o->sprites.at(0), g_titlePopupAnims[info->a].pad0, 1, 0);
            } else {
                PopupInfo *info = PopupInfo_Get(o->idxA);
                Sprite_SetupAnim(o->sprites.at(0), g_titlePopupAnims[info->a].pad4, 1, 0);
                SpriteAnim_SetFlag(o->sprites.at(0), 1);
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

extern "C" inline void ChoicePanel_PlaceTexts(ChoicePanel *o) {
    float offset = lbl_806D87C8;
    float scale = lbl_806D87DC;
    float pos[12];
    if (isJapanese()) {
        offset = lbl_806D87C4;
        scale = lbl_806D8848;
    }
    SpriteAnim_Sample(o->sprites.at(0), 0x23e5, (SpriteAnimSample *)pos);
    TexMgr_SetPos(o->labels.at(0), (12.0f + pos[0]) + offset, 12.0f + pos[1]);
    TexMgr_SetScale(o->labels.at(0), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(o->labels.at(0), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 0)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 0)->color = c;
    }
    SpriteAnim_Sample(o->sprites.at(0), 0x1ecd, (SpriteAnimSample *)pos);
    TexMgr_SetPos(o->labels.at(1), pos[0] + offset, pos[1]);
    TexMgr_SetScale(o->labels.at(1), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(o->labels.at(1), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 1)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 1)->color = c;
    }
    SpriteAnim_Sample(o->sprites.at(1), 0x23e5, (SpriteAnimSample *)pos);
    TexMgr_SetPos(o->labels.at(2), (12.0f + pos[0]) + offset, 12.0f + pos[1]);
    TexMgr_SetScale(o->labels.at(2), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(o->labels.at(2), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 2)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 2)->color = c;
    }
    SpriteAnim_Sample(o->sprites.at(1), 0x1ecd, (SpriteAnimSample *)pos);
    TexMgr_SetPos(o->labels.at(3), pos[0] + offset, pos[1]);
    TexMgr_SetScale(o->labels.at(3), pos[2] * scale, pos[3] * scale);
    TexMgr_SetAngle(o->labels.at(3), pos[4]);
    {
        unsigned int c = POPUP_TXT(o, 3)->color;
        c = __rlwimi(c, (int)(lbl_806D87F4 * pos[8]), 0, 24, 31);
        POPUP_TXT(o, 3)->color = c;
    }
}

extern "C" inline void ChoicePanel_Update(ChoicePanel *o, int step, bool confirm) {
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
        Sprite_SetupAnim(o->sprites.at(0), anim, 1, 0);
        if (o->mode == 1) anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].pad4;
        else anim = g_titlePopupAnims[PopupInfo_Get(o->idxB)->b].anim14;
        Sprite_SetupAnim(o->sprites.at(1), anim, 1, 0);
        SpriteAnim_SetFlag(o->sprites.at(0), 1);
        SpriteAnim_SetFlag(o->sprites.at(1), 1);
        ((Sprite *)o->cursor.s)->rot = o->mode == 0 ? lbl_806D87C8 : lbl_806D8838;
        ChoicePanel_RefreshLayout(o);
        o->shownMode = o->mode;
    }
    void **it;
    for (it = (void **)o->sprites.begin(); it != (void **)o->sprites.end(); ++it) {
        Sprite_AdvanceAnim((Sprite *)(*it), lbl_806D8830);
    }
    Sprite_AdvanceAnim((Sprite *)o->frame.s, lbl_806D8830);
    Sprite_AdvanceAnim((Sprite *)o->cursor.s, lbl_806D8830);
    Sprite_AdvanceAnim((Sprite *)o->prompt0.s, lbl_806D8830);
    Sprite_AdvanceAnim((Sprite *)o->prompt1.s, lbl_806D8830);
    ChoicePanel_UpdateCredits(o);
    ChoicePanel_PlaceTexts(o);
}

extern "C" inline void ChoicePanel_Draw(ChoicePanel *o) {
    void **it;
    void *mgr;
    if (o->showFrame) {
        ResCtrl r;
        r.mode = 2;
        r.SetSize(lbl_806D87CC, lbl_806D87D0);
        r.Show(lbl_806D87D4, lbl_806D87D8, lbl_806D87DC);
        r.SetColor(0x80);
        SpriteHandle_DrawOnce_r(&r, 4);
        SpriteAnim_Draw((Sprite *)o->frame.s);
        if (o->showPrompts) {
            ResCtrl_Clear(&r);
            r.resId = 0x1aea;
            r.Show(lbl_806D87D4, lbl_806D87E0, lbl_806D87DC);
            SpriteHandle_DrawOnce_r(&r, 4);
            SpriteAnim_Draw((Sprite *)o->prompt0.s);
            ResCtrl_Clear(&r);
            r.resId = 0x1875;
            r.Show(lbl_806D87E4, lbl_806D87E8, lbl_806D87DC);
            SpriteHandle_DrawOnce_r(&r, 4);
            SpriteAnim_Draw((Sprite *)o->prompt1.s);
            ResCtrl_Clear(&r);
            r.resId = 0x1874;
            r.Show(lbl_806D87EC, lbl_806D87E8, lbl_806D87DC);
            SpriteHandle_DrawOnce_r(&r, 4);
        }
    }
    for (it = (void **)o->sprites.begin(); it != (void **)o->sprites.end(); ++it) SpriteAnim_Draw((Sprite *)(*it));
    mgr = TextRenderer_GetInstance();
    {
        void **jt;
        for (jt = (void **)o->labels.begin(); jt != (void **)o->labels.end(); ++jt) TextRenderer_Draw(mgr, (TextManager *)*jt, 5);
    }
    SpriteAnim_Draw((Sprite *)o->cursor.s);
}

#endif /* GAME_CHOICEPANELINLINE_H */
