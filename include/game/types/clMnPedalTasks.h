#ifndef GAME_TYPES_CLMNPEDALTASKS_H
#define GAME_TYPES_CLMNPEDALTASKS_H

#include "game/FlowCountdown.h"
#include "game/clMnBackTask.h"
#include "game/FlowScene.h"
#include "game/types/clMnTaskInterface.h"
#include "game/GameIds.h"
#include "game/SpriteHandle.h"
#include "game/clFloatCntScheduler.h"
#include "game/types/AnimResStep.h"

/* Pedal banner and its font sprites; shared legacy countdown views remain available. */

struct LObjList;

struct clCamera;

struct clMnPedalFontLeft;
struct clMnPedalFontRight;
struct clMnHandleFont;

/* What the pedals do, for the caption under them: the accelerator's on the
 * right for the first three, the brake's on the left for the others. */
enum PedalPrompt {
    PEDALS_OK,     /* RES_SEL_CAPTION_OK, and so on */
    PEDALS_SKIP,
    PEDALS_DONE,
    PEDALS_CANCEL,
    PEDALS_BACK,
    PEDALS_ERASE
};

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
          scale(new clFloatCounter), fade(new clIntCounter) {
        if (type_ <= -1 || type_ >= 6) {
            type = 0;
        } else {
            type = type_;
        }
        PreloadResource(RES_SEL_CAPTION_OK);
        PreloadResource(RES_SEL_CAPTION_SKIP);
        PreloadResource(RES_SEL_CAPTION_DONE);
        scale.get()->Set(0.8f, 0.7f, 0xA);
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
          scale(new clFloatCounter), fade(new clIntCounter) {
        if (type_ <= -1 || type_ >= 6) {
            type = 0;
        } else {
            type = type_;
        }
        PreloadResource(RES_SEL_CAPTION_CANCEL);
        PreloadResource(RES_SEL_CAPTION_BACK);
        PreloadResource(RES_SEL_CAPTION_ERASE);
        scale.get()->Set(0.8f, 0.8f, 0x46);
        fade->Set(0xCC, 0xCC, 0x46);
    }
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

/* Animated countdown banner. */
struct clMnPedalSprTask : clMnTaskInterface {
    /* state: scales in, stays until Close, scales out */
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
    void Close();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

/* The steering-wheel prompt (vtable __vt__14clMnHandleTask); built by
 * clMnHandleTask_Create, faded out by Close. */
struct clMnHandleTask : clMnTaskInterface {
    /* state: scales in, stays until Close, scales out */
    enum State {
        STATE_OPENING = 0,
        STATE_OPEN = 1,
        STATE_CLOSING = 2,
        STATE_CLOSED = 3
    };
    int layer;
    int state;
    std::auto_ptr<clMnHandleFont> part;
    std::auto_ptr<clMnTaskManager> list;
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
    void Close();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

extern "C" {
clMnHandleTask *clMnHandleTask_Create(int layer, int id);
}

#endif
