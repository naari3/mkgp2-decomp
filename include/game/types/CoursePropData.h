#ifndef GAME_TYPES_COURSEPROPDATA_H
#define GAME_TYPES_COURSEPROPDATA_H

#include "game/types/Vec.h"

/* Where one of clKPChara's course characters stands: position, facing and
 * kind (index into sKinds). */
typedef struct CoursePropData {
    Vec position;
    float yaw;
    int kind;
} CoursePropData;

#endif /* GAME_TYPES_COURSEPROPDATA_H */
