#ifndef GAME_RESULTSCENE_GETTITLE_PANEL_H
#define GAME_RESULTSCENE_GETTITLE_PANEL_H

/*
 * The functions of the title-result screen that the original kept in a
 * header: clCSPartsGetTitle::Finish and the whole ChoicePanel (included by
 * game/resultscene/resultscene_nm1.cpp after game/resultscene_shared.h).
 *
 * What shows it: the unit is compiled with -inline deferred and -sym on, and
 * its .text has these functions in a group of their own behind the .cpp's,
 * while their exception tables are generated right behind the function that
 * first names each (Finish through the class's table, ChoicePanel_Draw
 * behind clCSPartsGetTitle::Draw, ChoicePanel_Update and what it calls
 * behind clCSPartsGetTitle::Update, the constructor and destructor behind
 * the detail screen's). That is how inline functions of an included file
 * are generated. The other users of the panel (clFlowEntry, clMnCardT01,
 * the continue screens ...) come later in the link and call this copy.
 */

inline void clCSPartsGetTitle::Finish() { delete this; }

inline ChoicePanel::~ChoicePanel() {
    void **it;
    for (it = sprites.data; it != sprites.data + sprites.b; ++it) Sprite_Destroy((Sprite *)(*it), 1);
    for (it = labels.data; it != labels.data + labels.b; ++it) {
        if (*it) delete (char *)*it;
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

extern "C" inline void ChoicePanel_TickConfirm(ChoicePanel *o) {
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

extern "C" inline void ChoicePanel_TickHide(ChoicePanel *o) {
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

extern "C" inline void ChoicePanel_RefreshLayout(ChoicePanel *o) {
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

extern "C" inline void ChoicePanel_UpdateCredits(ChoicePanel *o) {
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

extern "C" inline void ChoicePanel_PlaceTexts(ChoicePanel *o) {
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

extern "C" inline void ChoicePanel_Update(void *self, int step, bool confirm) {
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
    for (it = o->sprites.data; it != o->sprites.data + o->sprites.b; ++it) SpriteAnim_Draw((Sprite *)(*it));
    mgr = TextRenderer_GetInstance();
    {
        void **jt;
        for (jt = o->labels.data; jt != o->labels.data + o->labels.b; ++jt) TextRenderer_Draw(mgr, *jt, 5);
    }
    SpriteAnim_Draw((Sprite *)o->cursor.s);
}

#endif /* GAME_RESULTSCENE_GETTITLE_PANEL_H */
