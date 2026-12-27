/* clLapDisp, the race HUD's lap counter (current lap / total laps). */
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
extern "C" {
#include "game/clGame.h"
#include "game/types/tween_set_order.h"
}
static const float sLapDispBasePos[3][2] = {{530.0f,145.0f},{530.0f,145.0f},{530.0f,145.0f}};
static const float sLapDispSpriteOffsets[3][2] = {{0.0f,0.0f},{44.0f,-14.0f},{73.0f,-4.0f}};
#include "game/types/clLapDisp.h"
#include "game/SpriteHandle.h"
clLapDisp::clLapDisp(int mode_, int layer_)
    : layer(layer_), state(STATE_WAIT), position(mode_), fade(new clFloatCounter(0.0f)),
      scale(new clFloatCounter(0.0f)), currentLap(0), currentLapFloor(1) {
    PreloadResource(0xB3B);
    PreloadResource(0xB3C);
    if (g_longRoundFlag == 1) {
        totalLaps = 6;
    } else {
        totalLaps = 9;
    }
    fade->Set(-220.0f, 0.0f, 7);
    scale->Set(1.0f, 1.2f, 4);
    ResCtrl res;
    ResCtrl_Clear(&res);
    res.resId = 0xB3B;
    for (int i = 0; i < 3; ++i) {
        sprites[i] = SpriteHandle_CreateDefault(&res, layer);
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    SpriteLayer_SetResource(sprites[0], 0xB3B);
}

clLapDisp::~clLapDisp() {
    for (int i = 0; i < 3; ++i) {
        SpriteHandle_Destroy(sprites[i]);
    }
}
extern "C" clLapDisp *clLapDisp_Create(int mode, int layer) { return new clLapDisp(mode, layer); }
void clLapDisp::SetCurrentLap(int currentLap) {
    int clamped = currentLap;
    if (currentLap > totalLaps) {
        clamped = totalLaps;
    }
    if (currentLap < currentLapFloor) {
        clamped = currentLapFloor;
    }
    if (clamped != this->currentLap) {
        this->currentLap = clamped;
        SpriteLayer_SetResource(sprites[1], this->currentLap + 0xB3B);
    }
}
void clLapDisp::SetTotalLaps(int totalLaps) {
    int clamped = totalLaps;
    if (totalLaps > 9) {
        clamped = 9;
    }
    if (totalLaps < 1) {
        clamped = 1;
    }
    this->totalLaps = clamped;
    SpriteLayer_SetResource(sprites[2], this->totalLaps + 0xB44);
}
void clLapDisp::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        fade->Step();
        if (fade->Done()) {
            state = STATE_READY;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            state = STATE_POP_GROW;
            scale->Set(1.0f, 1.2f, 4);
        }
        break;
    case STATE_POP_GROW:
        scale->Step();
        if (scale->Done()) {
            state = STATE_POP_SHRINK;
            scale->Set(1.2f, 1.0f, 4);
        }
        break;
    case STATE_POP_SHRINK:
        scale->Step();
        if (scale->Done()) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SLIDE_OUT:
        fade->Step();
        if (fade->Done()) {
            state = STATE_HIDDEN;
            for (int i = 0; i < 3; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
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
            state = STATE_SLIDE_OUT;
            fade->Set(0.0f, -220.0f, 7);
        }
    }
    if (state != STATE_SHOWN) {
        int position = this->position;
        float offset = fade->Value();
        float scale = this->scale->Value();
        for (int i = 0; i < 3; i++) {
            SpriteHandle_SetPos(sprites[i], sLapDispBasePos[position][0] + sLapDispSpriteOffsets[i][0] - offset,
                                sLapDispBasePos[position][1] + sLapDispSpriteOffsets[i][1]);
            SpriteHandle_SetScale(sprites[i], scale, scale);
        }
    }
    for (int i = 0; i < 3; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 1);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}
void clLapDisp::IsDone() {
    if (state == STATE_HIDDEN) {
        return;
    }
}
void clLapDisp::SetTimeout(int time) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = time + 1;
    }
}
