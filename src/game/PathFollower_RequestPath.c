/* PathFollower member, compiled as C++ with C linkage. */
#pragma cplusplus on
#include "game/PathFollowerPrivate.h"

extern "C" void PathFollower_RequestPath(PathFollower *self, int value) {
    self->requested = value;
}
