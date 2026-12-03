/* Countdown HUD, retained after the result-popup class split. */
#include "game/FadeLogo.h"

extern "C" {
extern const int lbl_803C3E50[6];
extern const float lbl_806DAE60;
extern const float lbl_806DAE64;
extern const float lbl_806DAE68;
extern const float lbl_806DAE6C;
extern const float lbl_806DAE70;
extern const float lbl_806DAE74;
extern const float lbl_806DAE78;
extern const float lbl_806DAE7C;
extern const float lbl_806DAE80;
extern const float lbl_806DAE88;
extern const float lbl_806DAE8C;
extern const float lbl_806DAE90;
extern const float lbl_806DAE94;
extern int g_countdownPhase;
extern int g_gameMode;
void PreloadResource(int res);
void ReleaseResource(int res);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteLayer_SetResource(int sprite, int res);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
int Fraction_GetDigit(int value, int digit);
void Tachometer_SetDisplaySpeedRef(float v);
void Tachometer_SetMaxSpeedRef(float v);
}

/* ---- start countdown ---- */

#define CLCDISPINTERFACE_WEAK_TABLE
#include "game/types/clCDispInterface.h"
#include "game/types/CountPos.h"

static const CountPos countPos[2][6] = {
    {
        { 607.0f, 415.0f, 1.0f },
        { 544.0f, 413.0f, 1.0f },
        { 563.0f, 413.0f, 1.0f },
        { 579.0f, 413.0f, 1.0f },
        { 565.0f, 413.0f, 1.0f },
        { 625.0f, 413.0f, 1.0f },
    },
    {
        { 589.0f, 452.0f, 1.0f },
        { 526.0f, 450.0f, 1.0f },
        { 545.0f, 450.0f, 1.0f },
        { 561.0f, 450.0f, 1.0f },
        { 547.0f, 450.0f, 1.0f },
        { 607.0f, 450.0f, 1.0f },
    },
};

class clCoinDisp : public clCDispInterface {
public:
    int layer;
    int sprites[6];
    int state;
    int value;
    VHolder<clFloatCounter> slide;
    VHolder<clFloatCounter> zoom;
    clCoinDisp(int layer_);
    virtual ~clCoinDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetValue(int v);
};

/* Deferred code generation: definitions are in reverse address order. */
clCoinDisp::clCoinDisp(int layer_)
    : layer(layer_), state(-1), value(0), slide(new clFloatCounter(lbl_806DAE90)),
      zoom(new clFloatCounter(lbl_806DAE90)) {
    PreloadResource(0xB74);
    PreloadResource(0xB73);
    PreloadResource(0xBD4);
    slide.p->Set(lbl_806DAE94, lbl_806DAE90, 7);
    zoom.p->Set(lbl_806DAE88, lbl_806DAE88, 1);
    Tachometer_SetDisplaySpeedRef(slide.p->Value());
    if (g_gameMode == 2) {
        {
            ResCtrl a;
            a.resId = 0xBD4;
            sprites[4] = SpriteHandle_CreateDefault(&a, layer);
        }
        {
            ResCtrl b;
            b.resId = 0xBD5;
            sprites[5] = SpriteHandle_CreateDefault(&b, layer);
        }
    } else {
        sprites[4] = 0;
        sprites[5] = 0;
    }
    {
        ResCtrl c;
        c.resId = 0xB73;
        sprites[0] = SpriteHandle_CreateDefault(&c, layer);
    }
    {
        ResCtrl d;
        d.resId = 0xB74;
        sprites[1] = SpriteHandle_CreateDefault(&d, layer);
    }
    {
        ResCtrl e;
        e.resId = 0xB69;
        sprites[2] = SpriteHandle_CreateDefault(&e, layer);
        sprites[3] = SpriteHandle_CreateDefault(&e, layer);
    }
    for (int i = 0; i < 6; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

clCoinDisp::~clCoinDisp() {
    for (int i = 0; i < 6; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" clCoinDisp *clCoinDisp_Create(int layer) {
    return new clCoinDisp(layer);
}

extern "C" void clCoinDisp_Load(void) {
    PreloadResource(0xB74);
    PreloadResource(0xB73);
    PreloadResource(0xBD4);
}

void clCoinDisp::SetValue(int v) {
    if (v > 99) {
        v = 99;
    } else if (v < 0) {
        v = 0;
    }
    value = v;
}

void clCoinDisp::Update() {
    switch (state) {
    case -1:
        if (g_countdownPhase <= 3) {
            state = 0;
        }
        return;
    case 0:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 1;
        }
        break;
    case 1:
        if (g_countdownPhase <= 2) {
            zoom.p->Set(lbl_806DAE88, lbl_806DAE8C, 4);
            state = 2;
        }
        break;
    case 2:
        if (zoom.p->Done() && lbl_806DAE88 == zoom.p->Value()) {
            state = 3;
        }
        break;
    case 3:
        break;
    case 4:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 5;
            ReleaseResource(0xB74);
            ReleaseResource(0xB73);
            ReleaseResource(0xBD4);
            for (int i = 0; i < 6; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
            return;
        }
        break;
    case 5:
        return;
    }
    if (id > 0) {
        id--;
        if (id <= 0) {
            id = 0;
            state = 4;
            slide.p->Set(lbl_806DAE90, lbl_806DAE94, 7);
        }
    }
    if (state >= 5) {
        return;
    }
    float off = slide.p->Value();
    int big = 0;
    if (g_gameMode == 2) {
        big = 1;
    }
    SpriteLayer_SetResource(sprites[2], Fraction_GetDigit(value, 1) + 0xB69);
    SpriteLayer_SetResource(sprites[3], Fraction_GetDigit(value, 0) + 0xB69);
    for (int i = 0; i < 6; i++) {
        const CountPos *p = &countPos[big][i];
        float x = p->x - off;
        float s = p->scale * zoom.p->Value();
        SpriteHandle_SetPos(sprites[i], x, p->y);
        SpriteHandle_SetScale(sprites[i], s, s);
        SpriteHandle_SetActiveFlag(sprites[i], 1);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    Tachometer_SetDisplaySpeedRef(off);
    Tachometer_SetMaxSpeedRef(zoom.p->Value());
    zoom.p->Step();
    if (zoom.p->Done()) {
        float v = zoom.p->Value();
        if (lbl_806DAE8C == v) {
            zoom.p->Set(lbl_806DAE8C, lbl_806DAE88, 4);
        } else if (lbl_806DAE88 == v) {
            zoom.p->Set(lbl_806DAE88, lbl_806DAE88, 1);
        }
    }
}

void clCoinDisp::Draw() {
}

void clCoinDisp::Start(int n) {
    if (state < 4) {
        id = n + 1;
    }
}
