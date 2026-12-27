#ifndef GAME_TYPES_MODELPATH_H
#define GAME_TYPES_MODELPATH_H

#include "game/types/Vec.h"

typedef struct ModelPath {
    const Vec *points;
    int count;
    float speed;
} ModelPath;

#endif /* GAME_TYPES_MODELPATH_H */
