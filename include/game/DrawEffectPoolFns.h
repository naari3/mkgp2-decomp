#ifndef GAME_DRAWEFFECTPOOLFNS_H
#define GAME_DRAWEFFECTPOOLFNS_H

/* The functions of DrawEffectPool.cpp that the scenes call, as that unit
 * defines them (game/DrawEffectPool.h holds the pool and its inline
 * allocator). */

#include "game/types/Vec.h"
#include "game/DrawEffectPool.h"

void DrawEffectPool_Update(Vec position, Vec target);
extern "C" {


}

#endif /* GAME_DRAWEFFECTPOOLFNS_H */
