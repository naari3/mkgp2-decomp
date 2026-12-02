/* Boomerang_LaunchAndTickStateMachine (0x800FF18C): held, flying and
 * landed states of the boomerang item and its partner object. Sub-state 1
 * holds it in the kart's hand until it is thrown, sub-state 2 flies it
 * until it lands, and sub-state 3 lets the partner spin on the ground,
 * pacing its animation along a keyframe curve, until its timer runs out
 * and the return flight starts. A kart hit or a kick on either object ends
 * the flight. */
#include "game/types/ItemObject.h"
#include "game/types/BoomerangWork.h"
#include "game/types/Vec.h"

typedef struct PaceKey {
    float t[4];
    float v[4];
} PaceKey;

#include "game/types/BoomerangWork.h"

extern const PaceKey Boomerang_LaunchAndTickStateMachine_rodata_80330794;
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int a, float x, float y, float z);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern float BuildOrientationFromYaw(float yaw);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float x, float y);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Copy(void *dst, void *src);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(ItemObject *self, Vec n, int se, int flag, float k1, float k2);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(ItemObject *, Vec *, int, int, float, float);
static inline void Item_BounceOffWall_ByValue(ItemObject *self, Vec n, int se, int flag, float k1, float k2) { Item_BounceOffWall(self, &n, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceFallingDrop(ItemObject *self, int *out, void *groundY, float f);
#ifdef __MWERKS__
extern void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, int kind);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitBurst_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Boomerang_ReturnAndAcquireTargetTick(ItemObject *self, BoomerangWork *w);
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
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemObject_DispatchVtable18_GetState(void *kart);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, int b);
extern void SpriteSlot_Container_Free(void *self);

#define C8(o) (*(char *)(self + (o)))

static inline void PaceKey_Eval(PaceKey *k, float x, float *out)
{
    int j;

    if (x <= k->t[0]) {
        *out = k->v[0];
    } else if (k->t[3] <= x) {
        *out = k->v[3];
    } else {
        for (j = 0; j < 3; j++) {
            if (k->t[j] < x && x <= k->t[j + 1]) {
                *out = (x - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) + k->v[j];
            }
        }
    }
}

void Boomerang_LaunchAndTickStateMachine(ItemObject *self, BoomerangWork *w)
{
    PaceKey k;
    Vec n;
    int kicked;
    int hit;
    int landed;
    float x;
    float p;
    float p2;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            w->thrown = 0;
            if (w->sub != 0) {
                SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
            }
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 0.0f, 2.8797927f, 1.5f);
            self->rotation.y = BuildOrientationFromYaw(2.8797927f + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(w->driver)));
            if (w->sub != 0) {
                w->sub->rotation.y = self->rotation.y;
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
                w->thrown = 1;
                Item_InitLaunchFromKart(self, 0, 1.0f, 0.0f);
                if (w->sub != 0) {
                    w->sub->rotation.y = 3.141592f + self->rotation.y;
                }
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
            self->hitState = 1;
            if (w->sub != 0) {
                w->sub->hitState = 1;
            }
            self->sprite.castShadow = 1;
            self->subStep++;
            ItemHitRegistry_AddEntry(self);
        case 1:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            Item_DecayVelocityScalar(self, 4.5f);
            kicked = 0;
            if ((signed char)self->hitState == 2) {
                kicked = 1;
            }
            if (w->sub != 0 && (signed char)w->sub->hitState == 2) {
                Vec3_Copy(&self->hitImpulse, &w->sub->hitImpulse);
                kicked = 1;
            }
            if (kicked) {
                self->hitState = 0;
                if (w->sub != 0) {
                    w->sub->hitState = 0;
                }
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 1.0f;
                self->velocity.x *= 0.1f;
                self->velocity.z *= 0.1f;
                self->state = 2;
                self->step = 0;
                self->mode = 4;
                break;
            }
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(self, n, 0xAA, 1, 0.2f, 0.0f);
            }
            if (Item_AdvanceFallingDrop(self, &landed, 0, 0.0f)) {
                if (landed != 0) {
                    SoundMgr_PlaySE_Positional(0xAA, self->position, 0);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 1);
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    self->step++;
                    self->subStep = 0;
                }
            } else {
                self->hitState = 0;
                if (w->sub != 0) {
                    w->sub->hitState = 0;
                }
                self->state = 2;
                self->step = 0;
                self->mode = 9;
            }
            break;
        }
        break;
    case 3:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            if (w->sub != 0) {
                ItemTracker_AcquireLock(w->sub);
                ItemTracker_SetTrackPhase(w->sub, 0);
            }
            w->timers[0] = 120;
            if (w->sub != 0) {
                SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 3, 0.0f);
            }
            self->subStep++;
            self->mode = 0;
        case 1:
            if (w->sub != 0) {
                x = w->sub->sprite.frame;
                k = Boomerang_LaunchAndTickStateMachine_rodata_80330794;
                PaceKey_Eval(&k, x, &w->pace);
                if (w->sub->sprite.state == 1) {
                    w->timers[0] = 0;
                }
            }
            if (w->timers[0] == 0) {
                w->timers[0] = 900;
                w->pace = 1.0f;
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 1, 0.0f);
                }
                w->hits = 0;
                self->subStep++;
            }
            break;
        case 2:
            Boomerang_ReturnAndAcquireTargetTick(self, w);
            break;
        }
        p = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, p, 0.052359864f);
        p2 = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, p2, 0.052359864f);
        Item_DecayVelocityScalar(self, 4.5f);
        switch (hit = ItemCollision_Check(self)) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            if (hit == 1) {
                ItemObject_DispatchVtable18_GetState(ItemTracker_GetTargetKart(self));
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case 4:
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (w->sub != 0) {
                ItemTracker_ReleaseLock(w->sub);
            }
            if (w->sub != 0) {
                w->sub->hitState = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        }
        if (w->sub != 0) {
            switch (hit = ItemCollision_Check(w->sub)) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
            case 5:
                if (hit == 1) {
                    ItemObject_DispatchVtable18_GetState(ItemTracker_GetTargetKart(w->sub));
                    ItemHit_Dispatch(w->sub, 0, 0, 0);
                    w->hits++;
                    if (w->hits >= 3) {
                        w->timers[0] = 0;
                    }
                }
                ItemTracker_SetTrackPhase(w->sub, 0);
                break;
            case 4:
                w->target = ItemTracker_GetTargetKart(w->sub);
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                ItemTracker_ReleaseLock(w->sub);
                w->sub->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 3;
                return;
            }
        }
        kicked = 0;
        if ((signed char)self->hitState == 2) {
            kicked = 1;
        }
        if (w->sub != 0 && (signed char)w->sub->hitState == 2) {
            Vec3_Copy(&self->hitImpulse, &w->sub->hitImpulse);
            kicked = 1;
        }
        if (kicked) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (w->sub != 0) {
                ItemTracker_ReleaseLock(w->sub);
            }
            if (w->sub != 0) {
                w->sub->hitState = 0;
            }
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.y = 1.0f;
            self->velocity.x *= 0.1f;
            self->velocity.z *= 0.1f;
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (self->subStep == 2 && ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (w->sub != 0) {
                ItemTracker_ReleaseLock(w->sub);
            }
            if (w->sub != 0) {
                w->sub->hitState = 0;
            }
            SpriteSlot_Container_Free(w->sub);
            w->sub = 0;
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
