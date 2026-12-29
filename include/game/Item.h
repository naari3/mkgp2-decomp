#ifndef GAME_ITEM_H
#define GAME_ITEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
#include "game/types/Vec.h"

extern "C" {

struct KartDriver;
struct KartDriver *FindNearestDriverWithinConeAndRadius(Vec pos, struct KartDriver *exclude, int byDistance, float yaw, float cone, float radius);
void Item_BuildLocalTransformFromHandJoint(float height, float yaw, float scale, struct ItemObject *item, int mode);
struct ItemObject *ItemObject_AllocItemSetEffect(void);
int Item_AdvanceProjectileSimple(float targetHeight, float heightStep, struct ItemObject *item, float *height);
int Item_AdvanceTetherToJoint13(float tetherScale, float spinX, float spinY, struct ItemObject *item, float *progress);
void Item_BendVelocityByGroundProbe(Vec *vel, Vec pos, float yaw, float speed, float pitch);
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, struct ItemObject *item, Vec normal, unsigned int sound, signed char effect);
void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart, Vec pos, Vec vel);
void Item_ComputeBiasedTargetPos(Vec *out, Vec target, struct KartDriver *driver);
void ItemHitRegistry_PruneStale(void);
void ItemHitRegistry_Reset(void);
void Item_InitLaunchFromKart(float distance, float bend, struct ItemObject *self, const Vec *origin);
float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float distance, float heightAdjustment);
void KartDriver_GetJoint13_WorldPos(Vec *out, struct KartDriver *driver);
void KartDriver_TransformWorldToLocalY0(Vec *out, Vec world, struct KartDriver *kart);
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, Vec dir);

}

#endif /* GAME_ITEM_H */
