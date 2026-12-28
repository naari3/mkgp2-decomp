/* clCoinDisp: the coin count HUD (two digits, sliding in from the right
 * during the start countdown). */
#include "game/FlowScene.h"
#include "game/types/clYTaskInterface.h"
#include "game/GameIds.h"
#include "game/types/clCDispInterface.h"
#include "game/types/CountPos.h"
#include "game/types/clCoinDisp.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/CounterPop.h"

extern "C" {
#include "game/clFloatCntScheduler.h"
#include "game/Tachometer.h"
}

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
extern "C" void clCoinDisp_Load(void);


/* Deferred code generation: definitions are in reverse address order. */
clCoinDisp::clCoinDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), coins(0), slide(new clFloatCounter), zoom(new clFloatCounter) {
    clCoinDisp_Load();
    slide->Set(-220.0f, 0.0f, 7);
    zoom->Set(1.0f, 1.0f, 1);
    Tachometer_SetSlideX(slide->Value());
    if (g_gameMode == GAMEMODE_VS) {
        {
            ResCtrl a;
            a.resId = RES_CP_COIN_PANEL;
            sprites[4] = a.CreateHandle(layer);
        }
        {
            ResCtrl b;
            b.resId = RES_CP_COIN_PANEL_END;
            sprites[5] = b.CreateHandle(layer);
        }
    } else {
        sprites[4] = 0;
        sprites[5] = 0;
    }
    {
        ResCtrl c;
        c.resId = RES_CP_COINS;
        sprites[0] = c.CreateHandle(layer);
    }
    {
        ResCtrl d;
        d.resId = RES_CP_COIN_ICON;
        sprites[1] = d.CreateHandle(layer);
    }
    {
        ResCtrl e;
        e.resId = RES_CP_COIN_DIGIT_0;
        sprites[2] = e.CreateHandle(layer);
        sprites[3] = e.CreateHandle(layer);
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
    PreloadResource(RES_CP_COIN_ICON);
    PreloadResource(RES_CP_COINS);
    PreloadResource(RES_CP_COIN_PANEL);
}

void clCoinDisp::SetCoins(int v) {
    if (v > 99) {
        v = 99;
    } else if (v < 0) {
        v = 0;
    }
    coins = v;
}

/* The coin counter: slides in during the countdown, pops at "GO", slides
 * out when hideTimer runs out (and frees its pictures). The speedometer
 * follows its slide and zoom. */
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
            ReleaseResource(RES_CP_COIN_ICON);
            ReleaseResource(RES_CP_COINS);
            ReleaseResource(RES_CP_COIN_PANEL);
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
    SpriteLayer_SetResource(sprites[2], Fraction_GetDigit(coins, 1) + RES_CP_COIN_DIGIT_0);
    SpriteLayer_SetResource(sprites[3], Fraction_GetDigit(coins, 0) + RES_CP_COIN_DIGIT_0);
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
    ScaleCounter_ContinuePop(zoom);
}

void clCoinDisp::Draw() {}

void clCoinDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1; /* frames until it slides out */
    }
}
