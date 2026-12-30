/* clRaceCountNum, 0x80215508..0x802159E8.
 * Definitions are in reverse target order for deferred code generation.
 * Vtable, base lists, RTTI records and type names are compiler-emitted. */
#include "game/clRaceCountNum.h"
#include "game/FlowScene.h"
#include "game/SpriteHandle.h"
#include "game/GameIds.h"

extern "C" {
/* The sprite of each number (1..5); the constructor turns any other number into
 * 1, so entry 0 is never read. */
extern const int kRaceCountNumResIds[6] = {
    RES_COUNT_1, RES_COUNT_1, RES_COUNT_1 + 1, RES_COUNT_1 + 2, RES_COUNT_1 + 3, RES_COUNT_1 + 4
};
}

struct clRaceCountNum : clCTaskInterface {
    int layer;
    int number;
    std::auto_ptr<clIntCounter> alpha;
    std::auto_ptr<clFloatCounter> scale;
    clRaceCountNum(int number_, int layer_, int id_)
        : clCTaskInterface(id_), layer(layer_), number(number_), alpha(new clIntCounter),
          scale(new clFloatCounter) {
        if (number_ < 1 || number_ > 5) {
            number = 1;
        }
        alpha->Set(0, 0xFF, 15);
        scale->Set(0.25f, 1.1f, 15);
    }
    ~clRaceCountNum();
    void Finish();
    void run();
    void Draw();
};

clRaceCountNum::~clRaceCountNum() {}

clCTaskInterface *clRaceCountNum_Create(int number, int layer, int id) {
    return new clRaceCountNum(number, layer, id);
}

void clRaceCountNum::Finish() { delete this; }

void clRaceCountNum_Load(void) {
    PreloadResource(RES_COUNT_1);
    PreloadResource(RES_COUNT_1 + 1);
    PreloadResource(RES_COUNT_1 + 2);
    PreloadResource(RES_COUNT_1 + 3);
    PreloadResource(RES_COUNT_1 + 4);
}

void clRaceCountNum_Unload(void) {
    ReleaseResource(RES_COUNT_1);
    ReleaseResource(RES_COUNT_1 + 1);
    ReleaseResource(RES_COUNT_1 + 2);
    ReleaseResource(RES_COUNT_1 + 3);
    ReleaseResource(RES_COUNT_1 + 4);
}

/* One last-seconds number: grows in to 1.1 in 15 frames, settles to 1.0, holds
 * 20 frames, shrinks, then grows to 1.5 while it fades out; finishState is set
 * at the end. */
void clRaceCountNum::run() {
    ResCtrl rc;
    unsigned int c = alpha->Value() | 0xFFFFFF00;
    float s = scale->Value();
    rc.resId = kRaceCountNumResIds[number];
    rc.Show(320.0f, 160.0f);
    rc.SetColor(c);
    rc.SetScale(s);
    rc.DrawOnce(layer);
    alpha->Step();
    scale->Step();
    if (scale->Done()) {
        float v = scale->Value();
        if (v == 1.1f) {
            scale->Set(1.1f, 1.0f, 5);
        } else if (v == 1.0f) {
            scale->Set(1.0f, 0.99f, 20);
        } else if (v == 0.99f) {
            scale->Set(0.99f, 0.85f, 5);
        } else if (v == 0.85f) {
            alpha->Set(0xFF, 0, 15);
            scale->Set(0.85f, 1.5f, 15);
        } else {
            finishState = 1;
        }
    }
}

void clRaceCountNum::Draw() {}
