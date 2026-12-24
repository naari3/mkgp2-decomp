#ifndef GAME_TYPES_TRACKGROUP_H
#define GAME_TYPES_TRACKGROUP_H
#include "game/types/TrackKey.h"

/* A map animation group: its motion file and the joint lists animated from
 * it (clMapAnimManager::LoadGroup; the tables of MapAnim.cpp, clDNStartDino
 * and clDNBress end with an empty entry). */
struct TrackGroup {
    const char *name;
    const TrackBinding *tracks;
    const ChildBinding *children;
    const char *const *animated;
};

#endif
