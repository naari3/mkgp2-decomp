#ifndef GAME_TYPES_DLISTQUADINFO_H
#define GAME_TYPES_DLISTQUADINFO_H

#include "game/types/Vec.h"

/* One world-space quad that DList_GetWorldQuads (miyazakishare.cpp) extracts from
 * a joint's display list; clKPTrap.cpp reads them. */
typedef struct DListQuadInfo {
    Vec vertex[4];
    int flags;
    float value1;
    float value2;
} DListQuadInfo;

#endif /* GAME_TYPES_DLISTQUADINFO_H */
