#ifndef GAME_DEBRISBURST_H
#define GAME_DEBRISBURST_H

/* game/DebrisBurst.cpp: the falling debris bursts of the boss Koopa coin game
 * (clCGameKP.cpp). The game passes the debris object as void * and
 * tests DebrisBurst_AllActive's result as a byte, so DebrisBurst.cpp
 * (which returns int and takes Vec3f *) keeps its own definitions. */

#include "game/types/Vec3.h"

#ifdef __cplusplus
extern "C" {
#endif

void DebrisBurst_Draw(void *self);
void DebrisBurst_Update(void *self);
int DebrisBurst_TriggerNear(void *self, Vec3 *at, float radius);
int DebrisBurst_CountActive(void *self);
unsigned char DebrisBurst_AllActive(void *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DEBRISBURST_H */
