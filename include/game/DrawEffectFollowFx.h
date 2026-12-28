#ifndef GAME_DRAWEFFECTFOLLOWFX_H
#define GAME_DRAWEFFECTFOLLOWFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

extern "C" {

struct DrawEffect;
void KyuusyuuFx_Init(DrawEffect *);
void KyuusyuuFx_Update(DrawEffect *fx, Vec pos, float scale, float alpha);
void Effect_RefreshStandby_Init(DrawEffect *); /* the definition's own type */
void Effect_RefreshStandby_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_InkSplat_Update(DrawEffect *);
void Effect_GuruSwirl_FollowItem(DrawEffect *fx, Vec pos, float size, float alpha);
void Effect_GuruSwirl_Init(DrawEffect *);

}

#include "game/types/DrawEffect.h"

extern "C" {

void Effect_UsoAlarmLights_FollowItem(DrawEffect *effect, float matrix[4][4], float alpha);
void Effect_ShieldSphere_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_ShieldSphere_Init(DrawEffect *effect);
void Effect_BossGaraga_FollowItem(DrawEffect *effect, float matrix[4][4], float phase);
void Effect_PookaBalloon_Update(DrawEffect *effect);
void Effect_KlaxonWave_Update(DrawEffect *effect);
void Effect_BossGaraga_Update(DrawEffect *effect);
void Effect_MutekiRings_Init(DrawEffect *effect);
void Effect_ShellShard_Update(DrawEffect *effect);
void Effect_MutekiRings_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_UsoAlarmLights_Init(DrawEffect *effect);

}

#endif /* GAME_DRAWEFFECTFOLLOWFX_H */
