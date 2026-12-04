/* clAdjustment: compiler-owned vtable and RTTI. */
void operator delete(void *) throw();
extern "C" void SpriteHandle_ResetAll(void);
extern "C" void PreloadResource(int);

#include "game/types/clAdjustment.h"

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
