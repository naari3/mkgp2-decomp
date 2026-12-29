#ifndef GAME_TYPES_FIREPUFF_H
#define GAME_TYPES_FIREPUFF_H

#include "game/types/Vec.h"

struct FirePuff {
    unsigned char active;
    Vec vel;
    Vec pos;
    float scale;
    float alpha;
    float speed;
    float dscale;
    float pad2c;
    float lift;
    float pad34;
    float fade;
};

#endif /* GAME_TYPES_FIREPUFF_H */
