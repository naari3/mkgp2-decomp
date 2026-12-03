#ifndef GAME_TYPES_CLMNTIMESPRTASK_H
#define GAME_TYPES_CLMNTIMESPRTASK_H
#include "game/FlowCountdown.h"
#include "game/types/clMnTaskInterface.h"
/* One of the fifteen blinking timer dots (__vt__9clCGameKP __vt__17clMnTimeLightsSpr). */
struct clMnTimeLightsSpr : clMnTaskInterface {
    int active;
    int index;
    int layer;
    float x;
    float y;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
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
        PreloadResource(lbl_803C01C4[index]);
        Tween_Set(scale.p, 1, lbl_806DA878, lbl_806DA878);
        TweenI_Set(fade.p, 0, 0, 1);
    }
    ~clMnTimeLightsSpr();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

/* Big seconds numeral (__vt__9clCGameKP __vt__14clMnTimeNumSpr). */
struct clMnTimeNumSpr : clMnTaskInterface {
    int layer;
    float x;
    float y;
    int seconds;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
    clMnTimeNumSpr(int id, int layer_, int secs)
        : clMnTaskInterface(id), layer(layer_), x(lbl_806DA880), y(lbl_806DA880), seconds(secs),
          scale(new clFloatCounter(lbl_806DA880)), fade(new clIntCounter) {
        int i;
        int *res;
        if (secs < 0 || secs > 99) {
            seconds = 0;
        }
        for (i = 0, res = lbl_803C0200; i < 10; i++, res++) {
            PreloadResource(*res);
        }
        Tween_Set(scale.p, 0x1E, lbl_806DA878, lbl_806DA87C);
        TweenI_Set(fade.p, 0xFF, 0, 0x3C);
    }
    ~clMnTimeNumSpr();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

/* clMnTimeSprTask host (__vt__9clCGameKP __vt__15clMnTimeSprTask). */
struct clMnTimeSprTask : clMnTaskInterface {
    VHolder<FlowSceneList> list;
    int layer;
    float x;
    float y;
    VHolder<clIntCounter> fade;
    int timer;
    int field28;
    clMnTimeSprTask(int layer_, int id);
    ~clMnTimeSprTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

#endif
