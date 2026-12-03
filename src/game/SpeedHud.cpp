/*
 * Three-digit gauge HUD part @ 0x80251CD0..0x802529C8 (__vt__9clCGameKP __vt__9clTimDisp).
 *
 * clCDispInterface (__vt__9clCGameKP __vt__16clCDispInterface, dtor __dt__16clCDispInterfaceFv) is the base. The gauge
 * slides in once the countdown reaches phase 2, shows the value with up to
 * three digits (resources 0xB2A + digit), and pops a GaugeMark (resource
 * 0xB35 + digit) whenever the low range value changes.
 */

#include "game/FlowScene.h"

#include "game/types/Vec2.h"

extern "C" {
extern const float lbl_806DC118;
extern const float lbl_806DC11C;
extern const float lbl_806DC120;
extern const float lbl_806DC124;
extern const float lbl_806DC128;
extern const float lbl_806DC12C;
extern const float lbl_806DC130;
extern const float lbl_806DC134;
extern const float lbl_806DC138;
extern const float lbl_806DC13C;
extern const Vec2 SpeedHud_rodata_803F10B0[2];
extern const Vec2 SpeedHud_rodata_803F10C0[2][9];
extern int g_countdownPhase;
extern int g_gameMode;
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_SetCornerAlpha(int sprite, unsigned char alpha);
void SpriteLayer_SetResource(int sprite, int id);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
void SpriteHandle_SetRGB(int sprite, unsigned char r, unsigned char g, unsigned char b);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
float Tween_GetValue(clCounterInterface *fader);
int TweenI_GetValue(clCounterInterface *fader);
int Fraction_GetDigit(int value, int digit);
void PreloadResource(int id);
}

#include "game/types/clCDispInterface.h"

struct GaugeMark {
    int sprite;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    unsigned char active;
    float x;
    GaugeMark(int layer)
        : scale(new clFloatCounter(lbl_806DC128)), fade(new clIntCounter), active(0), x(lbl_806DC128) {
        ResCtrl rc;
        rc.resId = 0xB35;
        rc.mode = 4;
        sprite = SpriteHandle_CreateDefault(&rc, layer);
        SpriteHandle_SetActiveFlag(sprite, 0);
        SpriteHandle_RecomputeCull(sprite);
    }
    ~GaugeMark() { SpriteHandle_Destroy(sprite); }
    void Start(int d) {
        active = 1;
        Tween_Set(scale.p, 0x1E, lbl_806DC138, lbl_806DC120);
        TweenI_Set(fade.p, -0x100, 0x100, 0x1E);
        if (d >= 0 && d <= 5) {
            SpriteLayer_SetResource(sprite, d + 0xB35);
        }
    }
    void Hide() {
        active = 0;
        SpriteHandle_SetActiveFlag(sprite, 0);
        SpriteHandle_RecomputeCull(sprite);
    }
    void Update() {
        if (active) {
            int side;
            float px, s;
            scale.p->Step();
            fade.p->Step();
            if (scale.p->Done()) {
                Tween_Set(scale.p, 1, lbl_806DC120, lbl_806DC120);
            }
            if (fade.p->Done()) {
                TweenI_Set(fade.p, 0xFF, 0xFF, 1);
            }
            SpriteHandle_SetCornerAlpha(sprite, TweenI_GetValue(fade.p) < 0 ? 0 : (unsigned char)TweenI_GetValue(fade.p));
            {
                unsigned char c = 0x100 - ((TweenI_GetValue(fade.p) + 0x100) >> 1);
                SpriteHandle_SetRGB(sprite, c, c, c);
            }
            side = g_gameMode == 1 ? 1 : 0;
            px = x + SpeedHud_rodata_803F10C0[side][6].x;
            s = Tween_GetValue(scale.p);
            SpriteHandle_SetPos(sprite, px, SpeedHud_rodata_803F10C0[side][6].y);
            SpriteHandle_SetScale(sprite, s, s);
            SpriteHandle_SetActiveFlag(sprite, 1);
            SpriteHandle_RecomputeCull(sprite);
        }
    }
};

struct clTimDisp : clCDispInterface {
    int layer;
    int sprites[4];
    int state;
    VHolder<clFloatCounter> slide;
    VHolder<clFloatCounter> digitScale;
    VHolder<clFloatCounter> iconScale;
    float value;
    unsigned char showDigits;
    unsigned char low;
    int lastDigit;
    GaugeMark *mark;
    clTimDisp(int layer_);
    ~clTimDisp();
    void SetValue(float v);
    virtual void Update();
    virtual void Draw();
    virtual void SetDelay(int n);
};

clTimDisp::clTimDisp(int layer_)
    : layer(layer_), state(-1), slide(new clFloatCounter(lbl_806DC128)),
      digitScale(new clFloatCounter(lbl_806DC128)), iconScale(new clFloatCounter(lbl_806DC128)),
      value(lbl_806DC128), mark(0) {
    int i;
    PreloadResource(0xB29);
    PreloadResource(0xB34);
    PreloadResource(0xB2A);
    PreloadResource(0xB35);
    Tween_Set(slide.p, 7, lbl_806DC12C, lbl_806DC128);
    Tween_Set(digitScale.p, 4, lbl_806DC118, lbl_806DC11C);
    Tween_Set(iconScale.p, 4, lbl_806DC120, lbl_806DC124);
    {
        ResCtrl rc;
        rc.resId = 0xB29;
        for (i = 0; i < 4; i++) {
            sprites[i] = SpriteHandle_CreateDefault(&rc, layer);
            SpriteHandle_SetActiveFlag(sprites[i], 0);
            SpriteHandle_RecomputeCull(sprites[i]);
        }
        mark = new GaugeMark(layer);
    }
}

clTimDisp::~clTimDisp() {
    for (int i = 0; i < 4; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
    delete mark;
}

extern "C" clTimDisp *clTimDisp_Create(int layer) {
    return new clTimDisp(layer);
}

void clTimDisp::SetValue(float v) {
    if (v > lbl_806DC13C) {
        v = lbl_806DC13C;
    }
    if (v < lbl_806DC128) {
        v = lbl_806DC128;
    }
    value = v;
}

void clTimDisp::Update() {
    int side;
    int j;
    int i;
    switch (state) {
    case -1:
        if (g_countdownPhase < 4) {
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
            state = 2;
            Tween_Set(digitScale.p, 4, lbl_806DC118, lbl_806DC11C);
            Tween_Set(iconScale.p, 4, lbl_806DC120, lbl_806DC124);
        }
        break;
    case 2:
        digitScale.p->Step();
        iconScale.p->Step();
        if (digitScale.p->Done()) {
            state = 3;
            Tween_Set(digitScale.p, 4, lbl_806DC11C, lbl_806DC118);
            Tween_Set(iconScale.p, 4, lbl_806DC124, lbl_806DC120);
        }
        break;
    case 3:
        digitScale.p->Step();
        iconScale.p->Step();
        if (digitScale.p->Done()) {
            state = 4;
        }
        break;
    case 4:
        break;
    case 5:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 6;
            for (j = 0; j < 4; j++) {
                SpriteHandle_SetActiveFlag(sprites[j], 0);
                SpriteHandle_RecomputeCull(sprites[j]);
            }
            return;
        }
        break;
    case 6:
        return;
    default:
        return;
    }
    if (id > 0) {
        id--;
        if (id <= 0) {
            id = 0;
            state = 5;
            Tween_Set(slide.p, 7, lbl_806DC128, lbl_806DC12C);
        }
    }
    {
        float off, x;
        float v = value;
        float ds, is;
        if (v > lbl_806DC130) {
            low = 0;
            if (v >= lbl_806DC134) {
                showDigits = 1;
            } else {
                showDigits = 0;
            }
        } else {
            showDigits = 0;
            low = 1;
        }
        side = 0;
        if (g_gameMode == 1) {
            side = 1;
        }
        if (side == 0) {
            off = Tween_GetValue(slide.p);
        } else {
            off = -Tween_GetValue(slide.p);
        }
        ds = Tween_GetValue(digitScale.p);
        is = Tween_GetValue(iconScale.p);
        {
            int res = 0xB29;
            if (low) {
                res = 0xB34;
            }
            x = SpeedHud_rodata_803F10B0[side].x - off;
            SpriteLayer_SetResource(sprites[0], res);
            SpriteHandle_SetPos(sprites[0], x, SpeedHud_rodata_803F10B0[side].y);
            SpriteHandle_SetScale(sprites[0], is, is);
            SpriteHandle_SetActiveFlag(sprites[0], 1);
            SpriteHandle_SetActiveFlag(sprites[3], 1);
        }
        if (showDigits) {
            for (int i = 0; i < 3; i++) {
                int d = Fraction_GetDigit((int)v, i);
                x = SpeedHud_rodata_803F10C0[side][i].x - off;
                SpriteLayer_SetResource(sprites[3 - i], d + 0xB2A);
                SpriteHandle_SetPos(sprites[3 - i], x, SpeedHud_rodata_803F10C0[side][i].y);
                SpriteHandle_SetScale(sprites[3 - i], ds, ds);
            }
            SpriteHandle_SetActiveFlag(sprites[1], 1);
            SpriteHandle_SetActiveFlag(sprites[2], 1);
        } else if (low) {
            int d = Fraction_GetDigit((int)v, 0);
            if (d != lastDigit) {
                mark->Start(d);
            }
            lastDigit = d;
            mark->x = -off;
            SpriteHandle_SetActiveFlag(sprites[3], 0);
            SpriteHandle_SetActiveFlag(sprites[1], 0);
            SpriteHandle_SetActiveFlag(sprites[2], 0);
        } else {
            for (i = 0; i < 2; i++) {
                int d = Fraction_GetDigit((int)v, i);
                x = SpeedHud_rodata_803F10C0[side][i + 3].x - off;
                SpriteLayer_SetResource(sprites[3 - i], d + 0xB2A);
                SpriteHandle_SetPos(sprites[3 - i], x, SpeedHud_rodata_803F10C0[side][i + 3].y);
                SpriteHandle_SetScale(sprites[3 - i], ds, ds);
            }
            SpriteHandle_SetActiveFlag(sprites[1], 0);
            SpriteHandle_SetActiveFlag(sprites[2], 1);
        }
    }
    if (!low) {
        mark->Hide();
    }
    mark->Update();
    for (int i = 0; i < 4; i++) {
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

void clTimDisp::Draw() {
}

void clTimDisp::SetDelay(int n) {
    if (state < 5) {
        id = n + 1;
    }
}
