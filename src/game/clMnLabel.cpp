/*
 * Character-class selector flow task @ 0x80202180..0x80202BCC.
 */

#define GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
#include "game/FlowCountdown.h"
#include "game/GameIds.h"
#include "game/types/clMnTaskInterface.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
/* --- owned .rodata 0x803C0300..0x803C038A (tools/own_data.py) --- */
extern "C" const unsigned int kMnLabelResIds[22] = { 0x000008A9, 0x000008A9, 0x000008AA, 0x000008AB, 0x000008AC, 0x000008AD, 0x000008AE, 0x000008AF, 0x000008B0, 0x000008B1, 0x000008B2, 0x000008B3, 0x000008B4, 0x000008B5, 0x000008B6, 0x000008B7, 0x000008B8, 0x000008B9, 0x000008BA, 0x000008BB, 0x000008BC, 0x00001ADB };
extern "C" {
FlowSceneList *g_labelTasks;
int g_labelLayer;
}

/* Character-class selector (vtable __vt__9clMnLabel). */
struct clMnLabel : clMnTaskInterface {
    std::auto_ptr<FlowSceneList> list;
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

/* Hold a counter at 1 or 0. Plain static: generated here, so 1.0 and 0.0
 * open the pool, then inlined into Update and the ctor. */
static void HoldOne(clFloatCounter *c) {
    Tween_Set(c, 1, 1.0f, 1.0f);
}

static void HoldZero(clFloatCounter *c) {
    Tween_Set(c, 1, 0.0f, 0.0f);
}

static inline clMnLabel *CastMnLabel(clMnTaskInterface *task) {
    return dynamic_cast<clMnLabel *>((clMnTaskInterface *)task);
}

static inline void SetScaleXY(ResCtrl &c, float sx, float sy) {
    c.scaleX = sx;
    c.scaleY = sy;
}

void clMnLabel::Draw() {
    this->list->Draw();
}

void clMnLabel::Update() {
    ResCtrl ctrl;
    int col = -1;
    if (this->cur == 0) {
        col = -0x100;
    }
    if (this->prev != this->cur) {
        int res = kMnLabelResIds[this->prev];
        float px = 284.0f + Tween_GetValue(this->slideOut.get());
        float s = Tween_GetValue(this->scale.get());
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(px, 60.0f, 1.0f);
        SetScaleXY(ctrl, s, 1.0f);
        if (this->prev == 0) {
            ctrl.SetColor(-0x100);
        } else {
            ctrl.SetColor(-1);
        }
        SpriteHandle_DrawOnce(&ctrl, this->layer);
        res = kMnLabelResIds[this->cur];
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(284.0f + Tween_GetValue(this->slideIn.get()), 60.0f, 1.0f);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, this->layer);
    } else {
        int res = kMnLabelResIds[this->cur];
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(284.0f, 60.0f, 1.0f);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, this->layer);
    }
    this->slideOut->Step();
    this->slideIn->Step();
    this->scale->Step();
    if (this->slideOut->Done()) {
        float v = Tween_GetValue(this->slideOut.get());
        if (50.0f == v) {
            Tween_Set(this->slideOut.get(), 6, 50.0f, (-117.0f));
            Tween_Set(this->scale.get(), 6, 0.94f, 1.0f);
        } else if ((-117.0f) == v) {
            Tween_Set(this->slideOut.get(), 4, (-117.0f), (-309.0f));
            HoldOne(this->scale.get());
        } else if ((-309.0f) == v) {
            Tween_Set(this->slideOut.get(), 3, (-309.0f), (-640.0f));
        } else if ((-640.0f) == v) {
            Tween_Set(this->slideOut.get(), 0xA, (-640.0f), (-641.0f));
        } else if ((-641.0f) == v) {
            HoldZero(this->slideOut.get());
        }
    }
    if (this->slideIn->Done()) {
        float v = Tween_GetValue(this->slideIn.get());
        if (640.0f == v) {
            Tween_Set(this->slideIn.get(), 0xF, 640.0f, (-20.0f));
        } else if ((-20.0f) == v) {
            Tween_Set(this->slideIn.get(), 5, (-2.0f), 0.1f);
        } else if (0.1f == v) {
            HoldZero(this->slideIn.get());
            this->prev = this->cur;
        }
    }
    this->list->Update();
}

/* Dim the background over a second; plain static, generated before the
 * ctor that inlines it. */
static void DimBackground(clFloatCounter *c) {
    Tween_Set(c, 0x3C, 1.0f, 0.6f);
}

void clMnLabel::Finish() {
    delete this;
}

clMnLabel::~clMnLabel() {
    if (g_ccClass != CCCLASS_50) {
        ReleaseResource(0x8C5);
    }
    list->KillAll();
    delete[] bg;
}

clMnLabel::clMnLabel(int cur_, int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), cur(cur_), prev(cur_), layer(layer_),
      fade(new clFloatCounter(0.0f)), slideOut(new clFloatCounter(0.0f)),
      slideIn(new clFloatCounter(0.0f)), scale(new clFloatCounter(0.0f)) {
    if (g_ccClass != CCCLASS_50) {
        PreloadResource(0x8C5);
    }
    bg = new clFloatCounter[2];
    Tween_Set(bg, 0x1E0, 320.0f, (-320.0f));
    Tween_Set(bg + 1, 0x1E0, 960.0f, 320.0f);
    DimBackground(fade.get());
    HoldZero(slideOut.get());
    HoldZero(slideIn.get());
    HoldOne(scale.get());
}

extern "C" void clMnLabelManager_Draw(void) {
    if (g_labelTasks) {
        g_labelTasks->Draw();
    }
}

extern "C" void clMnLabelManager_Update(void) {
    if (g_labelTasks) {
        g_labelTasks->Update();
    }
}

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
            Tween_Set(c->slideOut.get(), 7, 0.0f, 50.0f);
            Tween_Set(c->slideIn.get(), 0xA, 640.0f, 640.0f);
            Tween_Set(c->scale.get(), 7, 1.0f, 0.94f);
        }
        return 1;
    }
    return 0;
}

extern "C" int clMnLabel_Add(int cur) {
    if (g_labelTasks == 0) {
        return 0;
    }
    int layer = g_labelLayer;
    g_labelTasks->Add((clMnTaskInterface *)new clMnLabel(cur, layer, 0), 2);
    return 1;
}
