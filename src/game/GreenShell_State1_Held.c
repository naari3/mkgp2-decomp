/* GreenShell_State1_Held (0x800EF2DC): held and flying states of the
 * green shell items (kinds 0x3D..0x3F). Sub-state 1 holds the shell in the
 * kart's hand until it is thrown, sub-state 2 rolls it along the ground
 * with a spin, bouncing off walls a few times and leaving the flying
 * state on a kart hit, a wall stop, a fall or a timeout. */
#include "game/types/ItemObject.h"
#include "game/types/GreenShellWork.h"
#include "game/types/Vec.h"

#include "game/types/GreenShellWork.h"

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
