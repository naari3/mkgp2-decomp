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
#endif
