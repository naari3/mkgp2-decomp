#ifndef GAME_SPRITEPAIROWNER_H
#define GAME_SPRITEPAIROWNER_H

#include "game/sprite/Sprite.h"
#include "game/FlowScene.h"
#include "game/types/Sprite.h"
#include "game/types/SpritePairOwner.h"
extern "C" {
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_SetPos(int, float, float);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(int);
void ResCtrl_Clear(ResCtrl *);
int SpriteHandle_CreateDefault(ResCtrl *, int);
}
/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SpritePairOwner;

#ifdef __cplusplus
extern "C" {
#endif

void SpritePairOwner_Tick(struct SpritePairOwner *);
void SpritePairOwner_dtor(struct SpritePairOwner *p, int flag);
void SpritePairOwner_Reset(struct SpritePairOwner *p); /* SpritePairOwner::Reset, under the name symbols.txt gives it */

#ifdef __cplusplus
}
#endif

#endif
