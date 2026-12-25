/* clStartNum and clStartGo: race countdown sprite tasks.
 * Definitions are reversed for MWCC deferred emission; RTTI and vtables are
 * emitted by the compiler. Shared base tables resolve to the existing unit. */

#include "game/FlowScene.h"

#include "game/types/Vec2.h"

extern "C" {
#include "game/SpriteHandle.h"
#include "game/clFloatCntScheduler.h"
}

#include "game/types/clYTaskInterface.h"

/* Screen centre of the countdown sprites (the unit's first .sdata2 entry). */
static const Vec2 sStartCenter = {320.0f, 198.0f};

#include "game/types/clStartNum.h"
clStartGo::clStartGo(int layer_, int id_)
    : clCTaskInterface(id_), layer(layer_), state(STATE_ZOOM_IN), scale(new clIntCounter), fade1(new clIntCounter),
      fade2(new clIntCounter) {
    PreloadResource(0x13A6);
    scale->Set(0x1900, 0x6400, 10);
    {
        ResCtrl rc;
        rc.resId = 0x13A6;
        rc.Show(sStartCenter.x, sStartCenter.y, 1.0f);
        sprites[0] = SpriteHandle_CreateDefault(&rc, layer);
        rc.mode = 3;
        sprites[1] = SpriteHandle_CreateDefault(&rc, layer);
        SpriteHandle_SetActiveFlag(sprites[0], 0);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
    }
}

clStartGo::~clStartGo() {
    for (int i = 0; i < 2; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" clStartGo *clStartGo_Create(int layer, int id) {
    return new clStartGo(layer, id);
}

extern "C" void clStartGo_Load(void) {
    PreloadResource(0x13A6);
}

extern "C" void clStartGo_Unload(void) {
    ReleaseResource(0x13A6);
    ReleaseResource(0x13AF);
}

void clStartGo::Update() {
    int i;
    switch (state) {
    case STATE_ZOOM_IN: {
        float s = (float)scale->Value();
        s *= 3.90625e-05f;
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
        scale->Step();
        if (scale->Done()) {
            scale->Set(0x7F, 0, 5);
            state = STATE_FLASH;
        }
        break;
    }
    case STATE_FLASH:
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 1);
        SpriteHandle_SetCornerAlpha(sprites[1], scale->Value());
        scale->Step();
        if (scale->Done()) {
            scale->Set(0x6400, 0xC800, 0xF);
            fade1->Set(0, 0, 1);
            fade2->Set(0xFF, 0, 0xF);
            state = STATE_ZOOM_OUT;
        }
        break;
    case STATE_ZOOM_OUT: {
        float s = (float)scale->Value();
        s *= 3.90625e-05f;
        SpriteHandle_SetCornerAlpha(sprites[0], fade2->Value());
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
        scale->Step();
        fade2->Step();
        if (fade2->Done()) {
            scale->Set(0, 0, 1);
            fade2->Set(0, 0, 1);
            state = STATE_DONE;
            for (i = 0; i < 2; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
            }
        }
        break;
    }
    case STATE_DONE:
        finishState = 1;
        break;
    }
    for (i = 0; i < 2; i++) {
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

void clStartGo::Draw() {
}

clStartNum::~clStartNum() {
    for (int i = 0; i < 3; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" clStartNum *clStartNum_Create(int kind, int layer, int id) {
    return new clStartNum(kind, layer, id);
}

extern "C" void clStartNum_Load(void) {
    PreloadResource(0x13A3);
}

extern "C" void clStartNum_Unload(void) {
    ReleaseResource(0x13A3);
}

void clStartNum::Update() {
    float cx = sStartCenter.x;
    float cy = sStartCenter.y;
    int i;
    switch (state) {
    case STATE_SLIDE_IN: {
        float d = (float)fade->Value();
        SpriteHandle_SetCornerAlpha(sprites[0], 0x7F);
        SpriteHandle_SetCornerAlpha(sprites[1], 0x7F);
        SpriteHandle_SetPos(sprites[0], cx - d, cy);
        SpriteHandle_SetPos(sprites[1], cx + d, cy);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 1);
        fade->Step();
        if (fade->Done()) {
            fade->Set(0x7F, 0, 5);
            state = STATE_JOIN;
        }
        break;
    }
    case STATE_JOIN:
        SpriteHandle_SetPos(sprites[0], cx, cy);
        SpriteHandle_SetPos(sprites[2], cx, cy);
        SpriteHandle_SetCornerAlpha(sprites[0], 0xFF);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
        SpriteHandle_SetActiveFlag(sprites[2], 1);
        state = STATE_FLASH;
    case STATE_FLASH:
        SpriteHandle_SetCornerAlpha(sprites[2], fade->Value());
        fade->Step();
        if (fade->Done()) {
            fade->Set(0xFF, 0, 0x2D);
            scale->Set(0x100, 0x200, 0x2D);
            state = STATE_ZOOM_OUT;
        }
        break;
    case STATE_ZOOM_OUT: {
        float s = (float)scale->Value();
        s *= 0.00390625f;
        SpriteHandle_SetCornerAlpha(sprites[0], fade->Value());
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetActiveFlag(sprites[2], 0);
        fade->Step();
        scale->Step();
        if (fade->Done()) {
            state = STATE_DONE;
            for (i = 0; i < 3; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
            }
        }
        break;
    }
    case STATE_DONE:
        finishState = 1;
        break;
    }
    for (i = 0; i < 3; i++) {
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

void clStartNum::Draw() {}
