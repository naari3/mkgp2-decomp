/* clStartNum and clStartGo: race countdown sprite tasks.
 * Definitions are reversed for MWCC deferred emission; RTTI and vtables are
 * emitted by the compiler. Shared base tables resolve to the existing unit. */

#include "game/FlowScene.h"

#include "game/types/Vec2.h"

extern "C" {
extern const Vec2 lbl_806DC0F8;
extern const float lbl_806DC100;
extern const float lbl_806DC110;
extern const float lbl_806DC114;
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_SetCornerAlpha(int sprite, unsigned char alpha);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
void TweenI_Set(FlowFader *fader, int a, int b, int c);
int TweenI_GetValue(FlowFader *fader);
void PreloadResource(int id);
void ReleaseResource(int id);
}

struct clYTaskInterface {
    virtual ~clYTaskInterface() {}
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    int id;
    int wait;
    int done;
    clYTaskInterface(int id_) : id(id_), wait(0), done(0) {}
};

struct clCTaskInterface : clYTaskInterface {
    clCTaskInterface(int id_) : clYTaskInterface(id_) {}
    virtual ~clCTaskInterface() {}
};

#include "game/types/clStartNum.h"
clStartGo::clStartGo(int layer_, int id_)
    : clCTaskInterface(id_), layer(layer_), state(0), scale(new FlowFaderI), fade1(new FlowFaderI),
      fade2(new FlowFaderI) {
    PreloadResource(0x13A6);
    TweenI_Set(scale.p, 0x1900, 0x6400, 10);
    {
        ResCtrl rc;
        rc.resId = 0x13A6;
        rc.Show(lbl_806DC0F8.x, lbl_806DC0F8.y, lbl_806DC114);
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

#pragma dont_inline on
extern "C" clStartGo *clStartGo_Create(int layer, int id) {
    return new clStartGo(layer, id);
}
#pragma dont_inline reset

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
    case 0: {
        float s = (float)TweenI_GetValue(scale.p);
        s *= lbl_806DC110;
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
        scale.p->Step();
        if (scale.p->Done()) {
            TweenI_Set(scale.p, 0x7F, 0, 5);
            state = 1;
        }
        break;
    }
    case 1:
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 1);
        SpriteHandle_SetCornerAlpha(sprites[1], TweenI_GetValue(scale.p));
        scale.p->Step();
        if (scale.p->Done()) {
            TweenI_Set(scale.p, 0x6400, 0xC800, 0xF);
            TweenI_Set(fade1.p, 0, 0, 1);
            TweenI_Set(fade2.p, 0xFF, 0, 0xF);
            state = 2;
        }
        break;
    case 2: {
        float s = (float)TweenI_GetValue(scale.p);
        s *= lbl_806DC110;
        SpriteHandle_SetCornerAlpha(sprites[0], TweenI_GetValue(fade2.p));
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
        scale.p->Step();
        fade2.p->Step();
        if (fade2.p->Done()) {
            TweenI_Set(scale.p, 0, 0, 1);
            TweenI_Set(fade2.p, 0, 0, 1);
            state = 3;
            for (i = 0; i < 2; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
            }
        }
        break;
    }
    case 3:
        done = 1;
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
    float cx = lbl_806DC0F8.x;
    float cy = lbl_806DC0F8.y;
    int i;
    switch (state) {
    case 0: {
        float d = (float)TweenI_GetValue(fade.p);
        SpriteHandle_SetCornerAlpha(sprites[0], 0x7F);
        SpriteHandle_SetCornerAlpha(sprites[1], 0x7F);
        SpriteHandle_SetPos(sprites[0], cx - d, cy);
        SpriteHandle_SetPos(sprites[1], cx + d, cy);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 1);
        fade.p->Step();
        if (fade.p->Done()) {
            TweenI_Set(fade.p, 0x7F, 0, 5);
            state = 1;
        }
        break;
    }
    case 1:
        SpriteHandle_SetPos(sprites[0], cx, cy);
        SpriteHandle_SetPos(sprites[2], cx, cy);
        SpriteHandle_SetCornerAlpha(sprites[0], 0xFF);
        SpriteHandle_SetActiveFlag(sprites[0], 1);
        SpriteHandle_SetActiveFlag(sprites[1], 0);
        SpriteHandle_SetActiveFlag(sprites[2], 1);
        state = 2;
    case 2:
        SpriteHandle_SetCornerAlpha(sprites[2], TweenI_GetValue(fade.p));
        fade.p->Step();
        if (fade.p->Done()) {
            TweenI_Set(fade.p, 0xFF, 0, 0x2D);
            TweenI_Set(scale.p, 0x100, 0x200, 0x2D);
            state = 3;
        }
        break;
    case 3: {
        float s = (float)TweenI_GetValue(scale.p);
        s *= lbl_806DC100;
        SpriteHandle_SetCornerAlpha(sprites[0], TweenI_GetValue(fade.p));
        SpriteHandle_SetScale(sprites[0], s, s);
        SpriteHandle_SetActiveFlag(sprites[2], 0);
        fade.p->Step();
        scale.p->Step();
        if (fade.p->Done()) {
            state = 4;
            for (i = 0; i < 3; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
            }
        }
        break;
    }
    case 4:
        done = 1;
        break;
    }
    for (i = 0; i < 3; i++) {
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

void clStartNum::Draw() {}
