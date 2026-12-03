/* HudManager: the final-lap banner hook. Only the scene-list lookup is
 * left (the callers set g_finalLapBannerShown themselves). */
#pragma cplusplus on
#include "game/HudManager.h"

extern "C" {
unsigned char FlowSceneList_Contains(FlowSceneList *list, int id);

void HudManager_ShowFinalLap(HudManager *self) {
    FlowSceneList_Contains(self->list.p, 0xF);
}
}
