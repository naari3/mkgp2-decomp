#include "game/RumbleUpdate_private.h"
#pragma exceptions on
extern "C" void DestroyRumbleController() {
    if (g_rumble) {
        delete g_rumble;
        g_rumble = 0;
    }
}
