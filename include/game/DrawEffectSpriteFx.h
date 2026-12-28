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
void CelebPop17_SpawnAll(DrawEffect *parent);
void CharaPop12_SpawnAll(DrawEffect *effect);
void CourseInteractMover_Update(ItemObject *self);
void DebrisArray_Update(DrawEffect *self);
void KartAttachedSpin_Update(ItemObject *self);
void KartBurstShard_SpawnSet(DrawEffect *self);
void KartShellRibbon_Update(DrawEffect *self);
void SpawnRisingTextAndBurst(DrawEffect *effect);
void TripleBladeRing_FollowItem(DrawEffect *self, float itemMtx[3][4], float alpha);
void TripleBladeRing_Update(DrawEffect *self);
void TwinSpriteOverlay_Update(DrawEffect *self);
void VfxBannerSequence_Tick(DrawEffect *self);
void VfxSpritePopup_TickType0(DrawEffect *p);
void VfxSpritePopup_TickType1(DrawEffect *p);

}

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
