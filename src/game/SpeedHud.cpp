/*
 * Three-digit gauge HUD part @ 0x80251CD0..0x802529C8 (vtable __vt__9clTimDisp).
 *
 * clCDispInterface (vtable __vt__16clCDispInterface, dtor __dt__16clCDispInterfaceFv) is the base. The gauge
 * slides in once the countdown reaches phase 2, shows the value with up to
 * three digits (resources 0xB2A + digit), and pops a GaugeMark (resource
 * 0xB35 + digit) whenever the low range value changes.
 */

#include "game/FlowScene.h"
#include "game/GameIds.h"

#include "game/types/Vec2.h"

extern "C" {
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/types/tween_set_order.h"
#include "game/clFloatCntScheduler.h"
}

/* Gauge origin per side (left, right) and the digit positions behind it. */
static const Vec2 sGaugeOrigin[2] = {
    { 64.0f, 27.0f },
    { 573.0f, 29.0f }
};
static const Vec2 sGaugeDigitPos[2][9] = {
    {
        { 94.0f, 59.0f },
        { 62.0f, 59.0f },
        { 30.0f, 59.0f },
        { 78.0f, 59.0f },
        { 46.0f, 59.0f },
        { -2.0000005f, 59.0f },
        { 64.0f, 59.0f },
        { -1.0f, 42.0f },
        { -1.0f, 42.0f }
    },
    {
        { 603.0f, 59.0f },
        { 571.0f, 59.0f },
        { 539.0f, 59.0f },
        { 587.0f, 59.0f },
        { 557.0f, 59.0f },
        { 544.0f, 59.0f },
        { 573.0f, 59.0f },
        { -1.0f, 42.0f },
        { -1.0f, 42.0f }
    }
};

#include "game/types/clCDispInterface.h"

struct GaugeMark {
    int sprite;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    unsigned char active;
    float x;
    GaugeMark(int layer)
        : scale(new clFloatCounter(0.0f)), fade(new clIntCounter), active(0), x(0.0f) {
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
        Tween_Set(scale.get(), 0x1E, 2.5f, 1.0f);
        fade->Set(-0x100, 0x100, 0x1E);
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
            scale->Step();
            fade->Step();
            if (scale->Done()) {
                Tween_Set(scale.get(), 1, 1.0f, 1.0f);
            }
            if (fade->Done()) {
                fade->Set(0xFF, 0xFF, 1);
            }
            SpriteHandle_SetCornerAlpha(sprite, fade->Value() < 0 ? 0 : (unsigned char)fade->Value());
            {
                unsigned char c = 0x100 - ((fade->Value() + 0x100) >> 1);
                SpriteHandle_SetRGB(sprite, c, c, c);
            }
            side = g_gameMode == GAMEMODE_TA ? 1 : 0;
            px = x + sGaugeDigitPos[side][6].x;
            s = Tween_GetValue(scale.get());
            SpriteHandle_SetPos(sprite, px, sGaugeDigitPos[side][6].y);
            SpriteHandle_SetScale(sprite, s, s);
            SpriteHandle_SetActiveFlag(sprite, 1);
            SpriteHandle_RecomputeCull(sprite);
        }
    }
};

#include "game/types/clTimDisp.h"

clTimDisp::clTimDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), slide(new clFloatCounter(0.0f)),
      digitScale(new clFloatCounter(0.0f)), iconScale(new clFloatCounter(0.0f)),
      value(0.0f), mark(0) {
    int i;
    PreloadResource(0xB29);
    PreloadResource(0xB34);
    PreloadResource(0xB2A);
    PreloadResource(0xB35);
    Tween_Set(slide.get(), 7, 220.0f, 0.0f);
    Tween_Set(digitScale.get(), 4, 0.9f, 1.08f);
    Tween_Set(iconScale.get(), 4, 1.0f, 1.2f);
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
    if (v > 999.0f) {
        v = 999.0f;
    }
    if (v < 0.0f) {
        v = 0.0f;
    }
    value = v;
}

void clTimDisp::Update() {
    int side;
    int j;
    int i;
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            state = STATE_POP_GROW;
            Tween_Set(digitScale.get(), 4, 0.9f, 1.08f);
            Tween_Set(iconScale.get(), 4, 1.0f, 1.2f);
        }
        break;
    case STATE_POP_GROW:
        digitScale->Step();
        iconScale->Step();
        if (digitScale->Done()) {
            state = STATE_POP_SHRINK;
            Tween_Set(digitScale.get(), 4, 1.08f, 0.9f);
            Tween_Set(iconScale.get(), 4, 1.2f, 1.0f);
        }
        break;
    case STATE_POP_SHRINK:
        digitScale->Step();
        iconScale->Step();
        if (digitScale->Done()) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_SLIDE_OUT:
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            for (j = 0; j < 4; j++) {
                SpriteHandle_SetActiveFlag(sprites[j], 0);
                SpriteHandle_RecomputeCull(sprites[j]);
            }
            return;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    }
    if (id > 0) {
        id--;
        if (id <= 0) {
            id = 0;
            state = STATE_SLIDE_OUT;
            Tween_Set(slide.get(), 7, 0.0f, 220.0f);
        }
    }
    {
        float off, x;
        float v = value;
        float ds, is;
        if (v > 6.0f) {
            low = 0;
            if (v >= 100.0f) {
                showDigits = 1;
            } else {
                showDigits = 0;
            }
        } else {
            showDigits = 0;
            low = 1;
        }
        side = 0;
        if (g_gameMode == GAMEMODE_TA) {
            side = 1;
        }
        if (side == 0) {
            off = Tween_GetValue(slide.get());
        } else {
            off = -Tween_GetValue(slide.get());
        }
        ds = Tween_GetValue(digitScale.get());
        is = Tween_GetValue(iconScale.get());
        {
            int res = 0xB29;
            if (low) {
                res = 0xB34;
            }
            x = sGaugeOrigin[side].x - off;
            SpriteLayer_SetResource(sprites[0], res);
            SpriteHandle_SetPos(sprites[0], x, sGaugeOrigin[side].y);
            SpriteHandle_SetScale(sprites[0], is, is);
            SpriteHandle_SetActiveFlag(sprites[0], 1);
            SpriteHandle_SetActiveFlag(sprites[3], 1);
        }
        if (showDigits) {
            for (int i = 0; i < 3; i++) {
                int d = Fraction_GetDigit((int)v, i);
                x = sGaugeDigitPos[side][i].x - off;
                SpriteLayer_SetResource(sprites[3 - i], d + 0xB2A);
                SpriteHandle_SetPos(sprites[3 - i], x, sGaugeDigitPos[side][i].y);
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
                x = sGaugeDigitPos[side][i + 3].x - off;
                SpriteLayer_SetResource(sprites[3 - i], d + 0xB2A);
                SpriteHandle_SetPos(sprites[3 - i], x, sGaugeDigitPos[side][i + 3].y);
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
    if (state < STATE_SLIDE_OUT) {
        id = n + 1;
    }
}
