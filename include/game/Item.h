#ifndef GAME_ITEM_H
#define GAME_ITEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Item;
struct ItemObject;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
void *FindNearestDriverWithinConeAndRadius(Vec pos, void *kart, int flag, float yaw, float cone, float radius);
void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, struct ItemObject *self, int flag);
int ItemCollision_Check(struct ItemObject *self);
void ItemHit_Dispatch(struct ItemObject *self, int a, void *pos, void *b);
void *ItemObject_AllocGabyou(void);
void ItemObject_DecrementCategoryBudget(struct ItemObject *self);
void Item_AccelClampVelocity(struct ItemObject *self, float accel, float maxv);
int Item_AdvanceFallingDrop(struct ItemObject *self, float f, int *out, int a);
int Item_AdvanceProjectileSimple(float a, float b, struct ItemObject *self, void *y);
int Item_AdvanceTetherToJoint13(float scale, float a, float b, struct ItemObject *self, float *tether);
int Item_AdvanceTrackedHomingState(void *item, struct Vec *offset, float k);
void Item_BendVelocityByGroundProbe(void *, struct Vec *, float, float, float);
void Item_BounceOffWall(float, float, struct ItemObject *, struct Vec *, int, int);
int Item_CheckWallCollision(struct ItemObject *self, struct Vec *n, int flag);
void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
void Item_DecayVelocityScalar(struct ItemObject *self, float k);
void Item_HomingScanAndSteer(struct ItemObject *self, void *yaw, int flag);
void Item_InitLaunchFromKart(float x, float y, struct ItemObject *self, void *pos);
int Item_OrbitAnchorKart(struct ItemObject *self, void *off, unsigned int t, float a, float b);
void Item_PrepareHitRebound(struct ItemObject *self, void *a, void *b, void *c);
float Item_ProbeForwardGroundPitch(struct Vec *, float, float, float);
float Item_ProbeLateralGroundPitch(struct Vec *, float, float, float);
void Item_PropagateHitToDriversInRadius(struct ItemObject *self, void *kart);
void Item_RenderCharacterScaledFromJoint12(void *item, const void *offset, const void *euler, int mode, float scale);
void Item_RenderFlyingFromKart(struct ItemObject *self, void *obj, int a, float x, float y, float z);
void Item_RenderHandheldByCharacter(struct ItemObject *, struct Vec *, struct Vec *, int, float);
void Item_SpawnGroundExplosionAndFX(struct ItemObject *self);
int KartCharacterParam_GetIdentityIndex(void *);
float KartCharacterParam_GetVfxBindHeightOffset(void *kart);
void KartDriver_CancelItem(void *kart);
void KartDriver_GetJoint13_WorldPos(struct Vec *out, void *kart);
void KartDriver_TransformWorldToLocalY0(void *dst, Vec src, void *kart);
float KartFxParam_GetConst1p5(void *kart);
void KartItem_ApplyEffectToTarget(struct Item *, void *, int);
int KartItem_QueryEffectStateFromIse(void *);
void Vec3_AddNormalizedXZ(struct ItemObject *self, void *a, struct Vec *b);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEM_H */
