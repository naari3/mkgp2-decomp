#ifndef GAME_DRAWEFFECTSPRITEFX_H
#define GAME_DRAWEFFECTSPRITEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver;
struct ItemObject;
void EffectActor_BindKartTargetPair(struct ItemObject *o, struct KartDriver *kart, struct KartDriver *target);
void KartPair3ArmUpdate(struct ItemObject *self);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"

#ifdef __cplusplus
extern "C" {
#endif

void CarrotItemEffect_Update(struct ItemObject *self);
void CelebPop17_SpawnAll(struct DrawEffect *parent);
void CharaPop12_SpawnAll(struct DrawEffect *effect);
void CourseInteractMover_Update(struct ItemObject *self);
void DebrisArray_Update(struct DrawEffect *self);
void KartAttachedSpin_Update(struct ItemObject *self);
void KartBurstShard_SpawnSet(struct DrawEffect *self);
void KartShellRibbon_Update(struct DrawEffect *self);
void SpawnRisingTextAndBurst(struct DrawEffect *effect);
void TripleBladeRing_SetWorldYaw(struct TripleBladeRing *self, float worldMtx[3][4], float yaw);
void TripleBladeRing_Update(struct TripleBladeRing *self);
void TwinSpriteOverlay_Update(struct DrawEffect *self);
void VfxBannerSequence_Tick(struct DrawEffect *self);
void VfxSpritePopup_TickType0(struct DrawEffect *p);
void VfxSpritePopup_TickType1(struct DrawEffect *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
