#include "game/FlashFx_rescue.h"

extern "C" FlashFx *FlashFx_GetInstance(void) {
    if (g_flashFx == 0) {
        g_flashFx = new FlashFx;
    }
    return g_flashFx;
}
