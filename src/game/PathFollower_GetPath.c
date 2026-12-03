/* PathFollower member, compiled as C++ with C linkage. */
#pragma cplusplus on
#include "game/PathFollowerPrivate.h"

extern "C" int PathFollower_GetPath(PathFollower *self) {
    return self->path;
}
