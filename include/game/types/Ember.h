#ifndef GAME_TYPES_EMBER_H
#define GAME_TYPES_EMBER_H

#include "game/types/Vec3f.h"

typedef struct Ember {
    unsigned char active;
    Vec pos;
    Vec vel;
    int color;
    float speed;
    float scale;
    float alpha;
    Vec accel;
} Ember;

#endif /* GAME_TYPES_EMBER_H */
