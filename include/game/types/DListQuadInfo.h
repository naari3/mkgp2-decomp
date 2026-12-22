#ifndef GAME_TYPES_DLISTQUADINFO_H
#define GAME_TYPES_DLISTQUADINFO_H

#include "game/types/Vec3.h"

/* One world-space quad that DList_GetWorldQuads (DListUtil.c) extracts from
 * a joint's display list; clKPTrap.cpp reads them. */
typedef struct DListQuadInfo {
    Vec3 vertex[4];
    int flags;
    float value1;
    float value2;
} DListQuadInfo;

#endif /* GAME_TYPES_DLISTQUADINFO_H */
