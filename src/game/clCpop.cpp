/*
 * The card prompts of the challenge result (clCpopSuccess, clCpopFail,
 * clCpopFail1), 0x802174F4..0x80218B5C. The text sprite row they draw is
 * TextRow.cpp, the unit in front. Built with -inline deferred and -sym on:
 * the functions are generated in the reverse of this order, and the two
 * Finish of types/clCpop.h get a .text section of their own after them.
 */
#include "game/types/Vec2.h"
#include "game/clCpop.h"
#include "game/TextRenderer_Draw.h"
#include "game/GameIds.h"
#include "game/FlowScene.h"
#include "game/types/clYTaskInterface.h"
#include "game/types/clCTaskManager.h"
#include "game/types/TextManager.h"
#include "game/types/TextRow.h"
#include "game/types/clFloatCntScheduler.h"
#include "game/types/clCpop.h"
#include "game/clGame.h"
#include "game/SpriteGroupCreate.h"
#include "game/SpriteHandle.h"

/* Deferred generation: out-of-line definitions follow reverse target order. */

/* Where the prompt sprites sit: the unit's first .rodata object. */
static const Vec2 sPromptPos[3] = { { 320.0f, 250.0f }, { 275.0f, 134.0f }, { 387.0f, 240.0f } };

extern "C" {
#include <dolphin/gx/GXEnum.h>
}

static int PromptRes() { return IsCardPlayAvailable() == 1 ? RES_POP_FINISH : RES_POP_SUCCESS_E; }

/* Card logo bouncing in (vtable __vt__11clCpopFail1). */
struct clCpopFail1 : clCTaskInterface {
    int layer;
    std::auto_ptr<clFloatCntSchedule> yKeys;
    std::auto_ptr<clFloatCntScheduler> yAnim;
    std::auto_ptr<clFloatCntSchedule> scaleXKeys;
    std::auto_ptr<clFloatCntScheduler> scaleXAnim;
    std::auto_ptr<clFloatCntSchedule> scaleYKeys;
    std::auto_ptr<clFloatCntScheduler> scaleYAnim;
    clCpopFail1(int layer_, int id_);
    ~clCpopFail1();
    void Finish();
    void Update();
    void Draw();
};

clCpopFail1::clCpopFail1(int layer_, int id_) : clCTaskInterface(id_), layer(layer_) {
    yKeys.reset(new clFloatCntSchedule(11, -5.0f, 310.0f));
    yKeys->Append(8, 280.0f);
    yKeys->Append(7, 310.0f);
    yKeys->Append(90, 310.0f);
    scaleXKeys.reset(new clFloatCntSchedule(11, 1.0f, 1.2f));
    scaleXKeys->Append(8, 0.8f);
    scaleXKeys->Append(7, 1.0f);
    scaleXKeys->Append(90, 1.0f);
    scaleYKeys.reset(new clFloatCntSchedule(11, 1.0f, 0.6f));
    scaleYKeys->Append(8, 1.25f);
    scaleYKeys->Append(7, 1.0f);
    scaleYKeys->Append(90, 1.0f);
    yAnim.reset(new clFloatCntScheduler(yKeys.get(), false));
    scaleXAnim.reset(new clFloatCntScheduler(scaleXKeys.get(), false));
    scaleYAnim.reset(new clFloatCntScheduler(scaleYKeys.get(), false));
}

clCpopFail1::~clCpopFail1() {}

void clCpopFail1::Finish() { delete this; }

/* Draws the failure word ("MISS" in the rival challenge, "TIME UP!" when
 * card play is available, else "FAILURE!") moving and stretching along its
 * schedules; done when the movement ends. */
void clCpopFail1::Update() {
    ResCtrl rc;
    if (g_cupId == CUP_RB_CHALLENGE) {
        rc.resId = RES_POP_MISS;
    } else if (IsCardPlayAvailable() == 1) {
        rc.resId = RES_POP_TIME_UP;
    } else {
        rc.resId = RES_POP_FAILURE_E;
    }
    rc.Show(320.0f, yAnim->tween->Value());
    rc.SetScaleXY(scaleXAnim->tween->Value(), scaleYAnim->tween->Value());
    rc.DrawOnce(layer);
    yAnim->Update();
    scaleXAnim->Update();
    scaleYAnim->Update();
    if (yAnim->Done()) {
        finishState = 1;
    }
}

void clCpopFail1::Draw() {}

clCpopFail::clCpopFail(int layer_, int id_) : clCTaskInterface(id_), list(new clCTaskManager) {
    clCTaskManager *l = list.get();
    l->Add(new clCpopFail1(layer_, 0), 0);
}

clCpopFail::~clCpopFail() {}

extern "C" void clCpopFail_Preload(void) {
    if (g_cupId == CUP_RB_CHALLENGE) {
        PreloadResource(RES_POP_MISS);
    } else if (IsCardPlayAvailable() == 1) {
        PreloadResource(RES_POP_TIME_UP);
    } else {
        PreloadResource(RES_POP_FAILURE_E);
    }
}

void clCpopFail::Update() {
    if (list->Count() <= 0) {
        finishState = 1;
    }
    list->Update();
    list->Draw();
}

void clCpopFail::Draw() {}

clCpopSuccess::clCpopSuccess(int layer_, int id_) : clCTaskInterface(id_), layer(layer_), state(CPOP_INTRO) {
    alpha = new clIntCounter[4];
    scale = new clFloatCounter[5];
    alpha[0].Set(0, 0, 6);
    alpha[1].Set(255, 255, 6);
    scale[0].Set(0.3f, 0.3f, 6);
    scale[1].Set(0.3f, 0.3f, 6);
    alpha[2].Set(0, 255, 12);
    scale[2].Set(0.3f, 1.1f, 12);
    alpha[3].Set(0, 0, 1);
    scale[3].Set(1.0f, 1.0f, 1);
    scale[4].Set(0.0f, 0.0f, 1);
}

clCpopSuccess::~clCpopSuccess() {
    delete[] scale;
    delete[] alpha;
}

extern "C" void clCpopSuccess_Preload(void) {
    if (IsCardPlayAvailable() == 1) {
        PreloadResource(RES_POP_FINISH);
    } else {
        PreloadResource(RES_POP_SUCCESS_E);
    }
}

/* The prompt word plain at alpha a0 and tinted white at alpha a1. */
static inline void DrawFlashingWord(ResCtrl &rc, float &sx, float &sy, int &a0, int &a1, int &layer) {
    rc.resId = PromptRes();
    rc.SetScaleXY(sx, sy);
    rc.Show(sPromptPos[0].x, sPromptPos[0].y);
    rc.SetColor(a0 | 0xFFFFFF00);
    rc.DrawOnce(layer);
    rc.mode = RESCTRL_TEV_TINT;
    rc.SetColor(a1 | 0xFFFFFF00);
    rc.DrawOnce(layer);
}

inline void clCpopSuccess::StepWord() {
    alpha[0].Step();
    alpha[1].Step();
    scale[0].Step();
    scale[1].Step();
}

/* The challenge "SUCCESS" (with a card "FINISH") word: grows in from 0.3 with
 * a bounce and a white flash, an additive copy swelling and fading behind
 * it, then holds about 80 frames before the squash that starts Hold. */
void clCpopSuccess::Intro() {
    float sx = scale[0].Value();
    float sy = scale[1].Value();
    int a0 = alpha[0].Value();
    int a1 = alpha[1].Value();
    ResCtrl rc;
    DrawFlashingWord(rc, sx, sy, a0, a1, layer);
    float gs = scale[2].Value();
    unsigned char g = alpha[2].Value();
    rc.Clear();
    rc.resId = PromptRes();
    rc.SetScaleXY(gs, gs);
    rc.blendMode = GX_BM_BLEND;
    rc.blendSrc = GX_BL_ONE;
    rc.blendDst = GX_BL_ONE;
    rc.Show(sPromptPos[0].x, sPromptPos[0].y);
    rc.SetColor((g << 24) | (g << 16) | (g << 8) | 0xFF);
    rc.DrawOnce(layer);
    alpha[2].Step();
    scale[2].Step();
    if (scale[2].Done()) {
        float v = scale[2].Value();
        if (1.1f == v) {
            alpha[2].Set(255, 127, 6);
            scale[2].Set(1.1f, 1.25f, 6);
        } else if (1.25f == v) {
            alpha[2].Set(127, 0, 5);
            scale[2].Set(1.25f, 1.5f, 5);
        }
    }
    StepWord();
    if (scale[0].Done()) {
        float v = scale[0].Value();
        if (0.3f == v) {
            scale[0].Set(0.3f, 0.99f, 9);
            scale[1].Set(0.3f, 0.99f, 9);
            alpha[0].Set(0, 255, 9);
        } else if (0.99f == v) {
            scale[0].Set(1.0f, 1.08f, 3);
            scale[1].Set(1.0f, 1.08f, 3);
        } else if (1.08f == v) {
            scale[0].Set(1.08f, 1.0f, 3);
            scale[1].Set(1.08f, 1.0f, 3);
        } else if (1.0f == v) {
            scale[0].Set(1.0f, 1.01f, 79);
            scale[1].Set(1.0f, 1.01f, 79);
            alpha[1].Set(255, 0, 14);
        } else {
            scale[0].Set(1.0f, 0.95f, 5);
            scale[1].Set(1.0f, 1.15f, 5);
            alpha[1].Set(0, 255, 5);
            alpha[2].Set(0, 0, 5);
            scale[2].Set(0.95f, 0.95f, 5);
            scale[3].Set(1.15f, 1.15f, 5);
            scale[4].Set(0.0f, 0.0f, 5);
            state = CPOP_HOLD;
        }
    }
}

/* The word squashes, then vanishes as two additive copies stretch and slide
 * apart (106 pixels each way); finishState is set at the end. */
void clCpopSuccess::Hold() {
    float sx = scale[0].Value();
    float sy = scale[1].Value();
    int a0 = alpha[0].Value();
    int a1 = alpha[1].Value();
    ResCtrl rc;
    DrawFlashingWord(rc, sx, sy, a0, a1, layer);
    float gx = scale[2].Value();
    float gy = scale[3].Value();
    float off = scale[4].Value();
    unsigned char g = alpha[2].Value();
    rc.Clear();
    rc.resId = PromptRes();
    rc.SetScaleXY(gx, gy);
    rc.blendMode = GX_BM_BLEND;
    rc.blendSrc = GX_BL_ONE;
    rc.blendDst = GX_BL_ONE;
    rc.Show(sPromptPos[0].x + off, sPromptPos[0].y);
    rc.SetColor((g << 24) | (g << 16) | (g << 8) | 0xFF);
    rc.DrawOnce(layer);
    rc.Show(sPromptPos[0].x - off, sPromptPos[0].y);
    rc.DrawOnce(layer);
    StepWord();
    alpha[2].Step();
    scale[2].Step();
    scale[3].Step();
    scale[4].Step();
    if (scale[2].Done()) {
        if (scale[2].Value() == 0.95f) {
            alpha[0].Set(0, 0, 1);
            alpha[1].Set(0, 0, 1);
            alpha[2].Set(0, 255, 10);
            scale[2].Set(0.95f, 1.8f, 10);
            scale[3].Set(1.15f, 0.4f, 10);
            scale[4].Set(0.0f, 106.0f, 10);
        } else {
            finishState = 1;
        }
    }
}

void clCpopSuccess::Update() {
    switch (state) {
    case CPOP_INTRO:
        Intro();
        break;
    case CPOP_HOLD:
        Hold();
        break;
    }
}

void clCpopSuccess::Draw() {}

