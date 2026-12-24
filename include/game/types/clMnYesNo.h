#ifndef GAME_TYPES_CLMNYESNO_H
#define GAME_TYPES_CLMNYESNO_H

#include "game/types/clMnYesNoSupport.h"

/*
 * Two-choice selector (0x80204474..0x80207324): clMnYesNoWindow owns a task list
 * holding the two option buttons and a blinking cursor.
 *
 *   clMnTaskInterface
 *     clMnYesNoWindow    (vtable __vt__15clMnYesNoWindow, size 0x24)
 *     clMnCdAllow  (vtable __vt__11clMnCdAllow, size 0x28)
 *     clMnCdAllowDraw   (vtable __vt__15clMnCdAllowDraw, size 0x2C)
 *     clMnYesNoInterface  (ctor __ct__18clMnYesNoInterfaceFibii, vtable __vt__18clMnYesNoInterface, size 0x6C)
 *       clMnSelYes (vtable __vt__10clMnSelYes, size 0x84)
 *       clMnSelNo (vtable __vt__9clMnSelNo, size 0x74)
 */

extern "C" {

#include "game/types/YesNoPos.h"
extern const YesNoPos lbl_806DAAF8;

#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
unsigned char PreloadResource(int id);
int ReleaseResource(int id);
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
    std::auto_ptr<clFloatCounter> fade;
    float x;
    float y;
    float slideX;
    float slideY;
    float scale;
    float scaleX;
    float scaleY;
    int alpha;
    bool selected;
    std::auto_ptr<clFloatCounter> appear;
    std::auto_ptr<clFloatCounter> offX;
    std::auto_ptr<clFloatCounter> offY;
    std::auto_ptr<clIntCounter> alphaF;
    std::auto_ptr<clFloatCounter> pulse;
    std::auto_ptr<clFloatCounter> zoomX;
    std::auto_ptr<clFloatCounter> zoomY;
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
        c.Show(ox * scaleX + (x + slideX), oy * scaleY + (y + slideY), 1.0f);
    }
    /* Draws resource res at the absolute position (px, py). */
    void PutAbs(ResCtrl &c, int res, unsigned int col, float px, float py, int lay) {
        ResCtrl_Clear(&c);
        c.resId = res;
        c.SetColor(col);
        c.SetScaleXY(scaleX, scaleY);
        c.Show(px, py, 1.0f);
        SpriteHandle_DrawOnce(&c, lay);
    }

    void SetSelected(bool sel) {
        if (selected != sel) {
            if (sel) {
                Tween_Set(fade.get(), 5, 0.0f, (-1.0f));
                Tween_Set(pulse.get(), 5, 0.8f, 0.73f);
                Tween_Set(zoomX.get(), 0xF, 1.0f, 1.06f);
                Tween_Set(zoomY.get(), 0xF, 1.0f, 1.04f);
            } else {
                Tween_Set(fade.get(), 5, 20.0f, 30.0f);
                Tween_Set(pulse.get(), 5, 1.0f, 1.06f);
                Tween_Set(zoomX.get(), 1, 1.0f, 1.0f);
                Tween_Set(zoomY.get(), 1, 1.0f, 1.0f);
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
                Tween_Set((b)->fade.get(), 5, 0.0f, (-1.0f));                \
                Tween_Set((b)->pulse.get(), 5, 0.8f, 0.73f);                \
                Tween_Set((b)->zoomX.get(), 0xF, 1.0f, 1.06f);            \
                Tween_Set((b)->zoomY.get(), 0xF, 1.0f, 1.04f);            \
            } else {                                                                    \
                Tween_Set((b)->fade.get(), 5, 20.0f, 30.0f);                \
                Tween_Set((b)->pulse.get(), 5, 1.0f, 1.06f);                \
                Tween_Set((b)->zoomX.get(), 1, 1.0f, 1.0f);              \
                Tween_Set((b)->zoomY.get(), 1, 1.0f, 1.0f);              \
            }                                                                           \
        }                                                                               \
        (b)->selected = (cond);                                                         \
    } while (0)

struct clMnSelYes : clMnYesNoInterface {
    unsigned char promptActive;
    unsigned char showText;
    std::auto_ptr<clIntCounter> fader70;
    std::auto_ptr<clFloatCounter> fader74;
    std::auto_ptr<clFloatCounter> fader78;
    TextManager *texts;
    bool noCredits;
    clMnSelYes(int kind_, int layer_) : clMnYesNoInterface(kind_, 1, layer_, 0), promptActive(0), showText(1),
        fader70(new clIntCounter), fader74(new clFloatCounter(0.0f)), fader78(new clFloatCounter(0.0f)) {
        PreloadResource(0x729);
        PreloadResource(0x730);
        fader70->Set(0, 0, 1);
        Tween_Set(fader74.get(), 1, 0.5f, 0.5f);
        Tween_Set(fader78.get(), 1, 0.5f, 0.5f);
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
    std::auto_ptr<clFloatCounter> offset;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clFloatCounter> alpha;
    int layer;
    float x;
    float y;
    unsigned char flag;
    clMnCdAllowDraw(int id, int layer_, float x_, float y_, unsigned char flag_)
        : clMnTaskInterface(id), offset(new clFloatCounter(0.0f)), scale(new clFloatCounter(0.0f)), alpha(new clFloatCounter(0.0f)),
          layer(layer_), x(x_), y(y_), flag(flag_) {
        Tween_Set(offset.get(), 0x14, 0.0f, 32.0f);
        Tween_Set(scale.get(), 0xA, 0.8f, 1.0f);
        Tween_Set(alpha.get(), 0xA, 0.0f, 1.0f);
    }
    ~clMnCdAllowDraw();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

struct clMnCdAllow : clMnTaskInterface {
    std::auto_ptr<FlowSceneList> list;
    std::auto_ptr<clIntCounter> timer;
    int layer;
    float x;
    float y;
    bool visible;
    clMnCdAllow(int layer_)
        : clMnTaskInterface(0xA), list(new clMnTaskManager), timer(new clIntCounter), layer(layer_),
          x(lbl_806DAAF8.x), y(lbl_806DAAF8.y), visible(1) {
        PreloadResource(0x8A3);
        timer->Set(0, 0x3C, 0x3C);
    }
    ~clMnCdAllow();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

struct clMnYesNoWindow : clMnTaskInterface {
    void PrintPoolStrings();
    std::auto_ptr<FlowSceneList> list;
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
