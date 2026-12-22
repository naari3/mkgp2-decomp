#include "game/types/ItemObject.h"
#include "game/types/DossunWork.h"
#include "game/types/Vec.h"
#include "game/DrawEffectAccess.h"

/* Dossun_State2_Drop (0x800ED010): drop state of the Dossun (Thwomp)
 * item. Sub-state 0 finds the ground under the item, sub-state 1 waits
 * until the item has fallen to it, sub-state 2 arms the landing timer and
 * fades the item out once it runs down. The kind (0xCB) picks the spin and
 * the drift of the falling item. */

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern float Vec3_ToYaw(const Vec *v);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern float AngleStepTowards_Shortest(float cur, float target, float step);

extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);

/* A plain static helper of ItemObject_Tick_Kind3b_Dossun, inlined there:
 * defined here, its constants open the unit's pool. */
static void Dossun_TetherToKart(ItemObject *self, DossunWork *w)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        w->groundY = 0.0f;
        w->tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->groundY) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

void Dossun_State2_Drop(ItemObject *self, DossunWork *w)
{
    switch (self->step) {
    case 0:
        if (self->mode != 9) {
            ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0);
        } else {
            w->groundY = self->position.y - 60.0f;
        }
        self->step++;
    case 1:
        switch (self->mode) {
        case 4:
            self->step++;
            self->subStep = 0;
            break;
        case 9:
            if (self->position.y < w->groundY) {
                self->step++;
                self->subStep = 0;
            }
            break;
        case 0:
        case 5:
            if (60.0f + w->groundY < self->position.y) {
                self->step++;
                self->subStep = 0;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            if (self->mode == 4) {
                if (1.570796f < FAbs_FloatAsDouble(BuildOrientationFromYaw(Vec3_ToYaw(&self->velocity) - self->rotation.y))) {
                    w->tetherScale = -1.0f;
                } else {
                    w->tetherScale = 1.0f;
                }
            }
            switch (self->mode) {
            case 4:
                w->timers[0] = 10;
                break;
            case 9:
                w->timers[0] = 0;
                break;
            case 0:
                w->timers[0] = 0;
                break;
            case 5:
                w->timers[0] = 0;
                break;
            }
            self->subStep++;
            break;
        case 1:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }
    Item_DecayVelocityScalar(self, 5.0f);
    switch (self->mode) {
    case 4:
        self->velocity.y += -0.1f;
        break;
    case 9:
        self->velocity.y += -0.5f;
        break;
    case 0:
        self->velocity.y += 0.1f;
        break;
    case 5:
        self->velocity.y += 0.1f;
        break;
    }
    switch (self->mode) {
    case 4:
        self->rotation.x = BuildOrientationFromYaw(0.034906577f * w->tetherScale + self->rotation.x);
        break;
    case 9:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
        break;
    case 0:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
        break;
    case 5:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
        break;
    }
    self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, 0.0f, 0.017453289f);
}

/* Dossun_State1And2_HeldOrFly (0x800ED3C0): held / flying states of the
 * Dossun (Thwomp) item. Sub-state 1 holds it in the kart's hand until it
 * is thrown, sub-state 2 flies it forward along the ground, and sub-state
 * 3 is the stomp: it slams down, bounces back up and repeats until its
 * hit registry entry is gone. A kart hit while airborne kicks the item
 * back into the drop state. */

extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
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
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
#ifdef __MWERKS__
extern void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, int kind);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitBurst_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
extern void DrawEffect_Cb_ItemBoxBurstSpawner(unsigned char *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float AngleStepForward_OrSnap(float current, float target, float step);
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
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, int b);

static inline void Dossun_Kick(ItemObject *self, DossunWork *w)
{
    self->hitState = 0;
    SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
    Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
    self->velocity.y = 3.0f;
    self->velocity.x *= 0.1f;
    self->velocity.z *= 0.1f;
    self->state = 2;
    self->step = 0;
    self->mode = 4;
}

static inline float Dossun_ClampPitch(float p)
{
    if (0.17453289f < FAbs_FloatAsDouble(p)) {
        p = 0.17453289f * (p / FAbs_FloatAsDouble(p));
    }
    return p;
}

void Dossun_State1And2_HeldOrFly(ItemObject *self, DossunWork *w)
{
    Vec n;
    Vec p;
    float gy;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            w->buildMtx = 0;
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(-1.0f, 2.8797927f, 1.0f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                w->buildMtx = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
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
            self->sprite.castShadow = 1;
            w->timers[0] = 10;
            ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0);
            w->tetherScale = 0.0f;
            self->subStep++;
        case 1:
            self->velocity.y += -0.1f;
            if (w->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case 2:
            self->velocity.y += 0.1f;
            self->velocity.x *= 0.98f;
            self->velocity.z *= 0.98f;
            break;
        }
        Item_HomingScanAndSteer(self, 0, 1);
        self->rotation.y = BuildOrientationFromYaw(0.17453289f + self->rotation.y);
        Item_DecayVelocityScalar(self, 5.0f);
        if ((signed char)self->hitState == 2) {
            self->hitState = 0;
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.y = 3.0f;
            self->velocity.x *= 0.1f;
            self->velocity.z *= 0.1f;
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            break;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            Item_BounceOffWall(0.2f, 0.0f, self, n, 0xAA, 3);
        }
        Vec3_Add_DestFirst(&p, &self->position, &self->velocity);
        if (ItemObject_GetGroundTypeAt(p, &gy, 0)) {
            self->position.y += gy - w->groundY;
            w->groundY = gy;
            if (p.y < gy && self->velocity.y < 0.0f) {
                self->velocity.y = 0.0f;
            }
        }
        w->tetherScale += self->velocity.y;
        if (60.0f < w->tetherScale) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            if (ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0)) {
                self->step = 3;
                self->subStep = 0;
            } else {
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 9;
            }
        }
        break;
    case 3:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            w->tetherScale = Vec3_ToYaw(&w->dir);
            w->timers[0] = 900;
            ItemHitRegistry_AddEntry(self);
            self->subStep = 1;
            self->mode = 0;
        case 1:
            switch (self->mode) {
            case 0:
                w->landed = 0;
                w->hitKart = 0;
                w->stopped = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                self->mode = 1;
            case 1:
                break;
            }
            if (w->stopped == 0) {
                self->velocity.y += -0.5f;
            }
            if (self->position.y + self->velocity.y < w->groundY - 3.0f || w->stopped != 0) {
                if (w->stopped == 0) {
                    unsigned char *e;

                    SoundMgr_PlaySE_Positional(0xB5, self->position, 0);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 3);
                    self->position.y = w->groundY - 3.0f;
                    if (w->hitKart != 0) {
                        e = (void *)DrawEffect_SpawnDirect(DrawEffect_Cb_ItemBoxBurstSpawner);
                        if (e != 0) {
                            Vec3_Copy((void *)(e + 0x8C), &self->position);
                        }
                    }
                }
                self->velocity.y = 0.0f;
                w->landed = 1;
                if (w->hitKart == 0) {
                    self->subStep = 2;
                    self->mode = 0;
                } else {
                    ItemTracker_ReleaseLock(self);
                    self->hitState = 0;
                    self->state = 2;
                    self->step = 0;
                    self->mode = 0;
                    return;
                }
                return;
            }
            break;
        case 2:
            switch (self->mode) {
            case 0:
                w->timers[1] = 30;
                self->mode = 1;
            case 1:
                break;
            }
            if (w->timers[1] == 0) {
                if (!ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
                    self->subStep = 3;
                    self->mode = 0;
                } else {
                    ItemTracker_ReleaseLock(self);
                    self->hitState = 0;
                    ItemObject_DecrementCategoryBudget(self);
                    SpriteSlot_Container_Free(self);
                    return;
                }
            }
            break;
        case 3:
            switch (self->mode) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                self->mode = 1;
            case 1:
                break;
            }
            self->velocity.y += 0.1f;
            if (60.0f + w->groundY < self->position.y) {
                self->subStep = 1;
                self->mode = 0;
            }
            break;
        }
        Item_DecayVelocityScalar(self, 5.0f);
        self->rotation.y = AngleStepForward_OrSnap(self->rotation.y, w->tetherScale, 0.17453289f);
        if (self->subStep == 1 || self->subStep == 2) {
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Dossun_ClampPitch(Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 10.0f, self->position.y - w->groundY)), 0.017453289f);
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, Dossun_ClampPitch(Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 10.0f, self->position.y - w->groundY)), 0.017453289f);
        } else {
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, 0.0f, 0.017453289f);
        }
        switch (ItemCollision_Check(self)) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
            if (w->landed == 0) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                w->hitKart = 1;
            } else {
                ItemHit_Dispatch(self, 1, &self->position, 0);
                ItemTracker_SetTrackPhase(self, 1);
            }
            break;
        case 2:
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
        case 3:
            if (ItemCollision_Check(self) == 3) {
                RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            }
            ItemTracker_SetTrackPhase(self, 1);
            if (w->landed == 0) {
                self->velocity.y = 0.0f;
                w->stopped = 1;
            }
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
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            Dossun_Kick(self, w);
        }
        break;
    }
}

/* ItemObject_Tick_Kind3b_Dossun (0x800EDE8C): per-frame tick of the Dossun
 * (Thwomp) item. State 1 is held/flying, state 2 dispatches on the drop
 * sub-state, sub-state 3 reels the item back to the kart's joint 13 before
 * it is retired. */

extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int on);
extern void Dossun_State1And2_HeldOrFly(ItemObject *self, DossunWork *w);
extern void Dossun_State2_Drop(ItemObject *self, DossunWork *w);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *t);

void ItemObject_Tick_Kind3b_Dossun(ItemObject *self)
{
    DossunWork *w = (DossunWork *)(self->work);

    switch (self->state) {
    case 0:
        w->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x3F);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->buildMtx = 1;
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Dossun_State1And2_HeldOrFly(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 4:
            Dossun_State2_Drop(self, w);
            break;
        case 9:
            Dossun_State2_Drop(self, w);
            break;
        case 0:
            Dossun_State2_Drop(self, w);
            break;
        case 5:
            Dossun_State2_Drop(self, w);
            break;
        case 3:
            Dossun_TetherToKart(self, w);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->buildMtx) {
        float m[4][4];
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        {
            Vec pos = *&self->position;
            Mtx44_Translate(m, m, &pos);
        }
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    if (w->timers[0] != 0) w->timers[0]--;
    if (w->timers[1] != 0) w->timers[1]--;
    if (w->timers[2] != 0) w->timers[2]--;
    if (w->timers[3] != 0) w->timers[3]--;
}

