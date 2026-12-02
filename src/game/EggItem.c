/*
 * EggItem @ 0x800EADB4..0x800EBC00 (unit-claim #71, retrofit).
 *
 * Goro-Egg item (item kind 0x3B/0x3C): EggItem_OnGroundDriftTick_3B3C /
 * EggItem_Tick_HeldAndHoming_3B3C / EggItem_Dispatch_3B3C, promoted from the
 * asm_fn park to true C (automatic extab, -Cpp_exceptions on). Structural twin
 * of the Taru/Shell item units.
 *
 * Master state (unsigned char)self->state: 0 init, 1 active, 2 hit, 3 free.
 * Hit type (unsigned char)self->mode: 0 rebound, 3 tether, 4/7 shatter, 5/9 ground drift.
 * Work area sub = self->work (ItemWorkCommon; rollSeCh = SE 200 channel).
 */

#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

/* --- extern decls: callees --- */
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
#ifdef __MWERKS__
extern int Item_AdvanceFallingDrop(ItemObject *self, float gravity, int *landed, float *groundY);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceFallingDrop(void *, int *, float *, float);
static inline int Item_AdvanceFallingDrop_Reordered(void *self, float gravity, int *landed, float *groundY) { return Item_AdvanceFallingDrop(self, landed, groundY, gravity); }
#define Item_AdvanceFallingDrop Item_AdvanceFallingDrop_Reordered
#endif
#ifdef __MWERKS__
extern void Item_BounceOffWall(float k1, float k2, void *self, float *normal, int se, int flag);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(void *, float *, int, int, float, float);
static inline void Item_BounceOffWall_Reordered(float k1, float k2, void *self, float *normal, int se, int flag) { Item_BounceOffWall(self, normal, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_Reordered
#endif
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern void Item_DecayVelocityScalar(ItemObject *item, float scalar);
extern float Item_ProbeLateralGroundPitch(float *pos, float yaw, float a, float b);
extern void Vec2_RotateY(float *dst, float *src, float yaw);
extern float Vec3_ToYaw(float *v);
extern void DrawEffect_ItemHitOriented_Spawn(float *pos, float *vel, int mode);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void GabyouItem_BuildLocalTransformFromHandJoint(float k1, float k2, float k3, void *self, int flag);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void GabyouItem_BuildLocalTransformFromHandJoint(void *, int, float, float, float);
static inline void GabyouItem_BuildLocalTransformFromHandJoint_Reordered(float k1, float k2, float k3, void *self, int flag) { GabyouItem_BuildLocalTransformFromHandJoint(self, flag, k1, k2, k3); }
#define GabyouItem_BuildLocalTransformFromHandJoint GabyouItem_BuildLocalTransformFromHandJoint_Reordered
#endif
#ifdef __MWERKS__
extern void GetSpawnPosition(float x, float y, float z, float *out);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void GetSpawnPosition(float *, float, float, float);
static inline void GetSpawnPosition_Reordered(float x, float y, float z, float *out) { GetSpawnPosition(out, x, y, z); }
#define GetSpawnPosition GetSpawnPosition_Reordered
#endif
extern int ItemAlias_HitRemapLookup(int itemId);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
#ifdef __MWERKS__
extern void Item_InitLaunchFromKart(float k1, float k2, void *self, float *vel);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Item_InitLaunchFromKart(void *, float *, float, float);
static inline void Item_InitLaunchFromKart_Reordered(float k1, float k2, void *self, float *vel) { Item_InitLaunchFromKart(self, vel, k1, k2); }
#define Item_InitLaunchFromKart Item_InitLaunchFromKart_Reordered
#endif
extern float *KartDriver_GetJointByIdx(void *kart, int idx);
extern float *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(float *out, float *mtx);
extern int SoundMgr_CountActiveSEInstances(int se);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int ch);
extern void SoundMgr_PlaySE_WithChannel(int se, float *pos, int ch);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void fn_801B129C(float *pos);
extern void fn_801B14B8(void *driver, void *target);
extern void fn_801B158C(void *driver, void *target);
extern void fn_801B1660(void *driver, void *target);
extern void fn_801B1D5C(void *driver, void *target, int remap, int flag);
extern void ItemHit_Dispatch(ItemObject *self, int a, float *pos, void *target);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
#ifdef __MWERKS__
extern int Item_AdvanceTetherToJoint13(float anchor, float k2, float k3, void *self, float *state);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceTetherToJoint13(void *, float *, float, float, float);
static inline int Item_AdvanceTetherToJoint13_Reordered(float anchor, float k2, float k3, void *self, float *state) { return Item_AdvanceTetherToJoint13(self, state, anchor, k2, k3); }
#define Item_AdvanceTetherToJoint13 Item_AdvanceTetherToJoint13_Reordered
#endif
extern void Item_PrepareHitRebound(ItemObject *self, float *pos, float *vel, int *timer);
extern void ShellPile_Spawn(void *self, void *sub);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int visible);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void Vec3_AddNormalizedXZ(void *self, float *a, float *b);
extern void Vec3_Add_DestFirst(float *dst, float *a, float *b);

/* --- extern decls: sdata2 float tuning bank --- */
extern const float lbl_806D5E28;
extern const float lbl_806D5E2C;
extern const float lbl_806D5E30;
extern const float lbl_806D5E34;
extern const float lbl_806D5E38;
extern const float lbl_806D5E3C;
extern const float lbl_806D5E40;
extern const float lbl_806D5E44;
extern const float lbl_806D5E48;
extern const float lbl_806D5E4C;
extern const float lbl_806D5E50;
extern const float lbl_806D5E54;
extern const float lbl_806D5E58;
extern const float lbl_806D5E5C;
extern const float lbl_806D5E60;
extern const float lbl_806D5E64;
extern const float lbl_806D5E68;
extern const float lbl_806D5E6C;
extern const float lbl_806D5E70;
extern const float lbl_806D5E74;

/* --- extern decls: other data --- */
extern int g_ccClass;
extern const char lbl_8032F480[]; /* "item_goro_egg" joint name */
extern const char lbl_8032F494[]; /* "item_goro_egg_hahen" joint name */

void EggItem_OnGroundDriftTick_3B3C(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec wallVec;
    Vec probePos;
    int landed;
    float groundY;
    float speedCap;
    float range;
    float pitch;

    switch (self->step) {
    case 0:
        if ((int)(unsigned char)self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step = (unsigned char)self->step + 1;
        break;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D5E38;
        if (self->sprite.alpha < lbl_806D5E28) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    self->velocity.y = self->velocity.y + lbl_806D5E3C;
    range = (g_ccClass == 0) ? lbl_806D5E40 : lbl_806D5E44;
    speedCap = (g_ccClass == 0) ? lbl_806D5E48 : lbl_806D5E4C;
    Item_AccelClampVelocity(self, speedCap, range);
    self->rotation.x = BuildOrientationFromYaw(lbl_806D5E34 + self->rotation.x);
    self->rotation.y =
        AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity.x), lbl_806D5E50);
    Item_DecayVelocityScalar(self, lbl_806D5E30);
    if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
        wallVec = wallResult;
        Item_BounceOffWall(lbl_806D5E54, lbl_806D5E28, self, (float *)&wallVec, 0, 0);
    }
    FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x));
    if (Item_AdvanceFallingDrop(self, lbl_806D5E30, &landed, &groundY) != 0 && landed != 0) {
        self->velocity.y = self->velocity.y * lbl_806D5E58;
        probePos = self->position;
        pitch = Item_ProbeLateralGroundPitch((float *)&probePos, self->rotation.y, lbl_806D5E5C,
                                             self->position.y - groundY);
        if (lbl_806D5E34 < FAbs_FloatAsDouble(pitch)) {
            if (lbl_806D5E28 < pitch) {
                Vec2_RotateY(&self->velocity.x, &self->velocity.x,
                             lbl_806D5E60 * -(pitch - lbl_806D5E34));
            } else {
                Vec2_RotateY(&self->velocity.x, &self->velocity.x,
                             lbl_806D5E60 * -(lbl_806D5E34 + pitch));
            }
        }
    }
}

static inline void EggItem_StopRollSE(ItemWorkCommon *sub)
{
    if (sub->rollSeCh >= 0) {
        SoundMgr_StopSE_OrSpecial(200, sub->rollSeCh);
        sub->rollSeCh = -1;
    }
}

void EggItem_Tick_HeldAndHoming_3B3C(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec localPos;
    Vec localVel;
    Vec wallVec;
    Vec burstPos;
    Vec burstVel;
    Vec probePos;
    Vec sePos1;
    Vec sePos2;
    int landed;
    float groundY;
    int collision;
    float speedCap;
    float range;
    float pitch;
    float ratio;
    float thr;

    switch (self->step) {
    case 0:
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fallthrough */
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = lbl_806D5E28;
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D5E30, lbl_806D5E28, lbl_806D5E64, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver) != 0) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(lbl_806D5E5C, lbl_806D5E68, self, &sub->anchor.x);
                self->step = (unsigned char)self->step + 1;
                self->subStep = 0;
                return;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
            Mtx44_GetTranslation_RowMajor(&sub->anchor.x,
                                          KartDriver_GetJointByIdx(sub->driver, 0xc));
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
            sub->timers[0] = 600;
            sub->timers[2] = 0;
            sub->timers[1] = 0;
            sub->u00.directHit = 8;
            sub->rollSeCh = -1;
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case 1:
            break;
        }
        self->velocity.y = self->velocity.y + lbl_806D5E3C;
        range = (g_ccClass == 0) ? lbl_806D5E40 : lbl_806D5E44;
        speedCap = (g_ccClass == 0) ? lbl_806D5E48 : lbl_806D5E4C;
        Item_AccelClampVelocity(self, speedCap, range);
        fn_801B129C(&self->position.x);
        self->rotation.x = BuildOrientationFromYaw(lbl_806D5E34 + self->rotation.x);
        self->rotation.y =
            AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity.x), lbl_806D5E50);
        Item_DecayVelocityScalar(self, lbl_806D5E30);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case 1:
            fn_801B1D5C(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
            /* fallthrough */
        case 2:
            if (collision == 2) {
                fn_801B1660(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            EggItem_StopRollSE(sub);
            if (collision == 1) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            fn_801B158C(sub->driver, ItemTracker_GetTargetKart(self));
            localVel = self->velocity;
            localPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            (float *)&localPos, (float *)&localVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[2] = 5;
            break;
        case 4:
            fn_801B14B8(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            EggItem_StopRollSE(sub);
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(lbl_806D5E28, lbl_806D5E28, lbl_806D5E28, &self->velocity.x);
            EggItem_StopRollSE(sub);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
            if (sub->u00.directHit != 0) {
                sub->u00.directHit = sub->u00.directHit - 1;
            }
            if (sub->u00.directHit != 0) {
                wallVec = wallResult;
                Item_BounceOffWall(lbl_806D5E54, lbl_806D5E28, self, (float *)&wallVec, 0xcb, 3);
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                GetSpawnPosition(lbl_806D5E28, lbl_806D5E28, lbl_806D5E28, &self->velocity.x);
                EggItem_StopRollSE(sub);
                self->state = 2;
                self->step = 0;
                self->mode = 7;
                return;
            }
        }
        ratio = FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x)) / lbl_806D5E6C;
        thr = lbl_806D5E74;
        if (Item_AdvanceFallingDrop(self,
                                    (ratio < thr) ? lbl_806D5E30 : lbl_806D5E70 * ((ratio - thr) / thr) + lbl_806D5E30,
                                    &landed, &groundY) != 0) {
            if (landed != 0) {
                if (sub->timers[1] == 0) {
                    burstVel = self->velocity;
                    burstPos = self->position;
                    DrawEffect_ItemHitOriented_Spawn((float *)&burstPos, (float *)&burstVel, 3);
                    sub->timers[1] = 3;
                }
                self->velocity.y = self->velocity.y * lbl_806D5E58;
                probePos = self->position;
                pitch = Item_ProbeLateralGroundPitch((float *)&probePos, self->rotation.y, lbl_806D5E5C,
                                                     self->position.y - groundY);
                if (lbl_806D5E34 < FAbs_FloatAsDouble(pitch)) {
                    if (lbl_806D5E28 < pitch) {
                        Vec2_RotateY(&self->velocity.x, &self->velocity.x,
                                     lbl_806D5E60 * -(pitch - lbl_806D5E34));
                    } else {
                        Vec2_RotateY(&self->velocity.x, &self->velocity.x,
                                     lbl_806D5E60 * -(lbl_806D5E34 + pitch));
                    }
                }
                if (sub->rollSeCh < 0) {
                    sub->rollSeCh = SoundMgr_CountActiveSEInstances(200);
                    if (sub->rollSeCh >= 0) {
                        sePos1 = self->position;
                        SoundMgr_PlaySE_Positional(200, (float *)&sePos1, sub->rollSeCh);
                    }
                } else {
                    sePos2 = self->position;
                    SoundMgr_PlaySE_WithChannel(200, (float *)&sePos2, sub->rollSeCh);
                }
            } else {
                EggItem_StopRollSE(sub);
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            EggItem_StopRollSE(sub);
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] != 0) {
            return;
        }
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        EggItem_StopRollSE(sub);
        self->state = 2;
        self->step = 0;
        self->mode = 5;
        return;
    }
}

void EggItem_Dispatch_3B3C(ItemObject *self)
{
    Vec pos;
    Vec rot;
    Vec hitVel;
    Vec kartPos;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    int code;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x3c);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_8032F480, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_8032F494, 0x10, 1);
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        /* fallthrough */
    case 1:
        EggItem_Tick_HeldAndHoming_3B3C(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Mtx44_GetTranslation_RowMajor((float *)&kartPos, KartDriver_GetKartRootMtx(sub->target));
            switch (self->step) {
            case 0:
                Item_PrepareHitRebound(self, &sub->vel.x, &sub->anchor.x, (int *)(&sub->timers[0]));
                self->step = (unsigned char)self->step + 1;
                /* fallthrough */
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position.x, sub->target);
                }
                ShellPile_Spawn(self, sub);
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            } else {
                hitVel = sub->anchor;
                Vec3_AddNormalizedXZ(self, &sub->vel.x, (float *)&hitVel);
                Vec3_Add_DestFirst(&self->position.x, (float *)&kartPos, &sub->vel.x);
                Item_DecayVelocityScalar(self, lbl_806D5E30);
                self->rotation.x = BuildOrientationFromYaw(lbl_806D5E34 + self->rotation.x);
            }
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(lbl_806D5E28, lbl_806D5E28, lbl_806D5E28, &self->velocity.x);
                self->sprite.castShadow = 0;
                sub->u14.f = lbl_806D5E28;
                sub->u18.f = self->scale;
                self->step = (unsigned char)self->step + 1;
                /* fallthrough */
            case 1:
                break;
            }
            code = Item_AdvanceTetherToJoint13(sub->u18.f, lbl_806D5E2C, lbl_806D5E2C, self,
                                               &sub->u14.f);
            if (code != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            ShellPile_Spawn(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 7:
            ShellPile_Spawn(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            EggItem_OnGroundDriftTick_3B3C(self, sub);
            break;
        case 5:
            EggItem_OnGroundDriftTick_3B3C(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position.x, &self->position.x, &self->velocity.x);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    if (sub->timers[0] != 0) {
        sub->timers[0] = sub->timers[0] - 1;
    }
    if (sub->timers[1] != 0) {
        sub->timers[1] = sub->timers[1] - 1;
    }
    if (sub->timers[2] != 0) {
        sub->timers[2] = sub->timers[2] - 1;
    }
    if (sub->timers[3] != 0) {
        sub->timers[3] = sub->timers[3] - 1;
    }
}
