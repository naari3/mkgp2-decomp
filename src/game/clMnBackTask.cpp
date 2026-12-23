/*
 * Countdown banner, gauge and character-class model tasks @ 0x80200240..0x80202180.
 */

#define GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
#include "game/types/clMnTimeSprTask.h"
#include "game/clNormal3D.h"
#include "game/types/clMnPedalTasks.h"

extern "C" {
extern const float lbl_806DA89C;
extern const float lbl_806DA8A0;
extern const float lbl_806DA8A4;
extern const float lbl_806DA8A8;
extern const float lbl_806DA8AC;
extern const float lbl_806DA8B0;
extern const float lbl_806DA8B4;
extern const float lbl_806DA8B8;
extern const float lbl_806DA8BC;
extern const float lbl_806DA8C0;
/* The background files and the countdown, gauge and class tables open the
 * unit's .rodata. */
const char *const kSelectBgFiles[4] = {
    "select_bg.dat", "select_bg_150.dat", "select_bg_G.dat", "select_bg_R.dat"
};
const CountdownResStep kHandleAnimSteps[13] = {
    { 0, 2205 },
    { 24, 2206 },
    { 28, 2207 },
    { 32, 2208 },
    { 45, 2207 },
    { 50, 2206 },
    { 58, 2205 },
    { 84, 2204 },
    { 88, 2203 },
    { 92, 2209 },
    { 105, 2203 },
    { 110, 2204 },
    { 116, 2205 }
};
const CountdownResStep kPedalAnimSteps[14] = {
    { 0, 2179 },
    { 10, 2183 },
    { 14, 2184 },
    { 18, 2185 },
    { 40, 2184 },
    { 44, 2183 },
    { 50, 2179 },
    { 60, 2179 },
    { 70, 2180 },
    { 74, 2181 },
    { 78, 2182 },
    { 100, 2181 },
    { 104, 2180 },
    { 110, 2179 }
};
const float kCountdownLightOffsets[15][2] = {
    { -1.0f, -33.0f },
    { 13.0f, -31.0f },
    { 23.0f, -23.0f },
    { 3e+01f, -12.0f },
    { 32.0f, 3.0f },
    { 28.0f, 16.0f },
    { 19.0f, 26.0f },
    { 6.0f, 32.0f },
    { -8.0f, 32.0f },
    { -2e+01f, 26.0f },
    { -3e+01f, 17.0f },
    { -33.0f, 4.0f },
    { -31.0f, -11.0f },
    { -25.0f, -23.0f },
    { -14.0f, -3e+01f }
};
const int kCountdownLightResIds[15] = {
    2164, 2165, 2166, 2167, 2168, 2169, 2170, 2171,
    2172, 2173, 2174, 2175, 2176, 2177, 2178
};
const int kCountdownDigitResIds[10] = {
    2154, 2155, 2156, 2157, 2158, 2159, 2160, 2161,
    2162, 2163
};
const float kCountdownDigitOffsets[2][2] = {
    { -16.0f, 2.0f },
    { 14.0f, 2.0f }
};
#include "game/clGame.h"
void HSD_StateInvalidate(int);
#include "game/LObjList.h"
#include "game/Scene3D.h"
}

/* Gauge sprite (vtable __vt__14clMnHandleFont). */
struct clMnHandleFont {
    virtual ~clMnHandleFont();
    void Draw();
    int layer;
    int unused08;
    float x;
    float y;
    float mul;
    int counter;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    clMnHandleFont(int layer_)
        : layer(layer_), unused08(0), x(lbl_806DA880), y(lbl_806DA880), mul(lbl_806DA878), counter(0),
          scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter) {
        PreloadResource(0x8A2);
        Tween_Set(scale.get(), 0xA, lbl_806DA894, lbl_806DA898);
        fade->Set(0xCC, 0xCC, 0xA);
    }
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};




#include "game/types/clCamera.h"
#include "game/types/LObjList.h"

#include "game/types/clNormal3D.h"

/* Character-class 3D badge (vtable __vt__12clMnBackTask). */
struct clMnBackTask : clMnTaskInterface {
    VHolder<clCamera> scene;
    VHolder<LObjList> lobj;
    std::auto_ptr<clNormal3D> model0;
    std::auto_ptr<clNormal3D> model1;
    std::auto_ptr<clFloatCounter> fade;
    int ccClass;
    clMnBackTask(int id);
    ~clMnBackTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

static inline void SetModelAlpha(clNormal3D *m, float a) {
    Object_SetColorRGBA(m, 0, lbl_806DA878, lbl_806DA878, lbl_806DA878, a);
}

inline void VHolder<LObjList>::Reset(LObjList *q) throw() {
    if (p != q) {
        delete p;
        p = q;
    }
}

inline void VHolder<clCamera>::Reset(clCamera *q) throw() {
    if (p != q) {
        delete p;
        p = q;
    }
}


clMnBackTask::clMnBackTask(int id) : clMnTaskInterface(id), fade(new clFloatCounter(lbl_806DA880)) {
    const char *name = kSelectBgFiles[0];
    ccClass = g_ccClass;
    scene.Reset(new clCamera(name));
    lobj.Reset(new LObjList(name, 1));
    model0.reset(new clNormal3D(name, 0));
    clNormal3D_SetAnimLoop(model0.get(), lbl_806DA880, 0, lbl_806DA8C0, lbl_806DA880, lbl_806DA880);
    name = kSelectBgFiles[1];
    model1.reset(new clNormal3D(name, 1));
    clNormal3D_SetAnimLoop(model1.get(), lbl_806DA880, 0, lbl_806DA8C0, lbl_806DA880, lbl_806DA880);
    if (ccClass != 0) {
        Tween_Set(fade.get(), 1, lbl_806DA878, lbl_806DA878);
        Object_SetColorRGBA(model1.get(), 0, lbl_806DA878, lbl_806DA878, lbl_806DA878, lbl_806DA878);
    } else {
        Tween_Set(fade.get(), 1, lbl_806DA880, lbl_806DA880);
        Object_SetColorRGBA(model1.get(), 0, lbl_806DA878, lbl_806DA878, lbl_806DA878, lbl_806DA880);
    }
}

clMnBackTask::~clMnBackTask() {
}

extern "C" clMnBackTask *clMnBackTask_Create(int id) {
    return new clMnBackTask(id);
}

void clMnBackTask::Finish() {
    delete this;
}

void clMnBackTask::Update() {
    clMnBackTask *self = this;
    int cc = g_ccClass;
    if (self->ccClass != cc) {
        if (cc != 0) {
            Tween_Set(self->fade.get(), 0xA, lbl_806DA880, lbl_806DA878);
        } else {
            Tween_Set(self->fade.get(), 0xA, lbl_806DA878, lbl_806DA880);
        }
        self->ccClass = cc;
    }
    {
        clNormal3D *m = self->model1.get();
        SetModelAlpha(m, Tween_GetValue(self->fade.get()));
    }
    clNormal3D_Exec(self->model0.get());
    clNormal3D_Exec(self->model1.get());
    Object_DriveAnimMatrix(self->model0.get());
    Object_DriveAnimMatrix(self->model1.get());
    self->fade->Step();
}

void clMnBackTask::Draw() {
    clMnBackTask *self = this;
    HSD_StateInvalidate(-1);
    if (self->scene.p->Ready()) {
        LObjList_ApplyForCObj(self->lobj.p);
        self->scene.p->DebugFlush();
        Object_RenderJObjTree(self->model0.get(), 7);
        Object_RenderJObjTree(self->model1.get(), 7);
        self->scene.p->Render();
    }
}

#include "src/game/clMnBackTask_holders.inc"

clMnHandleFont::~clMnHandleFont() {
}

void clMnHandleFont::Draw() {
    clMnHandleFont *self = this;
    ResCtrl ctrl;
    float s = self->mul * Tween_GetValue(self->scale.get());
    int col = self->fade->Value() | ~0xFF;
    ResCtrl_Clear(&ctrl);
    ctrl.resId = 0x8A2;
    {
        float px = lbl_806DA8BC * s + self->x;
        float py = lbl_806DA89C * s + self->y;
        ctrl.Show(px, py, lbl_806DA878);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, self->layer);
    self->counter++;
    if (self->counter >= 60) {
        self->counter = 0;
    }
    self->fade->Step();
    self->scale->Step();
    switch (self->counter) {
    case 0:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA898);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 10:
        Tween_Set(self->scale.get(), 0x10, lbl_806DA898, lbl_806DA87C);
        self->fade->Set(0xCC, 0xFF, 0x10);
        break;
    case 26:
        Tween_Set(self->scale.get(), 0xE, lbl_806DA87C, lbl_806DA898);
        self->fade->Set(0xFF, 0xCC, 0xE);
        break;
    case 40:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA898, lbl_806DA894);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 50:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA894);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    }
}

clMnHandleTask::clMnHandleTask(int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), state(0), part(new clMnHandleFont(layer_)), list(new clMnTaskManager),
      scale(new clFloatCounter(lbl_806DA880)), x(lbl_806DA8B4), y(lbl_806DA8B8), counter(0) {
    PreloadResource(0x89B);
    PreloadResource(0x89C);
    PreloadResource(0x89D);
    PreloadResource(0x89E);
    PreloadResource(0x89F);
    Tween_Set(scale.get(), 0xA, lbl_806DA880, lbl_806DA878);
}

clMnHandleTask::~clMnHandleTask() {
}

extern "C" clMnHandleTask *clMnHandleTask_Create(int layer, int id) {
    return new clMnHandleTask(layer, id);
}

void clMnHandleTask::Finish() {
    delete this;
}

extern "C" void clMnHandleTask_Close(clMnHandleTask *self) {
    if (self->state <= 1) {
        Tween_Set(self->scale.get(), 0xF, lbl_806DA878, lbl_806DA880);
        self->state = 2;
    }
}

void clMnHandleTask::Update() {
    clMnHandleTask *self = this;
    int i;
    const CountdownResStep *e = kHandleAnimSteps;
    int res = 0;
    for (i = 0; i < 13; i++, e++) {
        if (self->counter < e->threshold) {
            break;
        }
        res = e->resId;
    }
    ResCtrl ctrl;
    float s = Tween_GetValue(self->scale.get());
    ctrl.resId = res;
    ctrl.Show(self->x, self->y, lbl_806DA878);
    ctrl.SetScale(s);
    SpriteHandle_DrawOnce(&ctrl, self->layer);
    self->part->SetPos(self->x, self->y);
    self->part->mul = s;
    self->part->Draw();
    self->scale->Step();
    if (self->scale->Done()) {
        switch (self->state) {
        case 0:
            self->state = 1;
            break;
        case 1:
            break;
        case 2:
            self->finishState = 1;
            self->state = 3;
            break;
        }
    }
    self->counter++;
    if (self->counter >= 60) {
        self->counter = 0;
    }
    self->list->Update();
}

void clMnHandleTask::Draw() {
    clMnHandleTask *self = this;
    self->list->Draw();
}

clMnPedalFontRight::~clMnPedalFontRight() {
}

void clMnPedalFontRight::Draw() {
    clMnPedalFontRight *self = this;
    int type = self->type;
    ResCtrl ctrl;
    float s = self->mul * Tween_GetValue(self->scale.get());
    float offX;
    float offY;
    int col = self->fade->Value() | ~0xFF;
    offY = lbl_806DA89C * s;
    offX = lbl_806DA880;
    int res = 0x88D;
    if (type == 1) {
        res = 0x88E;
    } else if (type == 2) {
        res = 0x88F;
    }
    if (res == 0x88C) {
        offX += lbl_806DA8B0 * s;
    } else if (res == 0x88E) {
        offX += lbl_806DA8A4 * s;
    } else if (res == 0x88F) {
        offX += lbl_806DA8A8 * s;
    } else if (res == 0x890) {
        offX += lbl_806DA8A0 * s;
    } else if (res == 0x8A7) {
        offX += lbl_806DA8A0 * s;
    } else {
        offX += lbl_806DA8AC * s;
    }
    ResCtrl_Clear(&ctrl);
    ctrl.resId = res;
    ctrl.Show(self->x + offX, self->y + offY, lbl_806DA878);
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, self->layer);
    self->counter++;
    if (self->counter >= 120) {
        self->counter = 0;
    }
    bool repeat = 0;
    if (type == 0 || type == 1 || type == 2) {
        repeat = 1;
    }
    self->fade->Step();
    self->scale->Step();
    switch (self->counter) {
    case 0x0:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA898);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0xA:
        Tween_Set(self->scale.get(), 0x10, lbl_806DA898, lbl_806DA87C);
        self->fade->Set(0xCC, 0xFF, 0x10);
        break;
    case 0x1A:
        Tween_Set(self->scale.get(), 0xE, lbl_806DA87C, lbl_806DA898);
        self->fade->Set(0xFF, 0xCC, 0xE);
        break;
    case 0x28:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA898, lbl_806DA894);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x32:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA894);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x3C:
        if (repeat) {
            Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA898);
            self->fade->Set(0xCC, 0xCC, 0xA);
        }
        break;
    case 0x46:
        if (repeat) {
            Tween_Set(self->scale.get(), 0x10, lbl_806DA898, lbl_806DA87C);
            self->fade->Set(0xCC, 0xFF, 0x10);
        }
        break;
    case 0x56:
        if (repeat) {
            Tween_Set(self->scale.get(), 0xE, lbl_806DA87C, lbl_806DA898);
            self->fade->Set(0xFF, 0xCC, 0xE);
        }
        break;
    case 0x64:
        if (repeat) {
            Tween_Set(self->scale.get(), 0xA, lbl_806DA898, lbl_806DA894);
            self->fade->Set(0xCC, 0xCC, 0xA);
        }
        break;
    case 0x6E:
        if (repeat) {
            Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA894);
            self->fade->Set(0xCC, 0xCC, 0xA);
        }
        break;
    }
}

clMnPedalFontLeft::~clMnPedalFontLeft() {
}

void clMnPedalFontLeft::Draw() {
    clMnPedalFontLeft *self = this;
    int type;
    bool visible = 0;
    type = self->type;
    if (type == 3 || type == 4 || type == 5) {
        visible = 1;
    }
    ResCtrl ctrl;
    float s = self->mul * Tween_GetValue(self->scale.get());
    float offX;
    float offY;
    int col = self->fade->Value() | ~0xFF;
    offY = lbl_806DA89C * s;
    offX = lbl_806DA880;
    int res = 0x88C;
    if (type == 4) {
        res = 0x890;
    } else if (type == 5) {
        res = 0x8A7;
    }
    if (res == 0x88C) {
        offX += lbl_806DA8A0 * s;
    } else if (res == 0x88E) {
        offX += lbl_806DA8A4 * s;
    } else if (res == 0x88F) {
        offX += lbl_806DA8A8 * s;
    } else if (res == 0x890) {
        offX += lbl_806DA8A0 * s;
    } else if (res == 0x8A7) {
        offX += lbl_806DA8A0 * s;
    } else {
        offX += lbl_806DA8AC * s;
    }
    if (visible) {
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(self->x + offX, self->y + offY, lbl_806DA878);
        ctrl.SetScale(s);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, self->layer);
    }
    self->counter++;
    if (self->counter >= 120) {
        self->counter = 0;
    }
    self->fade->Step();
    self->scale->Step();
    switch (self->counter) {
    case 0x3C:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA894, lbl_806DA898);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x46:
        Tween_Set(self->scale.get(), 0x10, lbl_806DA898, lbl_806DA87C);
        self->fade->Set(0xCC, 0xFF, 0x10);
        break;
    case 0x56:
        Tween_Set(self->scale.get(), 0xE, lbl_806DA87C, lbl_806DA898);
        self->fade->Set(0xFF, 0xCC, 0xE);
        break;
    case 0x64:
        Tween_Set(self->scale.get(), 0xA, lbl_806DA898, lbl_806DA894);
        self->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x6E:
        Tween_Set(self->scale.get(), 0x46, lbl_806DA894, lbl_806DA894);
        self->fade->Set(0xCC, 0xCC, 0x46);
        break;
    }
}

clMnPedalSprTask::clMnPedalSprTask(int type_, int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), state(0), x(lbl_806DA88C), y(lbl_806DA890), counter(0),
      partA(new clMnPedalFontRight(type_, layer_)), partB(new clMnPedalFontLeft(type_, layer_)),
      scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter), resId(0x88B) {
    if (type_ <= -1 || type_ >= 6) {
        type = 0;
    } else {
        type = type_;
    }
    PreloadResource(0x883);
    PreloadResource(0x884);
    PreloadResource(0x885);
    PreloadResource(0x886);
    PreloadResource(0x887);
    PreloadResource(0x888);
    PreloadResource(0x889);
    PreloadResource(0x88A);
    PreloadResource(0x88B);
    PreloadResource(0x88C);
    PreloadResource(0x88D);
    PreloadResource(0x88E);
    PreloadResource(0x890);
    Tween_Set(scale.get(), 0xA, lbl_806DA880, lbl_806DA878);
    fade->Set(0, 0, 1);
}



clMnPedalSprTask::~clMnPedalSprTask() {
}

extern "C" clMnPedalSprTask *clMnPedalSprTask_Create(int type, int layer, int id) {
    return new clMnPedalSprTask(type, layer, id);
}

/*
 * clMnTimeSprTask timer display tasks @ 0x801FEBD8..0x801FF670.
 */



/* Reuse the original RTTI records through the CW cast runtime. */

static inline clMnTimeLightsSpr *CastCountdownDot(clMnTaskInterface *task) {
    return dynamic_cast<clMnTimeLightsSpr *>((clMnTaskInterface *)task);
}

static inline clMnTimeNumSpr *CastCountdownDigit(clMnTaskInterface *task) {
    return dynamic_cast<clMnTimeNumSpr *>((clMnTaskInterface *)task);
}

#define LOOKUP_BANNER_RES()                         \
    for (i = 0; i < 14; i++) {                      \
        if (count < kPedalAnimSteps[i].threshold) {    \
            break;                                  \
        }                                           \
        res = kPedalAnimSteps[i].resId;                \
    }


/* Deferred definitions follow reverse target address order. */
void clMnPedalSprTask::Finish() {
    delete this;
}

extern "C" void clMnPedalSprTask_Close(clMnPedalSprTask *self) {
    if (self->state <= 1) {
        Tween_Set(self->scale.get(), 0xF, lbl_806DA878, lbl_806DA880);
        self->state = 2;
    }
}

void clMnPedalSprTask::Update() {
    clMnPedalSprTask *self = this;
    int count;
    int type;
    int res;
    res = 0x883;
    type = self->type;
    count = self->counter;
    int i;
    switch (type) {
    case 0:
        LOOKUP_BANNER_RES();
        break;
    case 3:
    case 4:
    case 5:
        LOOKUP_BANNER_RES();
        break;
    case 1:
        LOOKUP_BANNER_RES();
        break;
    case 2:
        LOOKUP_BANNER_RES();
        break;
    }
    {
        ResCtrl ctrl;
        float s = Tween_GetValue(self->scale.get());
        int col;
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(self->x, self->y, lbl_806DA878);
        ctrl.SetScale(s);
        SpriteHandle_DrawOnce(&ctrl, self->layer);
        switch (count) {
        case 0x12:
            self->resId = 0x88B;
            self->fade->Set(0, 0xFF, 0xC);
            break;
        case 0x4E:
            self->resId = 0x88A;
            self->fade->Set(0, 0xFF, 0xC);
            break;
        }
        col = self->fade->Value() | ~0xFF;
        ResCtrl_Clear(&ctrl);
        ctrl.resId = self->resId;
        ctrl.Show(self->x, self->y, lbl_806DA878);
        ctrl.SetScale(s);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, self->layer);
        self->partA->SetPos(self->x, self->y);
        self->partB->SetPos(self->x, self->y);
        self->partA->mul = s;
        self->partB->mul = s;
        self->partA->Draw();
        self->partB->Draw();
        self->fade->Step();
        if (self->fade->Done() && self->fade->Value() == 0xFF) {
            self->fade->Set(0xFF, 0, 0xE);
        }
        self->scale->Step();
        if (self->scale->Done()) {
            switch (self->state) {
            case 0:
                self->state = 1;
                break;
            case 1:
                break;
            case 2:
                self->finishState = 1;
                self->state = 3;
                break;
            }
        }
    }
    {
        int limit = 60;
        self->counter++;
        int c = self->counter;
        if (type == 3 || type == 4 || type == 5) {
            limit = 120;
        }
        if (c >= limit) {
            self->counter = 0;
        }
    }
}

void clMnPedalSprTask::Draw() {
}

clMnTimeNumSpr::~clMnTimeNumSpr() {
}

void clMnTimeNumSpr::Finish() {
    delete this;
}

void clMnTimeNumSpr::Update() {
    clMnTimeNumSpr *self = this;
    ResCtrl ctrl;
    float s = Tween_GetValue(self->scale.get());
    int col = (self->fade->Value() & 0xFF) | ~0xFF;
    int d;
    d = Fraction_GetDigit(self->seconds, 1);
    ResCtrl_Clear(&ctrl);
    ctrl.resId = kCountdownDigitResIds[d];
    {
        float px = kCountdownDigitOffsets[0][0] * s + self->x;
        float py = kCountdownDigitOffsets[0][1] * s + self->y;
        ctrl.Show(px, py, lbl_806DA878);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, self->layer);
    d = Fraction_GetDigit(self->seconds, 0);
    ResCtrl_Clear(&ctrl);
    ctrl.resId = kCountdownDigitResIds[d];
    {
        float px = kCountdownDigitOffsets[1][0] * s + self->x;
        float py = kCountdownDigitOffsets[1][1] * s + self->y;
        ctrl.Show(px, py, lbl_806DA878);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, self->layer);
    self->scale->Step();
    self->fade->Step();
    if (self->scale->Done()) {
        if (lbl_806DA87C == Tween_GetValue(self->scale.get())) {
            Tween_Set(self->scale.get(), 0x1E, lbl_806DA87C, lbl_806DA878);
        } else {
            self->finishState = 1;
        }
    }
}

void clMnTimeNumSpr::Draw() {
}

clMnTimeLightsSpr::~clMnTimeLightsSpr() {
}

/*
 * clMnTimeSprTask timer display tasks (part 2) @ 0x801FF670..0x8020007C.
 */



void clMnTimeLightsSpr::Finish() {
    delete this;
}

void clMnTimeLightsSpr::Update() {
    clMnTimeLightsSpr *self = this;
    ResCtrl c[2];
    float s = Tween_GetValue(self->scale.get());
    int col = self->fade->Value() | ~0xFF;
    c[0].resId = kCountdownLightResIds[self->index];
    c[1].resId = kCountdownLightResIds[self->index];
    c[1].mode = 3;
    c[0].SetScale(s);
    c[1].SetScale(s);
    float px = s * kCountdownLightOffsets[self->index][0] + self->x;
    float py = s * kCountdownLightOffsets[self->index][1] + self->y;
    c[0].Show(px, py, lbl_806DA878);
    c[1].Show(px, py, lbl_806DA878);
    switch (self->active) {
    case 1:
        c[1].SetColor(col);
        self->scale->Step();
        self->fade->Step();
        if (self->scale->Done()) {
            c[0].SetScale(lbl_806DA878);
            c[1].SetScale(lbl_806DA878);
            c[1].SetColor(0xFFFFFF00);
            self->fade->Set(0xFF, 0, 0x30);
            self->active = 2;
        }
        SpriteHandle_DrawOnce(&c[0], self->layer);
        SpriteHandle_DrawOnce(&c[1], self->layer);
        break;
    case 2:
        c[0].SetColor(col);
        self->fade->Step();
        if (self->fade->Done()) {
            c[0].SetColor(0xFFFFFF00);
            self->active = 3;
        }
        SpriteHandle_DrawOnce(&c[0], self->layer);
        break;
    case 3:
        self->active = 0;
        Tween_Set(self->scale.get(), 1, lbl_806DA878, lbl_806DA878);
        self->fade->Set(0, 0, 1);
        break;
    }
}

void clMnTimeLightsSpr::Draw() {
}

clMnTimeSprTask::clMnTimeSprTask(int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), layer(layer_), x(lbl_806DA884), y(lbl_806DA888),
      fade(new clIntCounter), timer(0), unused28(0) {
    FlowSceneList *l;
    int lay;
    int i;
    PreloadResource(0x869);
    for (i = 0; i < 15; i++) {
        l = list.get();
        lay = layer;
        MnTaskManager_Add(l, (clMnTaskInterface *)new clMnTimeLightsSpr(i, lay), 0);
        clMnTaskInterface *t = MnTaskManager_Find(list.get(), i);
        if (t) {
            CastCountdownDot(t)->SetPos(x, y);
        }
    }
}

clMnTimeSprTask::~clMnTimeSprTask() {
    MnTaskManager_KillAll(list.get());
}

extern "C" clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id) {
    return new clMnTimeSprTask(layer, id);
}

void clMnTimeSprTask::Finish() {
    delete this;
}

extern "C" void clMnTimeSprTask_SetPos(clMnTimeSprTask *self, float x, float y) {
    int i;
    self->x = x;
    self->y = y;
    for (i = 0; i < 15; i++) {
        clMnTaskInterface *t = MnTaskManager_Find(self->list.get(), i);
        if (t) {
            CastCountdownDot(t)->SetPos(self->x, self->y);
        }
    }
}

extern "C" void clMnTimeSprTask_SetTimer(clMnTimeSprTask *self, int timer) {
    if (timer < 0 || timer > 5999) {
        timer = 0;
    }
    self->timer = timer;
}

void clMnTimeSprTask::Update() {
    clMnTimeSprTask *self = this;
    ResCtrl ctrl;
    if (self->timer > 0) {
        int frac;
        ctrl.resId = 0x869;
        ctrl.Show(self->x, self->y, lbl_806DA878);
        SpriteHandle_DrawOnce(&ctrl, self->layer);
        frac = self->timer % 60;
        if (frac % 4 == 0) {
            clMnTaskInterface *t = MnTaskManager_Find(self->list.get(), frac / 4);
            if (t) {
                clMnTimeLightsSpr *dot = CastCountdownDot(t);
                dot->active = 1;
                Tween_Set(dot->scale.get(), 8, lbl_806DA87C, lbl_806DA878);
                dot->fade->Set(0xFF, 0, 8);
            }
        }
        if (frac == 0) {
            FlowSceneList *list;
            int secs = self->timer / 60;
            int id = secs + 10000;
            if (MnTaskManager_Find(self->list.get(), id) == 0) {
                list = self->list.get();
                int layer = self->layer;
                MnTaskManager_Add(list, (clMnTaskInterface *)new clMnTimeNumSpr(id, layer, secs), 0);
                clMnTaskInterface *t = MnTaskManager_Find(self->list.get(), id);
                if (t) {
                    CastCountdownDigit(t)->SetPos(self->x, self->y);
                }
            }
        }
    }
    if (self->finishState >= 2) {
        MnTaskManager_KillAll(self->list.get());
    }
    self->list->Update();
}

void clMnTimeSprTask::Draw() {
    clMnTimeSprTask *self = this;
    self->list->Draw();
}
