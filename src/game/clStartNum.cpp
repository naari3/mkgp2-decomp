/* clStartNum and clStartGo: race countdown sprite tasks.
 * Definitions are reversed for MWCC deferred emission; RTTI and vtables are
 * emitted by the compiler. Shared base tables resolve to the existing unit. */

#include "game/FlowScene.h"
#include "game/types/Vec2.h"

extern "C" {
#include "game/SpriteHandle.h"
}

#include "game/types/clYTaskInterface.h"

/* Screen centre of the countdown sprites (the unit's first .sdata2 entry). */
static const Vec2 sStartCenter = {320.0f, 198.0f};

#include "game/types/clStartNum.h"

/* clStartGo's zoom counter counts in 1/25600ths of the sprite's size. */
enum StartGoScale { GO_SCALE_ONE = 25600 };
/* clStartNum's in 1/256ths. */
enum StartNumScale { NUM_SCALE_ONE = 256 };
clStartGo::clStartGo(int layer_, int id_)
    : clCTaskInterface(id_), layer(layer_), state(STATE_ZOOM_IN), scale(new clIntCounter), fade1(new clIntCounter),
      fade2(new clIntCounter) {
    PreloadResource(RES_START_GO);
    scale->Set(GO_SCALE_ONE / 4, GO_SCALE_ONE, 10);
    {
        ResCtrl rc;
        rc.resId = RES_START_GO;
        rc.Show(sStartCenter.x, sStartCenter.y, 1.0f);
        sprites[0] = rc.CreateHandle(layer);
        rc.mode = RESCTRL_TEV_TINT;
        sprites[1] = rc.CreateHandle(layer);
        SetVisible(0, 0);
        SetVisible(1, 0);
    }
}

clStartGo::~clStartGo() {
    for (int i = 0; i < 2; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" clCTaskInterface *clStartGo_Create(int layer, int id) { return new clStartGo(layer, id); }

extern "C" void clStartGo_Load(void) { PreloadResource(RES_START_GO); }

extern "C" void clStartGo_Unload(void) {
    ReleaseResource(RES_START_GO);
    ReleaseResource(RES_START_GO_GLOW);
}

/* "GO!": zooms in, flashes (sprite 1, fading over 5 frames), then grows to
 * twice its size while fading out over 15 frames. */
void clStartGo::Update() {
    int i;
    switch (state) {
    case STATE_ZOOM_IN: {
        float s = (float)scale->Value();
        s *= 1.0f / GO_SCALE_ONE;
        SpriteHandle_SetScale(sprites[0], s, s);
        SetVisible(0, 1);
        SetVisible(1, 0);
        scale->Step();
        if (scale->Done()) {
            scale->Set(0x7F, 0, 5);
            state = STATE_FLASH;
        }
        break;
    }
    case STATE_FLASH:
        SetVisible(0, 1);
        SetVisible(1, 1);
        SpriteHandle_SetCornerAlpha(sprites[1], scale->Value());
        scale->Step();
        if (scale->Done()) {
            scale->Set(GO_SCALE_ONE, 2 * GO_SCALE_ONE, 0xF);
            fade1->Set(0, 0, 1);
            fade2->Set(0xFF, 0, 0xF);
            state = STATE_ZOOM_OUT;
        }
        break;
    case STATE_ZOOM_OUT: {
        float s = (float)scale->Value();
        s *= 1.0f / GO_SCALE_ONE;
        SpriteHandle_SetCornerAlpha(sprites[0], fade2->Value());
        SpriteHandle_SetScale(sprites[0], s, s);
        SetVisible(0, 1);
        SetVisible(1, 0);
        scale->Step();
        fade2->Step();
        if (fade2->Done()) {
            scale->Set(0, 0, 1);
            fade2->Set(0, 0, 1);
            state = STATE_DONE;
            for (i = 0; i < 2; i++) {
                SetVisible(i, 0);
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

void clStartGo::Draw() {}

clStartNum::~clStartNum() {
    for (int i = 0; i < 3; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" clCTaskInterface *clStartNum_Create(int kind, int layer, int id) { return new clStartNum(kind, layer, id); }

extern "C" void clStartNum_Load(void) { PreloadResource(RES_START_NUMBER_0 + 1); }

extern "C" void clStartNum_Unload(void) { ReleaseResource(RES_START_NUMBER_0 + 1); }

/* A countdown number: two half-transparent copies slide together from both
 * sides, join with a flash (sprite 2), then the number grows to twice its
 * size while fading out over 45 frames. */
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
            scale->Set(NUM_SCALE_ONE, 2 * NUM_SCALE_ONE, 0x2D);
            state = STATE_ZOOM_OUT;
        }
        break;
    case STATE_ZOOM_OUT: {
        float s = (float)scale->Value();
        s *= 1.0f / NUM_SCALE_ONE;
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
