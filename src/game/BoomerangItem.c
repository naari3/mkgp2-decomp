#include "game/types/BoomerangWork.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/Vec.h"
#include "game/types/PaceKey.h"

/* Boomerang_ReturnAndAcquireTargetTick (0x800FEE8C): boomerang homing
 * state machine. State 1 picks the nearest racer within 300 units, state 2
 * turns toward it (5 deg/frame) until within 100 units or 30 frames, then
 * swings back (10 deg/frame) until the tracker reports the return. */

extern const float lbl_806D6478; /* 0.0 */
extern const float lbl_806D647C; /* 300.0 */
extern const float lbl_806D6480; /* 5 deg */
extern const float lbl_806D6484; /* 100.0 */
extern const float lbl_806D6488; /* 10 deg */
extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *ctx, int idx);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *, signed char anim, float frame);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern float Vec3_HorizontalDistance(const Vec *a, const Vec *b);
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern void ItemTracker_SetTrackPhase(ItemObject *item, int phase);
extern void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void * KartDriver_GetKartRootMtx(void *);
extern void Mtx_TransposeToMtx44(float dst[4][4], float src[3][4]);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, float mtx[3][4]);
extern float BuildOrientationFromYaw(float yaw);

void Boomerang_ReturnAndAcquireTargetTick(ItemObject *item, BoomerangWork *work)
{
    ItemObject *hand = work->sub;
    float bestDist;

    if (hand == 0) {
        return;
    }
    switch (hand->boomerangReturn.state) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&hand->sprite, 1, lbl_806D6478);
        hand->boomerangReturn.state++;
        hand->boomerangReturn.step = 0;
    case 1: {
        int i;

        switch (hand->boomerangReturn.step) {
        case 0:
            hand->common.target = 0;
            hand->boomerangReturn.step++;
        case 1:
            for (i = 0; i < 0x80; i++) {
                RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
                if (slot != 0 && (slot->type == 0 || (unsigned int)(slot->type - 1) <= 2 || slot->type == 6)) {
                    float m[4][4];
                    Vec pos;
                    float yaw;
                    float dist;
                    KartDriver *kart = slot->ownerKart;

                    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(kart));
                    Mtx44_GetTranslation_ColMajor(&pos, m);
                    yaw = Mtx44_GetYawOfPosZ(m);
                    BuildOrientationFromYaw(Vec3_HorizontalYawTo(&pos, &hand->position) - yaw);
                    dist = Vec3_HorizontalDistance(&hand->position, &pos);
                    if (dist < lbl_806D647C && (hand->common.target == 0 || dist < bestDist)) {
                        hand->common.target = kart;
                        bestDist = dist;
                    }
                }
            }
            if (hand->common.target != 0) {
                hand->boomerangReturn.state++;
                hand->boomerangReturn.step = 0;
            }
            break;
        }
        break;
    }
    case 2: {
        Vec target;
        float dist;
        float yaw;

        Mtx44_GetTranslation_RowMajor(&target, KartDriver_GetKartRootMtx(hand->common.target));
        dist = Vec3_HorizontalDistance(&hand->position, &target);
        yaw = Vec3_HorizontalYawTo(&hand->position, &target);
        switch (hand->boomerangReturn.step) {
        case 0:
            hand->common.timers[0] = 30;
            hand->boomerangReturn.step++;
        case 1:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, lbl_806D6480);
            if (dist < lbl_806D6484) {
                SpriteSlot_SetAnimFrameAndApplyScale(&hand->sprite, 2, lbl_806D6478);
                ItemTracker_SetTrackPhase(hand, 1);
                SoundMgr_PlaySE_Positional(0xAF, item->position, 0);
                hand->boomerangReturn.step++;
            } else if (lbl_806D647C < dist || hand->common.timers[0] == 0) {
                hand->boomerangReturn.state = 1;
                hand->boomerangReturn.step = 0;
            }
            break;
        case 2:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, lbl_806D6488);
            if (hand->sprite.state == 1) {
                ItemTracker_SetTrackPhase(hand, 0);
                hand->boomerangReturn.state = 0;
            }
            break;
        }
        break;
    }
    }
}

/* Boomerang_LaunchAndTickStateMachine (0x800FF18C): held, flying and
 * landed states of the boomerang item and its partner object. Sub-state 1
 * holds it in the kart's hand until it is thrown, sub-state 2 flies it
 * until it lands, and sub-state 3 lets the partner spin on the ground,
 * pacing its animation along a keyframe curve, until its timer runs out
 * and the return flight starts. A kart hit or a kick on either object ends
 * the flight. */

/* The boomerang tick addresses its joints relative to this table. */
const float BoomerangItem_Tick_rodata_80330398[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f,
};

const PaceKey Boomerang_LaunchAndTickStateMachine_rodata_80330794 = {
    { 0.0f, 25.0f, 40.0f, 60.0f },
    { 1.0f, 0.8f, 1.2f, 1.0f }
};
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Copy(void *dst, void *src);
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
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, void *groundY);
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
extern int ItemCollision_Check(ItemObject *self);
extern void ItemObject_DispatchVtable18_GetState(void *kart);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, int b);
extern void SpriteSlot_Container_Free(void *self);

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
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.5f, self, 1);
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
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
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
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0xAA, 1);
            }
            if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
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

static const char boomerangHatiJoint[] = "item_hati_joint";
static const char boomerangFlowerJoint[] = "item_flower_joint";
static const char boomerangTopJoint[] = "item_top_joint";
/* BoomerangItem_Tick (0x800FFBB8): per-frame tick of the boomerang item.
 * On spawn it allocates its partner object (kind 0x57) and splits the two
 * blade joints between them. State 1 is held/flying, state 2 fades it out
 * or tethers it back to the kart. Each frame the partner follows the
 * item's top joint, scaled by the spin pace. */

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void ItemObject_NullTick(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void Boomerang_LaunchAndTickStateMachine(ItemObject *self, BoomerangWork *w);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(void *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void BoomerangItem_Tick(ItemObject *self)
{
    BoomerangWork *w = &self->boomerang;
    float m[4][4];

    switch (self->state) {
    case 0:
        w->spawned = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x55);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, boomerangHatiJoint, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, boomerangFlowerJoint, 0x10, 1);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->thrown = 1;
        self->sprite.flags = 4;
        self->hitPriority = 4;
        self->hitState = 0;
        w->sub = ItemObject_AllocFromPool(ItemObject_NullTick);
        if (w->sub != 0) {
            w->sub->boomerang.shellColor = w->shellColor;
            w->sub->common.active = 1;
            w->sub->kind = 0x57;
            w->sub->parent = self;
            SpriteSlot_InitNonLoop(&w->sub->sprite, 0x56);
            SpriteSlot_SetJointVisibilityByName(&w->sub->sprite, boomerangHatiJoint, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&w->sub->sprite, boomerangFlowerJoint, 0x10, 0);
            w->sub->common.ownerSlot = w->owner.slot;
            w->sub->common.driver = w->driver;
            w->sub->hitPriority = 4;
            w->sub->hitState = 0;
        }
        w->pace = 1.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        Boomerang_LaunchAndTickStateMachine(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 4:
            switch (self->step) {
            case 0:
                if (self->mode != 5) {
                    w->timers[0] = 10;
                } else {
                    w->timers[0] = 0;
                }
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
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
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 4.5f);
            break;
        case 9:
            switch (self->step) {
            case 0:
                if (self->mode != 5) {
                    w->timers[0] = 10;
                } else {
                    w->timers[0] = 0;
                }
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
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
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 4.5f);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->tether = 0.0f;
                w->tetherScale = self->scale;
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.0f, 0.0f, self, &w->tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            switch (self->step) {
            case 0:
                if (self->mode != 5) {
                    w->timers[0] = 10;
                } else {
                    w->timers[0] = 0;
                }
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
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
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 4.5f);
            break;
        }
        break;
    case 3:
        SpriteSlot_Container_Free(w->sub);
        w->sub = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->thrown != 0) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    SpriteSlot_TickAnim(&self->sprite);
    if (w->sub != 0) {
        JointByName_GetWorldPosition(&w->sub->position, &self->sprite, boomerangTopJoint);
        w->sub->scale = self->scale * w->pace;
        w->sub->sprite.alpha = self->sprite.alpha;
        w->sub->sprite.animated = self->sprite.animated;
        SpriteSlot_SetTransform(&w->sub->sprite, w->sub->position, w->sub->rotation, w->sub->scale);
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

