#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern signed char ItemObject_GetGroundTypeAt(void *, float *outY, int a);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern float BuildOrientationFromYaw(float a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D6A74;
extern const float lbl_806D6A78;
extern const float lbl_806D6A68;
extern const float lbl_806D6A7C;
extern const float lbl_806D6A80;
extern const float lbl_806D6A6C;

void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec pos;
    float groundY;
    float h;

    switch (self->step) {
    case 0:
        self->step++;
    case 1:
        self->velocity.y += lbl_806D6A74;
        pos = self->position;
        if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0)) {
            if (self->position.y - lbl_806D6A78 * self->scale < groundY) {
                self->position.y = groundY + lbl_806D6A78 * self->scale;
                GetSpawnPosition(&self->velocity, lbl_806D6A68, lbl_806D6A68, lbl_806D6A68);
                sub->timers[0] = 10;
                self->step++;
            }
        } else {
            self->step = 3;
        }
        break;
    case 2:
        self->rotation.y = BuildOrientationFromYaw(lbl_806D6A7C + self->rotation.y);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - lbl_806D6A80;
            if (self->sprite.alpha < lbl_806D6A68) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    case 3:
        self->velocity.y += lbl_806D6A74;
        self->sprite.alpha = self->sprite.alpha - lbl_806D6A80;
        if (self->sprite.alpha < lbl_806D6A68) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D6A6C);
}

extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void CarrotItemEffect_Update(void);
extern unsigned char *ItemObject_AllocFromPool(void (*fn)(void));
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Effect_ExplosionPiece_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, void *, int a);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void Vec3_Add_DestFirst(void *, void *, void *);
extern const float lbl_806D6A88;
extern const float lbl_806D6A8C;
extern const float lbl_806D6A84;
extern const float lbl_806D6A94;
extern const float lbl_806D6A90;
extern const float lbl_806D6A98;
extern const float lbl_806D6A9C;
extern const float lbl_806D6AA0;

static inline void SetForward(void *p, float z)
{
    GetSpawnPosition(p, 0.0f, 0.0f, z);
}

void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec root;
    Vec hand;
    Vec pos;
    Vec dir;
    int i;
    unsigned char *e;
    float r;

    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(sub->target));
    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case 1:
        if (sub->timers[0] == 0) {
            if (sub->u00.directHit) {
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
                e = ItemObject_AllocFromPool(CarrotItemEffect_Update);
                *(void **)(e + 0x188) = sub->target;
            }
            Mtx44_GetTranslation_RowMajor(&hand, KartDriver_GetJointByIdx(sub->target, 0xF));
            for (i = 0; i < 5; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e) {
                    Vec3_Copy(e + 0x8C, &hand);
                    SetForward(e + 0xA4, lbl_806D6A84 * Rand_RangeFloat(lbl_806D6A88, lbl_806D6A8C));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, lbl_806D6A90 * Rand_RangeFloat(lbl_806D6A94, lbl_806D6A68));
                    Vec2_RotateY(e + 0xA4, e + 0xA4, lbl_806D6A90 * Rand_RangeFloat(lbl_806D6A98, lbl_806D6A9C));
                    e[0x190] = 0;
                    e[0x191] = 1;
                    *(void **)(e + 0x11C) = sub->target;
                    e[0x192] = 1;
                    GetSpawnPosition(e + 0x120, lbl_806D6AA0, lbl_806D6AA0, lbl_806D6AA0);
                    e[0x193] = 1;
                }
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0x87, &pos, 0);
            self->step++;
        }
        break;
    case 2:
        self->sprite.alpha = self->sprite.alpha - lbl_806D6A80;
        if (self->sprite.alpha < lbl_806D6A68) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    dir = sub->anchor;
    Vec3_AddNormalizedXZ(self, &sub->vel, &dir);
    Vec3_Add_DestFirst(&self->position, &root, &sub->vel);
    Item_DecayVelocityScalar(self, lbl_806D6A6C);
}

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);
extern void RaceVoice_OnItemMove(float *pos);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, float *normal, int se, int flag);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern int g_ccClass;

void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec posCopy;
    Vec sePos2;
    Vec localPos;
    Vec localVel;
    Vec sePos;
    Vec wallVec;
    float range;
    float speedCap;
    int collision;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case 1:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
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
    case 2:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.x *= 0.6f;
        self->velocity.z *= 0.6f;
        self->velocity.y = 2.0f;
        sePos2 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos2, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 1;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        (float *)&localPos, (float *)&localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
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
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.1f;
            self->velocity.z *= 0.1f;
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
        Item_BounceOffWall(0.1f, 2.0f, self, (float *)&wallVec, 0xcb, 2);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->velocity.y = 2.0f;
    self->velocity.x *= 0.1f;
    self->velocity.z *= 0.1f;
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub);
extern void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_UsaMimi(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8E);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 2.7925262f, 1.5f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    sub->launch = 0;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    Item_InitLaunchFromKart(1e+01f, 0.0f, self, 0);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub->launch = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                }
                break;
            }
            break;
        case 1:
            Item_UsaMimi_Homing(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_UsaMimi_HitRebound(self, sub);
            break;
        case 1:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case 4:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case 5:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

