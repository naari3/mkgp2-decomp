/*
 * clMnLabel @ 0x80202180..0x80202CC0: the menu's title label (one of the
 * kMnLabelResIds sprites). clMnLabel_Select switches it, sliding the old
 * title out and the new one in; the card menu (clMnCardT0) picks 0x10..0x12.
 */

#include "game/FlowCountdown.h"
#include "game/GameIds.h"
#include "game/clMnLabel.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clMnTaskManager.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
extern "C" const unsigned int kMnLabelResIds[22] = {
    0x8A9, 0x8A9, 0x8AA, 0x8AB, 0x8AC, 0x8AD, 0x8AE, 0x8AF, 0x8B0, 0x8B1, 0x8B2,
    0x8B3, 0x8B4, 0x8B5, 0x8B6, 0x8B7, 0x8B8, 0x8B9, 0x8BA, 0x8BB, 0x8BC, 0x1ADB
};
extern "C" {
clMnTaskManager *g_labelTasks;
int g_labelLayer;
}

/* The title label task (vtable __vt__9clMnLabel). */
struct clMnLabel : clMnTaskInterface {
    std::auto_ptr<clMnTaskManager> list;
    int cur;
    int prev;
    int layer;
    std::auto_ptr<clFloatCounter> fade;
    std::auto_ptr<clFloatCounter> slideOut;
    std::auto_ptr<clFloatCounter> slideIn;
    std::auto_ptr<clFloatCounter> scale;
    clFloatCounter *bg;
    clMnLabel(int cur_, int layer_, int id);
    ~clMnLabel();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

static void HoldOne(clFloatCounter *c);
static void HoldZero(clFloatCounter *c);
static void DimBackground(clFloatCounter *c);

extern "C" void clMnLabelManager_Load(int layer) {
    if (g_labelTasks == 0) {
        g_labelTasks = new clMnTaskManager;
    }
    g_labelLayer = layer;
    PreloadResource(RES_SEL_MARIO_KART_GLOW);
    PreloadResource(RES_SEL_SPARKLE);
    PreloadResource(RES_SEL_NEXT_ROUND_QUESTION);
}

extern "C" void clMnLabelManager_Free(void) {
    if (g_labelTasks) {
        delete g_labelTasks;
        g_labelTasks = 0;
    }
    g_labelLayer = 0;
    ReleaseResource(RES_SEL_MARIO_KART_GLOW);
    ReleaseResource(RES_SEL_SPARKLE);
    ReleaseResource(RES_SEL_NEXT_ROUND_QUESTION);
}

extern "C" int clMnLabel_Add(int cur) {
    if (g_labelTasks == 0) {
        return 0;
    }
    int layer = g_labelLayer;
    g_labelTasks->Add(new clMnLabel(cur, layer, 0), 2);
    return 1;
}

static inline clMnLabel *CastMnLabel(clMnTaskInterface *task) { return dynamic_cast<clMnLabel *>(task); }

extern "C" int clMnLabel_Select(int sel) {
    if (g_labelTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_labelTasks->Find(0);
    if (t) {
        clMnLabel *c = CastMnLabel(t);
        int next = 0;
        int old = c->cur;
        if (old > -1 && old < 22) {
            next = sel;
        }
        c->prev = old;
        c->cur = next;
        if (c->prev != c->cur) {
            c->slideOut->Set(0.0f, 50.0f, 7);
            c->slideIn->Set(640.0f, 640.0f, 10);
            c->scale->Set(1.0f, 0.94f, 7);
        }
        return 1;
    }
    return 0;
}

extern "C" void clMnLabelManager_Update(void) {
    if (g_labelTasks) {
        g_labelTasks->Update();
    }
}

extern "C" void clMnLabelManager_Draw(void) {
    if (g_labelTasks) {
        g_labelTasks->Draw();
    }
}

clMnLabel::clMnLabel(int cur_, int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), cur(cur_), prev(cur_), layer(layer_),
      fade(new clFloatCounter), slideOut(new clFloatCounter), slideIn(new clFloatCounter),
      scale(new clFloatCounter) {
    if (g_ccClass != CCCLASS_50) {
        PreloadResource(RES_SEL_150CC_BAND);
    }
    bg = new clFloatCounter[2];
    bg->Set(320.0f, -320.0f, 480);
    (bg + 1)->Set(960.0f, 320.0f, 480);
    DimBackground(fade.get());
    HoldZero(slideOut.get());
    HoldZero(slideIn.get());
    HoldOne(scale.get());
}

clMnLabel::~clMnLabel() {
    if (g_ccClass != CCCLASS_50) {
        ReleaseResource(RES_SEL_150CC_BAND);
    }
    list->KillAll();
    delete[] bg;
}

void clMnLabel::Finish() { delete this; }

/* Dim the background over a second; plain static, generated before the
 * ctor that inlines it. */
static void DimBackground(clFloatCounter *c) { c->Set(1.0f, 0.6f, 60); }

static inline void SetScaleXY(ResCtrl &c, float sx, float sy) {
    c.SetScaleXY(sx, sy);
}

/* The menu heading at the top. When the label changes, the old one slides
 * out to the left (in steps, with a squash) while the new one slides in
 * from the right; the first label (kMnLabelResIds[0]) is drawn yellow.
 * Note: the slide in jumps from -20 straight to -2 for its last step. */
void clMnLabel::Update() {
    ResCtrl ctrl;
    int col = -1; /* white; the first label is drawn yellow */
    if (cur == 0) {
        col = -0x100;
    }
    if (prev != cur) {
        int res = kMnLabelResIds[prev];
        float px = 284.0f + slideOut->Value();
        float s = scale->Value();
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(px, 60.0f, 1.0f);
        SetScaleXY(ctrl, s, 1.0f);
        if (prev == 0) {
            ctrl.SetColor(-0x100);
        } else {
            ctrl.SetColor(-1);
        }
        ctrl.DrawOnce(layer);
        res = kMnLabelResIds[cur];
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(284.0f + slideIn->Value(), 60.0f, 1.0f);
        ctrl.SetColor(col);
        ctrl.DrawOnce(layer);
    } else {
        int res = kMnLabelResIds[cur];
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(284.0f, 60.0f, 1.0f);
        ctrl.SetColor(col);
        ctrl.DrawOnce(layer);
    }
    slideOut->Step();
    slideIn->Step();
    scale->Step();
    if (slideOut->Done()) {
        float v = slideOut->Value();
        if (50.0f == v) {
            slideOut->Set(50.0f, -117.0f, 6);
            scale->Set(0.94f, 1.0f, 6);
        } else if (-117.0f == v) {
            slideOut->Set(-117.0f, -309.0f, 4);
            HoldOne(scale.get());
        } else if (-309.0f == v) {
            slideOut->Set(-309.0f, -640.0f, 3);
        } else if (-640.0f == v) {
            slideOut->Set(-640.0f, -641.0f, 10);
        } else if (-641.0f == v) {
            HoldZero(slideOut.get());
        }
    }
    if (slideIn->Done()) {
        float v = slideIn->Value();
        if (640.0f == v) {
            slideIn->Set(640.0f, -20.0f, 15);
        } else if (-20.0f == v) {
            slideIn->Set(-2.0f, 0.1f, 5);
        } else if (0.1f == v) {
            HoldZero(slideIn.get());
            prev = cur;
        }
    }
    list->Update();
}

void clMnLabel::Draw() { list->Draw(); }

static void HoldZero(clFloatCounter *c) { c->Set(0.0f, 0.0f, 1); }

/* Hold a counter at 1 or 0. Plain static: generated here, so 1.0 and 0.0
 * open the pool, then inlined into Update and the ctor. */
static void HoldOne(clFloatCounter *c) { c->Set(1.0f, 1.0f, 1); }
