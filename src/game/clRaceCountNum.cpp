/* clRaceCountNum, 0x80215508..0x802159E8.
 * Definitions are in reverse target order for deferred code generation.
 * Vtable, base lists, RTTI records and type names are compiler-emitted. */
#include "game/FlowScene.h"
#include "game/types/clRaceCountNum.h"

extern "C" {
extern const int lbl_803C3E50[6] = {2846, 2846, 2847, 2848, 2849, 2850};
extern const float lbl_806DAE88;
extern const float lbl_806DAE8C;
extern const float lbl_806DAE90;
extern const float lbl_806DAE94;
extern int g_countdownPhase;
extern int g_gameMode;
void PreloadResource(int res);
void ReleaseResource(int res);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteLayer_SetResource(int sprite, int res);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
int Fraction_GetDigit(int value, int digit);
void Tachometer_SetDisplaySpeedRef(float v);
void Tachometer_SetMaxSpeedRef(float v);
}

struct clRaceCountNum : clCTaskInterface {
    int layer;
    int kind;
    VHolder<clIntCounter> alpha;
    VHolder<clFloatCounter> scale;
    clRaceCountNum(int kind_, int layer_, int id_)
        : clCTaskInterface(id_), layer(layer_), kind(kind_), alpha(new clIntCounter),
          scale(new clFloatCounter(0.0f)) {
        if (kind_ < 1 || kind_ > 5) {
            kind = 1;
        }
        alpha.p->Set(0, 0xFF, 15);
        scale.p->Set(0.25f, 1.1f, 15);
    }
    ~clRaceCountNum();
    void Finish();
    void Update();
    void Draw();
};

clRaceCountNum::~clRaceCountNum() {
}

extern "C" clRaceCountNum *clRaceCountNum_Create(int kind, int layer, int id) {
    return new clRaceCountNum(kind, layer, id);
}

void clRaceCountNum::Finish() {
    delete this;
}

extern "C" void clRaceCountNum_Load(void) {
    PreloadResource(0xB1E);
    PreloadResource(0xB1F);
    PreloadResource(0xB20);
    PreloadResource(0xB21);
    PreloadResource(0xB22);
}

extern "C" void clRaceCountNum_Unload(void) {
    ReleaseResource(0xB1E);
    ReleaseResource(0xB1F);
    ReleaseResource(0xB20);
    ReleaseResource(0xB21);
    ReleaseResource(0xB22);
}

void clRaceCountNum::Update() {
    ResCtrl rc;
    unsigned int c = alpha.p->Value() | 0xFFFFFF00;
    float s = scale.p->Value();
    rc.resId = lbl_803C3E50[kind];
    rc.Show(320.0f, 160.0f, 1.0f);
    rc.SetColor(c);
    rc.SetScale(s);
    SpriteHandle_DrawOnce(&rc, layer);
    alpha.p->Step();
    scale.p->Step();
    if (scale.p->Done()) {
        float v = scale.p->Value();
        if (1.1f == v) {
            scale.p->Set(1.1f, 1.0f, 5);
        } else if (1.0f == v) {
            scale.p->Set(1.0f, 0.99f, 20);
        } else if (0.99f == v) {
            scale.p->Set(0.99f, 0.85f, 5);
        } else if (0.85f == v) {
            alpha.p->Set(0xFF, 0, 15);
            scale.p->Set(0.85f, 1.5f, 15);
        } else {
            finishState = 1;
        }
    }
}

void clRaceCountNum::Draw() {}
