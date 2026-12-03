#ifndef GAME_FLOWCOUNTDOWN_H
#define GAME_FLOWCOUNTDOWN_H

/* Countdown timer display tasks (0x801FEBD8..0x80200044). */

#include "game/FlowScene.h"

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
extern int lbl_803C0200[10];
extern int lbl_803C01C4[15];
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void PreloadResource(int id);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
float Tween_GetValue(clCounterInterface *fader);
int TweenI_GetValue(clCounterInterface *fader);
extern float lbl_803C014C[15][2];
extern float lbl_803C0228[2][2];
void ResCtrl_Clear(ResCtrl *ctrl);
int Fraction_GetDigit(int value, int digit);
}

/* One of the fifteen blinking timer dots (__vt__9clCGameKP __vt__17clMnTimeLightsSpr). */
struct CountdownDot : clMnTaskInterface {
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
    CountdownDot(int idx, int layer_)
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
    ~CountdownDot();
    virtual void _key3();
};

/* Big seconds numeral (__vt__9clCGameKP __vt__14clMnTimeNumSpr). */
struct CountdownDigit : clMnTaskInterface {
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
    CountdownDigit(int id, int layer_, int secs)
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
    ~CountdownDigit();
    virtual void _key3();
};

/* Countdown host (__vt__9clCGameKP __vt__15clMnTimeSprTask). */
struct Countdown : clMnTaskInterface {
    VHolder<FlowSceneList> list;
    int layer;
    float x;
    float y;
    VHolder<clIntCounter> fade;
    int timer;
    int pad_28;
    Countdown(int layer_, int id);
    ~Countdown();
    virtual void _key3();
};

/* Sprite overlay drawn on top of CountdownBanner (types 0..2). */
struct BannerPartA {
    virtual ~BannerPartA();
    virtual void _key();
    int type;
    int layer;
    int field0C;
    float x;
    float y;
    float mul;
    int counter;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    BannerPartA(int type_, int layer_)
        : layer(layer_), field0C(0), x(lbl_806DA880), y(lbl_806DA880), counter(0),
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

/* Sprite overlay drawn on top of CountdownBanner (types 3..5). */
struct BannerPartB {
    virtual ~BannerPartB();
    virtual void _key();
    int type;
    int layer;
    int field0C;
    float x;
    float y;
    float mul;
    int counter;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    BannerPartB(int type_, int layer_)
        : layer(layer_), field0C(0), x(lbl_806DA880), y(lbl_806DA880), counter(0),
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
extern CountdownResStep lbl_803C00DC[14];
void Draw__18clMnPedalFontRightFv(BannerPartA *part);
void Draw__17clMnPedalFontLeftFv(BannerPartB *part);

}

/* Animated "time up"-style banner (0x801FFAC0). */
struct CountdownBanner : clMnTaskInterface {
    int type;
    int layer;
    int state;
    float x;
    float y;
    int counter;
    VHolder<BannerPartA> partA;
    VHolder<BannerPartB> partB;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    int resId;
    CountdownBanner(int type_, int layer_, int id);
    ~CountdownBanner();
    virtual void _key3();
};

#endif
