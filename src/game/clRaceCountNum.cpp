/* clRaceCountNum, 0x80215508..0x802159E8.
 * Definitions are in reverse target order for deferred code generation.
 * Vtable, base lists, RTTI records and type names are compiler-emitted. */
#include "game/clRaceCountNum.h"
#include "game/FlowScene.h"
#include "game/types/clRaceCountNum.h"
#include "game/SpriteHandle.h"
#include "game/Tachometer.h"
#include "game/GameIds.h"

extern "C" {
/* The sprite resource of each kind (1..5); the constructor turns any other
 * kind into 1, so entry 0 is never read. */
extern const int kRaceCountNumResIds[6] = {RES_COUNT_1, RES_COUNT_1, 0xB1F, 0xB20, 0xB21, 0xB22};
}

struct clRaceCountNum : clCTaskInterface {
    int layer;
    int kind;
    std::auto_ptr<clIntCounter> alpha;
    std::auto_ptr<clFloatCounter> scale;
    clRaceCountNum(int kind_, int layer_, int id_)
        : clCTaskInterface(id_), layer(layer_), kind(kind_), alpha(new clIntCounter),
          scale(new clFloatCounter) {
        if (kind_ < 1 || kind_ > 5) {
            kind = 1;
        }
        alpha->Set(0, 0xFF, 15);
        scale->Set(0.25f, 1.1f, 15);
    }
    ~clRaceCountNum();
    void Finish();
    void Update();
    void Draw();
};

clRaceCountNum::~clRaceCountNum() {}

extern "C" clCTaskInterface *clRaceCountNum_Create(int kind, int layer, int id) {
    return new clRaceCountNum(kind, layer, id);
}

void clRaceCountNum::Finish() { delete this; }

extern "C" void clRaceCountNum_Load(void) {
    PreloadResource(RES_COUNT_1);
    PreloadResource(RES_COUNT_1 + 1);
    PreloadResource(RES_COUNT_1 + 2);
    PreloadResource(RES_COUNT_1 + 3);
    PreloadResource(RES_COUNT_1 + 4);
}

extern "C" void clRaceCountNum_Unload(void) {
    ReleaseResource(RES_COUNT_1);
    ReleaseResource(RES_COUNT_1 + 1);
    ReleaseResource(RES_COUNT_1 + 2);
    ReleaseResource(RES_COUNT_1 + 3);
    ReleaseResource(RES_COUNT_1 + 4);
}

/* One countdown number: settles from 1.1 to 1.0, holds 20 frames, shrinks,
 * then grows to 1.5 while it fades out; finishState is set at the end. */
void clRaceCountNum::Update() {
    ResCtrl rc;
    unsigned int c = alpha->Value() | 0xFFFFFF00;
    float s = scale->Value();
    rc.resId = kRaceCountNumResIds[kind];
    rc.Show(320.0f, 160.0f, 1.0f);
    rc.SetColor(c);
    rc.SetScale(s);
    rc.DrawOnce(layer);
    alpha->Step();
    scale->Step();
    if (scale->Done()) {
        float v = scale->Value();
        if (1.1f == v) {
            scale->Set(1.1f, 1.0f, 5);
        } else if (1.0f == v) {
            scale->Set(1.0f, 0.99f, 20);
        } else if (0.99f == v) {
            scale->Set(0.99f, 0.85f, 5);
        } else if (0.85f == v) {
            alpha->Set(0xFF, 0, 15);
            scale->Set(0.85f, 1.5f, 15);
        } else {
            finishState = 1;
        }
    }
}

void clRaceCountNum::Draw() {}
