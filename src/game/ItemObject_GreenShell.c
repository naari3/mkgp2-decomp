#include "game/types/ItemObject.h"
#include "game/types/GreenShellWork.h"
#include "game/types/Vec.h"

/* GreenShell_State1_Held (0x800EF2DC): held and flying states of the
 * green shell items (kinds 0x3D..0x3F). Sub-state 1 holds the shell in the
 * kart's hand until it is thrown, sub-state 2 rolls it along the ground
 * with a spin, bouncing off walls a few times and leaving the flying
 * state on a kart hit, a wall stop, a fall or a timeout. */

extern int g_ccClass;
#ifdef __MWERKS__
extern void Item_BendVelocityByGroundProbe(void *vel, Vec pos, float yaw, float speed, float pitch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(void *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(void *vel, Vec pos, float yaw, float speed, float pitch) { Item_BendVelocityByGroundProbe(vel, &pos, yaw, speed, pitch); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
#ifdef __MWERKS__
extern void KartDriver_TransformWorldToLocalY0(void *dst, Vec src, void *kart);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_TransformWorldToLocalY0(void *, Vec *, void *);
static inline void KartDriver_TransformWorldToLocalY0_ByValue(void *dst, Vec src, void *kart) { KartDriver_TransformWorldToLocalY0(dst, &src, kart); }
#define KartDriver_TransformWorldToLocalY0 KartDriver_TransformWorldToLocalY0_ByValue
#endif
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void SpriteSlot_Container_Free(void *self);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Effect_Cluster16_Update(unsigned char *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double x);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec n, int se, int flag);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceProjectileGravity(ItemObject *self, float *groundY, float a, float b, float c);

static inline float sinf(float x)
{
    return sin(x);
}

static inline void GreenShell_StopRollSE(GreenShellWork *w)
{
    if (w->seCh >= 0) {
        SoundMgr_StopSE_OrSpecial(0x80, w->seCh);
        w->seCh = -1;
    }
}

extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Effect_SparkSprayCompound_Update(unsigned char *self);
extern void Effect_SpinBurst_Update(unsigned char *self);
extern void GreenShell_State1_Held(ItemObject *self, GreenShellWork *w);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloatMax(float max);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec3_Scale(float s, void *out, void *in);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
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
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
#ifdef __MWERKS__
extern void Effect_SparkSpray_PlaceChildren(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_SparkSpray_PlaceChildren(unsigned char *, Vec *, float, float);
static inline void Effect_SparkSpray_PlaceChildren_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_SparkSpray_PlaceChildren(e, &pos, scale, alpha); }
#define Effect_SparkSpray_PlaceChildren Effect_SparkSpray_PlaceChildren_ByValue
#endif
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void GreenShell_Spin(ItemObject *self, GreenShellWork *w)
{
    self->rotation.y = BuildOrientationFromYaw(self->rotation.y + w->spin);
    w->phase = BuildOrientationFromYaw(0.5235987f + w->phase);
    self->rotation.x = 0.785398f * sinf(w->phase);
    Item_DecayVelocityScalar(self, 1.75f);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void GreenShell_Shatter(ItemObject *self, GreenShellWork *w, int copyTimer)
{
    unsigned char *e;
    int i;
    Vec v;
    Vec s;

    switch (self->kind) {
    case 0x3D:
    case 0x3F:
        for (i = 0; i < 15; i++) {
            e = DrawEffect_SpawnDirect(Effect_SpinBurst_Update);
            if (e != 0) {
                *(int *)(e + 0x10) = self->kind;
                Vec3_Copy(e + 0x8C, &self->position);
                GetSpawnPosition(&v, 0.0f, 0.0f, Rand_RangeFloatMax(7.0f));
                Vec2_RotateX(&v, &v, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                Vec2_RotateY(&v, &v, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                Vec3_Scale(0.2f, &s, &self->velocity);
                Vec3_Lerp(e + 0xA4, v, s, 0.5f);
                *(float *)(e + 0xB0) = 0.4f * self->scale;
                *(void **)(e + 0x11C) = w->target;
            }
        }
        break;
    case 0x3E:
        e = ItemObject_SpawnWithAlias(0x63, 0xFF);
        if (e != 0) {
            e[0x1DC] = w->shellColor;
            if (copyTimer) {
                *(int *)(e + 0x1E0) = w->shellTimer;
            }
            Vec3_Copy(e + 0xA0, &self->position);
            *(void **)(e + 0x180) = w->owner;
            *(void **)(e + 0x184) = w->driver;
        }
        break;
    }
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static void GreenShell_Break(ItemObject *self, GreenShellWork *w)
{
    GreenShell_Shatter(self, w, 0);
}

static void GreenShell_OrbitBack(ItemObject *self, GreenShellWork *w)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&w->launchPos, &self->position, &self->hitBy->position);
        w->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 1.75f);
    if (Item_OrbitAnchorKart(self, &w->launchPos, w->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void GreenShell_TetherToKart(ItemObject *self, GreenShellWork *w)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        w->groundY = 0.0f;
        w->spin = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->spin, 0.087266445f, 0.087266445f, self, &w->groundY)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void GreenShell_Rebound(ItemObject *self, GreenShellWork *w)
{
    Vec root;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &w->rebound, &w->launchPos, &w->timers[0]);
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        if (w->bounces != 0) {
            ItemHit_Dispatch(self, 0, &self->position, w->target);
        }
        GreenShell_Shatter(self, w, 1);
        return;
    }
    Vec3_AddNormalizedXZ(self, &w->rebound, w->launchPos);
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &root, &w->rebound);
    GreenShell_Spin(self, w);
}

static void GreenShell_FadeOnGround(ItemObject *self, GreenShellWork *w)
{
    float gy;

    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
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
    if (self->mode != 5) {
        self->velocity.y += -0.2f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y += gy - w->groundY;
        w->groundY = gy;
    }
    GreenShell_Spin(self, w);
}

void GreenShell_State1_Held(ItemObject *self, GreenShellWork *w)
{
    Vec n;
    int hit;

    switch (self->step) {
    case 0:
        if (self->variant != 0) {
            Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, g_ccClass == 0 ? 17.0f : 22.0f, 0.0f);
            KartDriver_TransformWorldToLocalY0(&self->position, self->position, w->driver);
            self->scale = 1.75f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 1;
            self->step = 2;
            self->subStep = 0;
            break;
        }
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            w->gabyou = ItemObject_AllocGabyou();
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            Item_RenderFlyingFromKart(self, w->gabyou, 1, 0.8f, 0.5235987f, 1.0f);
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
                SpriteSlot_Container_Free(w->gabyou);
                w->gabyou = 0;
                Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, 12));
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->launchPos);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                SpriteSlot_Container_Free(w->gabyou);
                w->gabyou = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->launchPos, KartDriver_GetJointByIdx(w->driver, 12));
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
            ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0);
            w->groundY = self->position.y - w->groundY;
            if (self->kind != 0x3E) {
                w->bounces = 8;
            } else {
                w->bounces = 1;
            }
            w->spin = 0.087266445f;
            w->phase = 0.0f;
            w->timers[0] = 300;
            w->timers[1] = 0;
            w->eff = DrawEffect_SpawnDirect(Effect_Cluster16_Update);
            if (w->eff != 0) {
                switch (self->kind) {
                case 0x3D:
                    *(int *)(w->eff + 0x10) = 0;
                    break;
                case 0x3E:
                    *(int *)(w->eff + 0x10) = 1;
                    break;
                case 0x3F:
                    *(int *)(w->eff + 0x10) = 0;
                    break;
                }
                switch (self->kind) {
                case 0x3D:
                    GetSpawnPosition(w->eff + 0x30, 0.0f, 1.0f, 0.0f);
                    break;
                case 0x3E:
                    GetSpawnPosition(w->eff + 0x30, 0.2f, 0.0f, 1.0f);
                    break;
                case 0x3F:
                    GetSpawnPosition(w->eff + 0x30, 1.0f, 1.0f, 0.0f);
                    break;
                }
            }
            w->seCh = -1;
            self->subStep++;
        case 1:
            break;
        }
        Item_AccelClampVelocity(self, g_ccClass == 0 ? 17.0f : 22.0f, g_ccClass == 0 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        w->spin += 0.034906577f;
        if (1.0471973f < w->spin) {
            w->spin = 1.0471973f;
        }
        self->rotation.y = BuildOrientationFromYaw(self->rotation.y + w->spin);
        w->phase = BuildOrientationFromYaw(0.5235987f + w->phase);
        self->rotation.x = 0.785398f * sinf(w->phase);
        Item_DecayVelocityScalar(self, 1.75f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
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
            GreenShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GreenShell_StopRollSE(w);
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
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.1f;
                self->velocity.z *= 0.1f;
                GreenShell_StopRollSE(w);
                self->state = 2;
                self->step = 0;
                self->mode = 4;
                return;
            }
            GreenShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            if (w->bounces != 0) {
                w->bounces--;
            }
            if (w->bounces != 0) {
                Item_BounceOffWall(0.8f, 0.0f, self, n, 0xCB, 2);
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                Item_BounceOffWall(0.8f, 0.0f, self, n, 0, 0);
                GreenShell_StopRollSE(w);
                self->state = 2;
                self->step = 0;
                self->mode = 7;
                return;
            }
        }
        if (!Item_AdvanceProjectileGravity(self, &w->groundY, 7.0f, 1.0f, -0.2f)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GreenShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (w->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GreenShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 5;
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0x80);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(0x80, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x80, self->position, w->seCh);
        }
        break;
    }
}

/* ItemObject_Tick_Kind3dTo3f_GreenShell (0x800EFC84): per-frame tick of
 * the green shell items (kinds 0x3D..0x3F). State 1 is held/flying, state 2
 * dispatches on how the shell left the flying state: hit rebound, tether
 * back to the kart, shatter, orbit, or a fade on the ground. Kind 0x3F
 * also drives a spark spray, and the shell's trail effect follows it. */

void ItemObject_Tick_Kind3dTo3f_GreenShell(ItemObject *self)
{
    GreenShellWork *w = (GreenShellWork *)(self->work);

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x3D:
            SpriteSlot_InitNonLoop(&self->sprite, 0x41);
            break;
        case 0x3E:
            SpriteSlot_InitNonLoop(&self->sprite, 0x42);
            break;
        case 0x3F:
            SpriteSlot_InitNonLoop(&self->sprite, 0x43);
            break;
        }
        self->hitPriority = 3;
        self->hitState = 0;
        if (self->kind == 0x3F) {
            w->spark = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        }
        self->state = 1;
        self->step = 0;
    case 1:
        GreenShell_State1_Held(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            GreenShell_Rebound(self, w);
            break;
        case 3:
            GreenShell_TetherToKart(self, w);
            break;
        case 4:
            GreenShell_Break(self, w);
            break;
        case 6:
            GreenShell_OrbitBack(self, w);
            break;
        case 7:
            GreenShell_Break(self, w);
            break;
        case 9:
            GreenShell_FadeOnGround(self, w);
            break;
        case 5:
            GreenShell_FadeOnGround(self, w);
            break;
        }
        break;
    case 3:
        if (w->eff != 0) {
            w->eff[0xC9] = 1;
        }
        if (w->spark != 0) {
            w->spark[0xC9] = 1;
        }
        w->eff = 0;
        w->spark = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->eff != 0) {
        Vec3_Copy(w->eff + 0x8C, &self->position);
        *(float *)(w->eff + 0xB0) = 0.7f * self->scale;
        *(float *)(w->eff + 0x2C) = self->sprite.alpha;
        w->eff[0x28] = self->sprite.animated;
    }
    if (w->spark != 0) {
        if (self->sprite.animated) {
            Effect_SparkSpray_PlaceChildren(w->spark, self->position, 3.0f * self->scale, self->sprite.alpha);
        } else {
            Effect_SparkSpray_PlaceChildren(w->spark, self->position, 3.0f * self->scale, 0.0f);
        }
    }
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

