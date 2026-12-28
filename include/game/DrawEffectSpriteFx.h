#ifndef GAME_DRAWEFFECTSPRITEFX_H
#define GAME_DRAWEFFECTSPRITEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct KartDriver;
struct ItemObject;
void EffectActor_BindKartTargetPair(ItemObject *o, KartDriver *kart, KartDriver *target);
void KartPair3ArmUpdate(ItemObject *self);

}

#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"

extern "C" {

void CarrotItemEffect_Update(ItemObject *self);
void ToonSmoke_SpawnAll(DrawEffect *parent);
void CharaPop_SpawnParts(DrawEffect *effect);
void CourseInteractMover_Update(ItemObject *self);
void DebrisArray_Update(DrawEffect *self);
void BananaTrainScatter_Update(ItemObject *self);
void PompSplat_Spawn(DrawEffect *self);
void KartShellRibbon_Update(DrawEffect *self);
void SpawnRisingTextAndBurst(DrawEffect *effect);
void MagnetRing_FollowItem(DrawEffect *self, float itemMtx[3][4], float alpha);
void MagnetRing_Update(DrawEffect *self);
void PompInkDrip_Update(DrawEffect *self);
void DrawEffect_FireMovie_Tick(DrawEffect *self);
void DrawEffect_FadeToBlackB_Tick(DrawEffect *p);
void DrawEffect_FadeToBlackA_Tick(DrawEffect *p);

}

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
