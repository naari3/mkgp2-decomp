#ifndef GAME_TYPES_DINOMOTIONFILE_H
#define GAME_TYPES_DINOMOTIONFILE_H
#include "game/types/TrackKey.h"

/* A motion file and the joint lists animated from it (clDNStartDino,
 * clDNBress); the tables end with an empty entry. */
struct DinoMotionFile {
    const char *file;
    const struct TrackBinding *joints;
    const struct ChildBinding *extra;
    const char *const *names;
};

#endif
