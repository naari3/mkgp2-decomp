#include "game/types/Obj.h"

extern void Waypoint_Advance(int);

void PathFollower_AdvanceWaypoint(void *p0) {
    Waypoint_Advance(((Obj *)p0)->f_C);
}
