#ifndef GAME_DRAWEFFECTSMOKEFX_H
#define GAME_DRAWEFFECTSMOKEFX_H

#include "game/types/DrawEffect.h"

struct DrawEffect;

extern "C" {

void Effect_Kakukaku_SpawnChildren(DrawEffect *);

void Effect_RakugakiInk_Update(DrawEffect *);

}

extern "C" {

void Effect_OilPool_Update(DrawEffect *self);
void Effect_Kira2_Update(DrawEffect *self);
void Effect_PeachFeather_Update(DrawEffect *self);
void Effect_SurpriseBall_Update(DrawEffect *self);
void Effect_HeartCompound_Update(DrawEffect *self);
void Effect_Heart_Update(DrawEffect *self);
void Effect_WarioGas_Update(DrawEffect *self);
void Effect_SmokeCloud_Update(DrawEffect *self);
void Effect_StarRing_Update(DrawEffect *self);

}

#endif /* GAME_DRAWEFFECTSMOKEFX_H */
