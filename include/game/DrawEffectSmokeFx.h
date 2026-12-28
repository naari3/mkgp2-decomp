#ifndef GAME_DRAWEFFECTSMOKEFX_H
#define GAME_DRAWEFFECTSMOKEFX_H

#include "game/types/DrawEffect.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

extern "C" {

void Effect_Kakukaku_SpawnChildren(DrawEffect *);
void Effect_Kakukaku_FollowItem(DrawEffect *child, Vec pos, float scale, float alpha);

void Effect_RakugakiInk_Update(DrawEffect *);

}

struct Mtx34;

extern "C" {

void Effect_OilPool_Update(DrawEffect *self);
void Effect_Kira2_Update(DrawEffect *self);
void Effect_PeachFeather_Update(DrawEffect *self);
void Effect_HeartCompound_PlaceChildren(DrawEffect *effect, float (*source)[4], float angle, float scale, float opacity);
void Effect_SurpriseBall_Update(DrawEffect *self);
void Effect_HeartCompound_Update(DrawEffect *effect);
void Effect_Heart_Update(DrawEffect *self);
void Effect_WarioGas_Update(DrawEffect *effect);
void Effect_SmokeCloud_DriveSubslots(DrawEffect *e, Vec pos, Vec dir, float alpha);
void Effect_SmokeCloud_Update(DrawEffect *e);
void Effect_StarRing_Update(DrawEffect *effect);

}

#endif /* GAME_DRAWEFFECTSMOKEFX_H */
