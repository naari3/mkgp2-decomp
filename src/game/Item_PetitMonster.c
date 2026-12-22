#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern float BuildOrientationFromYaw(float a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);

extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);

static void PetitMonster_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[1] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 5.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[1], 0.0f, 0.34906578f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void PetitMonster_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->u14.f = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.34906578f, self, &sub->u14.f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec t;
    Vec dir;
    Vec pos;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[1]);
        self->step++;
    case 1:
        dir = sub->anchor;
        Vec3_AddNormalizedXZ(self, &sub->vel, &dir);
        if (sub->timers[1] == 0) {
            if (sub->directHit) {
                ItemHit_Dispatch(self, 0, 0, sub->target);
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0xCB, &pos, 0);
            self->step++;
            self->subStep = 0;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            sub->anchor.y = 2.0f;
            sub->anchor.x *= 0.2f;
            sub->anchor.z *= 0.2f;
            sub->timers[1] = 10;
            self->subStep++;
        case 1:
            break;
        }
        sub->anchor.y += (-0.1f);
        Vec3_Add_DestFirst(&sub->vel, &sub->vel, &sub->anchor);
        if (sub->timers[1] == 0) {
            self->sprite.alpha = self->sprite.alpha - 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    Item_DecayVelocityScalar(self, 5.0f);
    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float a, float b, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void Item_AccelClampVelocity(ItemObject *self, float speedCap, float range);
extern float BuildOrientationFromYaw(float yaw);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern int g_ccClass;

void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec g;
    Vec apPos;
    Vec apVel;
    Vec se;
    Vec wall;
    float range;
    float speedCap;
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(0.5f, 2.8797927f, 1.6666666f, self, 1);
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
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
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
            g = self->position;
            ItemObject_GetGroundTypeAt(&g, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[1] = 300;
            sub->timers[2] = 0;
            self->subStep++;
        case 1:
            break;
        }
        range = (g_ccClass == 0) ? 1.0f : 2.0f;
        speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
        Item_AccelClampVelocity(self, speedCap, range);
        self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
        Item_DecayVelocityScalar(self, 5.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                sub->directHit = 1;
            } else {
                sub->directHit = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[2] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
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
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.1f;
                self->velocity.z *= 0.1f;
                se = self->position;
                SoundMgr_PlaySE_Positional(0xCB, &se, 0);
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
        if (Item_CheckWallCollision(self, &n, 0)) {
            wall = n;
            Item_BounceOffWall(0.1f, 2.0f, self, &wall, 0xCB, 2);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *sub);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

extern const char lbl_80331648[];
extern const char lbl_80331658[];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_TickFallFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec g1;
    Vec g2;
    float gy;

    switch (self->step) {
    case 0:
        g1 = self->position;
        ItemObject_GetGroundTypeAt(&g1, &sub->u14.f, 0);
        if (self->mode != 5) {
            sub->timers[1] = 10;
        } else {
            sub->timers[1] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[1] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    g2 = self->position;
    if (ItemObject_GetGroundTypeAt(&g2, &gy, 0)) {
        self->position.y = self->position.y + (gy - sub->u14.f);
        sub->u14.f = gy;
    }
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    Item_DecayVelocityScalar(self, 5.0f);
}

void Item_Tick_PetitMonster(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x69);
        self->hitPriority = 3;
        self->hitState = 0;
        self->rotation.y = 0.0f;
        sub->timers[0] = 0;
        sub->u00.directHit = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_PetitMonster_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_PetitMonster_HitRebound(self, sub);
            break;
        case 3:
            PetitMonster_TetherToKart(self, sub);
            break;
        case 4:
            Item_TickFallFade(self, sub);
            break;
        case 6:
            PetitMonster_OrbitBack(self, sub);
            break;
        case 7:
            Item_TickFallFade(self, sub);
            break;
        case 9:
            Item_TickFallFade(self, sub);
            break;
        case 5:
            Item_TickFallFade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (sub->timers[0] == 0) {
        sub->u00.directHit ^= 1;
        if (sub->u00.directHit) {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331648, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331658, 0x10, 1);
        } else {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331648, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331658, 0x10, 0);
        }
        sub->timers[0] = 30;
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

