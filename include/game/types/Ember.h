#ifndef GAME_TYPES_EMBER_H
#define GAME_TYPES_EMBER_H

#include "game/types/Vec.h"

typedef struct Ember {
    unsigned char active;
    Vec pos;
    Vec vel;
    int color;
    float speed;
    float scale;
    float alpha;
    Vec accel;
    void SetPosition(const Vec *position, float velocityZ);
} Ember;

#endif /* GAME_TYPES_EMBER_H */
