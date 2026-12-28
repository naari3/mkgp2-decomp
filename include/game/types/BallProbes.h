#ifndef GAME_TYPES_BALLPROBES_H
#define GAME_TYPES_BALLPROBES_H

#include "game/types/Vec.h"

/* The watermelon ball's four probe points (SuikaBallObj.cpp): the
 * centre moved out by the radius along +x, -x, +z and -z. */
typedef struct BallProbes BallProbes;
struct BallProbes {
    /* 0x000 */ Vec v[4];
};

#endif /* GAME_TYPES_BALLPROBES_H */
