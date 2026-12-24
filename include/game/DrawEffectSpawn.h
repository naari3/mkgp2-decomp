#ifndef GAME_DRAWEFFECTSPAWN_H
#define GAME_DRAWEFFECTSPAWN_H

/* DrawEffectPool.cpp's spawn entry point: takes a free pool entry and
 * gives it the update callback it runs once a frame. */
#include "game/types/DrawEffect.h"

#ifdef __cplusplus
extern "C" {
#endif
DrawEffect *DrawEffect_SpawnDirect(DrawEffectCallback callback);
#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSPAWN_H */
