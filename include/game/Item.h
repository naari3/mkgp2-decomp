#ifndef GAME_ITEM_H
#define GAME_ITEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
#include "game/types/Vec.h"

/* Some item units were compiled calling a few of these with a Vec by value
 * (the caller copies it to the stack and passes its address). Such a unit
 * defines the matching switch before including this header:
 *   ITEM_PROBE_BY_VALUE   Item_ProbeForward/LateralGroundPitch
 *   ITEM_BEND_BY_VALUE    Item_BendVelocityByGroundProbe (pos)
 *   ITEM_RENDER_BY_VALUE  Item_RenderCharacterScaledFromJoint12,
 *                         Item_RenderHandheldByCharacter (offset, rotation)
 *   ITEM_LOCALY0_BY_VALUE KartDriver_TransformWorldToLocalY0 (world)
 *   ITEM_NEAREST_BY_VALUE FindNearestDriverWithinConeAndRadius (pos)
 * A unit that wraps such calls for the host (docs/notes/port_abi.md) defines
 * the switch under __MWERKS__ only, and the host gets the pointer form.
 * ITEM_VECS_BY_VALUE leaves out Item_ComputeYawRelativeApproach and
 * Item_ProbeForwardGroundPitch for a unit that declares them itself. */

#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver;
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *kart);
#ifdef ITEM_NEAREST_BY_VALUE
void *FindNearestDriverWithinConeAndRadius(Vec pos, void *kart, int flag, float yaw, float cone, float radius);
#else
void *FindNearestDriverWithinConeAndRadius(const Vec *pos, void *kart, int flag, float yaw, float cone, float radius);
#endif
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
#ifdef ITEM_BEND_BY_VALUE
void Item_BendVelocityByGroundProbe(Vec *vel, Vec pos, float yaw, float speed, float pitch);
#else
void Item_BendVelocityByGroundProbe(Vec *vel, const Vec *pos, float yaw, float speed, float pitch);
#endif
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, struct ItemObject *self, const Vec *normal, unsigned int sound, signed char effect);
int Item_CheckWallCollision(struct ItemObject *self, Vec *outNormal, Vec *outHitPosition);
#ifndef ITEM_VECS_BY_VALUE /* set by a unit that declares these two with the vectors by value */
void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart, const Vec *position, const Vec *direction);
#endif
void Item_DecayVelocityScalar(struct ItemObject *self, float k);
void Item_ComputeBiasedTargetPos(Vec *out, const Vec *target, struct KartDriver *driver);
void ItemObject_TargetFirstHomingMatch(struct ItemObject *self, void *target);
float KartCharacterParam_GetKinopioBoostBonus(const struct KartDriver *self);
void ItemHitRegistry_PruneStale(void);
void ItemHitRegistry_Reset(void);
void KartDriver_GrantItemIfBounded(struct KartDriver *kart, int id, unsigned char force);
void Item_HomingScanAndSteer(struct ItemObject *self, float *yaw, int scanEnabled);
void Item_InitLaunchFromKart(float distance, float bend, struct ItemObject *self, const Vec *origin);
int Item_OrbitAnchorKart(struct ItemObject *self, Vec *off, unsigned int keep, float dYaw, float dPitch);
void Item_PrepareHitRebound(struct ItemObject *self, Vec *rebound, Vec *oldPosition, unsigned int *state);
#ifdef ITEM_PROBE_BY_VALUE
float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
#else
#ifndef ITEM_VECS_BY_VALUE
float Item_ProbeForwardGroundPitch(const Vec *origin, float yaw, float distance, float heightAdjustment);
#endif
float Item_ProbeLateralGroundPitch(const Vec *origin, float yaw, float distance, float heightAdjustment);
#endif
void Item_PropagateHitToDriversInRadius(struct ItemObject *self, struct KartDriver *kart);
#ifdef ITEM_RENDER_BY_VALUE
void Item_RenderCharacterScaledFromJoint12(struct ItemObject *item, Vec offset, Vec euler, int mode, float scale);
#else
void Item_RenderCharacterScaledFromJoint12(struct ItemObject *item, const void *offset, const void *euler, int mode, float scale);
#endif
void Item_RenderFlyingFromKart(struct ItemObject *self, struct ItemObject *held, int mode, float height, float yaw, float scale);
#ifdef ITEM_RENDER_BY_VALUE
void Item_RenderHandheldByCharacter(struct ItemObject *self, Vec offset, Vec rotation, int mode, float baseScale);
#else
void Item_RenderHandheldByCharacter(struct ItemObject *self, const Vec *offset, const Vec *rotation, int mode, float baseScale);
#endif
void Item_SpawnGroundExplosionAndFX(struct ItemObject *self);
float KartCharacterParam_GetBoostFxSizeFactor(const struct KartDriver *self);
float KartCharacterParam_GetFxSizeFactor(const struct KartDriver *self);
int KartCharacterParam_GetIdentityIndex(const struct KartDriver*self);
float KartCharacterParam_GetVfxBindHeightOffset(const struct KartDriver*self);
int KartDriver_CancelItem(struct KartDriver *kart);
void KartDriver_GetJoint13_WorldPos(Vec *out, void *kart);
#ifdef ITEM_LOCALY0_BY_VALUE
void KartDriver_TransformWorldToLocalY0(Vec *out, Vec world, struct KartDriver *kart);
#else
void KartDriver_TransformWorldToLocalY0(Vec *out, const Vec *world, struct KartDriver *kart);
#endif
float KartFxParam_GetConst1p5(void *kart);
void KartItem_ApplyEffectToTarget(struct ItemObject *item, struct KartDriver *target, int mode);
int KartItem_QueryEffectStateFromIse(struct KartDriver *);
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, const Vec *dir);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEM_H */
