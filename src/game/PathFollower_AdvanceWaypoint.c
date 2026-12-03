/* PathFollower member, compiled as C++ with C linkage. */
#pragma cplusplus on
#include "game/PathFollowerPrivate.h"

extern "C" void PathFollower_AdvanceWaypoint(PathFollower *self) {
    Waypoint_Advance(self->cursor.p);
}
