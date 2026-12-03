/* PathFollower member, compiled as C++ with C linkage. */
#pragma cplusplus on
#include "game/PathFollowerPrivate.h"

extern "C" void PathFollower_SetWaypointIndex(PathFollower *self, int index) {
    PathCursor_SetIndex(self->cursor.p, index);
}
