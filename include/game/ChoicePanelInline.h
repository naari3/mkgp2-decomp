#ifndef GAME_CHOICEPANELINLINE_H
#define GAME_CHOICEPANELINLINE_H

/* The yes/no panel of the card, continue and result screens. Its functions
 * are inline in the original, in a header every user of the panel included:
 * this header (the class is game/types/ChoicePanel.h). Each
 * unit generates its own copies behind their first user and the linker keeps
 * those of game/resultscene/resultscene_nm1.cpp.
 *
 * The units that own a panel include the bodies: resultscene_nm1,
 * clCSSceneAccoladeTA, clFlowCard, clCSSceneNextRaceBT,  clRsContinueTaskBT,
 *  clRsContinueTask, clFlowEntry, clFlowEntryBT, clMnCardT01, CardCreditFlow.
 * What a unit needs:
 *   - game/ChoicePanelClass.h as its first include (the class with its
 *     std::vector lists and TextManager's inline destructor), then
 *     game/ChoicePanelInline.h behind its own headers;
 *   - the TexMgr_* setters declared with TextManager * (types/TextManager.h,
 *     game/TextRenderer_Draw.h);
 *   - the MSL headers (MslObject in configure.py);
 *   - the confirm flag of ChoicePanel::Update passed as a bool
 *     (clMenuInput::Decided()).
 */

#include "game/GameIds.h"
#include "game/SpriteAnimIds.h"
#include "game/DegToRad.h"
#include "game/UISeHelpers.h"

/*
 * The yes/no panel's functions (the class is game/types/ChoicePanel.h). The
 * original kept them in a header that every user of the panel included:
 * each is generated behind its first user in the unit and none is expanded,
 * because their estimates are above the inline limit
 * (docs/thread_tips.md, "Why a header function is generated behind its user
 * and not expanded"). The linker keeps the copy of the first unit,
 * game/resultscene/resultscene_nm1.cpp.
 */

#include "game/Clamp.h"
#include "game/types/SpriteAnimSample.h"
#ifndef GAME_RESULTSCENE_SHARED_H
/* What the bodies name, for the units that do not include
 * game/resultscene_shared.h (which declares the same things). */
#include "game/sprite/Sprite.h"
#include "game/resultscene_private.h"
#include "game/types/TextManager.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/PopupInfo.h"
#include "game/types/clMenuInput.h"
#include "game/types/ResCtrl.h"
#include "game/types/ChoicePanel.h"
#include "game/types/BackupData.h"

#include "game/types/teSingleton.h"
#include "game/BootDispatcher.h"
#include "game/CreditMgr.h"
#include "game/PopupInline.h"

extern "C" {
extern const PopupAnim g_titlePopupAnims[];
}
#endif

/* Move both buttons, their labels and the cursor. */
inline void ChoicePanel::SetRect(float x0, float y0, float x1, float y1) {
    ax = x0;
    ay = y0;
    bx = x1;
    by = y1;
    sprites.at(0)->SetPos(ax, ay);
    sprites.at(1)->SetPos(bx, by);

    TextManager *label = labels.at(0);
    float x = ax + offs[0][0];
    float y = ay + offs[0][1];
    label->SetPos(x, y);
    label = labels.at(1);
    x = ax + offs[1][0];
    y = ay + offs[1][1];
    label->SetPos(x, y);
    label = labels.at(2);
    x = bx + offs[2][0];
    y = by + offs[2][1];
    label->SetPos(x, y);
    label = labels.at(3);
    x = bx + offs[3][0];
    y = by + offs[3][1];
    label->SetPos(x, y);

    cursor->SetPos(0.5f * (bx - ax) + ax, 0.5f * (by - ay) + ay);
}

inline ChoicePanel::~ChoicePanel() {
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) delete *it;
    for (std::vector<TextManager *>::iterator jt = labels.begin(); jt != labels.end(); ++jt) {
        delete *jt;
    }
}

inline ChoicePanel::ChoicePanel(int initialMode, int enabled, int index)
    : active(enabled), sprites(2), state(STATE_OPENING), shownMode(2), mode(initialMode),
      ax(213.0f), ay(250.0f), bx(426.0f), by(250.0f),
      idxA(index), idxB(index), credits(-1), creditOn(0), showFrame(0), showPrompts(0),
      nextIdx(0), fadeAlpha(0), fadeFrame(0), creditMgr(-1), changed(1), labels(4),
      frame(new Sprite(SPR_ANI_BLUE_PLATE02_START)),
      cursor(new Sprite(SPR_ANI_SP_CURSOL_START)),
      prompt0(new Sprite(SPR_ANI_HANDLE_ROT)),
      prompt1(new Sprite(SPR_ANI_PEDAL_A)) {
    if (idxA == 4 || idxA == 5 || idxA == 7 || idxA == 8) {
        creditOn = 1;
        nextIdx = idxA;
        int idx = 3;
        if (!g_backupData.options.coin) idx = 2;
        idxA = idx;
        switch (nextIdx) {
        case 4: creditMgr = 2; break;
        case 5: creditMgr = 3; break;
        case 7: creditMgr = 1; break;
        case 8: creditMgr = 1; break;
        }
    }
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) *it = 0;
    for (std::vector<TextManager *>::iterator it = labels.begin(); it != labels.end(); ++it) *it = 0;
    sprites.at(0) = new Sprite(
        mode == 0 ? g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].chosenIn : g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].otherIn);
    sprites.at(1) = new Sprite(
        mode == 1 ? g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].chosenIn : g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].otherIn);
    sprites.at(0)->SetAnimParam(RES_SYSFONT_24_DIGIT_0, RES_BLANK);
    sprites.at(1)->SetAnimParam(RES_SYSFONT_24_DIGIT_0, RES_BLANK);
    for (std::vector<TextManager *>::iterator it = labels.begin(); it != labels.end(); ++it) {
        *it = new TextManager;
        (*it)->SetText("");
        (*it)->font = 1;
        (*it)->SetAlign(1);
        (*it)->advance = -3.0f;
    }
    labels.at(0)->SetText(PopupInfo_Get(idxA)->textA);
    labels.at(1)->SetText(PopupInfo_Get(idxA)->textB);
    labels.at(2)->SetText(PopupInfo_Get(idxB)->textC);
    labels.at(3)->SetText(PopupInfo_Get(idxB)->textD);
    for (std::vector<TextManager *>::iterator it = labels.begin(); it != labels.end(); ++it) (*it)->ApplyAlign();
    UpdateCredits();
    frame->SetPos(320.0f, 250.0f);
    cursor->SetPos(320.0f, 250.0f);
    cursor->rot = mode == 0 ? 0.0f : DEG_TO_RAD(180.0f);
    prompt0->SetPos(193.0f, 450.0f);
    prompt0->SetLoop(1);
    prompt1->SetPos(346.0f, 454.0f);
    prompt1->SetLoop(1);
    RefreshLayout();
}

inline int ChoicePanel::Choose(int newMode, bool unused) {
    if (state == STATE_OPENING) return 0;
    mode = newMode;
    shownMode = -1;
    Update(0, unused);
    return 1;
}

inline void ChoicePanel::Close() {
    active = 1;
    Choose(mode, 1);
    StartConfirm();
}

inline void ChoicePanel::StartConfirm() {
    int anim;
    if (mode == 0) {
        anim = g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].chosenDecide;
    } else {
        anim = g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].otherLoop;
    }
    sprites.at(0)->SetupAnim(anim);
    if (mode == 1) {
        anim = g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].chosenDecide;
    } else {
        anim = g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].otherLoop;
    }
    sprites.at(1)->SetupAnim(anim);
    RefreshLayout();
    state = STATE_CONFIRM;
}

inline void ChoicePanel::TickConfirm() {
    if (active) {
        UiSE_Decide2();
        if (mode == 0) {
            sprites.at(1)->SetupAnim(g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].otherOut);
            labels.at(2)->SetText("");
            labels.at(3)->SetText("");
        } else {
            sprites.at(0)->SetupAnim(g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].otherOut);
            labels.at(0)->SetText("");
            labels.at(1)->SetText("");
        }
        cursor->Release();
        RefreshLayout();
        state = STATE_HIDING;
    }
}

inline int ChoicePanel::CountIdle() {
    int cnt = 0;
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) {
        if (!(*it)->IsRunning()) cnt++;
    }
    return cnt;
}

inline void ChoicePanel::TickHide() {
    int cnt = 0;
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) {
        if (!(*it)->IsRunning()) cnt++;
    }
    if (cnt == 2) {
        if (mode == 0) {
            sprites.at(0)->SetupAnim(g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].chosenOut);
        } else {
            sprites.at(1)->SetupAnim(g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].chosenOut);
        }
        RefreshLayout();
        fadeAlpha = 0x80;
        fadeFrame = 0;
        state = STATE_FADING_OUT;
        showPrompts = 0;
        frame->SetupAnim(SPR_ANI_BLUE_PLATE02_END);
    }
}

inline void ChoicePanel::RefreshLayout() {
    sprites.at(0)->SetPos(ax, ay);
    sprites.at(1)->SetPos(bx, by);
    sprites.at(0)->SetAnimParam(RES_SYSFONT_24_DIGIT_0, RES_BLANK);
    sprites.at(1)->SetAnimParam(RES_SYSFONT_24_DIGIT_0, RES_BLANK);
    sprites.at(0)->SetAnimParam(RES_CARD_IMG_SHOW_CARD, PopupInfo_Get(idxA)->pictureA);
    sprites.at(1)->SetAnimParam(RES_CARD_IMG_SHOW_CARD, PopupInfo_Get(idxB)->pictureB);
    /* The second option is the "no", in blue. */
    sprites.at(1)->SetAnimParam(RES_POPUP_YES, RES_POPUP_NO);
    sprites.at(1)->SetAnimParam(RES_POPUP_FRAME_ORANGE, RES_POPUP_FRAME_BLUE);
    sprites.at(1)->SetAnimParam(RES_POPUP_FRAME_TALL_ORANGE, RES_POPUP_FRAME_TALL_BLUE);
    if (g_backupData.options.region == REGION_ENG) {
        sprites.at(0)->SetAnimParam(RES_CARD_IMG_SHOW_CARD, RES_CARD_IMG_MARIO_KART);
    }
    if (mode == 0) {
        sprites.at(0)->SetScale(1.0f);
        sprites.at(1)->SetScale(0.8f);
        labels.at(0)->color = 0xFFFFFFFF;
        labels.at(1)->color = 0xFFFFFFFF;
        labels.at(2)->color = 0xC3D7F5FF;
        labels.at(3)->color = 0xC3D7F5FF;
    } else {
        sprites.at(0)->SetScale(0.8f);
        sprites.at(1)->SetScale(1.0f);
        labels.at(0)->color = 0xC3D7F5FF;
        labels.at(1)->color = 0xC3D7F5FF;
        labels.at(2)->color = 0xFFFFFFFF;
        labels.at(3)->color = 0xFFFFFFFF;
    }
    PlaceTexts();
}

inline void ChoicePanel::UpdateCredits() {
    if (state < STATE_START_CONFIRM && creditOn == 1) {
        int needed = CreditMgr_GetCoinsNeeded(creditMgr);
        bool unavailable = needed <= 0 || CreditMgr_GetCoinsPerStart(creditMgr) == -1;
        if (!unavailable && credits != needed) {
            credits = needed;
            if (!isEnglishVersion()) {
                labels.at(0)->SetText(PopupInfo_Get(idxA)->textA, CreditMgr_GetCoinsNeeded(creditMgr));
                labels.at(0)->ApplyAlign();
            } else {
                labels.at(1)->SetText(PopupInfo_Get(idxA)->textB, CreditMgr_GetCoinsNeeded(creditMgr));
                labels.at(1)->ApplyAlign();
            }
        } else if (unavailable == 1) {
            creditOn = 0;
            idxA = nextIdx;
            nextIdx = 0;
            mode = 0;
            labels.at(0)->SetText(PopupInfo_Get(idxA)->textA);
            labels.at(1)->SetText(PopupInfo_Get(idxA)->textB);
            labels.at(0)->ApplyAlign();
            labels.at(1)->ApplyAlign();
            if (state == STATE_OPENING) {
                sprites.at(0)->SetupAnim(g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].chosenIn);
            } else {
                sprites.at(0)->SetupAnim(g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].chosenLoop);
                sprites.at(0)->SetLoop(1);
            }
            if (teSingleton<clMenuInput>::GetInstance()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
            changed = 1;
            RefreshLayout();
        }
    }
}

inline void ChoicePanel::PlaceTexts() {
    float offset = 0.0f;
    float scale = 1.0f;
    SpriteAnimSample joint;
    if (isEnglishVersion()) {
        offset = 12.0f;
        scale = 0.8f;
    }
    sprites.at(0)->Sample(0x23e5, &joint);
    labels.at(0)->SetPos((12.0f + joint.x) + offset, 12.0f + joint.y);
    labels.at(0)->SetScale(joint.scaleX * scale, joint.scaleY * scale);
    labels.at(0)->SetAngle(joint.rotation);
    unsigned int c = labels.at(0)->color;
    c = ((int)(255.0f * joint.alpha) & 0xFF) | (c & 0xFFFFFF00);
    labels.at(0)->color = c;
    sprites.at(0)->Sample(RES_BLANK, &joint);
    labels.at(1)->SetPos(joint.x + offset, joint.y);
    labels.at(1)->SetScale(joint.scaleX * scale, joint.scaleY * scale);
    labels.at(1)->SetAngle(joint.rotation);
    {
        unsigned int c = labels.at(1)->color;
        c = ((int)(255.0f * joint.alpha) & 0xFF) | (c & 0xFFFFFF00);
        labels.at(1)->color = c;
    }
    sprites.at(1)->Sample(0x23e5, &joint);
    labels.at(2)->SetPos((12.0f + joint.x) + offset, 12.0f + joint.y);
    labels.at(2)->SetScale(joint.scaleX * scale, joint.scaleY * scale);
    labels.at(2)->SetAngle(joint.rotation);
    {
        unsigned int c = labels.at(2)->color;
        c = ((int)(255.0f * joint.alpha) & 0xFF) | (c & 0xFFFFFF00);
        labels.at(2)->color = c;
    }
    sprites.at(1)->Sample(RES_BLANK, &joint);
    labels.at(3)->SetPos(joint.x + offset, joint.y);
    labels.at(3)->SetScale(joint.scaleX * scale, joint.scaleY * scale);
    labels.at(3)->SetAngle(joint.rotation);
    {
        unsigned int c = labels.at(3)->color;
        c = ((int)(255.0f * joint.alpha) & 0xFF) | (c & 0xFFFFFF00);
        labels.at(3)->color = c;
    }
}

inline void ChoicePanel::Update(int step, bool confirm) {
    if (state == STATE_OPENING) {
        if (fadeFrame <= 10) {
            fadeAlpha = (int)(128.0f * ((float)fadeFrame / 10.0f));
            fadeFrame++;
        }
        if (CountIdle() == 2 && cursor->IsRunning() != 1) {
            cursor->SetupAnim(SPR_ANI_SP_CURSOL_LOOP);
            cursor->SetLoop(1);
            state = STATE_CHOOSING;
            if (teSingleton<clMenuInput>::GetInstance()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
            showPrompts = 1;
            shownMode = -1;
        }
    } else if (state == STATE_CHOOSING) {
        if (!confirm) changed = 0;
        if (confirm == 1 && !changed) {
            state = STATE_START_CONFIRM;
            if (teSingleton<clMenuInput>::GetInstance()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
            }
        } else {
            int old = mode;
            mode = Clamp<int>(old + step, 0, 1);
            if (old != mode) UiSE_SelectChange();
        }
    } else if (state == STATE_START_CONFIRM) {
        StartConfirm();
    } else if (state == STATE_CONFIRM) {
        TickConfirm();
    } else if (state == STATE_HIDING) {
        TickHide();
    } else if (state == STATE_FADING_OUT) {
        if (fadeFrame <= 15) {
            fadeAlpha = (int)(128.0f * (1.0f - (float)fadeFrame / 15.0f));
            fadeFrame++;
        }
        if (CountIdle() == 2) state = STATE_CLOSED;
    }
    if (shownMode != mode && state < STATE_CONFIRM && state > STATE_OPENING) {
        int anim = mode == 0 ? g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].chosenLoop : g_titlePopupAnims[PopupInfo_Get(idxA)->linesA].otherLoop;
        sprites.at(0)->SetupAnim(anim);
        anim = mode == 1 ? g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].chosenLoop : g_titlePopupAnims[PopupInfo_Get(idxB)->linesB].otherLoop;
        sprites.at(1)->SetupAnim(anim);
        sprites.at(0)->SetLoop(1);
        sprites.at(1)->SetLoop(1);
        cursor->rot = mode == 0 ? 0.0f : DEG_TO_RAD(180.0f);
        RefreshLayout();
        shownMode = mode;
    }
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) {
        (*it)->AdvanceAnim(0.0165f);
    }
    frame->AdvanceAnim(0.0165f);
    cursor->AdvanceAnim(0.0165f);
    prompt0->AdvanceAnim(0.0165f);
    prompt1->AdvanceAnim(0.0165f);
    UpdateCredits();
    PlaceTexts();
}

/* Draw the control once on a layer . */
inline void ResCtrl::Draw(int layer) { DrawOnce(layer); }
inline void ChoicePanel::Draw() {
    if (showFrame) {
        ResCtrl r;
        r.mode = RESCTRL_TEV_COLOR;
        r.SetSize(640.0f, 480.0f);
        r.Show(320.0f, 240.0f);
        r.SetColor(0x80);
        r.Draw(4);
        frame->Draw();
        if (showPrompts) {
            r.Clear();
            r.resId = RES_SOLO_PLAY_QUESTION;
            r.Show(320.0f, 130.0f);
            r.Draw(4);
            prompt0->Draw();
            r.Clear();
            r.resId = RES_JOU_CAPTION_SELECT;
            r.Show(244.0f, 450.0f);
            r.Draw(4);
            prompt1->Draw();
            r.Clear();
            r.resId = RES_JOU_CAPTION_OK;
            r.Show(400.0f, 450.0f);
            r.Draw(4);
        }
    }
    for (std::vector<Sprite *>::iterator it = sprites.begin(); it != sprites.end(); ++it) (*it)->Draw();
    TextRenderer *mgr = TextRenderer::GetInstance();
    for (std::vector<TextManager *>::iterator jt = labels.begin(); jt != labels.end(); ++jt) mgr->Draw(*jt, 5);
    cursor->Draw();
}

#endif /* GAME_CHOICEPANELINLINE_H */
