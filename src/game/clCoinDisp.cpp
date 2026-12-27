/* clCoinDisp: the coin count HUD (two digits, sliding in from the right
 * during the start countdown). */
#include "game/FlowScene.h"
#include "game/types/clYTaskInterface.h"
#include "game/GameIds.h"

extern "C" {
#include "game/clFloatCntScheduler.h"
#include "game/Tachometer.h"
}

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

#include "game/types/clCoinDisp.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"

/* Deferred code generation: definitions are in reverse address order. */
clCoinDisp::clCoinDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), value(0), slide(new clFloatCounter(0.0f)), zoom(new clFloatCounter(0.0f)) {
    PreloadResource(0xB74);
    PreloadResource(0xB73);
    PreloadResource(0xBD4);
    slide->Set(-220.0f, 0.0f, 7);
    zoom->Set(1.0f, 1.0f, 1);
    Tachometer_SetSlideX(slide->Value());
    if (g_gameMode == GAMEMODE_VS) {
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

extern "C" clCoinDisp *clCoinDisp_Create(int layer) { return new clCoinDisp(layer); }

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
    case STATE_WAIT:
        if (g_countdownPhase <= 3) {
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
            zoom->Set(1.0f, 1.2f, 4);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (zoom->Done() && 1.0f == zoom->Value()) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_SLIDE_OUT:
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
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
    case STATE_HIDDEN:
        return;
    }
    if (hideTimer > 0) {
        hideTimer--;
        if (hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, -220.0f, 7);
        }
    }
    if (state >= STATE_HIDDEN) {
        return;
    }
    float off = slide->Value();
    int big = 0;
    if (g_gameMode == GAMEMODE_VS) {
        big = 1;
    }
    SpriteLayer_SetResource(sprites[2], Fraction_GetDigit(value, 1) + 0xB69);
    SpriteLayer_SetResource(sprites[3], Fraction_GetDigit(value, 0) + 0xB69);
    for (int i = 0; i < 6; i++) {
        const CountPos *p = &countPos[big][i];
        float x = p->x - off;
        float s = p->scale * zoom->Value();
        SpriteHandle_SetPos(sprites[i], x, p->y);
        SpriteHandle_SetScale(sprites[i], s, s);
        SpriteHandle_SetActiveFlag(sprites[i], 1);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    Tachometer_SetSlideX(off);
    Tachometer_SetMaxSpeedRef(zoom->Value());
    zoom->Step();
    if (zoom->Done()) {
        float v = zoom->Value();
        if (1.2f == v) {
            zoom->Set(1.2f, 1.0f, 4);
        } else if (1.0f == v) {
            zoom->Set(1.0f, 1.0f, 1);
        }
    }
}

void clCoinDisp::Draw() {}

void clCoinDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1; /* frames until it slides out */
    }
}
