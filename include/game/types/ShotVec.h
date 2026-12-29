#ifndef GAME_TYPES_SHOTVEC_H
#define GAME_TYPES_SHOTVEC_H

#include "game/types/Vec.h"

/* A coin shot's position or velocity (clCGameCoinBase.h). */
struct ShotVec : Vec {
    void Zero() { x = y = z = 0.0f; }
};

#endif /* GAME_TYPES_SHOTVEC_H */
