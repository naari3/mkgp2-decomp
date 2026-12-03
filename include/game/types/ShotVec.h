#ifndef GAME_TYPES_SHOTVEC_H
#define GAME_TYPES_SHOTVEC_H

#include "game/types/Vec3.h"

/* A coin shot's position or velocity (clCGameCoinBase.h). Zero() loads the
 * owning unit's own 0.0f constant, so each unit defines it (inline) right
 * after including this header. */
struct ShotVec : Vec3 {
    inline void Zero();
};

#endif /* GAME_TYPES_SHOTVEC_H */
