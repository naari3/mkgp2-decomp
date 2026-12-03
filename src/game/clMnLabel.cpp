/*
 * Character-class selector flow task @ 0x80202148..0x80202BCC.
 */

#define GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
#include "game/FlowCountdown.h"
#include "game/types/clMnTaskInterface.h"
/* --- owned .rodata 0x803C0300..0x803C038A (tools/own_data.py) --- */
#pragma force_active on
extern "C" const unsigned int lbl_803C0300[22] = { 0x000008A9, 0x000008A9, 0x000008AA, 0x000008AB, 0x000008AC, 0x000008AD, 0x000008AE, 0x000008AF, 0x000008B0, 0x000008B1, 0x000008B2, 0x000008B3, 0x000008B4, 0x000008B5, 0x000008B6, 0x000008B7, 0x000008B8, 0x000008B9, 0x000008BA, 0x000008BB, 0x000008BC, 0x00001ADB };
#pragma force_active reset
extern "C" 
clFloatCounter::clFloatCounter() : x(lbl_806DA880), y(lbl_806DA880), z(lbl_806DA880) {}

extern "C" {
extern const float lbl_806DA8C8;
extern const float lbl_806DA8CC;
extern const float lbl_806DA8D0;
extern const float lbl_806DA8D4;
extern const float lbl_806DA8D8;
extern const float lbl_806DA8DC;
extern const float lbl_806DA8E0;
extern const float lbl_806DA8E4;
extern const float lbl_806DA8E8;
extern const float lbl_806DA8EC;
extern const float lbl_806DA8F0;
extern const float lbl_806DA8F4;
extern const float lbl_806DA8F8;
extern const float lbl_806DA8FC;
extern const float lbl_806DA900;
extern const float lbl_806DA904;
extern const float lbl_806DA908;
extern const float lbl_806DA90C;
extern FlowSceneList *g_labelTasks;
extern int g_labelLayer;
extern int g_ccClass;
void ReleaseResource(int id);
}

/* Character-class selector (__vt__9clCGameKP __vt__9clMnLabel). */
struct clMnLabel : clMnTaskInterface {
    VHolder<FlowSceneList> list;
    int cur;
    int prev;
    int layer;
    VHolder<clFloatCounter> fade;
    VHolder<clFloatCounter> slideOut;
    VHolder<clFloatCounter> slideIn;
    VHolder<clFloatCounter> scale;
    clFloatCounter *bg;
    clMnLabel(int cur_, int layer_, int id);
    ~clMnLabel();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

static inline clMnLabel *CastMnLabel(clMnTaskInterface *task) {
    return dynamic_cast<clMnLabel *>((clMnTaskInterface *)task);
}

static inline void SetScaleXY(ResCtrl &c, float sx, float sy) {
    c.scaleX = sx;
    c.scaleY = sy;
}

void clMnLabel::Draw() {
    clMnLabel *self = this;
    self->list.p->Draw();
}

void clMnLabel::Update() {
    clMnLabel *self = this;
    ResCtrl ctrl;
    int col = -1;
    if (self->cur == 0) {
        col = -0x100;
    }
    if (self->prev != self->cur) {
        int res = lbl_803C0300[self->prev];
        float px = lbl_806DA8D0 + Tween_GetValue(self->slideOut.p);
        float s = Tween_GetValue(self->scale.p);
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(px, lbl_806DA8D4, 1.0f);
        SetScaleXY(ctrl, s, 1.0f);
        if (self->prev == 0) {
            ctrl.SetColor(-0x100);
        } else {
            ctrl.SetColor(-1);
        }
        SpriteHandle_DrawOnce(&ctrl, self->layer);
        res = lbl_803C0300[self->cur];
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(lbl_806DA8D0 + Tween_GetValue(self->slideIn.p), lbl_806DA8D4, 1.0f);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, self->layer);
    } else {
        int res = lbl_803C0300[self->cur];
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(lbl_806DA8D0, lbl_806DA8D4, 1.0f);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, self->layer);
    }
    self->slideOut.p->Step();
    self->slideIn.p->Step();
    self->scale.p->Step();
    if (self->slideOut.p->Done()) {
        float v = Tween_GetValue(self->slideOut.p);
        if (lbl_806DA8D8 == v) {
            Tween_Set(self->slideOut.p, 6, lbl_806DA8D8, lbl_806DA8DC);
            Tween_Set(self->scale.p, 6, lbl_806DA8E0, 1.0f);
        } else if (lbl_806DA8DC == v) {
            Tween_Set(self->slideOut.p, 4, lbl_806DA8DC, lbl_806DA8E4);
            Tween_Set(self->scale.p, 1, 1.0f, 1.0f);
        } else if (lbl_806DA8E4 == v) {
            Tween_Set(self->slideOut.p, 3, lbl_806DA8E4, lbl_806DA8E8);
        } else if (lbl_806DA8E8 == v) {
            Tween_Set(self->slideOut.p, 0xA, lbl_806DA8E8, lbl_806DA8EC);
        } else if (lbl_806DA8EC == v) {
            Tween_Set(self->slideOut.p, 1, lbl_806DA8CC, lbl_806DA8CC);
        }
    }
    if (self->slideIn.p->Done()) {
        float v = Tween_GetValue(self->slideIn.p);
        if (lbl_806DA8F0 == v) {
            Tween_Set(self->slideIn.p, 0xF, lbl_806DA8F0, lbl_806DA8F4);
        } else if (lbl_806DA8F4 == v) {
            Tween_Set(self->slideIn.p, 5, lbl_806DA8F8, lbl_806DA8FC);
        } else if (lbl_806DA8FC == v) {
            Tween_Set(self->slideIn.p, 1, lbl_806DA8CC, lbl_806DA8CC);
            self->prev = self->cur;
        }
    }
    self->list.p->Update();
}

void clMnLabel::Finish() {
    delete this;
}

clMnLabel::~clMnLabel() {
    if (g_ccClass != 0) {
        ReleaseResource(0x8C5);
    }
    MnTaskManager_KillAll(list.p);
    delete[] bg;
}

clMnLabel::clMnLabel(int cur_, int layer_, int id)
    : clMnTaskInterface(id), list(new SceneListImpl), cur(cur_), prev(cur_), layer(layer_),
      fade(new clFloatCounter(lbl_806DA8CC)), slideOut(new clFloatCounter(lbl_806DA8CC)),
      slideIn(new clFloatCounter(lbl_806DA8CC)), scale(new clFloatCounter(lbl_806DA8CC)) {
    if (g_ccClass != 0) {
        PreloadResource(0x8C5);
    }
    bg = new clFloatCounter[2];
    Tween_Set(bg, 0x1E0, lbl_806DA904, lbl_806DA908);
    Tween_Set(bg + 1, 0x1E0, lbl_806DA90C, lbl_806DA904);
    Tween_Set(fade.p, 0x3C, lbl_806DA8C8, lbl_806DA900);
    Tween_Set(slideOut.p, 1, lbl_806DA8CC, lbl_806DA8CC);
    Tween_Set(slideIn.p, 1, lbl_806DA8CC, lbl_806DA8CC);
    Tween_Set(scale.p, 1, lbl_806DA8C8, lbl_806DA8C8);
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
    clMnTaskInterface *t = MnTaskManager_Find(g_labelTasks, 0);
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
            Tween_Set(c->slideOut.p, 7, lbl_806DA8CC, lbl_806DA8D8);
            Tween_Set(c->slideIn.p, 0xA, lbl_806DA8F0, lbl_806DA8F0);
            Tween_Set(c->scale.p, 7, lbl_806DA8C8, lbl_806DA8E0);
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
    MnTaskManager_Add(g_labelTasks, (clMnTaskInterface *)new clMnLabel(cur, layer, 0), 2);
    return 1;
}
