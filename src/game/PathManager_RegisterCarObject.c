/* PathManager_RegisterCarObject @ 0x8003CF44: claim a path participant slot
 * (first free one when slot == -1) for a car and reset its progress.
 * The free-slot search is a plain loop; mwcc fully unrolls it. */

#include "game/types/PathEntry.h"

typedef struct PathMgr {
    unsigned char pad0[0x10];
    PathEntry entries[8];
    int bonusLap;  /* laps that already gave the timer bonus (PathManager_UpdateAll) */
} PathMgr;

extern const float lbl_806D24E8;
int PathManager_HasPathLoaded(PathMgr *mgr);
int Path_GetTotalCount(PathMgr *mgr);
int Waypoint_FindBestAhead(PathMgr *path, int start, int from, int to, float x, float y, float z, float *outDist);
void KartItem_SetField2ac(void *kart, int slot);

#pragma exceptions on

int PathManager_RegisterCarObject(PathMgr *self, float *px, float *py, float *pz, void *obj,
                                  void *kart, int slot)
{
    PathEntry *e;

    if (PathManager_HasPathLoaded(self) == 0) {
        return -1;
    }
    if (slot == -1) {
        int i;
        for (i = 0; i < 8; i++) {
            if (self->entries[i].node < 0) {
                slot = i;
                break;
            }
        }
    }
    if (slot == -1) {
        return -1;
    }
    e = &self->entries[slot];
    self->bonusLap = 0;
    e->node = Waypoint_FindBestAhead(self, 0, 0, 3, *px, *py, *pz, &e->distance);
    e->field8 = 0;
    e->px = px;
    e->py = py;
    e->pz = pz;
    e->previous[0] = *px;
    e->previous[1] = *py;
    e->previous[2] = *pz;
    e->maxNode = 0;
    e->field74 = 0;
    e->field94 = 0;
    e->field44 = 0;
    e->crossedEnd = 1;
    e->progress = 0;
    e->maxProgress = Path_GetTotalCount(self);
    e->lap = -1;
    e->rank = -1;
    e->field5C = -1;
    e->field60 = 1;
    e->bestLap = lbl_806D24E8;
    e->rankImproved = 0;
    e->totalTime = lbl_806D24E8;
    e->field78 = 0;
    e->pathVariant = 0;
    e->item = obj;
    e->kart = kart;
    e->lapTimes[0] = lbl_806D24E8;
    e->lapTimes[1] = lbl_806D24E8;
    e->lapTimes[2] = lbl_806D24E8;
    e->lapTimes[3] = lbl_806D24E8;
    e->lapTimes[4] = lbl_806D24E8;
    e->lapTimes[5] = lbl_806D24E8;
    e->lapTimes[6] = lbl_806D24E8;
    e->lapTimes[7] = lbl_806D24E8;
    e->lapTimes[8] = lbl_806D24E8;
    e->lapTimes[9] = lbl_806D24E8;
    if (kart != 0) {
        KartItem_SetField2ac(kart, slot);
    }
    return slot;
}

