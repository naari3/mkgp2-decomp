/* ---- Item_BossGaraga.c ---- */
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

extern CameraView g_drawEffectCamera;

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
            self->rotation.y * (1.0f - w) + w * Vec3_HorizontalYawTo(&self->position, &g_drawEffectCamera.eye);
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
extern const Vec g_bossGaragaHeldOffset;
extern const Vec g_bossGaragaHeldRotation;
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
            b = g_bossGaragaHeldRotation;
            a = g_bossGaragaHeldOffset;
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

/* ---- Item_Tick_Killer2Shot.c ---- */
/* Item class 112: the shot "killer 2" (class 111, Item_Tick_Hou2) turns into
 * when fired (g_itemAliasTable {111, 112}). Item_Killer2Shot_Fly is its homing
 * flight step: lock on, fly at 30 (40 above class 0), report the hit. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_SpawnGroundExplosionAndFX(ItemObject *self);
extern float Vec3_Magnitude_Wrapper(void *v);
extern void Vec3_Scale(float s, void *dst, void *src);
extern void Effect_Res76_MatrixSource_Init(void);
extern float Vec3_ToPitch(void *v);
extern int ItemCollision_Check(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern int g_ccClass;

void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *sub)
{
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    float speed;
    float mag;
    int collision;

    switch (self->step) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 0;
        self->sprite.castShadow = 1;
        Item_SpawnGroundExplosionAndFX(self);
        speed = (g_ccClass == 0) ? 3e+01f : 4e+01f;
        mag = 1.0f / Vec3_Magnitude_Wrapper(&self->velocity);
        Vec3_Scale(mag * speed, &self->velocity, &self->velocity);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 1.5f;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt(&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 0;
        sub->timers[1] = 3;
        sub->fx = DrawEffect_SpawnDirect(Effect_Res76_MatrixSource_Init);
        self->step++;
    case 1:
        break;
    }
    self->rotation.x = Vec3_ToPitch(&self->velocity);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (collision == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
    case 4:
        if (collision == 4) {
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
        }
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (collision == 1) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        if (collision != 4) {
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 3;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        &localPos, &localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[0] = 5;
        break;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[0] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (sub->timers[1] == 0 && (signed char)self->hitState == 0) {
        self->hitState = 1;
    }
    if ((int)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 4;
        return;
    }
    if (Item_CheckWallCollision(self, 0, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 9;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_PrepareHitRebound(ItemObject *self, void *pos, void *vel, void *timer);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *target);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_AddNormalizedXZ(void *self, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void DrawEffect_Free(void *e);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetLocalMatrix4x3(void *out, void *slot, const char *name);
extern void VfxEffect_UpdateChildSpinMatrix_Helper(void *e, void *m);
extern char lbl_80331680[];


void Item_Tick_Killer2Shot(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    float m[3][4];
    Vec pos;
    Vec rot;
    Vec hitVel;
    Vec kartPos;
    unsigned char *o;

    switch (self->state) {
    case 0:
        self->kind = 0x70;
        SpriteSlot_InitNonLoop(&self->sprite, 0x6B);
        self->sprite.flags = 4;
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_Killer2Shot_Fly(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
                Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                }
                o = ItemObject_SpawnWithAlias(0x64, 0xFF);
                if (o) {
                    Vec3_Copy(o + 0xA0, &self->position);
                    *(int *)(o + 0x180) = (int)sub->owner;
                    *(int *)(o + 0x184) = (int)sub->driver;
                }
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            } else {
                hitVel = sub->anchor;
                Vec3_AddNormalizedXZ(self, &sub->vel, &hitVel);
                Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
                Vec3_Add_DestFirst(&self->position, &kartPos, &sub->vel);
            }
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u14.tether = 0.0f;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 7:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            switch (self->step) {
            case 0:
                sub->timers[0] = 10;
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                self->sprite.alpha = self->sprite.alpha - 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
            }
            break;
        }
        break;
    case 3:
        DrawEffect_Free(sub->fx);
        sub->fx = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    JointByName_GetLocalMatrix4x3(m, &self->sprite, lbl_80331680);
    VfxEffect_UpdateChildSpinMatrix_Helper(sub->fx, m);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

/* ---- Item_Tick_Hou2.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

void Item_Tick_Hou2(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    if (w->launch) {
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
    }
}
