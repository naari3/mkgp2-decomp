#include "game/types/Vec3.h"
#include "game/types/ItemObject.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"

typedef struct HitFlashSrc {
    unsigned char pad00[8];
    int kind;                    /* 0x08 */
    unsigned char pad0c[0x9C - 0x0C];
    int param9C;                 /* 0x9C */
    Vec3 pos;                    /* 0xA0 */
} HitFlashSrc;

typedef struct HitFlashTarget {
    unsigned char pad00[0x98];
    int param98;                 /* 0x98 */
    int param9C;                 /* 0x9C */
} HitFlashTarget;

typedef struct HitFlashEffect {
    unsigned char pad000[0x10];
    int variant;                 /* 0x010 */
    unsigned char pad014[0x8C - 0x14];
    Vec3 pos;                    /* 0x08C */
    unsigned char pad098[0xA4 - 0x98];
    Vec3 dir;                    /* 0x0A4 */
    unsigned char pad0b0[0xCC - 0xB0];
    int paramCC;                 /* 0x0CC */
    unsigned char pad0d0[0x11C - 0xD0];
    int param11C;                /* 0x11C */
    unsigned char pad120[0x190 - 0x120];
    unsigned char flag190;       /* 0x190 */
} HitFlashEffect;

extern void Effect_HitFlash_Update(void);
extern HitFlashEffect * DrawEffect_SpawnDirect(void *);
extern void Vec3_Copy(void *, void *);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern void Vec2_RotateX(Vec3 *out, const Vec3 *in, float angle);
extern void Vec2_RotateY(Vec3 *out, const Vec3 *in, float angle);
extern float BuildOrientationFromYaw(float yaw);

extern const float lbl_806D6654; /* 1.5f */
extern const float lbl_806D6658; /* 0.8f */
extern const float lbl_806D665C; /* 1.2f */
extern const float lbl_806D6660; /* deg->rad */
extern const float lbl_806D6664; /* -90.0f */
extern const float lbl_806D6668; /* -30.0f */
extern const float lbl_806D666C; /* -180.0f */
extern const float lbl_806D6670; /* 180.0f */
extern const float lbl_806D6674; /* 90.0f */
extern const float lbl_806D6678; /* 270.0f */

void Item_FireBall_SpawnHitFlash(HitFlashSrc *src, HitFlashTarget *target, signed char type, float yaw)
{
    Vec3 dir;
    int i;

    for (i = 0; i < 8; i++) {
        HitFlashEffect *e = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
        if (e != 0) {
            if (src->kind == 0x5F) {
                e->variant = 3;
            } else {
                e->variant = 4;
            }
            Vec3_Copy(&e->pos, &src->pos);
            GetSpawnPosition(&dir, 0.0f, 0.0f,
                             lbl_806D6654 * Rand_RangeFloat(lbl_806D6658, lbl_806D665C));
            switch (type) {
            case 0:
            case 2:
            case 3:
            case 4:
                Vec2_RotateX(&dir, &dir, lbl_806D6660 * Rand_RangeFloat(lbl_806D6664, lbl_806D6668));
                Vec2_RotateY(&dir, &dir, lbl_806D6660 * Rand_RangeFloat(lbl_806D666C, lbl_806D6670));
                break;
            case 1:
            case 5:
                Vec2_RotateX(&dir, &dir, lbl_806D6660 * Rand_RangeFloat(lbl_806D6664, lbl_806D6668));
                Vec2_RotateY(&dir, &dir,
                             BuildOrientationFromYaw(lbl_806D6660 * Rand_RangeFloat(lbl_806D6674, lbl_806D6678) + yaw));
                break;
            case 6:
                GetSpawnPosition(&dir, 0.0f, 0.0f, 0.0f);
                break;
            }
            Vec3_Copy(&e->dir, &dir);
            if (type == 0) {
                e->param11C = target->param98;
            } else {
                e->param11C = target->param9C;
            }
            if (type == 6) {
                e->paramCC = src->param9C;
            }
            if (type == 3 || type == 4 || type == 5) {
                e->flag190 = 1;
            }
        }
    }
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_SetScale(void *slot, float scale);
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
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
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
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec n, int se, int flag);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif

extern void Effect_Cluster16_Update(unsigned char *e);
extern int Item_AdvanceFallingDrop(ItemObject *self, float k, int *landed, float *gy);

extern int g_ccClass;

void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *w)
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
            GabyouItem_BuildLocalTransformFromHandJoint(4.0f, 0.0f, 0.7f, self, 1);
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
                Item_InitLaunchFromKart(10.0f, 0.0f, self, &w->anchor);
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
            Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 0, 0.0f);
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_Cluster16_Update);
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
            RaceVoice_OnItemMove(&self->position);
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
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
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
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[3] = 5;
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
                Item_BounceOffWall(1.0f, 0.0f, self, n, 0, 0);
                self->rotation.y = Vec3_ToYaw(&n);
                if (w->bounces != 0) {
                    w->bounces--;
                }
                if (w->bounces != 0) {
                    if (w->timers[2] == 0) {
                        Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 1, self->rotation.y);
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
            if (Item_AdvanceFallingDrop(self, 0.6f, &landed, &gy)) {
                self->position.y += self->velocity.y;
                self->position.y += gy - w->u18.groundY;
                w->u18.groundY = gy;
                if (self->position.y < 0.6f * self->scale + gy) {
                    self->position.y = 0.6f * self->scale + gy;
                    self->velocity.y = 4.0f;
                    if (w->timers[2] == 0) {
                        Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 2, 0.0f);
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

extern void SpriteSlot_InitLoop(void *slot, int id);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *w);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
#ifdef __MWERKS__
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_AddNormalizedXZ(ItemObject *, void *, Vec *);
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *self, void *a, Vec b) { Vec3_AddNormalizedXZ(self, a, &b); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#endif
extern void *KartDriver_GetKartRootMtx(void *kart);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern double sin(double);
#ifdef __MWERKS__
extern void SpriteSlot_SetPositionFromVec(void *slot, Vec pos);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetPositionFromVec(void *, Vec *);
static inline void SpriteSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { SpriteSlot_SetPositionFromVec(slot, &pos); }
#define SpriteSlot_SetPositionFromVec SpriteSlot_SetPositionFromVec_ByValue
#endif
extern void SpriteSlot_SetRotationQuat(void *slot, float x, float y, float z);
extern void SpriteSlot_SetScaleUniform(void *slot, float s);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item8010670C_Finish(ItemObject *self, ThrownItemWork *w)
{
    switch (self->mode) {
    case 1:
        Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 3, 0.0f);
        break;
    case 4:
        Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 4, 0.0f);
        break;
    case 7:
        Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 5, self->rotation.y);
        break;
    }
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void Item8010670C_GroundFade(ItemObject *self, ThrownItemWork *w)
{
    int landed;
    float gy;

    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    self->position.y -= self->velocity.y;
    if (Item_AdvanceFallingDrop(self, 0.6f, &landed, &gy)) {
        self->position.y += self->velocity.y;
        self->position.y += gy - w->u18.groundY;
        w->u18.groundY = gy;
        if (self->position.y < 0.6f * self->scale + gy) {
            self->position.y = 0.6f * self->scale + gy;
            self->velocity.y = 4.0f;
        }
    } else {
        self->position.y += self->velocity.y;
    }
    self->velocity.y += -0.5f;
    Item_DecayVelocityScalar(self, 1.2f);
}

static inline void Item8010670C_Rebound(ItemObject *self, ThrownItemWork *w)
{
    Vec tp;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &w->offset, &w->anchor, &w->timers[0]);
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        if (w->bounces) {
            ItemHit_Dispatch(self, 0, 0, w->target);
        }
        Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 3, 0.0f);
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
    Vec3_AddNormalizedXZ(self, &w->offset, w->anchor);
    Mtx44_GetTranslation_RowMajor(&tp, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &tp, &w->offset);
    Item_DecayVelocityScalar(self, 1.2f);
}

void Item_Tick_FireBall(ItemObject *self)
{
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float mA[4][4];
    float mB[4][4];
    float s;

    switch (self->state) {
    case 0:
        if (self->kind == 0x5F) {
            SpriteSlot_InitLoop(&self->sprite, 0x5E);
        } else {
            SpriteSlot_InitLoop(&self->sprite, 0x5F);
        }
        w->applyTransform = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 6, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 0.5f);
        self->hitPriority = 2;
        self->hitState = 0;
        w->frame = 0.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_FireBall_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item8010670C_Rebound(self, w);
            break;
        case 1:
            Item8010670C_Finish(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u18.groundY = 0.0f;
                w->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->u18.groundY)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item8010670C_Finish(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                Item_FireBall_SpawnHitFlash((void *)self, (void *)w, 6, 0.0f);
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.2f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item8010670C_Finish(self, w);
            break;
        case 9:
            Item8010670C_GroundFade(self, w);
            break;
        case 5:
            Item8010670C_GroundFade(self, w);
            break;
        }
        break;
    case 3:
        if (w->fx != 0) {
            w->fx[0xC9] = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    w->frame = BuildOrientationFromYaw(0.10471973f + w->frame);
    s = 0.15f * (float)sin(w->frame) + 1.0f;
    if (w->applyTransform == 0) {
        SpriteSlot_SetPositionFromVec(&self->sprite, self->position);
        SpriteSlot_SetRotationQuat(&self->sprite, 0.0f, 0.0f, 0.0f);
        SpriteSlot_SetScaleUniform(&self->sprite, self->scale * s);
    } else {
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_Uniform(s, mB, mB);
        Matrix4_Multiply(mA, mB, mA);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mA);
    }
    if (w->fx != 0) {
        Vec3_Copy(w->fx + 0x8C, &self->position);
        *(float *)(w->fx + 0xB0) = self->scale;
        *(float *)(w->fx + 0x2C) = self->sprite.alpha;
        w->fx[0x28] = self->sprite.animated;
        *(float *)(w->fx + 0x154) = self->sprite.frame / 15.0f;
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

