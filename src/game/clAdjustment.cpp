/* clAdjustment: compiler-owned vtable and RTTI. */
void operator delete(void *) throw();

#include "game/types/clAdjustment.h"
#include "game/SpriteHandle.h"

extern "C" const int resourceIds[4] = {0, 1, 3, 2};

/* The status bit of each button lamp. clButtonLamp.cpp reads them from
 * memory, so they are objects of another file; their two bytes are a .sdata2
 * block of their own between LampTester.cpp's and DisplayContext.c's, and
 * this unit is the only other one linked there. */
extern "C" const unsigned char g_lamp0StatusBit = 0x04;
extern "C" const unsigned char g_lamp1StatusBit = 0x08;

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
