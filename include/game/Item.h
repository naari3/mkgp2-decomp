#ifndef GAME_ITEM_H
#define GAME_ITEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver;
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *kart);
struct KartDriver *FindNearestDriverWithinConeAndRadius(Vec pos, void *kart, int flag, float yaw, float cone, float radius);
void Item_BuildLocalTransformFromHandJoint(float height, float yaw, float scale, struct ItemObject *self, int flag);
int ItemCollision_Check(struct ItemObject *self);
void ItemHit_Dispatch(struct ItemObject *self, signed char kind, Vec *pos, struct KartDriver *kart);
struct ItemObject *ItemObject_AllocItemSetEffect(void);
void ItemObject_DecrementCategoryBudget(struct ItemObject *self);
void Item_AccelClampVelocity(struct ItemObject *self, float accel, float maxv);
int Item_AdvanceFallingDrop(struct ItemObject *self, float clearance, int *landed, float *outGroundY);
int Item_AdvanceProjectileSimple(float targetHeight, float heightStep, struct ItemObject *self, float *height);
int Item_AdvanceTetherToJoint13(float scale, float yawStep, float pitchStep, struct ItemObject *self, float *tether);
int Item_AdvanceTrackedHomingState(struct ItemObject *item, Vec *velocity, float step);
void Item_BendVelocityByGroundProbe(Vec *vel, Vec pos, float yaw, float speed, float pitch);
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, struct ItemObject *self, Vec normal, unsigned int sound, signed char effect);
int Item_CheckWallCollision(struct ItemObject *self, Vec *outNormal, Vec *outHitPosition);
void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart, Vec pos, Vec vel);
void Item_EaseScale(struct ItemObject *self, float k);
void Item_ComputeBiasedTargetPos(Vec *out, Vec target, struct KartDriver *driver);
void ItemObject_TargetFirstHomingMatch(struct ItemObject *self, void *target);
float KartCharacterParam_GetHeldItemScale(const struct KartDriver *self);
void ItemHitRegistry_PruneStale(void);
void ItemHitRegistry_Reset(void);
void KartDriver_GrantItemIfBounded(struct KartDriver *kart, int id, unsigned char force);
void Item_HomingScanAndSteer(struct ItemObject *self, float *yaw, int scanEnabled);
void Item_InitLaunchFromKart(float distance, float bend, struct ItemObject *self, const Vec *origin);
int Item_OrbitAnchorKart(struct ItemObject *self, Vec *off, unsigned int keep, float dYaw, float dPitch);
void Item_PrepareHitRebound(struct ItemObject *self, Vec *rebound, Vec *oldPosition, unsigned int *state);
float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
void Item_PropagateHitToDriversInRadius(struct ItemObject *self, struct KartDriver *kart);
void Item_RenderCharacterScaledFromJoint12(struct ItemObject *item, Vec offset, Vec euler, int mode, float scale);
void Item_RenderFlyingFromKart(struct ItemObject *self, struct ItemObject *held, int mode, float height, float yaw, float scale);
void Item_RenderHandheldByCharacter(struct ItemObject *self, Vec offset, Vec rotation, int mode, float baseScale);
void Item_SpawnGroundExplosionAndFX(struct ItemObject *self);
float KartCharacterParam_GetBoostFxSizeFactor(const struct KartDriver *self);
float KartCharacterParam_GetFxSizeFactor(const struct KartDriver *self);
int KartCharacterParam_GetIdentityIndex(const struct KartDriver*self);
float KartCharacterParam_GetVfxBindHeightOffset(const struct KartDriver*self);
int KartDriver_CancelItem(struct KartDriver *kart);
void KartDriver_GetJoint13_WorldPos(Vec *out, struct KartDriver *kart);
void KartDriver_TransformWorldToLocalY0(Vec *out, Vec world, struct KartDriver *kart);
float KartFxParam_GetConst1p5(struct KartDriver *kart);
void KartItem_ApplyEffectToTarget(struct ItemObject *item, struct KartDriver *target, int mode);
int KartItem_QueryEffectStateFromIse(struct KartDriver *);
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, Vec dir);

void Item_PropagateHitToAllDrivers(ItemObject *self, struct KartDriver *driver);
int Item_AdvanceProjectileGravity(ItemObject *self, float *groundY, float targetHeight, float heightStep, float gravity);
#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEM_H */
