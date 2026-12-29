#ifndef GAME_TYPES_CLMNTIMESPRTASK_H
#define GAME_TYPES_CLMNTIMESPRTASK_H
#include "game/FlowCountdown.h"
/* One of the fifteen blinking timer dots (vtable __vt__17clMnTimeLightsSpr). */
/* clMnTimeLightsSpr::active: one countdown light's blink. */
enum TimeLightStep {
    TIMELIGHT_OFF = 0,
    TIMELIGHT_POP = 1,   /* the tint grows in (set by clMnTimeSprTask) */
    TIMELIGHT_FADE = 2,  /* the light fades out (48 frames) */
    TIMELIGHT_RESET = 3  /* the counters go back to rest, then off */
};

struct clMnTimeLightsSpr : clMnTaskInterface {
    int active;
    int index;
    int layer;
    float x;
    float y;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
    clMnTimeLightsSpr(int idx, int layer_)
        : clMnTaskInterface(idx), active(TIMELIGHT_OFF), layer(layer_), x(0.0f), y(0.0f),
          scale(new clFloatCounter), fade(new clIntCounter) {
        if (idx < 0 || idx > 14) {
            index = 0;
        } else {
            index = idx;
        }
        PreloadResource(kCountdownLightResIds[index]);
        scale->Set(1.0f, 1.0f, 1);
        fade->Set(0, 0, 1);
    }
    ~clMnTimeLightsSpr();
    virtual void Finish();
    virtual void run();
    virtual void Draw();
};

/* Big seconds numeral (vtable __vt__14clMnTimeNumSpr). */
struct clMnTimeNumSpr : clMnTaskInterface {
    int layer;
    float x;
    float y;
    int seconds;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
    clMnTimeNumSpr(int id, int layer_, int secs)
        : clMnTaskInterface(id), layer(layer_), x(0.0f), y(0.0f), seconds(secs),
          scale(new clFloatCounter), fade(new clIntCounter) {
        int i;
        const int *res;
        if (secs < 0 || secs > 99) {
            seconds = 0;
        }
        for (i = 0, res = kCountdownDigitResIds; i < 10; i++, res++) {
            PreloadResource(*res);
        }
        scale->Set(1.0f, 1.2f, 0x1E);
        fade->Set(0xFF, 0, 0x3C);
    }
    ~clMnTimeNumSpr();
    virtual void Finish();
    virtual void run();
    virtual void Draw();
};

/* clMnTimeSprTask host (vtable __vt__15clMnTimeSprTask). */
struct clMnTimeSprTask : clMnTaskInterface {
    /* Ids in list: the lights count from 0, the numbers from here by the
     * second they show. */
    enum { TASK_SECONDS = 10000 };
    std::auto_ptr<clMnTaskManager> list;
    int layer;
    float x;
    float y;
    std::auto_ptr<clIntCounter> fade;
    int timer;
    int unused28;
    clMnTimeSprTask(int layer_, int id);
    ~clMnTimeSprTask();
    void SetPos(float x, float y);
    void SetTimer(int timer);
    virtual void Finish();
    virtual void run();
    virtual void Draw();
};

#endif
