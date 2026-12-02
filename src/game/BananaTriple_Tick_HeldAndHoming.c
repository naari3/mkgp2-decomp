#include "game/types/c_region.h"
C_REGION_BEGIN
/* BananaTriple_Tick_HeldAndHoming_32to36 (0x800E8CAC): banana variants
 * 0x32..0x36 while held on the kart (state 1) and while thrown/homing or
 * lying on the ground (state 2). w is the item's work area (BananaWork).
 * Compiled as C++: the hit call's last parameter is a bool, and the int
 * ternary argument is normalised (neg/or/srwi) at the call. */
C_REGION_END
#pragma cplusplus on

extern "C" {

#include "game/types/ItemObject.h"
#include "game/types/BananaWork.h"
#include "game/types/Vec.h"

extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern float BuildOrientationFromYaw(float yaw);
#ifdef __MWERKS__
extern void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, int kind);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitBurst_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern short ItemAlias_HitRemapLookup(int id);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *groundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *groundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, groundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern KartDriver *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
#ifdef __MWERKS__
extern int Item_AdvanceFallingDrop(ItemObject *self, float gravity, int *landed, float *groundY);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceFallingDrop(ItemObject *, int *, float *, float);
static inline int Item_AdvanceFallingDrop_Reordered(ItemObject *self, float gravity, int *landed, float *groundY) { return Item_AdvanceFallingDrop(self, landed, groundY, gravity); }
#define Item_AdvanceFallingDrop Item_AdvanceFallingDrop_Reordered
#endif
extern int Item_AdvanceProjectileSimple(ItemObject *self, void *groundY, float a, float b);
#ifdef __MWERKS__
extern void Item_BendVelocityByGroundProbe(void *vel, Vec pos, float yaw, float speed, float pitch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(void *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(void *vel, Vec pos, float yaw, float speed, float pitch) { Item_BendVelocityByGroundProbe(vel, &pos, yaw, speed, pitch); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
#ifdef __MWERKS__
extern void Item_BounceOffWall(ItemObject *self, Vec n, int se, int flag, float k1, float k2);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(ItemObject *, Vec *, int, int, float, float);
static inline void Item_BounceOffWall_ByValue(ItemObject *self, Vec n, int se, int flag, float k1, float k2) { Item_BounceOffWall(self, &n, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float x, float y);
#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeForwardGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, Vec a, Vec b, int flag, float s);
extern void Item_SpawnGroundExplosionAndFX(ItemObject *self);
#ifdef __MWERKS__
extern void KartDriver_TransformWorldToLocalY0(void *dst, Vec src, void *kart);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_TransformWorldToLocalY0(void *, Vec *, void *);
static inline void KartDriver_TransformWorldToLocalY0_ByValue(void *dst, Vec src, void *kart) { KartDriver_TransformWorldToLocalY0(dst, &src, kart); }
#define KartDriver_TransformWorldToLocalY0 KartDriver_TransformWorldToLocalY0_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int visible);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern float Vec3_ToPitch(void *v);
extern float Vec3_ToYaw(void *v);
extern void fn_801B14B8(void *kart, void *target);
extern void fn_801B158C(void *kart, void *target);
extern void fn_801B1660(void *kart, void *target);
extern void fn_801B1D5C(void *kart, void *target, int alias, bool flag);

extern int g_ccClass;
extern unsigned char BananaTriple_Tick_HeldAndHoming_32to36_rodata_8032EFF0[];
extern char BananaTriple_data_804211B0[][0xC0];
extern const float lbl_806D5D90;
extern const float lbl_806D5D94;
extern const float lbl_806D5D98;
extern const float lbl_806D5DA0;
extern const float lbl_806D5DA4;
extern const float lbl_806D5DAC;
extern const float lbl_806D5DB4;
extern const float lbl_806D5DB8;
extern const float lbl_806D5DBC;
extern const float lbl_806D5DC0;
extern const float lbl_806D5DC4;
extern const float lbl_806D5DC8;
extern const float lbl_806D5DCC;
extern const float lbl_806D5DD0;
extern const float lbl_806D5DD4;
extern const float lbl_806D5DD8;


static inline void BananaTriple_SetIdleAnim(ItemObject *self)
{
    if (self->sprite.anim != 4) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, lbl_806D5D90);
        SpriteSlot_SetScale(&self->sprite, lbl_806D5DAC);
    }
}

#pragma exceptions on
#pragma use_lmw_stmw on
void BananaTriple_Tick_HeldAndHoming_32to36(ItemObject *self, BananaWork *w)
{
    unsigned char *base = BananaTriple_Tick_HeldAndHoming_32to36_rodata_8032EFF0;
    Vec n;
    int landed;
    float groundY;
    float pitch;
    float roll;
    int result;
    ItemObject *chained;

    switch (self->step) {
    case 0:
        if (self->kind == 0x35 || self->kind == 0x36 || self->variant != 0) {
            if (self->kind == 0x35 || self->kind == 0x36) {
                Item_SpawnGroundExplosionAndFX(self);
            } else {
                Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, lbl_806D5DAC,
                                               lbl_806D5D90);
                KartDriver_TransformWorldToLocalY0(&self->position, self->position, w->driver);
            }
            self->scale = lbl_806D5D94;
            self->sprite.alpha = lbl_806D5DAC;
            self->sprite.animated = 0;
            self->step = 2;
            self->subStep = 0;
            break;
        }
        self->step++;
        self->subStep = 0;
        /* fallthrough */
    case 1:
        switch (self->subStep) {
        case 0:
            w->applyTransform = 0;
            if (self->kind != 0x34) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 5, lbl_806D5D90);
                SpriteSlot_SetScale(&self->sprite, lbl_806D5D90);
            } else {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, lbl_806D5D90);
                SpriteSlot_SetScale(&self->sprite, lbl_806D5D90);
            }
            self->sprite.animated = 1;
            self->sprite.alpha = lbl_806D5D90;
            self->subStep++;
            /* fallthrough */
        case 1:
            if (self->kind != 0x34) {
                Item_RenderCharacterScaledFromJoint12(self, *(Vec *)(base + 0x3fc), *(Vec *)(base + 0x408), 1,
                                                      lbl_806D5DB8);
            } else {
                Item_RenderCharacterScaledFromJoint12(self, *(Vec *)(base + 0x414), *(Vec *)(base + 0x420), 1,
                                                      lbl_806D5DBC);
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
                Item_InitLaunchFromKart(self, 0, lbl_806D5DAC, lbl_806D5D90);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            self->sprite.animated = 1;
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetJointVisibilityByName(&self->sprite, BananaTriple_data_804211B0[w->variant], 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, BananaTriple_data_804211B0[w->variant] + 0x40, 0x10,
                                                1);
            ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
            w->u18.groundY = self->position.y - w->u18.groundY;
            w->timers[2] = 0;
            if (self->kind == 0x35 || self->kind == 0x36) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, lbl_806D5D90);
                SpriteSlot_SetScale(&self->sprite, lbl_806D5DAC);
                w->timers[0] = 300;
                w->timers[1] = 60;
                self->subStep = 1;
            } else {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, lbl_806D5D90);
                SpriteSlot_SetScale(&self->sprite, lbl_806D5DAC);
                w->timers[0] = 0;
                w->timers[1] = 0;
                self->subStep = 2;
            }
            break;
        case 1:
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            Item_AccelClampVelocity(self, g_ccClass == 0 ? lbl_806D5DC0 : lbl_806D5DC4,
                                    g_ccClass == 0 ? lbl_806D5DAC : lbl_806D5DA4);
            if (w->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case 2:
            self->velocity.y = self->velocity.y + lbl_806D5DB4;
            if (self->kind == 0x32 || self->kind == 0x33 || self->kind == 0x34) {
                Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            }
            break;
        case 3:
            self->velocity.y = self->velocity.y + lbl_806D5DB4;
            break;
        }
        if (w->timers[1] == 0) {
            BananaTriple_SetIdleAnim(self);
        }
        if (self->kind != 0x34) {
            Item_DecayVelocityScalar(self, lbl_806D5D94);
        } else {
            Item_DecayVelocityScalar(self, lbl_806D5D98);
        }
        result = ItemCollision_Check(self);
        switch (result) {
        case 1:
            fn_801B1D5C(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind),
                        self->subStep == 3 ? 1 : 0);
            /* fallthrough */
        case 2:
            if (result == 2) {
                fn_801B1660(w->driver, ItemTracker_GetTargetKart(self));
            }
            /* fallthrough */
        case 3:
            if (result == 3) {
                fn_801B158C(w->driver, ItemTracker_GetTargetKart(self));
            }
            fn_801B14B8(w->driver, ItemTracker_GetTargetKart(self));
            if (self->subStep != 3 && result == 3) {
                w->approach = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                w->timers[2] = 5;
                break;
            }
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            if (self->subStep == 1) {
                w->landed = 1;
            } else {
                w->landed = 0;
            }
            if (result == 1) {
                w->directHit = 1;
            } else {
                w->directHit = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 4:
            fn_801B14B8(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            if ((int)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = lbl_806D5DA4;
                self->velocity.x = self->velocity.x * lbl_806D5DC8;
                self->velocity.z = self->velocity.z * lbl_806D5DC8;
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
        if (self->subStep != 3 && Item_CheckWallCollision(self, &n, 0)) {
            if (self->kind != 0x34) {
                Item_BounceOffWall(self, n, 0, 2, lbl_806D5DC8, lbl_806D5D90);
            } else {
                Item_BounceOffWall(self, n, 0, 3, lbl_806D5DC8, lbl_806D5D90);
            }
            BananaTriple_SetIdleAnim(self);
            if (self->subStep == 1) {
                w->timers[0] = 0;
            }
        }
        if (self->subStep == 0 || self->subStep == 1) {
            result = Item_AdvanceProjectileSimple(self, &w->u18.groundY, lbl_806D5DCC, lbl_806D5DCC);
            if (self->kind == 0x35 || self->kind == 0x36) {
                self->rotation.x = BuildOrientationFromYaw(lbl_806D5DD0 + Vec3_ToPitch(&self->velocity));
            } else {
                self->rotation.x = Vec3_ToPitch(&self->velocity);
            }
        } else {
            if (self->kind != 0x34) {
                result = Item_AdvanceFallingDrop(self, lbl_806D5DD4, &landed, &groundY);
            } else {
                result = Item_AdvanceFallingDrop(self, lbl_806D5DD4, &landed, &groundY);
            }
            if (landed != 0) {
                if (self->subStep == 2) {
                    if (self->kind != 0x34) {
                        DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    } else {
                        DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 3);
                    }
                    w->timers[0] = 900;
                    self->subStep = 3;
                    ItemHitRegistry_AddEntry(self);
                }
                BananaTriple_SetIdleAnim(self);
                GetSpawnPosition(&self->velocity, lbl_806D5D90, lbl_806D5D90, lbl_806D5D90);
            }
            pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, lbl_806D5DD8, self->position.y - groundY);
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, pitch, lbl_806D5DA0);
            roll = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, lbl_806D5DD8, self->position.y - groundY);
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, roll, lbl_806D5DA0);
        }
        if (result == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (self->subStep == 3 && ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            chained = w->chained;
            if (chained != 0) {
                chained->step = 1;
            }
            w->chained = 0;
            if (self->kind != 0x35 && self->kind != 0x36) {
                ItemObject_DecrementCategoryBudget(self);
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

}
