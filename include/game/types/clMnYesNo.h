#ifndef GAME_TYPES_CLMNYESNO_H
#define GAME_TYPES_CLMNYESNO_H

#include "game/types/clMnYesNoSupport.h"

/*
 * Two-choice selector (0x80204474..0x80207324): clMnYesNoWindow owns a task list
 * holding the two option buttons and a blinking cursor.
 *
 *   clMnTaskInterface
 *     clMnYesNoWindow    (__vt__9clCGameKP __vt__15clMnYesNoWindow, size 0x24)
 *     clMnCdAllow  (__vt__9clCGameKP __vt__11clMnCdAllow, size 0x28)
 *     clMnCdAllowDraw   (__vt__9clCGameKP __vt__15clMnCdAllowDraw, size 0x2C)
 *     clMnYesNoInterface  (ctor __ct__18clMnYesNoInterfaceFibii, __vt__9clCGameKP __vt__18clMnYesNoInterface, size 0x6C)
 *       clMnSelYes (__vt__9clCGameKP __vt__10clMnSelYes, size 0x84)
 *       clMnSelNo (__vt__9clCGameKP __vt__9clMnSelNo, size 0x74)
 */

extern "C" {
extern const float lbl_806DAB10;
extern const float lbl_806DAB14;
extern const float lbl_806DAB18;
extern const float lbl_806DAB1C;
extern const float lbl_806DAB20;
extern const float lbl_806DAB24;
extern const float lbl_806DAB28;
extern const float lbl_806DAB2C;
extern const float lbl_806DAB30;
extern const float lbl_806DAB40;
extern const float lbl_806DAB44;
extern const float lbl_806DAB48;
extern const float lbl_806DAB4C;
extern const float lbl_806DAB50;
extern const float lbl_806DAB54;

#include "game/types/YesNoPos.h"
extern const YesNoPos lbl_806DAAF8;

#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
int TweenI_GetValue(clCounterInterface *fader);
void PreloadResource(int id);
void ReleaseResource(int id);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void ResCtrl_Clear(ResCtrl *ctrl);
}

struct clMnYesNoInterface : clMnTaskInterface {
    int layer;
    int kind;
    int buttonRes;
    const char *text0;
    const char *text1;
    int state;
    VHolder<clFloatCounter> fade;
    float x;
    float y;
    float slideX;
    float slideY;
    float scale;
    float scaleX;
    float scaleY;
    int alpha;
    bool selected;
    VHolder<clFloatCounter> appear;
    VHolder<clFloatCounter> offX;
    VHolder<clFloatCounter> offY;
    VHolder<clIntCounter> alphaF;
    VHolder<clFloatCounter> pulse;
    VHolder<clFloatCounter> zoomX;
    VHolder<clFloatCounter> zoomY;
    clMnYesNoInterface(int kind_, bool flag, int layer_, int id);
    ~clMnYesNoInterface();

    void Animate();

    unsigned int Color() {
        int c = 0x7FFFFF;
        if (selected) {
            c = -1;
        }
        return (c & ~0xFF) | alpha;
    }
    /* Fills colour, scale and the (ox, oy) button-space position of c. */
    void Place(ResCtrl &c, unsigned int col, float ox, float oy) {
        c.SetColor(col);
        c.SetScaleXY(scaleX, scaleY);
        c.Show(ox * scaleX + (x + slideX), oy * scaleY + (y + slideY), lbl_806DAB20);
    }
    /* Draws resource res at the absolute position (px, py). */
    void PutAbs(ResCtrl &c, int res, unsigned int col, float px, float py, int lay) {
        ResCtrl_Clear(&c);
        c.resId = res;
        c.SetColor(col);
        c.SetScaleXY(scaleX, scaleY);
        c.Show(px, py, lbl_806DAB20);
        SpriteHandle_DrawOnce(&c, lay);
    }

    void SetSelected(bool sel) {
        if (selected != sel) {
            if (sel) {
                Tween_Set(fade.p, 5, lbl_806DAB10, lbl_806DAB14);
                Tween_Set(pulse.p, 5, lbl_806DAB18, lbl_806DAB1C);
                Tween_Set(zoomX.p, 0xF, lbl_806DAB20, lbl_806DAB24);
                Tween_Set(zoomY.p, 0xF, lbl_806DAB20, lbl_806DAB28);
            } else {
                Tween_Set(fade.p, 5, lbl_806DAB2C, lbl_806DAB30);
                Tween_Set(pulse.p, 5, lbl_806DAB20, lbl_806DAB24);
                Tween_Set(zoomX.p, 1, lbl_806DAB20, lbl_806DAB20);
                Tween_Set(zoomY.p, 1, lbl_806DAB20, lbl_806DAB20);
            }
        }
        selected = sel;
    }
};



/* Draws resource res of a clMnYesNoInterface member function at (ox, oy) in button space. */
#define YN_PUT(c, res, col, ox, oy, lay) \
    ResCtrl_Clear(&c);                    \
    c.resId = res;                      \
    Place(c, col, ox, oy);              \
    SpriteHandle_DrawOnce(&c, lay)

/* Same as clMnYesNoInterface::SetSelected, with the condition re-evaluated in place. */
#define YESNO_SET_SELECTED(b, cond)                                                     \
    do {                                                                                \
        if ((b)->selected != (bool)(cond)) {                                            \
            if (cond) {                                                                 \
                Tween_Set((b)->fade.p, 5, lbl_806DAB10, lbl_806DAB14);                \
                Tween_Set((b)->pulse.p, 5, lbl_806DAB18, lbl_806DAB1C);                \
                Tween_Set((b)->zoomX.p, 0xF, lbl_806DAB20, lbl_806DAB24);            \
                Tween_Set((b)->zoomY.p, 0xF, lbl_806DAB20, lbl_806DAB28);            \
            } else {                                                                    \
                Tween_Set((b)->fade.p, 5, lbl_806DAB2C, lbl_806DAB30);                \
                Tween_Set((b)->pulse.p, 5, lbl_806DAB20, lbl_806DAB24);                \
                Tween_Set((b)->zoomX.p, 1, lbl_806DAB20, lbl_806DAB20);              \
                Tween_Set((b)->zoomY.p, 1, lbl_806DAB20, lbl_806DAB20);              \
            }                                                                           \
        }                                                                               \
        (b)->selected = (cond);                                                         \
    } while (0)

struct clMnSelYes : clMnYesNoInterface {
    unsigned char promptActive;
    unsigned char showText;
    VHolder<clIntCounter> fader70;
    VHolder<clFloatCounter> fader74;
    VHolder<clFloatCounter> fader78;
    TextManager *texts;
    bool noCredits;
    clMnSelYes(int kind_, int layer_) : clMnYesNoInterface(kind_, 1, layer_, 0), promptActive(0), showText(1),
        fader70(new clIntCounter), fader74(new clFloatCounter(lbl_806DAB10)), fader78(new clFloatCounter(lbl_806DAB10)) {
        PreloadResource(0x729);
        PreloadResource(0x730);
        TweenI_Set(fader70.p, 0, 0, 1);
        Tween_Set(fader74.p, 1, lbl_806DAB40, lbl_806DAB40);
        Tween_Set(fader78.p, 1, lbl_806DAB40, lbl_806DAB40);
        texts = new TextManager[2];
        texts[0].font = 1;
        TexMgr_SetTexture(&texts[0], text0);
        texts[1].font = 1;
        TexMgr_SetTexture(&texts[1], text1);
        noCredits = 0;
    }
    ~clMnSelYes();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void DrawCredits();
    void DrawLabel();
};

struct clMnSelNo : clMnYesNoInterface {
    TextManager *texts;
    bool showText;
    clMnSelNo(int kind_, int layer_) : clMnYesNoInterface(kind_, 0, layer_, 1), showText(1) {
        PreloadResource(0x72A);
        texts = new TextManager[2];
        texts[0].font = 1;
        TexMgr_SetTexture(&texts[0], text0);
        texts[1].font = 1;
        TexMgr_SetTexture(&texts[1], text1);
    }
    ~clMnSelNo();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void DrawLabel();
};

struct clMnCdAllowDraw : clMnTaskInterface {
    VHolder<clFloatCounter> offset;
    VHolder<clFloatCounter> scale;
    VHolder<clFloatCounter> alpha;
    int layer;
    float x;
    float y;
    unsigned char flag;
    clMnCdAllowDraw(int id, int layer_, float x_, float y_, unsigned char flag_)
        : clMnTaskInterface(id), offset(new clFloatCounter(lbl_806DAB10)), scale(new clFloatCounter(lbl_806DAB10)), alpha(new clFloatCounter(lbl_806DAB10)),
          layer(layer_), x(x_), y(y_), flag(flag_) {
        Tween_Set(offset.p, 0x14, lbl_806DAB10, lbl_806DAB54);
        Tween_Set(scale.p, 0xA, lbl_806DAB18, lbl_806DAB20);
        Tween_Set(alpha.p, 0xA, lbl_806DAB10, lbl_806DAB20);
    }
    ~clMnCdAllowDraw();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

struct clMnCdAllow : clMnTaskInterface {
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> timer;
    int layer;
    float x;
    float y;
    bool visible;
    clMnCdAllow(int layer_)
        : clMnTaskInterface(0xA), list(new clMnTaskManager), timer(new clIntCounter), layer(layer_),
          x(lbl_806DAAF8.x), y(lbl_806DAAF8.y), visible(1) {
        PreloadResource(0x8A3);
        TweenI_Set(timer.p, 0, 0x3C, 0x3C);
    }
    ~clMnCdAllow();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

struct clMnYesNoWindow : clMnTaskInterface {
    void PrintPoolStrings();
    VHolder<FlowSceneList> list;
    int layer;
    int kind;
    int choice;
    unsigned char promptActive;
    clMnYesNoWindow(int kind_, unsigned char defYes, int layer_, int id);
    ~clMnYesNoWindow();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

#endif
