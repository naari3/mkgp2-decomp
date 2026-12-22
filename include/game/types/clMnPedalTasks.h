#ifndef GAME_TYPES_CLMNPEDALTASKS_H
#define GAME_TYPES_CLMNPEDALTASKS_H

/* Pedal banner and its font sprites; shared legacy countdown views remain available. */

#include "game/FlowScene.h"
#include "game/types/clMnTaskInterface.h"

struct LObjList;

template <> struct VHolder<LObjList> {
    LObjList *p;
    VHolder() : p(0) {}
    VHolder(LObjList *q) : p(q) {}
    ~VHolder() throw();
    void Reset(LObjList *q) throw();
};
struct clCamera;

template <> struct VHolder<clCamera> {
    clCamera *p;
    VHolder() : p(0) {}
    VHolder(clCamera *q) : p(q) {}
    ~VHolder() throw();
    void Reset(clCamera *q) throw();
};


struct clMnPedalFontLeft;
struct clMnPedalFontRight;
struct clMnHandleFont;





extern "C" {
extern const float lbl_806DA878;
extern const float lbl_806DA87C;
extern const float lbl_806DA880;
extern const float lbl_806DA88C;
extern const float lbl_806DA890;
extern const float lbl_806DA894;
extern const float lbl_806DA898;
extern const float lbl_806DA884;
extern const float lbl_806DA888;
extern const int kCountdownDigitResIds[10];
extern const int kCountdownLightResIds[15];
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void PreloadResource(int id);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
float Tween_GetValue(clCounterInterface *fader);
int TweenI_GetValue(clCounterInterface *fader);
extern const float kCountdownLightOffsets[15][2];
extern const float kCountdownDigitOffsets[2][2];
void ResCtrl_Clear(ResCtrl *ctrl);
int Fraction_GetDigit(int value, int digit);
}

/* Sprite overlay drawn on top of clMnPedalSprTask (types 0..2). */
struct clMnPedalFontRight {
    void Draw();
    virtual ~clMnPedalFontRight();
    int type;
    int layer;
    int unused0C;
    float x;
    float y;
    float mul;
    int counter;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    clMnPedalFontRight(int type_, int layer_)
        : layer(layer_), unused0C(0), x(lbl_806DA880), y(lbl_806DA880), counter(0),
          scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter) {
        if (type_ <= -1 || type_ >= 6) {
            type = 0;
        } else {
            type = type_;
        }
        PreloadResource(0x88D);
        PreloadResource(0x88E);
        PreloadResource(0x88F);
        Tween_Set(scale.p, 0xA, lbl_806DA894, lbl_806DA898);
        TweenI_Set(fade.p, 0xCC, 0xCC, 0xA);
    }
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

/* Sprite overlay drawn on top of clMnPedalSprTask (types 3..5). */
struct clMnPedalFontLeft {
    void Draw();
    virtual ~clMnPedalFontLeft();
    int type;
    int layer;
    int unused0C;
    float x;
    float y;
    float mul;
    int counter;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    clMnPedalFontLeft(int type_, int layer_)
        : layer(layer_), unused0C(0), x(lbl_806DA880), y(lbl_806DA880), counter(0),
          scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter) {
        if (type_ <= -1 || type_ >= 6) {
            type = 0;
        } else {
            type = type_;
        }
        PreloadResource(0x88C);
        PreloadResource(0x890);
        PreloadResource(0x8A7);
        Tween_Set(scale.p, 0x46, lbl_806DA894, lbl_806DA894);
        TweenI_Set(fade.p, 0xCC, 0xCC, 0x46);
    }
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

#include "game/types/CountdownResStep.h"

extern "C" {
extern const CountdownResStep kPedalAnimSteps[14];



}

/* Animated countdown banner. */
struct clMnPedalSprTask : clMnTaskInterface {
    int type;
    int layer;
    int state;
    float x;
    float y;
    int counter;
    VHolder<clMnPedalFontRight> partA;
    VHolder<clMnPedalFontLeft> partB;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    int resId;
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
    clMnPedalSprTask(int type_, int layer_, int id);
    ~clMnPedalSprTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

/* The steering-wheel prompt (vtable __vt__14clMnHandleTask); built by
 * clMnHandleTask_Create, faded out by clMnHandleTask_Close. */
struct clMnHandleTask : clMnTaskInterface {
    int layer;
    int state;
    VHolder<clMnHandleFont> part;
    VHolder<FlowSceneList> list;
    VHolder<clFloatCounter> scale;
    float x;
    float y;
    int counter;
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
    clMnHandleTask(int layer_, int id);
    ~clMnHandleTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

extern "C" {
clMnHandleTask *clMnHandleTask_Create(int layer, int id);
void clMnHandleTask_Close(clMnHandleTask *self);
clMnPedalSprTask *clMnPedalSprTask_Create(int type, int layer, int id);
void clMnPedalSprTask_Close(clMnPedalSprTask *self);
}

#endif
