/*
 * clTimDisp, the race HUD's time-left display @ 0x80251CD0..0x802529C8
 * (vtable __vt__9clTimDisp; HudManager feeds it the seconds left through
 * SetValue).
 *
 * clCDispInterface (vtable __vt__16clCDispInterface, dtor __dt__16clCDispInterfaceFv) is the base. The
 * display slides in once the countdown reaches phase 2 and shows the seconds
 * with two or three digits (RES_TIME_DIGIT_0 + digit); in the last six
 * seconds a large LastSecondsDigit (RES_LAST_DIGIT_0 + digit) pops each time
 * the second changes.
 */

#include "game/FlowScene.h"
#include "game/GameIds.h"
#include "game/types/Vec2.h"
#include "game/types/clCDispInterface.h"
#include "game/types/clTimDisp.h"

extern "C" {
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/clFloatCntScheduler.h"
}

/* The display's resources: the icon in front of the digits (another one in
 * the last six seconds) and the first of the ten digits of each size. */
enum TimDispResource {
    RES_TIME_ICON = 0xB29,
    RES_TIME_DIGIT_0 = 0xB2A,
    RES_TIME_ICON_LAST = 0xB34,
    RES_LAST_DIGIT_0 = 0xB35
};

/* The display's origin per side (left; right in time attack) and the digit
 * positions behind it. */
static const Vec2 sTimerOrigin[2] = {
    { 64.0f, 27.0f },
    { 573.0f, 29.0f }
};
static const Vec2 sTimerDigitPos[2][9] = {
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

struct LastSecondsDigit {
    int sprite;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    unsigned char active;
    float x;
    LastSecondsDigit(int layer)
        : scale(new clFloatCounter), fade(new clIntCounter), active(0), x(0.0f) {
        ResCtrl rc;
        rc.resId = RES_LAST_DIGIT_0;
        rc.mode = RESCTRL_TEV_ADD;
        sprite = rc.CreateHandle(layer);
        SpriteHandle_SetActiveFlag(sprite, 0);
        SpriteHandle_RecomputeCull(sprite);
    }
    ~LastSecondsDigit() { SpriteHandle_Destroy(sprite); }
    void Start(int d) {
        active = 1;
        scale->Set(2.5f, 1.0f, 0x1E);
        fade->Set(-0x100, 0x100, 0x1E);
        if (d >= 0 && d <= 5) {
            SpriteLayer_SetResource(sprite, d + RES_LAST_DIGIT_0);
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
                scale->Set(1.0f, 1.0f, 1);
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
            px = x + sTimerDigitPos[side][6].x;
            s = scale->Value();
            SpriteHandle_SetPos(sprite, px, sTimerDigitPos[side][6].y);
            SpriteHandle_SetScale(sprite, s, s);
            SpriteHandle_SetActiveFlag(sprite, 1);
            SpriteHandle_RecomputeCull(sprite);
        }
    }
};

clTimDisp::clTimDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), slide(new clFloatCounter), digitScale(new clFloatCounter),
      iconScale(new clFloatCounter), timeLeft(0.0f), mark(0) {
    int i;
    PreloadResource(RES_TIME_ICON);
    PreloadResource(RES_TIME_ICON_LAST);
    PreloadResource(RES_TIME_DIGIT_0);
    PreloadResource(RES_LAST_DIGIT_0);
    slide->Set(220.0f, 0.0f, 7);
    digitScale->Set(0.9f, 1.08f, 4);
    iconScale->Set(1.0f, 1.2f, 4);
    {
        ResCtrl rc;
        rc.resId = RES_TIME_ICON;
        for (i = 0; i < 4; i++) {
            sprites[i] = rc.CreateHandle(layer);
            SpriteHandle_SetActiveFlag(sprites[i], 0);
            SpriteHandle_RecomputeCull(sprites[i]);
        }
        mark = new LastSecondsDigit(layer);
    }
}

clTimDisp::~clTimDisp() {
    for (int i = 0; i < 4; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
    delete mark;
}

extern "C" clTimDisp *clTimDisp_Create(int layer) { return new clTimDisp(layer); }

void clTimDisp::SetTimeLeft(float v) {
    if (v > 999.0f) {
        v = 999.0f;
    }
    if (v < 0.0f) {
        v = 0.0f;
    }
    timeLeft = v;
}

/* The race time-left counter (on the other side of the screen in time
 * attack): three digits from 100 up, two below, and for the last 6 seconds
 * the big countdown mark instead, with the icon switched to its "last" look. */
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
            digitScale->Set(0.9f, 1.08f, 4);
            iconScale->Set(1.0f, 1.2f, 4);
        }
        break;
    case STATE_POP_GROW:
        digitScale->Step();
        iconScale->Step();
        if (digitScale->Done()) {
            state = STATE_POP_SHRINK;
            digitScale->Set(1.08f, 0.9f, 4);
            iconScale->Set(1.2f, 1.0f, 4);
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
    if (hideTimer > 0) {
        hideTimer--;
        if (hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, 220.0f, 7);
        }
    }
    {
        float off, x;
        float v = timeLeft;
        float ds, is;
        if (v > 6.0f) {
            lastSeconds = 0;
            if (v >= 100.0f) {
                showDigits = 1;
            } else {
                showDigits = 0;
            }
        } else {
            showDigits = 0;
            lastSeconds = 1;
        }
        side = 0;
        if (g_gameMode == GAMEMODE_TA) {
            side = 1;
        }
        if (side == 0) {
            off = slide->Value();
        } else {
            off = -slide->Value();
        }
        ds = digitScale->Value();
        is = iconScale->Value();
        {
            int res = RES_TIME_ICON;
            if (lastSeconds) {
                res = RES_TIME_ICON_LAST;
            }
            x = sTimerOrigin[side].x - off;
            SpriteLayer_SetResource(sprites[0], res);
            SpriteHandle_SetPos(sprites[0], x, sTimerOrigin[side].y);
            SpriteHandle_SetScale(sprites[0], is, is);
            SpriteHandle_SetActiveFlag(sprites[0], 1);
            SpriteHandle_SetActiveFlag(sprites[3], 1);
        }
        if (showDigits) {
            for (int i = 0; i < 3; i++) {
                int d = Fraction_GetDigit((int)v, i);
                x = sTimerDigitPos[side][i].x - off;
                SpriteLayer_SetResource(sprites[3 - i], d + RES_TIME_DIGIT_0);
                SpriteHandle_SetPos(sprites[3 - i], x, sTimerDigitPos[side][i].y);
                SpriteHandle_SetScale(sprites[3 - i], ds, ds);
            }
            SpriteHandle_SetActiveFlag(sprites[1], 1);
            SpriteHandle_SetActiveFlag(sprites[2], 1);
        } else if (lastSeconds) {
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
                x = sTimerDigitPos[side][i + 3].x - off;
                SpriteLayer_SetResource(sprites[3 - i], d + RES_TIME_DIGIT_0);
                SpriteHandle_SetPos(sprites[3 - i], x, sTimerDigitPos[side][i + 3].y);
                SpriteHandle_SetScale(sprites[3 - i], ds, ds);
            }
            SpriteHandle_SetActiveFlag(sprites[1], 0);
            SpriteHandle_SetActiveFlag(sprites[2], 1);
        }
    }
    if (!lastSeconds) {
        mark->Hide();
    }
    mark->Update();
    for (int i = 0; i < 4; i++) {
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

void clTimDisp::Draw() {}

void clTimDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1;
    }
}
