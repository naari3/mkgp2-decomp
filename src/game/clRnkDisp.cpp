/*
 * clRnkDisp (0x802494BC..0x80249E0C), the race HUD's place display at the
 * top right: the place (0..7, sprite RES_RANK_0 + place) slides in with the
 * countdown, grows for a moment when it changes, and spins out when Finish
 * is called. Deferred: definitions follow reverse target address order.
 */
#include "game/clRnkDisp.h"
#include "game/DegToRad.h"
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
#include "game/types/clRnkDisp.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/CounterPop.h"

/* Where the rank sits on screen. */
static const float sRankPos[2] = { 582.5f, 58.5f };

/* The first of the eight place sprites. */
enum RnkDispResource { RES_RANK_0 = 0xB23 };

clRnkDisp::clRnkDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), position(0), offset(-220.0f), countdown(0), slide(new clFloatCounter),
      scale(new clFloatCounter), rotation(new clFloatCounter), alpha(new clIntCounter) {
    PreloadResource(RES_RANK_0);
    slide->Set(-220.0f, 0.0f, 7);
    scale->Set(1.0f, 1.0f, 1);
    rotation->Set(0.0f, 0.0f, 1);
    alpha->Set(0, 0, 1);
    ResCtrl res;
    res.resId = RES_RANK_0;
    sprites[0] = res.CreateHandle(layer);
    res.mode = RESCTRL_TEV_TINT;
    sprites[1] = res.CreateHandle(layer);
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}
clRnkDisp::~clRnkDisp() {
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_Destroy(sprites[i]);
    }
}
extern "C" clRnkDisp *clRnkDisp_Create(int layer) { return new clRnkDisp(layer); }
void clRnkDisp::SetPosition(int newPosition) {
    int p = newPosition;
    if (p >= 8) {
        p = 7;
    }
    if (p < 0) {
        p = 0;
    }
    if (position != p) {
        scale->Set(1.0f, 1.2f, 4);
    }
    position = p;
}
/* The race position: slides in during the countdown and pops at "GO" and on
 * every change of place (with a flash on sprite 1). At the end it spins once
 * while growing to 1.5, shrinks to 0.95 and is hidden. Bug: the last step
 * sets slide (0.95 to 0.1) where scale was meant, and then tests scale,
 * which is already done, so the final shrink never shows. */
void clRnkDisp::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        offset = slide->Value();
        slide->Step();
        if (slide->Done()) {
            offset = 0.0f;
            state = STATE_READY;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            scale->Set(1.0f, 1.2f, 4);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (scale->Done() && 1.0f == scale->Value()) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_DELAY:
        if (--countdown == 0) {
            state = STATE_SHOWN;
            alpha->Set(0, 255, 2);
        }
        break;
    case STATE_SPIN_OUT:
        if (scale->Done()) {
            state = STATE_SHRINK;
            scale->Set(1.5f, 0.95f, 15);
            rotation->Set(0.0f, 0.0f, 1);
        }
        break;
    case STATE_SHRINK:
        if (scale->Done()) {
            state = STATE_FADE_OUT;
            slide->Set(0.95f, 0.1f, 5);
        }
        break;
    case STATE_FADE_OUT:
        if (scale->Done()) {
            state = STATE_HIDDEN;
            ReleaseResource(RES_RANK_0);
            for (int i = 0; i < 2; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
            return;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    case STATE_SHOWN:
        break;
    }
    if (hideTimer > 0) {
        hideTimer--;
        if (hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SPIN_OUT;
            scale->Set(1.0f, 1.5f, 15);
            rotation->Set(0.0f, MTXDegToRad(359.5f), 15);
        }
    }
    int resource;
    unsigned char active = 0;
    resource = position + RES_RANK_0;
    if (resource) {
        SpriteHandle_SetCornerAlpha(sprites[1], (unsigned char)alpha->Value());
        float x = sRankPos[0] - offset;
        float y = sRankPos[1];
        active = 1;
        float rotationValue = rotation->Value();
        float scaleValue = scale->Value();
        for (int i = 0; i < 2; i++) {
            SpriteLayer_SetResource(sprites[i], resource);
            SpriteHandle_SetPos(sprites[i], x, y);
            SpriteHandle_SetScale(sprites[i], scaleValue, scaleValue);
            SpriteHandle_SetRot(sprites[i], rotationValue);
        }
    }
    for (int i = 0; i < 2; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], active);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    scale->Step();
    rotation->Step();
    ScaleCounter_ContinuePop(scale);
    alpha->Step();
    if (alpha->Done()) {
        unsigned char value = alpha->Value();
        if (value == 255) {
            alpha->Set(255, 0, 2);
        } else if (value == 0) {
            alpha->Set(0, 0, 1);
        }
    }
}

void clRnkDisp::Draw() {
    if (state == STATE_HIDDEN) {
        return;
    }
}
void clRnkDisp::Start(int delay) {
    if (state < STATE_SPIN_OUT) {
        hideTimer = 1;
    }
}
