#ifndef GAME_DRAWEFFECTSPAWN_H
#define GAME_DRAWEFFECTSPAWN_H

/* DrawEffectPool.cpp's spawn entry point: takes a free pool entry and
 * gives it the update callback it runs once a frame. */
#include "game/types/DrawEffect.h"

extern "C" {
DrawEffect *DrawEffect_SpawnDirect(DrawEffectCallback callback);
}

#endif /* GAME_DRAWEFFECTSPAWN_H */
