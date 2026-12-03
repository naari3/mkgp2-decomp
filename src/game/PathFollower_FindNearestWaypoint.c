/* PathFollower member, compiled as C++ with C linkage. */
#pragma cplusplus on
#include "game/PathFollowerPrivate.h"

extern "C" int PathFollower_FindNearestWaypoint(PathFollower *self, float x, float y, float z, float maxDist) {
    return Waypoint_FindNearest(self->cursor.p, 0, x, y, z, maxDist);
}
