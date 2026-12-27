/* clRnkDisp: deferred definitions follow reverse target address order. */
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
extern "C" {
#include "game/types/tween_set_order.h"
#include "game/clFloatCntScheduler.h"
#include "game/SpriteHandle.h"

}
#include "game/types/clRnkDisp.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
/* Where the rank sits on screen. */
static const float sRankPos[2] = { 582.5f, 58.5f };

clRnkDisp::clRnkDisp(int layer_)
    : layer(layer_), state(STATE_WAIT), position(0), offset(-220.0f), countdown(0), fade(new clFloatCounter(0.0f)),
      scale(new clFloatCounter(0.0f)), rotation(new clFloatCounter(0.0f)), alpha(new clIntCounter) {
    PreloadResource(0xB23);
    fade->Set(-220.0f, 0.0f, 7);
    scale->Set(1.0f, 1.0f, 1);
    rotation->Set(0.0f, 0.0f, 1);
    alpha->Set(0, 0, 1);
    ResCtrl res;
    res.resId = 0xB23;
    sprites[0] = SpriteHandle_CreateDefault(&res, layer);
    res.mode = 3;
    sprites[1] = SpriteHandle_CreateDefault(&res, layer);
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
        Tween_Set(scale.get(), 4, 1.0f, 1.2f);
    }
    position = p;
}
void clRnkDisp::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        offset = Tween_GetValue(fade.get());
        fade->Step();
        if (fade->Done()) {
            offset = 0.0f;
            state = STATE_READY;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            Tween_Set(scale.get(), 4, 1.0f, 1.2f);
            state = STATE_POP;
        }
        break;
    case STATE_POP:
        if (scale->Done() && 1.0f == Tween_GetValue(scale.get())) {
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
            Tween_Set(scale.get(), 15, 1.5f, 0.95f);
            Tween_Set(rotation.get(), 1, 0.0f, 0.0f);
        }
        break;
    case STATE_SHRINK:
        if (scale->Done()) {
            state = STATE_FADE_OUT;
            Tween_Set(fade.get(), 5, 0.95f, 0.1f);
        }
        break;
    case STATE_FADE_OUT:
        if (scale->Done()) {
            state = STATE_HIDDEN;
            ReleaseResource(0xB23);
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
    if (id > 0) {
        id--;
        if (id <= 0) {
            id = 0;
            state = STATE_SPIN_OUT;
            Tween_Set(scale.get(), 15, 1.0f, 1.5f);
            Tween_Set(rotation.get(), 15, 0.0f, 6.2744584f);
        }
    }
    int resource;
    int active = 0;
    resource = position + 0xB23;
    if (resource) {
        SpriteHandle_SetCornerAlpha(sprites[1], (unsigned char)alpha->Value());
        float x = sRankPos[0] - offset;
        float y = sRankPos[1];
        active = 1;
        float rotationValue = Tween_GetValue(rotation.get());
        float scaleValue = Tween_GetValue(scale.get());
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
    if (scale->Done()) {
        float value = Tween_GetValue(scale.get());
        if (1.2f == value) {
            Tween_Set(scale.get(), 4, 1.2f, 1.0f);
        } else if (1.0f == value) {
            Tween_Set(scale.get(), 1, 1.0f, 1.0f);
        }
    }
    alpha->Step();
    if (alpha->Done()) {
        unsigned char value = (unsigned char)alpha->Value();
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
void clRnkDisp::Finish() {
    if (state < STATE_SPIN_OUT) {
        id = 1;
    }
}
