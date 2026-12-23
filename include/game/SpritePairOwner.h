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

void SpritePairOwner_Draw(struct SpritePairOwner *);
void SpritePairOwner_FadeIn(struct SpritePairOwner *p);
void SpritePairOwner_FadeOut(struct SpritePairOwner *p);
void SpritePairOwner_SetFrontHandlePos(struct SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetFrontPos(struct SpritePairOwner *p, float a, float b);
void SpritePairOwner_Tick(struct SpritePairOwner *);
void SpritePairOwner_dtor(struct SpritePairOwner *p, int flag);

#ifdef __cplusplus
}
#endif

#endif
