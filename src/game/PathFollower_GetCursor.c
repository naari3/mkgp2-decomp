/* PathFollower member, compiled as C++ with C linkage. */
#pragma cplusplus on
#include "game/PathFollowerPrivate.h"

extern "C" FollowerCursor *PathFollower_GetCursor(PathFollower *self) {
    return self->cursor.p;
}
