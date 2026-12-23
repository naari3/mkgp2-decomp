#ifndef GAME_TYPES_CLMNTIMESPRTASK_H
#define GAME_TYPES_CLMNTIMESPRTASK_H
#include "game/FlowCountdown.h"
#include "game/types/clMnTaskInterface.h"
/* One of the fifteen blinking timer dots (vtable __vt__17clMnTimeLightsSpr). */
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
        : clMnTaskInterface(idx), active(0), layer(layer_), x(lbl_806DA880), y(lbl_806DA880),
          scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter) {
        if (idx < 0 || idx > 14) {
            index = 0;
        } else {
            index = idx;
        }
        PreloadResource(kCountdownLightResIds[index]);
        Tween_Set(scale.get(), 1, lbl_806DA878, lbl_806DA878);
        fade->Set(0, 0, 1);
    }
    ~clMnTimeLightsSpr();
    virtual void Finish();
    virtual void Update();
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
        : clMnTaskInterface(id), layer(layer_), x(lbl_806DA880), y(lbl_806DA880), seconds(secs),
          scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter) {
        int i;
        const int *res;
        if (secs < 0 || secs > 99) {
            seconds = 0;
        }
        for (i = 0, res = kCountdownDigitResIds; i < 10; i++, res++) {
            PreloadResource(*res);
        }
        Tween_Set(scale.get(), 0x1E, lbl_806DA878, lbl_806DA87C);
        fade->Set(0xFF, 0, 0x3C);
    }
    ~clMnTimeNumSpr();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

/* clMnTimeSprTask host (vtable __vt__15clMnTimeSprTask). */
struct clMnTimeSprTask : clMnTaskInterface {
    std::auto_ptr<FlowSceneList> list;
    int layer;
    float x;
    float y;
    std::auto_ptr<clIntCounter> fade;
    int timer;
    int unused28;
    clMnTimeSprTask(int layer_, int id);
    ~clMnTimeSprTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

#endif
