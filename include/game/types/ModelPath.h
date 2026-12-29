#ifndef GAME_TYPES_MODELPATH_H
#define GAME_TYPES_MODELPATH_H

#include "game/types/Vec.h"

struct ModelPath {
    const Vec *points;
    int count;
    float speed;
};

#endif /* GAME_TYPES_MODELPATH_H */
