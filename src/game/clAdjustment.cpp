/* clAdjustment: compiler-owned vtable and RTTI. */
void operator delete(void *) throw();

#include "game/types/clAdjustment.h"
#include "game/SpriteHandle.h"

extern "C" const int resourceIds[4] = {0, 1, 3, 2};

clAdjustment::~clAdjustment() {
    SpriteHandle_ResetAll();
}

clAdjustment::clAdjustment(int mode) {
    count = 4;
    arg = mode;
    for (int i = 0; i < count; ++i) {
        PreloadResource(resourceIds[i]);
    }
}
