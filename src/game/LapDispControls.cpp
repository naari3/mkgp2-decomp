/* clLapDisp, the race HUD's lap counter (current lap / total laps). */
#include "game/types/Vec2.h"
#include "game/LapDispControls.h"
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
#include "game/types/clLapDisp.h"
#include "game/SpriteHandle.h"
#include "game/GameIds.h"
#include "game/clGame.h"

static const Vec2 sLapDispBasePos[3] = {{530.0f,145.0f},{530.0f,145.0f},{530.0f,145.0f}};
static const Vec2 sLapDispSpriteOffsets[3] = {{0.0f,0.0f},{44.0f,-14.0f},{73.0f,-4.0f}};
clLapDisp::clLapDisp(int mode_, int layer_)
    : layer(layer_), state(STATE_WAIT), gameMode(mode_), slide(new clFloatCounter),
      scale(new clFloatCounter), currentLap(0), minLap(1) {
    PreloadResource(RES_CP_LAP);
    PreloadResource(RES_CP_LAP_1);
    if (g_longRoundFlag == 1) {
        totalLaps = 6;
    } else {
        totalLaps = 9;
    }
    slide->Set(-220.0f, 0.0f, 7);
    scale->Set(1.0f, 1.2f, 4);
    ResCtrl res;
    res.Clear();
    res.resId = RES_CP_LAP;
    for (int i = 0; i < 3; ++i) {
        sprites[i] = res.CreateHandle(layer);
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    SpriteLayer_SetResource(sprites[0], RES_CP_LAP);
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
    if (currentLap < minLap) {
        clamped = minLap;
    }
    if (clamped != this->currentLap) {
        this->currentLap = clamped;
        SpriteLayer_SetResource(sprites[1], this->currentLap + RES_CP_LAP);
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
    SpriteLayer_SetResource(sprites[2], this->totalLaps + RES_CP_LAP_TOTAL_0);
}
/* The lap counter: slides in during the countdown, pops at "GO", slides out
 * when hideTimer runs out. Positions are only refreshed while it moves. */
void clLapDisp::Update() {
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
        slide->Step();
        if (slide->Done()) {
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
            slide->Set(0.0f, -220.0f, 7);
        }
    }
    if (state != STATE_SHOWN) {
        int gameMode = this->gameMode;
        float offset = slide->Value();
        float scale = this->scale->Value();
        for (int i = 0; i < 3; i++) {
            SpriteHandle_SetPos(sprites[i], sLapDispBasePos[gameMode].x + sLapDispSpriteOffsets[i].x - offset,
                                sLapDispBasePos[gameMode].y + sLapDispSpriteOffsets[i].y);
            SpriteHandle_SetScale(sprites[i], scale, scale);
        }
    }
    for (int i = 0; i < 3; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 1);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}
void clLapDisp::Draw() {
    if (state == STATE_HIDDEN) {
        return;
    }
}
void clLapDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1;
    }
}
