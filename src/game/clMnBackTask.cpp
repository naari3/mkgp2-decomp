/*
 * Menu tasks @ 0x801FEBD8..0x80202180: the select background (clMnBackTask,
 * which fades in the 150cc model), the steering wheel and pedal prompt
 * animations (clMnHandle*, clMnPedal*) and the menu time-limit counter
 * (clMnTimeSprTask with its digits and lights).
 */

#include "game/clMnBackTask.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/ResCtrl.h"
#include "game/clNormal3D.h"
#include "game/types/clMnPedalTasks.h"
#include "game/GameIds.h"
#include "game/types/clCamera.h"
#include "game/types/LObjList.h"
#include "game/types/clNormal3D.h"
#include "game/clGame.h"
#include "sysdolphin/baselib/state.h"
#include "game/LObjList.h"
#include "game/Scene3D.h"

extern "C" {
/* The background files, the wheel and pedal animation steps and the time
 * counter tables open the unit's .rodata. */
const char *const kSelectBgFiles[4] = {
    "select_bg.dat", "select_bg_150.dat", "select_bg_G.dat", "select_bg_R.dat"
};
const AnimResStep kHandleAnimSteps[13] = {
    { 0, RES_SEL_WHEEL_0 + 2 },
    { 24, RES_SEL_WHEEL_0 + 3 },
    { 28, RES_SEL_WHEEL_0 + 4 },
    { 32, RES_SEL_WHEEL_0 + 5 },
    { 45, RES_SEL_WHEEL_0 + 4 },
    { 50, RES_SEL_WHEEL_0 + 3 },
    { 58, RES_SEL_WHEEL_0 + 2 },
    { 84, RES_SEL_WHEEL_0 + 1 },
    { 88, RES_SEL_WHEEL_0 },
    { 92, RES_SEL_WHEEL_0 + 6 },
    { 105, RES_SEL_WHEEL_0 },
    { 110, RES_SEL_WHEEL_0 + 1 },
    { 116, RES_SEL_WHEEL_0 + 2 }
};
const AnimResStep kPedalAnimSteps[14] = {
    { 0, RES_SEL_PEDALS_0 },
    { 10, RES_SEL_PEDALS_0 + 4 },
    { 14, RES_SEL_PEDALS_0 + 5 },
    { 18, RES_SEL_PEDALS_0 + 6 },
    { 40, RES_SEL_PEDALS_0 + 5 },
    { 44, RES_SEL_PEDALS_0 + 4 },
    { 50, RES_SEL_PEDALS_0 },
    { 60, RES_SEL_PEDALS_0 },
    { 70, RES_SEL_PEDALS_0 + 1 },
    { 74, RES_SEL_PEDALS_0 + 2 },
    { 78, RES_SEL_PEDALS_0 + 3 },
    { 100, RES_SEL_PEDALS_0 + 2 },
    { 104, RES_SEL_PEDALS_0 + 1 },
    { 110, RES_SEL_PEDALS_0 }
};
const float kCountdownLightOffsets[15][2] = {
    { -1.0f, -33.0f },
    { 13.0f, -31.0f },
    { 23.0f, -23.0f },
    { 30.0f, -12.0f },
    { 32.0f, 3.0f },
    { 28.0f, 16.0f },
    { 19.0f, 26.0f },
    { 6.0f, 32.0f },
    { -8.0f, 32.0f },
    { -20.0f, 26.0f },
    { -30.0f, 17.0f },
    { -33.0f, 4.0f },
    { -31.0f, -11.0f },
    { -25.0f, -23.0f },
    { -14.0f, -30.0f }
};
const int kCountdownLightResIds[15] = {
    RES_SEL_TIMER_LIGHT_0, RES_SEL_TIMER_LIGHT_0 + 1, RES_SEL_TIMER_LIGHT_0 + 2, RES_SEL_TIMER_LIGHT_0 + 3,
    RES_SEL_TIMER_LIGHT_0 + 4, RES_SEL_TIMER_LIGHT_0 + 5, RES_SEL_TIMER_LIGHT_0 + 6, RES_SEL_TIMER_LIGHT_0 + 7,
    RES_SEL_TIMER_LIGHT_0 + 8, RES_SEL_TIMER_LIGHT_0 + 9, RES_SEL_TIMER_LIGHT_0 + 10, RES_SEL_TIMER_LIGHT_0 + 11,
    RES_SEL_TIMER_LIGHT_0 + 12, RES_SEL_TIMER_LIGHT_0 + 13, RES_SEL_TIMER_LIGHT_0 + 14
};
const int kCountdownDigitResIds[10] = {
    RES_SEL_TIMER_DIGIT_0, RES_SEL_TIMER_DIGIT_0 + 1, RES_SEL_TIMER_DIGIT_0 + 2, RES_SEL_TIMER_DIGIT_0 + 3,
    RES_SEL_TIMER_DIGIT_0 + 4, RES_SEL_TIMER_DIGIT_0 + 5, RES_SEL_TIMER_DIGIT_0 + 6, RES_SEL_TIMER_DIGIT_0 + 7,
    RES_SEL_TIMER_DIGIT_0 + 8, RES_SEL_TIMER_DIGIT_0 + 9
};
const Vec2 kCountdownDigitOffsets[2] = {
    { -16.0f, 2.0f },
    { 14.0f, 2.0f }
};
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
          scale(new clFloatCounter), fade(new clIntCounter) {
        PreloadResource(RES_SEL_CAPTION_SELECT);
        scale->Set(0.8f, 0.7f, 10);
        fade->Set(204, 204, 10);
    }
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

/* Character-class 3D badge (vtable __vt__12clMnBackTask). */
struct clMnBackTask : clMnTaskInterface {
    std::auto_ptr<clCamera> scene;
    std::auto_ptr<LObjList> lobj;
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

inline void clNormal3D::SetModelAlpha(float a) { SetColorRGBA(0, 1.0f, 1.0f, 1.0f, a); }

clMnBackTask::clMnBackTask(int id) : clMnTaskInterface(id), fade(new clFloatCounter) {
    const char *name = kSelectBgFiles[0];
    ccClass = g_ccClass;
    scene.reset(new clCamera(name));
    lobj.reset(new LObjList(name, 1));
    model0.reset(new clNormal3D(name, 0));
    model0->SetAnimLoop(0.0f, 0, 0.5f);
    name = kSelectBgFiles[1];
    model1.reset(new clNormal3D(name, 1));
    model1->SetAnimLoop(0.0f, 0, 0.5f);
    if (ccClass != 0) {
        fade->Set(1.0f, 1.0f, 1);
        model1->SetColorRGBA(0, 1.0f, 1.0f, 1.0f, 1.0f);
    } else {
        fade->Set(0.0f, 0.0f, 1);
        model1->SetColorRGBA(0, 1.0f, 1.0f, 1.0f, 0.0f);
    }
}

clMnBackTask::~clMnBackTask() {}

extern "C" clMnTaskInterface *clMnBackTask_Create(int id) { return new clMnBackTask(id); }

void clMnBackTask::Finish() { delete this; }

/* Fades the 150 cc background model in or out over 10 frames when the
 * class changes, and animates both models. */
void clMnBackTask::Update() {
    int cc = g_ccClass;
    if (ccClass != cc) {
        if (cc != 0) {
            fade->Set(0.0f, 1.0f, 10);
        } else {
            fade->Set(1.0f, 0.0f, 10);
        }
        ccClass = cc;
    }
    {
        clNormal3D *m = model1.get();
        m->SetModelAlpha(fade->Value());
    }
    model0->Exec();
    model1->Exec();
    model0->DriveAnimMatrix();
    model1->DriveAnimMatrix();
    fade->Step();
}

/* Draws both background models through the menu camera and light. */
void clMnBackTask::Draw() {
    HSD_StateInvalidate(HSD_STATE_ALL);
    if (scene->Ready()) {
        lobj->ApplyForCObj();
        scene->DebugFlush();
        model0->RenderJObjTree(7);
        model1->RenderJObjTree(7);
        scene->Render();
    }
}

/* ASSUMED: a class nothing uses, dropped by the linker. Its constructor's
 * leftovers survive: the holder destructors for LObjList and clCamera, made
 * right after ~clMnHandleFont, and behind them the default constructor of
 * clFloatCounter for an array. Its name and the rest are not known. */
struct clDroppedBackTask {
    clFloatCounter *fades;
    std::auto_ptr<clCamera> scene;
    std::auto_ptr<LObjList> lobj;
    clDroppedBackTask();
};

clDroppedBackTask::clDroppedBackTask() : fades(new clFloatCounter[2]) {}

clMnHandleFont::~clMnHandleFont() {}

/* The "select" caption by the wheel, pulsing in size and brightness on a
 * 60-frame cycle. */
void clMnHandleFont::Draw() {
    ResCtrl ctrl;
    float s = mul * scale->Value();
    int col = fade->Value() | ~0xFF;
    ctrl.Clear();
    ctrl.resId = RES_SEL_CAPTION_SELECT;
    {
        float px = 60.0f * s + x;
        float py = -4.0f * s + y;
        ctrl.Show(px, py);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    ctrl.DrawOnce(layer);
    counter++;
    if (counter >= 60) {
        counter = 0;
    }
    fade->Step();
    scale->Step();
    switch (counter) {
    case 0:
        scale->Set(0.8f, 0.7f, 10);
        fade->Set(204, 204, 10);
        break;
    case 10:
        scale->Set(0.7f, 1.2f, 16);
        fade->Set(204, 255, 16);
        break;
    case 26:
        scale->Set(1.2f, 0.7f, 14);
        fade->Set(255, 204, 14);
        break;
    case 40:
        scale->Set(0.7f, 0.8f, 10);
        fade->Set(204, 204, 10);
        break;
    case 50:
        scale->Set(0.8f, 0.8f, 10);
        fade->Set(204, 204, 10);
        break;
    }
}

clMnHandleTask::clMnHandleTask(int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), state(STATE_OPENING), part(new clMnHandleFont(layer_)),
      list(new clMnTaskManager), scale(new clFloatCounter), x(89.0f), y(458.0f), counter(0) {
    PreloadResource(RES_SEL_WHEEL_0);
    PreloadResource(RES_SEL_WHEEL_0 + 1);
    PreloadResource(RES_SEL_WHEEL_0 + 2);
    PreloadResource(RES_SEL_WHEEL_0 + 3);
    PreloadResource(RES_SEL_WHEEL_0 + 4);
    scale->Set(0.0f, 1.0f, 10);
}

clMnHandleTask::~clMnHandleTask() {}

extern "C" clMnHandleTask *clMnHandleTask_Create(int layer, int id) { return new clMnHandleTask(layer, id); }

void clMnHandleTask::Finish() { delete this; }

void clMnHandleTask::Close() {
    if (state <= STATE_OPEN) {
        scale->Set(1.0f, 0.0f, 15);
        state = STATE_CLOSING;
    }
}

/* Draws the wheel turning by kHandleAnimSteps and its caption, opening and
 * closing by scale. The counter wraps at 60, so the steps from frame 84 on
 * (the turn the other way) never show (original_bugs.md); +5 is shown
 * without being preloaded. */
void clMnHandleTask::Update() {
    const AnimResStep *e = kHandleAnimSteps;
    int res = 0;
    for (int i = 0; i < 13; i++, e++) {
        if (counter < e->threshold) {
            break;
        }
        res = e->resId;
    }
    ResCtrl ctrl;
    float s = scale->Value();
    ctrl.resId = res;
    ctrl.Show(x, y);
    ctrl.SetScale(s);
    ctrl.DrawOnce(layer);
    part->SetPos(x, y);
    part->mul = s;
    part->Draw();
    scale->Step();
    if (scale->Done()) {
        switch (state) {
        case STATE_OPENING:
            state = STATE_OPEN;
            break;
        case STATE_OPEN:
            break;
        case STATE_CLOSING:
            finishState = 1;
            state = STATE_CLOSED;
            break;
        }
    }
    counter++;
    if (counter >= 60) {
        counter = 0;
    }
    list->Update();
}

void clMnHandleTask::Draw() { list->Draw(); }

clMnPedalFontRight::~clMnPedalFontRight() {}

/* The right caption: "skip" or "done" for those types, else "OK". It
 * pulses on a 120-frame cycle, twice for the OK, skip and done types and
 * once for the others, whose left caption pulses in the second half. The
 * offsets of the left captions are never used here. */
void clMnPedalFontRight::Draw() {
    int type = this->type;
    ResCtrl ctrl;
    float s = mul * scale->Value();
    float offX;
    int col = fade->Value() | ~0xFF;
    float offY = -4.0f * s;
    offX = 0.0f;
    int res = RES_SEL_CAPTION_OK;
    if (type == PEDALS_SKIP) {
        res = RES_SEL_CAPTION_SKIP;
    } else if (type == PEDALS_DONE) {
        res = RES_SEL_CAPTION_DONE;
    }
    if (res == RES_SEL_CAPTION_CANCEL) {
        offX += -56.0f * s;
    } else if (res == RES_SEL_CAPTION_SKIP) {
        offX += 70.0f * s;
    } else if (res == RES_SEL_CAPTION_DONE) {
        offX += 84.0f * s;
    } else if (res == RES_SEL_CAPTION_BACK) {
        offX += -70.0f * s;
    } else if (res == RES_SEL_CAPTION_ERASE) {
        offX += -70.0f * s;
    } else {
        offX += 61.0f * s;
    }
    ctrl.Clear();
    ctrl.resId = res;
    ctrl.Show(x + offX, y + offY);
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    ctrl.DrawOnce(layer);
    counter++;
    if (counter >= 120) {
        counter = 0;
    }
    bool repeat = 0;
    if (type == PEDALS_OK || type == PEDALS_SKIP || type == PEDALS_DONE) {
        repeat = 1;
    }
    fade->Step();
    scale->Step();
    switch (counter) {
    case 0:
        scale->Set(0.8f, 0.7f, 10);
        fade->Set(204, 204, 10);
        break;
    case 10:
        scale->Set(0.7f, 1.2f, 16);
        fade->Set(204, 255, 16);
        break;
    case 26:
        scale->Set(1.2f, 0.7f, 14);
        fade->Set(255, 204, 14);
        break;
    case 40:
        scale->Set(0.7f, 0.8f, 10);
        fade->Set(204, 204, 10);
        break;
    case 50:
        scale->Set(0.8f, 0.8f, 10);
        fade->Set(204, 204, 10);
        break;
    case 60:
        if (repeat) {
            scale->Set(0.8f, 0.7f, 10);
            fade->Set(204, 204, 10);
        }
        break;
    case 70:
        if (repeat) {
            scale->Set(0.7f, 1.2f, 16);
            fade->Set(204, 255, 16);
        }
        break;
    case 86:
        if (repeat) {
            scale->Set(1.2f, 0.7f, 14);
            fade->Set(255, 204, 14);
        }
        break;
    case 100:
        if (repeat) {
            scale->Set(0.7f, 0.8f, 10);
            fade->Set(204, 204, 10);
        }
        break;
    case 110:
        if (repeat) {
            scale->Set(0.8f, 0.8f, 10);
            fade->Set(204, 204, 10);
        }
        break;
    }
}

clMnPedalFontLeft::~clMnPedalFontLeft() {}

/* The left caption ("cancel", "back" or "erase"), shown only for those
 * types, pulsing in the second half of the 120-frame cycle. */
void clMnPedalFontLeft::Draw() {
    int type;
    bool visible = 0;
    type = this->type;
    if (type == PEDALS_CANCEL || type == PEDALS_BACK || type == PEDALS_ERASE) {
        visible = 1;
    }
    ResCtrl ctrl;
    float s = mul * scale->Value();
    float offX;
    int col = fade->Value() | ~0xFF;
    float offY = -4.0f * s;
    offX = 0.0f;
    int res = RES_SEL_CAPTION_CANCEL;
    if (type == PEDALS_BACK) {
        res = RES_SEL_CAPTION_BACK;
    } else if (type == PEDALS_ERASE) {
        res = RES_SEL_CAPTION_ERASE;
    }
    if (res == RES_SEL_CAPTION_CANCEL) {
        offX += -70.0f * s;
    } else if (res == RES_SEL_CAPTION_SKIP) {
        offX += 70.0f * s;
    } else if (res == RES_SEL_CAPTION_DONE) {
        offX += 84.0f * s;
    } else if (res == RES_SEL_CAPTION_BACK) {
        offX += -70.0f * s;
    } else if (res == RES_SEL_CAPTION_ERASE) {
        offX += -70.0f * s;
    } else {
        offX += 61.0f * s;
    }
    if (visible) {
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(x + offX, y + offY);
        ctrl.SetScale(s);
        ctrl.SetColor(col);
        ctrl.DrawOnce(layer);
    }
    counter++;
    if (counter >= 120) {
        counter = 0;
    }
    fade->Step();
    scale->Step();
    switch (counter) {
    case 60:
        scale->Set(0.8f, 0.7f, 10);
        fade->Set(204, 204, 10);
        break;
    case 70:
        scale->Set(0.7f, 1.2f, 16);
        fade->Set(204, 255, 16);
        break;
    case 86:
        scale->Set(1.2f, 0.7f, 14);
        fade->Set(255, 204, 14);
        break;
    case 100:
        scale->Set(0.7f, 0.8f, 10);
        fade->Set(204, 204, 10);
        break;
    case 110:
        scale->Set(0.8f, 0.8f, 70);
        fade->Set(204, 204, 70);
        break;
    }
}

clMnPedalSprTask::clMnPedalSprTask(int type_, int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), state(STATE_OPENING), x(315.0f), y(457.0f), counter(0),
      partA(new clMnPedalFontRight(type_, layer_)), partB(new clMnPedalFontLeft(type_, layer_)),
      scale(new clFloatCounter), fade(new clIntCounter), resId(RES_SEL_PEDALS_ACCEL_LIT) {
    if (type_ <= -1 || type_ >= 6) {
        type = 0;
    } else {
        type = type_;
    }
    PreloadResource(RES_SEL_PEDALS_0);
    PreloadResource(RES_SEL_PEDALS_0 + 1);
    PreloadResource(RES_SEL_PEDALS_0 + 2);
    PreloadResource(RES_SEL_PEDALS_0 + 3);
    PreloadResource(RES_SEL_PEDALS_0 + 4);
    PreloadResource(RES_SEL_PEDALS_0 + 5);
    PreloadResource(RES_SEL_PEDALS_0 + 6);
    PreloadResource(RES_SEL_PEDALS_BRAKE_LIT);
    PreloadResource(RES_SEL_PEDALS_ACCEL_LIT);
    PreloadResource(RES_SEL_CAPTION_CANCEL);
    PreloadResource(RES_SEL_CAPTION_OK);
    PreloadResource(RES_SEL_CAPTION_SKIP);
    PreloadResource(RES_SEL_CAPTION_BACK);
    scale->Set(0.0f, 1.0f, 10);
    fade->Set(0, 0, 1);
}

clMnPedalSprTask::~clMnPedalSprTask() {}

extern "C" clMnPedalSprTask *clMnPedalSprTask_Create(int type, int layer, int id) {
    return new clMnPedalSprTask(type, layer, id);
}

void clMnPedalSprTask::Finish() { delete this; }

void clMnPedalSprTask::Close() {
    if (state <= STATE_OPEN) {
        scale->Set(1.0f, 0.0f, 15);
        state = STATE_CLOSING;
    }
}

/* Draws the pedals stepping by kPedalAnimSteps with the lit accelerator at
 * frame 18 and the lit brake at frame 78, then both captions; the cycle is
 * 60 frames (the accelerator only) or 120 for the types with a left
 * caption. Opens and closes by scale. */
void clMnPedalSprTask::Update() {
    int count;
    int type;
    int res = RES_SEL_PEDALS_0;
    type = this->type;
    count = counter;
    switch (type) {
    case PEDALS_OK:
        for (int i = 0; i < 14; i++) {
            if (count < kPedalAnimSteps[i].threshold) {
                break;
            }
            res = kPedalAnimSteps[i].resId;
        }
        break;
    case PEDALS_CANCEL:
    case PEDALS_BACK:
    case PEDALS_ERASE:
        for (int i = 0; i < 14; i++) {
            if (count < kPedalAnimSteps[i].threshold) {
                break;
            }
            res = kPedalAnimSteps[i].resId;
        }
        break;
    case PEDALS_SKIP:
        for (int i = 0; i < 14; i++) {
            if (count < kPedalAnimSteps[i].threshold) {
                break;
            }
            res = kPedalAnimSteps[i].resId;
        }
        break;
    case PEDALS_DONE:
        for (int i = 0; i < 14; i++) {
            if (count < kPedalAnimSteps[i].threshold) {
                break;
            }
            res = kPedalAnimSteps[i].resId;
        }
        break;
    }
    {
        ResCtrl ctrl;
        float s = scale->Value();
        int col;
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(x, y);
        ctrl.SetScale(s);
        ctrl.DrawOnce(layer);
        switch (count) {
        case 18:
            resId = RES_SEL_PEDALS_ACCEL_LIT;
            fade->Set(0, 255, 12);
            break;
        case 78:
            resId = RES_SEL_PEDALS_BRAKE_LIT;
            fade->Set(0, 255, 12);
            break;
        }
        col = fade->Value() | ~0xFF;
        ctrl.Clear();
        ctrl.resId = resId;
        ctrl.Show(x, y);
        ctrl.SetScale(s);
        ctrl.SetColor(col);
        ctrl.DrawOnce(layer);
        partA->SetPos(x, y);
        partB->SetPos(x, y);
        partA->mul = s;
        partB->mul = s;
        partA->Draw();
        partB->Draw();
        fade->Step();
        if (fade->Done() && fade->Value() == 0xFF) {
            fade->Set(255, 0, 14);
        }
        scale->Step();
        if (scale->Done()) {
            switch (state) {
            case STATE_OPENING:
                state = STATE_OPEN;
                break;
            case STATE_OPEN:
                break;
            case STATE_CLOSING:
                finishState = 1;
                state = STATE_CLOSED;
                break;
            }
        }
    }
    {
        int limit = 60;
        counter++;
        int c = counter;
        if (type == PEDALS_CANCEL || type == PEDALS_BACK || type == PEDALS_ERASE) {
            limit = 120;
        }
        if (c >= limit) {
            counter = 0;
        }
    }
}

void clMnPedalSprTask::Draw() {}

clMnTimeNumSpr::~clMnTimeNumSpr() {}

void clMnTimeNumSpr::Finish() { delete this; }

/* The two digits of the seconds left, popping from 1.2 and done once the
 * shrink ends. */
void clMnTimeNumSpr::Update() {
    ResCtrl ctrl;
    float s = scale->Value();
    int col = (fade->Value() & 0xFF) | ~0xFF;
    int d = Fraction_GetDigit(seconds, 1);
    ctrl.Clear();
    ctrl.resId = kCountdownDigitResIds[d];
    {
        float px = kCountdownDigitOffsets[0].x * s + x;
        float py = kCountdownDigitOffsets[0].y * s + y;
        ctrl.Show(px, py);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    ctrl.DrawOnce(layer);
    d = Fraction_GetDigit(seconds, 0);
    ctrl.Clear();
    ctrl.resId = kCountdownDigitResIds[d];
    {
        float px = kCountdownDigitOffsets[1].x * s + x;
        float py = kCountdownDigitOffsets[1].y * s + y;
        ctrl.Show(px, py);
    }
    ctrl.SetScale(s);
    ctrl.SetColor(col);
    ctrl.DrawOnce(layer);
    scale->Step();
    fade->Step();
    if (scale->Done()) {
        if (1.2f == scale->Value()) {
            scale->Set(1.2f, 1.0f, 30);
        } else {
            finishState = 1;
        }
    }
}

void clMnTimeNumSpr::Draw() {}

clMnTimeLightsSpr::~clMnTimeLightsSpr() {}

void clMnTimeLightsSpr::Finish() { delete this; }

/* One of the 15 lights around the timer: pops in, then fades out over 48
 * frames. */
void clMnTimeLightsSpr::Update() {
    ResCtrl c[2];
    float s = scale->Value();
    int col = fade->Value() | ~0xFF;
    c[0].resId = kCountdownLightResIds[index];
    c[1].resId = kCountdownLightResIds[index];
    c[1].mode = RESCTRL_TEV_TINT;
    c[0].SetScale(s);
    c[1].SetScale(s);
    float px = s * kCountdownLightOffsets[index][0] + x;
    float py = s * kCountdownLightOffsets[index][1] + y;
    c[0].Show(px, py);
    c[1].Show(px, py);
    switch (active) {
    case TIMELIGHT_POP:
        c[1].SetColor(col);
        scale->Step();
        fade->Step();
        if (scale->Done()) {
            c[0].SetScale(1.0f);
            c[1].SetScale(1.0f);
            c[1].SetColor(0xFFFFFF00);
            fade->Set(255, 0, 48);
            active = TIMELIGHT_FADE;
        }
        c[0].DrawOnce(layer);
        c[1].DrawOnce(layer);
        break;
    case TIMELIGHT_FADE:
        c[0].SetColor(col);
        fade->Step();
        if (fade->Done()) {
            c[0].SetColor(0xFFFFFF00);
            active = TIMELIGHT_RESET;
        }
        c[0].DrawOnce(layer);
        break;
    case TIMELIGHT_RESET:
        active = TIMELIGHT_OFF;
        scale->Set(1.0f, 1.0f, 1);
        fade->Set(0, 0, 1);
        break;
    }
}

void clMnTimeLightsSpr::Draw() {}

clMnTimeSprTask::clMnTimeSprTask(int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), layer(layer_), x(586.0f), y(55.0f), fade(new clIntCounter),
      timer(0), unused28(0) {
    clMnTaskManager *l;
    int lay;
    PreloadResource(RES_SEL_TIMER_RING);
    for (int i = 0; i < 15; i++) {
        l = list.get();
        lay = layer;
        l->Add(new clMnTimeLightsSpr(i, lay), 0);
        clMnTaskInterface *t = list->Find(i);
        if (t) {
            dynamic_cast<clMnTimeLightsSpr *>(t)->SetPos(x, y);
        }
    }
}

clMnTimeSprTask::~clMnTimeSprTask() { list->KillAll(); }

extern "C" clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id) { return new clMnTimeSprTask(layer, id); }

void clMnTimeSprTask::Finish() { delete this; }

void clMnTimeSprTask::SetPos(float px, float py) {
    x = px;
    y = py;
    for (int i = 0; i < 15; i++) {
        clMnTaskInterface *t = list->Find(i);
        if (t) {
            dynamic_cast<clMnTimeLightsSpr *>(t)->SetPos(x, y);
        }
    }
}

void clMnTimeSprTask::SetTimer(int t) {
    if (t < 0 || t > 5999) {
        t = 0;
    }
    timer = t;
}

/* While time is left: the ring, a light popping every 4 frames around the
 * second, and the seconds number at each new second. */
void clMnTimeSprTask::Update() {
    ResCtrl ctrl;
    if (timer > 0) {
        ctrl.resId = RES_SEL_TIMER_RING;
        ctrl.Show(x, y);
        ctrl.DrawOnce(this->layer);
        int frac = timer % 60;
        if (frac % 4 == 0) {
            clMnTaskInterface *t = this->list->Find(frac / 4);
            if (t) {
                clMnTimeLightsSpr *dot = dynamic_cast<clMnTimeLightsSpr *>(t);
                dot->active = TIMELIGHT_POP;
                dot->scale->Set(1.2f, 1.0f, 8);
                dot->fade->Set(255, 0, 8);
            }
        }
        if (frac == 0) {
            clMnTaskManager *list;
            int secs = timer / 60;
            int id = secs + 10000;
            if (this->list->Find(id) == 0) {
                list = this->list.get();
                int layer = this->layer;
                list->Add(new clMnTimeNumSpr(id, layer, secs), 0);
                clMnTaskInterface *t = this->list->Find(id);
                if (t) {
                    (dynamic_cast<clMnTimeNumSpr *>(t))->SetPos(x, y);
                }
            }
        }
    }
    if (finishState >= 2) {
        this->list->KillAll();
    }
    this->list->Update();
}

void clMnTimeSprTask::Draw() { list->Draw(); }
