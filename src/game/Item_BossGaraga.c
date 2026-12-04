#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/types/CameraView.h"

typedef float Mtx44[4][4];

extern void GetSpawnPosition(void *out, float x, float y, float z);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void Effect_SeC2_PositionalUpdate(void);
extern void Vec3_Copy(void *dst, void *src);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Lerp(void *dst, Vec *a, Vec *b, float t);
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern float KartFxParam_GetConst1p5(void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Matrix4_Identity(Mtx44 m);
extern void Matrix4_PreMultiplyRotX(float a, Mtx44 dst, Mtx44 src);
extern void Matrix4_PreMultiplyRotY(float a, Mtx44 dst, Mtx44 src);
extern void Matrix4_PreMultiplyRotZ(float a, Mtx44 dst, Mtx44 src);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, Mtx44 dst, Mtx44 src);
extern void Mtx44_Scale_Uniform(float s, Mtx44 dst, Mtx44 src);
extern void Mtx44_Translate(Mtx44 dst, Mtx44 src, Vec *v);
extern void Effect_BindRes5Aor5B_AnimSpeed(void *e, Mtx44 m, float speed);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);

extern CameraView lbl_805DF3D0;

#define KART_FLAGS(k) (((KartDriver *)(k))->itemBus->mask)

static inline unsigned char Kart_IsFlag200(void *kart)
{
    unsigned char result;
    if ((KART_FLAGS(kart) & 0x20000000000ULL) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

/* State 2, mode 0: fly from the anchor to the target kart (lerped by u14),
 * then hand over to the hit; mode 1 is Item_BossGaraga_StickAndFade. */
void Item_BossGaraga_SeekTarget(ItemObject *self, ItemWorkCommon *sub)
{
    Mtx44 m;
    Vec t;
    Vec t2;
    Vec t3;
    Vec t4;
    Vec b;
    Vec a;
    Vec p;
    float w;

    switch (self->step) {
    case 0:
        sub->timers[1] = 10;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            sub->u14.f = 0.0f;
            sub->fx = DrawEffect_SpawnDirect(Effect_SeC2_PositionalUpdate);
            sub->u18.f = 0.0f;
            Vec3_Copy(&sub->anchor, &self->position);
            Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
            t.y += 25.0f;
            Vec3_Copy(&sub->anchor, &t);
            self->subStep++;
        case 1:
            sub->u14.f += 0.05f;
            if (1.0f < sub->u14.f) {
                sub->u14.f = 1.0f;
            }
            if (1.0f == sub->u14.f && Kart_IsFlag200(sub->target) == 1) {
                self->subStep++;
            }
            if (!(KART_FLAGS(sub->target) & 0x400000000ULL)) {
                self->subStep = 3;
            }
            break;
        case 2:
            sub->u18.f += 0.016666668f;
            if (1.0f < sub->u18.f) {
                sub->u18.f = 1.0f;
            }
            if (!(KART_FLAGS(sub->target) & 0x20000000000ULL)) {
                sub->u14.f = 0.0f;
                self->subStep++;
            }
            break;
        case 3:
            sub->u14.f += 0.05f;
            if (1.0f < sub->u14.f) {
                sub->u14.f = 1.0f;
            }
            sub->u18.f = sub->u18.f - 0.016666668f;
            if (sub->u18.f < 0.0f) {
                sub->u18.f = 0.0f;
                self->sprite.alpha = self->sprite.alpha - 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    if (sub->fx) {
                        (sub->fx)[0xC9] = 1;
                    }
                    sub->fx = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    return;
                }
            }
            break;
        }
        if (!Kart_IsFlag200(sub->target)) {
            Mtx44_GetTranslation_RowMajor(&t2, KartDriver_GetKartRootMtx(sub->target));
            t2.y += 25.0f;
            Vec3_Copy(&sub->anchor, &t2);
        }
        if (1.0f != sub->u14.f || !(KART_FLAGS(sub->target) & 0x20000000000ULL)) {
            a = self->position;
            b = sub->anchor;
            Vec3_Lerp(&self->position, &b, &a, sub->u14.f);
        }
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 1.570796f, 0.17453289f);
        w = sub->u14.f;
        self->rotation.y =
            self->rotation.y * (1.0f - w) + w * Vec3_HorizontalYawTo(&self->position, &lbl_805DF3D0.eye);
        Item_DecayVelocityScalar(self, KartFxParam_GetConst1p5(sub->target));
        if (sub->target && sub->timers[1] == 0) {
            ItemEffectBus *fl = sub->target->itemBus;
            if (!(fl->mask & 0x400000000ULL)) {
                sub->timers[0] = 0;
            }
            if (fl->mask & 0x10000ULL) {
                if (sub->fx) {
                    (sub->fx)[0xC9] = 1;
                }
                sub->fx = 0;
                Mtx44_GetTranslation_RowMajor(&t3, KartDriver_GetKartRootMtx(sub->target));
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &t3);
                GetSpawnPosition(&sub->vel, 0.0f, 1.0f, 1.0f);
                Vec2_RotateY(&sub->vel, &sub->vel, BuildOrientationFromYaw(3.141592f + self->rotation.y));
                self->step = 2;
                self->subStep = 0;
                return;
            }
        }
        if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (sub->fx) {
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotX(-1.570796f, m, m);
            Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 1.0f, m, m);
            Mtx44_Scale_Uniform(1.8f * self->scale, m, m);
            Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
            Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
            Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
            p = self->position;
            Mtx44_Translate(m, m, &p);
            if (self->sprite.animated != 0) {
                Effect_BindRes5Aor5B_AnimSpeed(sub->fx, m, sub->u18.f);
            } else {
                Effect_BindRes5Aor5B_AnimSpeed(sub->fx, m, 0.0f);
            }
        }
        break;
    case 2:
        self->sprite.animated = 1;
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        sub->vel.y += -0.1f;
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&t4, KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->position, &t4, &sub->anchor);
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.17453289f);
        break;
    }
}

extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outY, int a);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern float BuildOrientationFromYaw(float a);
extern const float lbl_806D6788;
extern const float lbl_806D679C;
extern const float lbl_806D67BC;
extern const float lbl_806D67AC;
extern const float lbl_806D678C;

void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec kpos;
    Vec root;
    Vec pos0;
    float groundY;
    Vec pos;

    switch (self->step) {
    case 0:
        pos0 = self->position;
        ItemObject_GetGroundTypeAt(&pos0, &sub->u14.groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = lbl_806D6788;
        }
        if (sub->target) {
            Mtx44_GetTranslation_RowMajor(&kpos, KartDriver_GetKartRootMtx(sub->target));
            Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &kpos);
            Vec3_Copy(&sub->vel, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D6788, lbl_806D6788, lbl_806D6788);
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D679C;
        if (self->sprite.alpha < lbl_806D6788) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (sub->target == 0) {
        if (self->mode != 5) {
            self->velocity.y += lbl_806D67BC;
        }
        pos = self->position;
        if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0)) {
            self->position.y = self->position.y + (groundY - sub->u14.groundY);
            sub->u14.groundY = groundY;
        }
    } else {
        sub->vel.y += lbl_806D67BC;
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->position, &root, &sub->anchor);
    }
    switch (self->mode) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D67AC);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D67AC);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D67AC);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D67AC + self->rotation.x);
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D678C);
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern void Item_InitLaunchFromKart(float a, float b, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_AccelClampVelocity(ItemObject *self, float speedCap, float range);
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
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec *a, Vec *b, int n, float k);
extern void RaceVoice_OnItemMove(void *pos);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern float Vec3_ToYaw(void *v);
extern const Vec lbl_80331668;
extern const Vec lbl_80331674;
extern int g_ccClass;

void Item_BossGaraga_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec a;
    Vec b;
    Vec g;
    Vec apPos;
    Vec apVel;
    Vec se;
    Vec wall;
    float range;
    float speedCap;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 0.0f;
            self->subStep++;
        case 1:
            b = lbl_80331674;
            a = lbl_80331668;
            Item_RenderHandheldByCharacter(self, &a, &b, 2, 1.6f);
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
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            break;
        }
        range = (g_ccClass == 0) ? 1.0f : 2.0f;
        speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
        Item_AccelClampVelocity(self, speedCap, range);
        RaceVoice_OnItemMove(&self->position);
        Item_DecayVelocityScalar(self, 3.0f);
        switch (ItemCollision_Check(self)) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
            ItemHit_Dispatch(self, 0, 0, 0);
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 2:
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            self->state = 2;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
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
        if (sub->timers[1] == 0) {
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
                self->rotation.y = Vec3_ToYaw(&self->velocity);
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
            Item_BounceOffWall(0.1f, 1.0f, self, &wall, 0xCB, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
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
        if (sub->timers[0] == 0) {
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
extern void Item_BossGaraga_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void Item_BossGaraga_SeekTarget(ItemObject *self, ItemWorkCommon *sub);
extern void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *sub);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern const float lbl_806D6794;
extern const float lbl_806D6790;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_BossGaraga(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x6A);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_BossGaraga_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_BossGaraga_SeekTarget(self, sub);
            break;
        case 1:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D6788, lbl_806D6788, lbl_806D6788);
                self->sprite.castShadow = 0;
                sub->u14.tether = lbl_806D6788;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, lbl_806D6794, lbl_806D6794, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D6788, lbl_806D6788, lbl_806D6788);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D678C);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], lbl_806D6790, lbl_806D6790)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case 9:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case 5:
            Item_BossGaraga_StickAndFade(self, sub);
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

