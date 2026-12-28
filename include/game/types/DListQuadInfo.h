#ifndef GAME_TYPES_DLISTQUADINFO_H
#define GAME_TYPES_DLISTQUADINFO_H

#include "game/types/Vec.h"

/* One world-space quad that DList_GetWorldQuads (miyazakishare.cpp) extracts from
 * a joint's display list. It has the layout of a ZoneSrc (game/types/
 * ZoneVolume.h): clKPTrap.cpp builds a trigger ZoneVolume from one. The
 * extraction leaves flags, top and bottom 0. */
typedef struct DListQuadInfo {
    Vec vertex[4];
    int flags;
    float top;
    float bottom;
} DListQuadInfo;

#endif /* GAME_TYPES_DLISTQUADINFO_H */
