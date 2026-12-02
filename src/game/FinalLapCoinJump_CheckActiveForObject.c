#include "game/types/KartDriver.h"

extern unsigned char g_finalLapCoinJumpEnabled;

int FinalLapCoinJump_CheckActiveForObject(KartDriver *object)
{
    int active;

    if (object == 0) {
        return 0;
    }

    if (object == 0) {
        active = 0;
    } else if (object->visible_238 != 0) {
        active = 1;
    } else {
        active = 0;
    }
    if (active) {
        return g_finalLapCoinJumpEnabled != 0;
    }
    return 0;
}
