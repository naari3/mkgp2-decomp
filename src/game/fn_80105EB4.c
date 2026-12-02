#include "game/types/ItemObject.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int flag, float a, float b, float c);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float x, float y);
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
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void fn_801B129C(void *pos);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void fn_801B1D5C(void *kart, void *target, int alias, int flag);
extern void fn_801B1660(void *kart, void *target);
extern void fn_801B158C(void *kart, void *target);
extern void fn_801B14B8(void *kart, void *target);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern float Vec3_ToYaw(void *v);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(ItemObject *self, Vec n, int se, int flag, float k1, float k2);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(ItemObject *, Vec *, int, int, float, float);
static inline void Item_BounceOffWall_ByValue(ItemObject *self, Vec n, int se, int flag, float k1, float k2) { Item_BounceOffWall(self, &n, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif

extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void fn_80105CC4(ItemObject *self, ThrownItemWork *w, int type, float yaw);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_Cluster16_Update(unsigned char *e);
extern int Item_AdvanceFallingDrop(ItemObject *self, int *landed, float *gy, float k);

extern int g_ccClass;

#define WB(o) (*(unsigned char **)(w + (o)))

void fn_80105EB4(ItemObject *self, ThrownItemWork *w)
{
    Vec n;
    int landed;
    float gy;
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            w->applyTransform = 1;
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 4.0f, 0.0f, 0.7f);
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                w->applyTransform = 0;
                Item_InitLaunchFromKart(self, &w->anchor, 10.0f, 0.0f);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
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
            w->bounces = 8;
            w->timers[0] = 300;
            w->timers[1] = 0;
            w->timers[2] = 30;
            w->timers[3] = 0;
            Vec3_Copy(&w->anchor, &self->velocity);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            fn_80105CC4(self, w, 0, 0.0f);
            w->fx = DrawEffect_SpawnDirect(Effect_Cluster16_Update);
            if (w->fx != 0) {
                switch (self->kind) {
                case 0x5F:
                    *(int *)(w->fx + 0x10) = 2;
                    break;
                case 0x60:
                    *(int *)(w->fx + 0x10) = 3;
                    break;
                }
                GetSpawnPosition(w->fx + 0x30, 1.0f, 1.0f, 1.0f);
            }
            SoundMgr_PlaySE_Positional(0xA9, self->position, 0);
            self->subStep++;
        case 1:
            self->velocity.y += -0.5f;
            Item_AccelClampVelocity(self, g_ccClass == 0 ? 17.0f : 22.0f,
                                    g_ccClass == 0 ? 1.0f : 2.0f);
            fn_801B129C(&self->position);
            break;
        case 2:
            if (w->timers[1] == 0) {
                Vec3_Copy(&self->velocity, &w->anchor);
                self->subStep = 1;
            }
            break;
        }
        Item_DecayVelocityScalar(self, 1.2f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            fn_801B1D5C(w->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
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
        case 2:
            fn_801B1660(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            fn_801B158C(w->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[3] = 5;
            break;
        case 4:
            fn_801B14B8(w->driver, ItemTracker_GetTargetKart(self));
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
        if (w->timers[3] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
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
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(self, n, 0, 0, 1.0f, 0.0f);
                self->rotation.y = Vec3_ToYaw(&n);
                if (w->bounces != 0) {
                    w->bounces--;
                }
                if (w->bounces != 0) {
                    if (w->timers[2] == 0) {
                        fn_80105CC4(self, w, 1, self->rotation.y);
                    }
                    if (w->timers[2] == 0) {
                        w->timers[1] = 3;
                        Vec3_Copy(&w->anchor, &self->velocity);
                        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                        self->subStep = 2;
                        return;
                    }
                } else {
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    ItemTracker_ReleaseLock(self);
                    self->hitState = 0;
                    self->state = 2;
                    self->step = 0;
                    self->mode = 7;
                    return;
                }
            }
            self->position.y -= self->velocity.y;
            if (Item_AdvanceFallingDrop(self, &landed, &gy, 0.6f)) {
                self->position.y += self->velocity.y;
                self->position.y += gy - w->u18.groundY;
                w->u18.groundY = gy;
                if (self->position.y < 0.6f * self->scale + gy) {
                    self->position.y = 0.6f * self->scale + gy;
                    self->velocity.y = 4.0f;
                    if (w->timers[2] == 0) {
                        fn_80105CC4(self, w, 2, 0.0f);
                    }
                    if (w->timers[2] == 0) {
                        w->timers[1] = 3;
                        Vec3_Copy(&w->anchor, &self->velocity);
                        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                        self->subStep = 2;
                        return;
                    }
                }
            } else {
                self->position.y += self->velocity.y;
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 9;
                return;
            }
        }
        if (w->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}
