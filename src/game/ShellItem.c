/*
 * ShellItem @ 0x800F4C28..0x800F5B7C (unit-claim #64, retrofit #68).
 *
 * Shell-family item unit (item ids 0x47/0x48/0x49):
 * ShellItem_TickReboundOrCarry / ShellItem_TickHitResolve /
 * ShellItem_TickActive / ShellItem_Update, promoted from the asm_fn
 * park to true C. ItemObject_Partial layout is accessed by raw offsets
 * (no committed struct header yet); see Ghidra bmp_output plate comments.
 *
 * Master state (unsigned char)self->state: 0 init, 1 active, 2 hit, 3 free.
 * Hit type (unsigned char)self->mode: 0 rebound/carry, 3 tether, 4/5/7/9 settle,
 * 6 orbit-anchor recovery.
 * Sub-state buffer sub = self->work.
 */

#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

/* --- extern decls: callees referenced from C bodies --- */
extern signed char ItemObject_GetGroundTypeAt(float *pos, float *outGroundY, int flag);
extern float *KartDriver_GetKartRootMtx(void *kart);
extern float *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(float *out, float *mtx);
extern void Vec3_Add_DestFirst(float *dst, float *a, float *b);
extern void Vec3_Subtract_DestFirst(float *dst, float *a, float *b);
extern void Vec3_AddNormalizedXZ(void *self, float *a, float *b);
extern float Vec3_HorizontalMagnitude(float *v);
extern void Vec3_ScaleXZ(float *dst, float *src, float k);
extern float Vec3_ToYaw(float *v);
#ifdef __MWERKS__
extern void GetSpawnPosition(float x, float y, float z, float *out);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void GetSpawnPosition(float *, float, float, float);
static inline void GetSpawnPosition_Reordered(float x, float y, float z, float *out) { GetSpawnPosition(out, x, y, z); }
#define GetSpawnPosition GetSpawnPosition_Reordered
#endif
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *item, float scalar);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_Container_Free(void *self);
extern void *ItemObject_AllocGabyou(void);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void Item_PrepareHitRebound(ItemObject *self, float *pos, float *vel, int *timer);
extern void ItemHit_Dispatch(ItemObject *self, int a, float *pos, void *target);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int flag);
extern void Item_SpawnGroundExplosionAndFX(ItemObject *self);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *gabyou, int flag, float k1, float k2, float k3);
#ifdef __MWERKS__
extern void Item_InitLaunchFromKart(float k1, float k2, void *self, float *vel);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Item_InitLaunchFromKart(void *, float *, float, float);
static inline void Item_InitLaunchFromKart_Reordered(float k1, float k2, void *self, float *vel) { Item_InitLaunchFromKart(self, vel, k1, k2); }
#define Item_InitLaunchFromKart Item_InitLaunchFromKart_Reordered
#endif
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float k1, float k2, void *self, float *normal, int se, int flag);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(void *, float *, int, int, float, float);
static inline void Item_BounceOffWall_Reordered(float k1, float k2, void *self, float *normal, int se, int flag) { Item_BounceOffWall(self, normal, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_Reordered
#endif
#ifdef __MWERKS__
extern int Item_AdvanceProjectileSimple(float k1, float k2, void *self, float *anchor);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceProjectileSimple(void *, float *, float, float);
static inline int Item_AdvanceProjectileSimple_Reordered(float k1, float k2, void *self, float *anchor) { return Item_AdvanceProjectileSimple(self, anchor, k1, k2); }
#define Item_AdvanceProjectileSimple Item_AdvanceProjectileSimple_Reordered
#endif
#ifdef __MWERKS__
extern int Item_AdvanceTetherToJoint13(float anchor, float k2, float k3, void *self, float *state);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceTetherToJoint13(void *, float *, float, float, float);
static inline int Item_AdvanceTetherToJoint13_Reordered(float anchor, float k2, float k3, void *self, float *state) { return Item_AdvanceTetherToJoint13(self, state, anchor, k2, k3); }
#define Item_AdvanceTetherToJoint13 Item_AdvanceTetherToJoint13_Reordered
#endif
#ifdef __MWERKS__
extern int Item_OrbitAnchorKart(float k1, float k2, void *self, float *offset, int timer);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_OrbitAnchorKart(void *, float *, int, float, float);
static inline int Item_OrbitAnchorKart_Reordered(float k1, float k2, void *self, float *offset, int timer) { return Item_OrbitAnchorKart(self, offset, timer, k1, k2); }
#define Item_OrbitAnchorKart Item_OrbitAnchorKart_Reordered
#endif
extern void fn_801B129C(float *pos);
extern void fn_801B14B8(void *driver, void *target);
extern void fn_801B158C(void *driver, void *target);
extern void fn_801B1660(void *driver, void *target);
extern void fn_801B1D5C(void *driver, void *target, int remap, int flag);

/* --- extern decls: sdata2 float tuning bank --- */
extern const float lbl_806D6128;
extern const float lbl_806D612C;
extern const float lbl_806D6130;
extern const float lbl_806D6134;
extern const float lbl_806D6138;
extern const float lbl_806D613C;
extern const float lbl_806D6140;
extern const float lbl_806D6144;
extern const float lbl_806D6148;
extern const float lbl_806D614C;
extern const float lbl_806D6150;
extern const float lbl_806D6154;
extern const float lbl_806D6158;
extern const float lbl_806D615C;
extern const float lbl_806D6160;
extern const float lbl_806D6164;
extern const float lbl_806D6168;
extern const float lbl_806D616C;
extern const float lbl_806D6170;
extern const float lbl_806D6174;

/* --- extern decls: other data --- */
extern int g_ccClass;
extern unsigned int ShellItem_TickActive_rodata_8032FA38[];

void ShellItem_TickReboundOrCarry(ItemObject *self, ItemWorkCommon *sub)
{
    Vec kartPos;
    Vec hitVel;
    Vec sePos;

    Mtx44_GetTranslation_RowMajor((float *)&kartPos, KartDriver_GetKartRootMtx(sub->target));
    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &sub->vel.x, &sub->anchor.x, (int *)(&sub->timers[0]));
        self->step = (unsigned char)self->step + 1;
        /* fallthrough */
    case 1:
        hitVel = sub->anchor;
        Vec3_AddNormalizedXZ(self, &sub->vel.x, (float *)&hitVel);
        if (sub->timers[0] == 0) {
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            if (sub->u00.directHit != 0) {
                ItemHit_Dispatch(self, 0, &self->position.x, sub->target);
            }
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos, 0);
            sub->anchor.y = lbl_806D612C;
            sub->anchor.x = sub->anchor.x * lbl_806D6138;
            sub->anchor.z = sub->anchor.z * lbl_806D6138;
            sub->timers[0] = 10;
            self->subStep = (unsigned char)self->subStep + 1;
            break;
        case 1:
            break;
        }
        sub->anchor.y = sub->anchor.y + lbl_806D613C;
        Vec3_Add_DestFirst(&sub->vel.x, &sub->vel.x, &sub->anchor.x);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - lbl_806D6140;
            if (self->sprite.alpha < lbl_806D6128) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }
    Vec3_Add_DestFirst(&self->position.x, (float *)&kartPos, &sub->vel.x);
    self->rotation.x = BuildOrientationFromYaw(lbl_806D6144 + self->rotation.x);
    Item_DecayVelocityScalar(self, lbl_806D612C);
    if (FinalLapCoinJump_CheckActiveForObject(sub->target) != 0) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

void ShellItem_TickHitResolve(ItemObject *self, ItemWorkCommon *sub)
{
    float groundY;
    Vec pos;
    Vec pos2;

    switch (self->step) {
    case 0:
        pos = self->position;
        ItemObject_GetGroundTypeAt((float *)&pos, &sub->u14.groundY, 0);
        if ((int)(unsigned char)self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if ((int)(unsigned char)self->mode == 5) {
            self->velocity.y = lbl_806D6128;
        }
        self->step = (unsigned char)self->step + 1;
        break;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D6140;
        if (self->sprite.alpha < lbl_806D6128) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if ((int)(unsigned char)self->mode != 5) {
        self->velocity.y = self->velocity.y + lbl_806D613C;
    }
    pos2 = self->position;
    if (ItemObject_GetGroundTypeAt((float *)&pos2, &groundY, 0) != 0) {
        self->position.y = self->position.y + (groundY - sub->u14.groundY);
        sub->u14.groundY = groundY;
    }
    switch (self->mode) {
    case 4:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D6148 + self->rotation.x);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D6148 + self->rotation.x);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D614C + self->rotation.x);
        break;
    case 5:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D614C + self->rotation.x);
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D612C);
}

void ShellItem_TickActive(ItemObject *self, ItemWorkCommon *sub)
{
    Vec kartPos;
    Vec relPos;
    Vec wallResult;
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    Vec sePos;
    Vec wallVec;
    int collision;
    float speedCap;
    float scaleF;
    float range;
    float dist;

    switch (self->step) {
    case 0:
        if (self->kind == 0x49) {
            Item_SpawnGroundExplosionAndFX(self);
            self->scale = lbl_806D612C;
            self->sprite.alpha = lbl_806D6150;
            self->sprite.animated = 0;
            self->step = 2;
            self->subStep = 0;
            return;
        }
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fallthrough */
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            sub->child = ItemObject_AllocGabyou();
            self->sprite.animated = 1;
            self->sprite.alpha = lbl_806D6128;
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case 1:
            Item_RenderFlyingFromKart(self, sub->child, 1, lbl_806D6154, lbl_806D6158,
                                      lbl_806D6150);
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
                SpriteSlot_Container_Free(sub->child);
                sub->child = 0;
                Item_InitLaunchFromKart(lbl_806D615C, lbl_806D6128, self, &sub->anchor.x);
                self->step = (unsigned char)self->step + 1;
                self->subStep = 0;
                return;
            case 2:
                sub->launch = 0;
                SpriteSlot_Container_Free(sub->child);
                sub->child = 0;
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
            self->sprite.animated = 1;
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            posCopy = self->position;
            ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep = 1;
            /* fallthrough */
        case 1:
            break;
        }
        self->rotation.x = BuildOrientationFromYaw(lbl_806D614C + self->rotation.x);
        switch (self->kind) {
        case 0x47:
            range = (g_ccClass == 0) ? lbl_806D6150 : lbl_806D612C;
            speedCap = (g_ccClass == 0) ? lbl_806D6160 : lbl_806D6164;
            Item_AccelClampVelocity(self, speedCap, range);
            fn_801B129C(&self->position.x);
            break;
        case 0x48:
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            range = (g_ccClass == 0) ? lbl_806D6150 : lbl_806D612C;
            speedCap = (g_ccClass == 0) ? lbl_806D6168 : lbl_806D6160;
            Item_AccelClampVelocity(self, speedCap, range);
            break;
        case 0x49:
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            speedCap = lbl_806D6150 / Vec3_HorizontalMagnitude(&self->velocity.x);
            scaleF = speedCap * ((g_ccClass == 0) ? lbl_806D616C : lbl_806D6170);
            if (sub->homing != 0) {
                Mtx44_GetTranslation_RowMajor((float *)&kartPos,
                                              KartDriver_GetKartRootMtx(sub->homing));
                relPos = *(Vec *)ShellItem_TickActive_rodata_8032FA38;
                relPos.x = kartPos.x - self->position.x;
                relPos.z = kartPos.z - self->position.z;
                dist = Vec3_HorizontalMagnitude((float *)&relPos);
                if (dist < ((g_ccClass == 0) ? lbl_806D616C : lbl_806D6170)) {
                    scaleF = speedCap * dist;
                }
            }
            Vec3_ScaleXZ(&self->velocity.x, &self->velocity.x, scaleF);
            break;
        }
        Item_DecayVelocityScalar(self, lbl_806D612C);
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
            sub->homing = 0;
            localVel = self->velocity;
            localPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            (float *)&localPos, (float *)&localVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        case 4:
            fn_801B14B8(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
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
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((int)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->hitImpulse.x);
                self->velocity.y = lbl_806D612C;
                self->velocity.x = self->velocity.x * lbl_806D6138;
                self->velocity.z = self->velocity.z * lbl_806D6138;
                sePos = self->position;
                SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos, 0);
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
        if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            wallVec = wallResult;
            Item_BounceOffWall(lbl_806D6138, lbl_806D612C, self, (float *)&wallVec, 0xcb, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceProjectileSimple(lbl_806D6174, lbl_806D6150, self, &sub->u14.groundY) == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->sprite.castShadow = 0;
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
        self->state = 2;
        self->step = 0;
        self->mode = 5;
        return;
    }
}

void ShellItem_Update(ItemObject *self)
{
    Vec pos;
    Vec rot;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    int code;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x47:
            SpriteSlot_InitNonLoop(&self->sprite, 0x4a);
            break;
        case 0x48:
            SpriteSlot_InitNonLoop(&self->sprite, 0x4b);
            break;
        case 0x49:
            SpriteSlot_InitNonLoop(&self->sprite, 0x17);
            break;
        }
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        /* fallthrough */
    case 1:
        ShellItem_TickActive(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            ShellItem_TickReboundOrCarry(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(lbl_806D6128, lbl_806D6128, lbl_806D6128, &self->velocity.x);
                self->sprite.castShadow = 0;
                sub->u14.groundY = lbl_806D6128;
                sub->u18.f = self->scale;
                self->step = (unsigned char)self->step + 1;
                break;
            case 1:
                break;
            }
            code = Item_AdvanceTetherToJoint13(sub->u18.f, lbl_806D6134, lbl_806D6134,
                                               self, &sub->u14.groundY);
            if (code != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            ShellItem_TickHitResolve(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(lbl_806D6128, lbl_806D6128, lbl_806D6128, &self->velocity.x);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor.x, &self->position.x,
                                        (float *)(&self->hitBy->position));
                sub->timers[0] = 0x1e;
                self->step = (unsigned char)self->step + 1;
                break;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D612C);
            code = Item_OrbitAnchorKart(lbl_806D6130, lbl_806D6130, self, &sub->anchor.x,
                                        (int)sub->timers[0]);
            if (code != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            ShellItem_TickHitResolve(self, sub);
            break;
        case 9:
            ShellItem_TickHitResolve(self, sub);
            break;
        case 5:
            ShellItem_TickHitResolve(self, sub);
            break;
        }
        break;
    case 3:
        if (self->kind != 0x49) {
            ItemObject_DecrementCategoryBudget(self);
        }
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
