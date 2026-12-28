/* clAdjustment: compiler-owned vtable and RTTI. */
#include "game/clAdjustment.h"
#include "game/types/operator_new.h"
#include "game/types/clAdjustment.h"
#include "game/SpriteHandle.h"

extern "C" const int g_adjustPatternRes[4] = {0, 1, 3, 2};

clAdjustment::clAdjustment(int mode) {
    count = 4;
    pattern = mode;
    for (int i = 0; i < count; ++i) {
        PreloadResource(g_adjustPatternRes[i]);
    }
}

clAdjustment::~clAdjustment() { SpriteHandle_ResetAll(); }
