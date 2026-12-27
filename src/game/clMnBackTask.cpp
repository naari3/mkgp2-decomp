/*
 * Countdown banner, gauge and character-class model tasks @ 0x80200240..0x80202180.
 */

#define GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
#include "game/types/clMnTimeSprTask.h"
#include "game/clNormal3D.h"
#include "game/types/clMnPedalTasks.h"

extern "C" {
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
/* SDK, C library and sysdolphin functions as this unit calls them: the SDK headers need MSL's <stdarg.h>, which game units do not see, and the sysdolphin ones are declared with other types (docs/open_work.md). */
#include "sysdolphin/baselib/state.h"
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
        : layer(layer_), unused08(0), x(0.0f), y(0.0f), mul(1.0f), counter(0),
          scale(new clFloatCounter(0.0f)), fade(new clIntCounter) {
        PreloadResource(0x8A2);
        Tween_Set(scale.get(), 0xA, 0.8f, 0.7f);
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
    Object_SetColorRGBA(m, 0, 1.0f, 1.0f, 1.0f, a);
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


clMnBackTask::clMnBackTask(int id) : clMnTaskInterface(id), fade(new clFloatCounter(0.0f)) {
    const char *name = kSelectBgFiles[0];
    ccClass = g_ccClass;
    scene.Reset(new clCamera(name));
    lobj.Reset(new LObjList(name, 1));
    model0.reset(new clNormal3D(name, 0));
    clNormal3D_SetAnimLoop(model0.get(), 0.0f, 0, 0.5f, 0.0f, 0.0f);
    name = kSelectBgFiles[1];
    model1.reset(new clNormal3D(name, 1));
    clNormal3D_SetAnimLoop(model1.get(), 0.0f, 0, 0.5f, 0.0f, 0.0f);
    if (ccClass != 0) {
        Tween_Set(fade.get(), 1, 1.0f, 1.0f);
        Object_SetColorRGBA(model1.get(), 0, 1.0f, 1.0f, 1.0f, 1.0f);
    } else {
        Tween_Set(fade.get(), 1, 0.0f, 0.0f);
        Object_SetColorRGBA(model1.get(), 0, 1.0f, 1.0f, 1.0f, 0.0f);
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
    int cc = g_ccClass;
    if (this->ccClass != cc) {
        if (cc != 0) {
            Tween_Set(this->fade.get(), 0xA, 0.0f, 1.0f);
        } else {
            Tween_Set(this->fade.get(), 0xA, 1.0f, 0.0f);
        }
        this->ccClass = cc;
    }
    {
        clNormal3D *m = this->model1.get();
        SetModelAlpha(m, Tween_GetValue(this->fade.get()));
    }
    clNormal3D_Exec(this->model0.get());
    clNormal3D_Exec(this->model1.get());
    Object_DriveAnimMatrix(this->model0.get());
    Object_DriveAnimMatrix(this->model1.get());
    this->fade->Step();
}

void clMnBackTask::Draw() {
    HSD_StateInvalidate(-1);
    if (this->scene.p->Ready()) {
        this->lobj.p->ApplyForCObj();
        this->scene.p->DebugFlush();
        Object_RenderJObjTree(this->model0.get(), 7);
        Object_RenderJObjTree(this->model1.get(), 7);
        this->scene.p->Render();
    }
}

#include "src/game/clMnBackTask_holders.inc"

clMnHandleFont::~clMnHandleFont() {
}

void clMnHandleFont::Draw() {
    ResCtrl ctrl;
    float s = this->mul * Tween_GetValue(this->scale.get());
    int col = this->fade->Value() | ~0xFF;
    ResCtrl_Clear(&ctrl);
    ctrl.resId = 0x8A2;
    {
        float px = 60.0f * s + this->x;
        float py = -4.0f * s + this->y;
        ctrl.Show(px, py, 1.0f);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, this->layer);
    this->counter++;
    if (this->counter >= 60) {
        this->counter = 0;
    }
    this->fade->Step();
    this->scale->Step();
    switch (this->counter) {
    case 0:
        Tween_Set(this->scale.get(), 0xA, 0.8f, 0.7f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 10:
        Tween_Set(this->scale.get(), 0x10, 0.7f, 1.2f);
        this->fade->Set(0xCC, 0xFF, 0x10);
        break;
    case 26:
        Tween_Set(this->scale.get(), 0xE, 1.2f, 0.7f);
        this->fade->Set(0xFF, 0xCC, 0xE);
        break;
    case 40:
        Tween_Set(this->scale.get(), 0xA, 0.7f, 0.8f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 50:
        Tween_Set(this->scale.get(), 0xA, 0.8f, 0.8f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    }
}

clMnHandleTask::clMnHandleTask(int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), state(STATE_OPENING), part(new clMnHandleFont(layer_)), list(new clMnTaskManager),
      scale(new clFloatCounter(0.0f)), x(89.0f), y(458.0f), counter(0) {
    PreloadResource(0x89B);
    PreloadResource(0x89C);
    PreloadResource(0x89D);
    PreloadResource(0x89E);
    PreloadResource(0x89F);
    Tween_Set(scale.get(), 0xA, 0.0f, 1.0f);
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
    if (self->state <= clMnHandleTask::STATE_OPEN) {
        Tween_Set(self->scale.get(), 0xF, 1.0f, 0.0f);
        self->state = clMnHandleTask::STATE_CLOSING;
    }
}

void clMnHandleTask::Update() {
    int i;
    const CountdownResStep *e = kHandleAnimSteps;
    int res = 0;
    for (i = 0; i < 13; i++, e++) {
        if (this->counter < e->threshold) {
            break;
        }
        res = e->resId;
    }
    ResCtrl ctrl;
    float s = Tween_GetValue(this->scale.get());
    ctrl.resId = res;
    ctrl.Show(this->x, this->y, 1.0f);
    ctrl.SetScale(s);
    SpriteHandle_DrawOnce(&ctrl, this->layer);
    this->part->SetPos(this->x, this->y);
    this->part->mul = s;
    this->part->Draw();
    this->scale->Step();
    if (this->scale->Done()) {
        switch (this->state) {
        case STATE_OPENING:
            this->state = STATE_OPEN;
            break;
        case STATE_OPEN:
            break;
        case STATE_CLOSING:
            this->finishState = 1;
            this->state = STATE_CLOSED;
            break;
        }
    }
    this->counter++;
    if (this->counter >= 60) {
        this->counter = 0;
    }
    this->list->Update();
}

void clMnHandleTask::Draw() {
    this->list->Draw();
}

clMnPedalFontRight::~clMnPedalFontRight() {
}

void clMnPedalFontRight::Draw() {
    int type = this->type;
    ResCtrl ctrl;
    float s = this->mul * Tween_GetValue(this->scale.get());
    float offX;
    float offY;
    int col = this->fade->Value() | ~0xFF;
    offY = -4.0f * s;
    offX = 0.0f;
    int res = 0x88D;
    if (type == 1) {
        res = 0x88E;
    } else if (type == 2) {
        res = 0x88F;
    }
    if (res == 0x88C) {
        offX += -56.0f * s;
    } else if (res == 0x88E) {
        offX += 70.0f * s;
    } else if (res == 0x88F) {
        offX += 84.0f * s;
    } else if (res == 0x890) {
        offX += -70.0f * s;
    } else if (res == 0x8A7) {
        offX += -70.0f * s;
    } else {
        offX += 61.0f * s;
    }
    ResCtrl_Clear(&ctrl);
    ctrl.resId = res;
    ctrl.Show(this->x + offX, this->y + offY, 1.0f);
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, this->layer);
    this->counter++;
    if (this->counter >= 120) {
        this->counter = 0;
    }
    bool repeat = 0;
    if (type == 0 || type == 1 || type == 2) {
        repeat = 1;
    }
    this->fade->Step();
    this->scale->Step();
    switch (this->counter) {
    case 0x0:
        Tween_Set(this->scale.get(), 0xA, 0.8f, 0.7f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0xA:
        Tween_Set(this->scale.get(), 0x10, 0.7f, 1.2f);
        this->fade->Set(0xCC, 0xFF, 0x10);
        break;
    case 0x1A:
        Tween_Set(this->scale.get(), 0xE, 1.2f, 0.7f);
        this->fade->Set(0xFF, 0xCC, 0xE);
        break;
    case 0x28:
        Tween_Set(this->scale.get(), 0xA, 0.7f, 0.8f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x32:
        Tween_Set(this->scale.get(), 0xA, 0.8f, 0.8f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x3C:
        if (repeat) {
            Tween_Set(this->scale.get(), 0xA, 0.8f, 0.7f);
            this->fade->Set(0xCC, 0xCC, 0xA);
        }
        break;
    case 0x46:
        if (repeat) {
            Tween_Set(this->scale.get(), 0x10, 0.7f, 1.2f);
            this->fade->Set(0xCC, 0xFF, 0x10);
        }
        break;
    case 0x56:
        if (repeat) {
            Tween_Set(this->scale.get(), 0xE, 1.2f, 0.7f);
            this->fade->Set(0xFF, 0xCC, 0xE);
        }
        break;
    case 0x64:
        if (repeat) {
            Tween_Set(this->scale.get(), 0xA, 0.7f, 0.8f);
            this->fade->Set(0xCC, 0xCC, 0xA);
        }
        break;
    case 0x6E:
        if (repeat) {
            Tween_Set(this->scale.get(), 0xA, 0.8f, 0.8f);
            this->fade->Set(0xCC, 0xCC, 0xA);
        }
        break;
    }
}

clMnPedalFontLeft::~clMnPedalFontLeft() {
}

void clMnPedalFontLeft::Draw() {
    int type;
    bool visible = 0;
    type = this->type;
    if (type == 3 || type == 4 || type == 5) {
        visible = 1;
    }
    ResCtrl ctrl;
    float s = this->mul * Tween_GetValue(this->scale.get());
    float offX;
    float offY;
    int col = this->fade->Value() | ~0xFF;
    offY = -4.0f * s;
    offX = 0.0f;
    int res = 0x88C;
    if (type == 4) {
        res = 0x890;
    } else if (type == 5) {
        res = 0x8A7;
    }
    if (res == 0x88C) {
        offX += -70.0f * s;
    } else if (res == 0x88E) {
        offX += 70.0f * s;
    } else if (res == 0x88F) {
        offX += 84.0f * s;
    } else if (res == 0x890) {
        offX += -70.0f * s;
    } else if (res == 0x8A7) {
        offX += -70.0f * s;
    } else {
        offX += 61.0f * s;
    }
    if (visible) {
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(this->x + offX, this->y + offY, 1.0f);
        ctrl.SetScale(s);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, this->layer);
    }
    this->counter++;
    if (this->counter >= 120) {
        this->counter = 0;
    }
    this->fade->Step();
    this->scale->Step();
    switch (this->counter) {
    case 0x3C:
        Tween_Set(this->scale.get(), 0xA, 0.8f, 0.7f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x46:
        Tween_Set(this->scale.get(), 0x10, 0.7f, 1.2f);
        this->fade->Set(0xCC, 0xFF, 0x10);
        break;
    case 0x56:
        Tween_Set(this->scale.get(), 0xE, 1.2f, 0.7f);
        this->fade->Set(0xFF, 0xCC, 0xE);
        break;
    case 0x64:
        Tween_Set(this->scale.get(), 0xA, 0.7f, 0.8f);
        this->fade->Set(0xCC, 0xCC, 0xA);
        break;
    case 0x6E:
        Tween_Set(this->scale.get(), 0x46, 0.8f, 0.8f);
        this->fade->Set(0xCC, 0xCC, 0x46);
        break;
    }
}

clMnPedalSprTask::clMnPedalSprTask(int type_, int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), state(STATE_OPENING), x(315.0f), y(457.0f), counter(0),
      partA(new clMnPedalFontRight(type_, layer_)), partB(new clMnPedalFontLeft(type_, layer_)),
      scale(new clFloatCounter(0.0f)), fade(new clIntCounter), resId(0x88B) {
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
    Tween_Set(scale.get(), 0xA, 0.0f, 1.0f);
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
    return dynamic_cast<clMnTimeLightsSpr *>(task);
}

static inline clMnTimeNumSpr *CastCountdownDigit(clMnTaskInterface *task) {
    return dynamic_cast<clMnTimeNumSpr *>(task);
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
    if (self->state <= clMnPedalSprTask::STATE_OPEN) {
        Tween_Set(self->scale.get(), 0xF, 1.0f, 0.0f);
        self->state = clMnPedalSprTask::STATE_CLOSING;
    }
}

void clMnPedalSprTask::Update() {
    int count;
    int type;
    int res;
    res = 0x883;
    type = this->type;
    count = this->counter;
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
        float s = Tween_GetValue(this->scale.get());
        int col;
        ResCtrl_Clear(&ctrl);
        ctrl.resId = res;
        ctrl.Show(this->x, this->y, 1.0f);
        ctrl.SetScale(s);
        SpriteHandle_DrawOnce(&ctrl, this->layer);
        switch (count) {
        case 0x12:
            this->resId = 0x88B;
            this->fade->Set(0, 0xFF, 0xC);
            break;
        case 0x4E:
            this->resId = 0x88A;
            this->fade->Set(0, 0xFF, 0xC);
            break;
        }
        col = this->fade->Value() | ~0xFF;
        ResCtrl_Clear(&ctrl);
        ctrl.resId = this->resId;
        ctrl.Show(this->x, this->y, 1.0f);
        ctrl.SetScale(s);
        ctrl.SetColor(col);
        SpriteHandle_DrawOnce(&ctrl, this->layer);
        this->partA->SetPos(this->x, this->y);
        this->partB->SetPos(this->x, this->y);
        this->partA->mul = s;
        this->partB->mul = s;
        this->partA->Draw();
        this->partB->Draw();
        this->fade->Step();
        if (this->fade->Done() && this->fade->Value() == 0xFF) {
            this->fade->Set(0xFF, 0, 0xE);
        }
        this->scale->Step();
        if (this->scale->Done()) {
            switch (this->state) {
            case STATE_OPENING:
                this->state = STATE_OPEN;
                break;
            case STATE_OPEN:
                break;
            case STATE_CLOSING:
                this->finishState = 1;
                this->state = STATE_CLOSED;
                break;
            }
        }
    }
    {
        int limit = 60;
        this->counter++;
        int c = this->counter;
        if (type == 3 || type == 4 || type == 5) {
            limit = 120;
        }
        if (c >= limit) {
            this->counter = 0;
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
    ResCtrl ctrl;
    float s = Tween_GetValue(this->scale.get());
    int col = (this->fade->Value() & 0xFF) | ~0xFF;
    int d;
    d = Fraction_GetDigit(this->seconds, 1);
    ResCtrl_Clear(&ctrl);
    ctrl.resId = kCountdownDigitResIds[d];
    {
        float px = kCountdownDigitOffsets[0][0] * s + this->x;
        float py = kCountdownDigitOffsets[0][1] * s + this->y;
        ctrl.Show(px, py, 1.0f);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, this->layer);
    d = Fraction_GetDigit(this->seconds, 0);
    ResCtrl_Clear(&ctrl);
    ctrl.resId = kCountdownDigitResIds[d];
    {
        float px = kCountdownDigitOffsets[1][0] * s + this->x;
        float py = kCountdownDigitOffsets[1][1] * s + this->y;
        ctrl.Show(px, py, 1.0f);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    SpriteHandle_DrawOnce(&ctrl, this->layer);
    this->scale->Step();
    this->fade->Step();
    if (this->scale->Done()) {
        if (1.2f == Tween_GetValue(this->scale.get())) {
            Tween_Set(this->scale.get(), 0x1E, 1.2f, 1.0f);
        } else {
            this->finishState = 1;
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
    ResCtrl c[2];
    float s = Tween_GetValue(this->scale.get());
    int col = this->fade->Value() | ~0xFF;
    c[0].resId = kCountdownLightResIds[this->index];
    c[1].resId = kCountdownLightResIds[this->index];
    c[1].mode = 3;
    c[0].SetScale(s);
    c[1].SetScale(s);
    float px = s * kCountdownLightOffsets[this->index][0] + this->x;
    float py = s * kCountdownLightOffsets[this->index][1] + this->y;
    c[0].Show(px, py, 1.0f);
    c[1].Show(px, py, 1.0f);
    switch (this->active) {
    case 1:
        c[1].SetColor(col);
        this->scale->Step();
        this->fade->Step();
        if (this->scale->Done()) {
            c[0].SetScale(1.0f);
            c[1].SetScale(1.0f);
            c[1].SetColor(0xFFFFFF00);
            this->fade->Set(0xFF, 0, 0x30);
            this->active = 2;
        }
        SpriteHandle_DrawOnce(&c[0], this->layer);
        SpriteHandle_DrawOnce(&c[1], this->layer);
        break;
    case 2:
        c[0].SetColor(col);
        this->fade->Step();
        if (this->fade->Done()) {
            c[0].SetColor(0xFFFFFF00);
            this->active = 3;
        }
        SpriteHandle_DrawOnce(&c[0], this->layer);
        break;
    case 3:
        this->active = 0;
        Tween_Set(this->scale.get(), 1, 1.0f, 1.0f);
        this->fade->Set(0, 0, 1);
        break;
    }
}

void clMnTimeLightsSpr::Draw() {
}

clMnTimeSprTask::clMnTimeSprTask(int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), layer(layer_), x(586.0f), y(55.0f),
      fade(new clIntCounter), timer(0), unused28(0) {
    FlowSceneList *l;
    int lay;
    int i;
    PreloadResource(0x869);
    for (i = 0; i < 15; i++) {
        l = list.get();
        lay = layer;
        l->Add(new clMnTimeLightsSpr(i, lay), 0);
        clMnTaskInterface *t = list->Find(i);
        if (t) {
            CastCountdownDot(t)->SetPos(x, y);
        }
    }
}

clMnTimeSprTask::~clMnTimeSprTask() {
    list->KillAll();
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
        clMnTaskInterface *t = self->list->Find(i);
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
    ResCtrl ctrl;
    if (this->timer > 0) {
        int frac;
        ctrl.resId = 0x869;
        ctrl.Show(this->x, this->y, 1.0f);
        SpriteHandle_DrawOnce(&ctrl, this->layer);
        frac = this->timer % 60;
        if (frac % 4 == 0) {
            clMnTaskInterface *t = this->list->Find(frac / 4);
            if (t) {
                clMnTimeLightsSpr *dot = CastCountdownDot(t);
                dot->active = 1;
                Tween_Set(dot->scale.get(), 8, 1.2f, 1.0f);
                dot->fade->Set(0xFF, 0, 8);
            }
        }
        if (frac == 0) {
            FlowSceneList *list;
            int secs = this->timer / 60;
            int id = secs + 10000;
            if (this->list->Find(id) == 0) {
                list = this->list.get();
                int layer = this->layer;
                list->Add(new clMnTimeNumSpr(id, layer, secs), 0);
                clMnTaskInterface *t = this->list->Find(id);
                if (t) {
                    CastCountdownDigit(t)->SetPos(this->x, this->y);
                }
            }
        }
    }
    if (this->finishState >= 2) {
        this->list->KillAll();
    }
    this->list->Update();
}

void clMnTimeSprTask::Draw() {
    this->list->Draw();
}
