#ifndef GAME_TYPES_GOALLINEPAIR_H
#define GAME_TYPES_GOALLINEPAIR_H

#include "game/types/Vec3.h"

/* The two ends of a goal line, for each driving direction (clCGameDN). */
struct GoalLinePair {
    Vec fwd[2];
    Vec rev[2];
};

#endif
