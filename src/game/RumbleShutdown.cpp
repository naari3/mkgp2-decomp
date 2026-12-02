#include "game/RumbleUpdate_private.h"
extern "C" void DestroyRumbleController() {
    if (g_rumble) {
        delete g_rumble;
        g_rumble = 0;
    }
}
