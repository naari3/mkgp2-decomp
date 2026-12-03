#include "game/types/ItemObject.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *y, void *n);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Effect_Cluster16_Update(unsigned char *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void VfxEffect_InitVariantAndResetPos(void *e, int variant, float a, float b, float c);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern int g_ccClass;


void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w)
{
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            w->applyTransform = 0;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            if (self->kind != 0x5B) {
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, -0.785398f, 1.2f, self, 1);
            } else {
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, -0.26179934f, 1.2f, self, 1);
            }
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                w->applyTransform = 1;
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.alpha = 0.0f;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
            w->u18.groundY = self->position.y - w->u18.groundY;
            w->timers[0] = 300;
            w->timers[1] = 0;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            w->fx2 = DrawEffect_SpawnDirect(Effect_Cluster16_Update);
            VfxEffect_InitVariantAndResetPos(w->fx2, 0, 0.5f, 0.0f, 0.8f);
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == 0 ? 17.0f : 22.0f,
                                    g_ccClass == 0 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                w->bounces = 1;
            } else {
                w->bounces = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            w->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                self->state = 2;
                self->step = 0;
                self->mode = 4;
                return;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u18.groundY) && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (w->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}
