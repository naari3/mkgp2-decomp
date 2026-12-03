#pragma cplusplus on
#include "game/HudManager.h"

extern "C" void HudManager_SetBestLapTime(HudManager *self, float time) {
    self->bestLapTime = time;
}
