#ifndef GAME_TYPES_CLMNPEDALTASKS_H
#define GAME_TYPES_CLMNPEDALTASKS_H

/* Pedal banner and its font sprites; shared legacy countdown views remain available. */

#include "game/FlowScene.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/VHolder.h"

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
extern const int kCountdownDigitResIds[10];
extern const int kCountdownLightResIds[15];
unsigned char SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
#include "game/SpriteHandle.h"
#include "game/types/tween_set_order.h"
#include "game/clFloatCntScheduler.h"
extern const float kCountdownLightOffsets[15][2];
extern const float kCountdownDigitOffsets[2][2];
void ResCtrl_Clear(ResCtrl *ctrl);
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
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    clMnPedalFontRight(int type_, int layer_)
        : layer(layer_), unused0C(0), x(0.0f), y(0.0f), counter(0),
          scale(new clFloatCounter(0.0f)), fade(new clIntCounter) {
        if (type_ <= -1 || type_ >= 6) {
            type = 0;
        } else {
            type = type_;
        }
        PreloadResource(0x88D);
        PreloadResource(0x88E);
        PreloadResource(0x88F);
        Tween_Set(scale.get(), 0xA, 0.8f, 0.7f);
        fade->Set(0xCC, 0xCC, 0xA);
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
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    clMnPedalFontLeft(int type_, int layer_)
        : layer(layer_), unused0C(0), x(0.0f), y(0.0f), counter(0),
          scale(new clFloatCounter(0.0f)), fade(new clIntCounter) {
        if (type_ <= -1 || type_ >= 6) {
            type = 0;
        } else {
            type = type_;
        }
        PreloadResource(0x88C);
        PreloadResource(0x890);
        PreloadResource(0x8A7);
        Tween_Set(scale.get(), 0x46, 0.8f, 0.8f);
        fade->Set(0xCC, 0xCC, 0x46);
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
    /* state: scales in, stays until _Close, scales out */
    enum State {
        STATE_OPENING = 0,
        STATE_OPEN = 1,
        STATE_CLOSING = 2,
        STATE_CLOSED = 3
    };
    int type;
    int layer;
    int state;
    float x;
    float y;
    int counter;
    std::auto_ptr<clMnPedalFontRight> partA;
    std::auto_ptr<clMnPedalFontLeft> partB;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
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
    /* state: scales in, stays until _Close, scales out */
    enum State {
        STATE_OPENING = 0,
        STATE_OPEN = 1,
        STATE_CLOSING = 2,
        STATE_CLOSED = 3
    };
    int layer;
    int state;
    std::auto_ptr<clMnHandleFont> part;
    std::auto_ptr<FlowSceneList> list;
    std::auto_ptr<clFloatCounter> scale;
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
