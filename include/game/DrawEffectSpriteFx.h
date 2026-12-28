#ifndef GAME_DRAWEFFECTSPRITEFX_H
#define GAME_DRAWEFFECTSPRITEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct KartDriver;
struct ItemObject;
void EffectActor_BindKartTargetPair(struct ItemObject *o, struct KartDriver *kart, struct KartDriver *target);
void KartPair3ArmUpdate(struct ItemObject *self);

}

#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"

extern "C" {

void CarrotItemEffect_Update(struct ItemObject *self);
void CelebPop17_SpawnAll(struct DrawEffect *parent);
void CharaPop12_SpawnAll(struct DrawEffect *effect);
void CourseInteractMover_Update(struct ItemObject *self);
void DebrisArray_Update(struct DrawEffect *self);
void KartAttachedSpin_Update(struct ItemObject *self);
void KartBurstShard_SpawnSet(struct DrawEffect *self);
void KartShellRibbon_Update(struct DrawEffect *self);
void SpawnRisingTextAndBurst(struct DrawEffect *effect);
void TripleBladeRing_FollowItem(struct DrawEffect *self, float itemMtx[3][4], float alpha);
void TripleBladeRing_Update(struct DrawEffect *self);
void TwinSpriteOverlay_Update(struct DrawEffect *self);
void VfxBannerSequence_Tick(struct DrawEffect *self);
void VfxSpritePopup_TickType0(struct DrawEffect *p);
void VfxSpritePopup_TickType1(struct DrawEffect *p);

}

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
