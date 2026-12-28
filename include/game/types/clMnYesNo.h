#ifndef GAME_TYPES_CLMNYESNO_H
#define GAME_TYPES_CLMNYESNO_H

#include "game/types/clMnYesNoSupport.h"
#include "game/GameIds.h"
#include "game/types/YesNoPos.h"
#include "game/SpriteHandle.h"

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

extern const YesNoPos g_yesNoArrowStartPos;

}

struct ResCtrl;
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
    clMnYesNoInterface(int kind_, bool yes, int layer_, int id);
    ~clMnYesNoInterface();

    void Animate();
    void Close();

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
        c.Clear();
        c.resId = res;
        c.SetColor(col);
        c.SetScaleXY(scaleX, scaleY);
        c.Show(px, py, 1.0f);
        c.DrawOnce(lay);
    }

    /* The button's place in a window of this kind. */
    void Place(int kind, float px) {
        if (kind == 0xD) {
            x = px;
            y = 242.0f;
        } else {
            x = px;
            y = 262.0f;
        }
    }
    void SetSelected(bool sel) {
        if (selected != sel) {
            if (sel) {
                fade.get()->Set(0.0f, (-1.0f), 5);
                pulse.get()->Set(0.8f, 0.73f, 5);
                zoomX.get()->Set(1.0f, 1.06f, 0xF);
                zoomY.get()->Set(1.0f, 1.04f, 0xF);
            } else {
                fade.get()->Set(20.0f, 30.0f, 5);
                pulse.get()->Set(1.0f, 1.06f, 5);
                zoomX.get()->Set(1.0f, 1.0f, 1);
                zoomY.get()->Set(1.0f, 1.0f, 1);
            }
        }
        selected = sel;
    }
    float ButtonX(float offset) const;
    float ButtonY(float offset) const;
    void PlaceButton(ResCtrl &c, unsigned int col, float ox, float oy);
    float SpriteX(float offset) const;
    float SpriteY(float offset) const;
    void PlaceButtonSprite(ResCtrl &c, unsigned int col, float ox, float oy);
    float SlidingX(float offset, float slide) const;
};

/* Draws resource res of a clMnYesNoInterface member function at (ox, oy) in button space. */
#define YN_PUT(c, res, col, ox, oy, lay) \
    c.Clear();                    \
    c.resId = res;                      \
    Place(c, col, ox, oy);              \
    c.DrawOnce(lay)

/* Same as clMnYesNoInterface::SetSelected, with the condition re-evaluated in place. */
#define YESNO_SET_SELECTED(b, cond)                                                     \
    do {                                                                                \
        if ((b)->selected != (bool)(cond)) {                                            \
            if (cond) {                                                                 \
                ((b)->fade.get())->Set(0.0f, (-1.0f), 5);                \
                ((b)->pulse.get())->Set(0.8f, 0.73f, 5);                \
                ((b)->zoomX.get())->Set(1.0f, 1.06f, 0xF);            \
                ((b)->zoomY.get())->Set(1.0f, 1.04f, 0xF);            \
            } else {                                                                    \
                ((b)->fade.get())->Set(20.0f, 30.0f, 5);                \
                ((b)->pulse.get())->Set(1.0f, 1.06f, 5);                \
                ((b)->zoomX.get())->Set(1.0f, 1.0f, 1);              \
                ((b)->zoomY.get())->Set(1.0f, 1.0f, 1);              \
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
    bool creditReady; /* no more coins needed: the button shows its own text */
    void FadePrompt(unsigned char on);
    clMnSelYes(int kind_, int layer_) : clMnYesNoInterface(kind_, 1, layer_, 0), promptActive(0), showText(1),
        fader70(new clIntCounter), fader74(new clFloatCounter), fader78(new clFloatCounter) {
        PreloadResource(RES_SEL3_YES);
        PreloadResource(RES_SEL3_GLOW);
        fader70->Set(0, 0, 1);
        fader74.get()->Set(0.5f, 0.5f, 1);
        fader78.get()->Set(0.5f, 0.5f, 1);
        texts = new TextManager[2];
        texts[0].font = 1;
        texts[0].SetTexture(text0);
        texts[1].font = 1;
        texts[1].SetTexture(text1);
        creditReady = 0;
    }
    ~clMnSelYes();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void DrawCredits();
    void DrawLabel();
    void DrawBackground();
};

struct clMnSelNo : clMnYesNoInterface {
    TextManager *texts;
    bool showText;
    clMnSelNo(int kind_, int layer_) : clMnYesNoInterface(kind_, 0, layer_, 1), showText(1) {
        PreloadResource(RES_SEL3_NO);
        texts = new TextManager[2];
        texts[0].font = 1;
        texts[0].SetTexture(text0);
        texts[1].font = 1;
        texts[1].SetTexture(text1);
    }
    ~clMnSelNo();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void DrawLabel();
    void DrawButtonSprites();
};

struct clMnCdAllowDraw : clMnTaskInterface {
    std::auto_ptr<clFloatCounter> offset;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clFloatCounter> alpha;
    int layer;
    float x;
    float y;
    unsigned char toRight;  /* moves right; 0: moves left, drawn mirrored */
    clMnCdAllowDraw(int id, int layer_, float x_, float y_, unsigned char toRight_)
        : clMnTaskInterface(id), offset(new clFloatCounter), scale(new clFloatCounter), alpha(new clFloatCounter),
          layer(layer_), x(x_), y(y_), toRight(toRight_) {
        offset.get()->Set(0.0f, 32.0f, 0x14);
        scale.get()->Set(0.8f, 1.0f, 0xA);
        alpha.get()->Set(0.0f, 1.0f, 0xA);
    }
    ~clMnCdAllowDraw();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

struct clMnCdAllow : clMnTaskInterface {
    std::auto_ptr<clMnTaskManager> list;
    std::auto_ptr<clIntCounter> timer;
    int layer;
    float x;
    float y;
    bool visible;
    clMnCdAllow(int layer_)
        : clMnTaskInterface(0xA), list(new clMnTaskManager), timer(new clIntCounter), layer(layer_),
          x(g_yesNoArrowStartPos.x), y(g_yesNoArrowStartPos.y), visible(1) {
        PreloadResource(RES_SEL_ARROW_RIGHT_ORANGE);
        timer->Set(0, 0x3C, 0x3C);
    }
    ~clMnCdAllow();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

struct clMnYesNoWindow : clMnTaskInterface {
    std::auto_ptr<clMnTaskManager> list;
    int layer;
    int kind;
    int choice;
    unsigned char promptActive;
    clMnYesNoWindow(int kind_, unsigned char defYes, int layer_, int id);
    ~clMnYesNoWindow();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    /* A step of the constructor (ASSUMED), expanded there: without it the
     * constructor has over 30 statements, and then clMnYesNoWindow_Create
     * would be expanded in YesNo_Open. */
    inline void InitButtons(int kind_);
};

#endif
