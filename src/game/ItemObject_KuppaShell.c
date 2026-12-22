#include "game/types/ItemObject.h"
#include "game/types/KuppaShellWork.h"
#include "game/types/Vec.h"

/* KuppaShell_State1_Held (0x800F17F4): held and flying states of the Kuppa
 * (Bowser) shell. Sub-state 1 holds it in the kart's hand until it is
 * thrown, sub-state 2 rolls it forward, bouncing off walls a few times and
 * hopping along the ground, until a kart hit, a wall stop, a fall or a
 * timeout ends the flight. */

extern int g_ccClass;
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, int b);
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
extern void GetSpawnPosition(void *out, float x, float y, float z);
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
extern void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec pos, Vec vel, int mode) { DrawEffect_ItemHitOriented_Spawn(&pos, &vel, mode); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
extern float Vec3_ToYaw(const void *v);
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern float FAbs_FloatAsDouble(float x);
extern void Vec2_RotateY(void *dst, void *src, float a);

static inline void KuppaShell_StopRollSE(KuppaShellWork *w)
{
    if (w->seCh >= 0) {
        SoundMgr_StopSE_OrSpecial(0xB2, w->seCh);
        w->seCh = -1;
    }
}

extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);

/* Plain static helpers of ItemObject_Tick_Kind41_KuppaShell, inlined there:
 * defined here, their constants open the unit's pool. */
static void KuppaShell_TetherToKart(ItemObject *self, KuppaShellWork *w)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        w->tether = 0.0f;
        w->tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->tether)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void KuppaShell_RollFade(ItemObject *self, KuppaShellWork *w)
{
    Vec n;
    int landed;
    float gy;

    switch (self->step) {
    case 0:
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
    self->velocity.y += -0.2f;
    Item_AccelClampVelocity(self, g_ccClass == 0 ? 12.0f : 17.0f, g_ccClass == 0 ? 1.0f : 2.0f);
    self->rotation.y = BuildOrientationFromYaw(0.26179934f + self->rotation.y);
    Item_DecayVelocityScalar(self, 8.0f);
    if (Item_CheckWallCollision(self, &n, 0)) {
        Item_BounceOffWall(0.5f, 0.0f, self, n, 0, 0);
    }
    if (Item_AdvanceFallingDrop(self, 2.5f, &landed, &gy) && landed != 0) {
        self->velocity.y *= 0.1f;
        self->rotation.z = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - gy);
        if (0.26179934f < FAbs_FloatAsDouble(self->rotation.z)) {
            if (0.0f < self->rotation.z) {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(self->rotation.z - 0.26179934f));
            } else {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(0.26179934f + self->rotation.z));
            }
        }
    }
}

void KuppaShell_State1_Held(ItemObject *self, KuppaShellWork *w)
{
    Vec n;
    int hit;
    int landed;
    float gy;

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
            GabyouItem_BuildLocalTransformFromHandJoint(1.5f, 0.17453289f, 1.4f, self, 1);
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
                Item_InitLaunchFromKart(5.0f, -0.17453289f, self, &w->launchPos);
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
            w->timers[0] = 600;
            w->timers[2] = 0;
            w->timers[1] = 0;
            w->bounces = 8;
            w->seCh = -1;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.2f;
        Item_AccelClampVelocity(self, g_ccClass == 0 ? 12.0f : 17.0f, g_ccClass == 0 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        self->rotation.y = BuildOrientationFromYaw(0.26179934f + self->rotation.y);
        Item_DecayVelocityScalar(self, 8.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[2] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            KuppaShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            KuppaShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            if (w->bounces != 0) {
                w->bounces--;
            }
            if (w->bounces != 0) {
                Item_BounceOffWall(0.5f, 0.0f, self, n, 0xCB, 3);
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                KuppaShell_StopRollSE(w);
                self->state = 2;
                self->step = 0;
                self->mode = 7;
                return;
            }
        }
        if (Item_AdvanceFallingDrop(self, 2.5f, &landed, &gy)) {
            if (landed != 0) {
                if (w->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 3);
                    w->timers[1] = 3;
                }
                self->velocity.y *= -0.1f;
                Item_ProbeLateralGroundPitch(self->position, Vec3_ToYaw(&self->velocity), 5.0f, self->position.y - gy);
                if (0.26179934f < FAbs_FloatAsDouble(self->rotation.z)) {
                    if (0.0f < self->rotation.z) {
                        Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(self->rotation.z - 0.26179934f));
                    } else {
                        Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(0.26179934f + self->rotation.z));
                    }
                }
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            KuppaShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (w->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            KuppaShell_StopRollSE(w);
            self->state = 2;
            self->step = 0;
            self->mode = 5;
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0xB2);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(0xB2, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0xB2, self->position, w->seCh);
        }
        break;
    }
}

/* ItemObject_Tick_Kind41_KuppaShell (0x800F1F84): per-frame tick of the
 * Kuppa (Bowser) shell. State 1 is held/flying, state 2 dispatches on how
 * it left the flying state: tether back to the kart, break into a shell
 * pile, or keep rolling while it fades out. */

static const char sKouraNullJoint[] = "it_n_01_k_koura_null_joint";
static const char sKowareJoint[] = "it_n_01_koware_joint";
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void KuppaShell_State1_Held(ItemObject *self, KuppaShellWork *w);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void ShellPile_Spawn(ItemObject *self, KuppaShellWork *w);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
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

void ItemObject_Tick_Kind41_KuppaShell(ItemObject *self)
{
    KuppaShellWork *w = (KuppaShellWork *)(self->work);

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x45);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, sKouraNullJoint, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, sKowareJoint, 0x10, 1);
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        KuppaShell_State1_Held(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 3:
            KuppaShell_TetherToKart(self, w);
            break;
        case 4:
            ShellPile_Spawn(self, w);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 7:
            ShellPile_Spawn(self, w);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            KuppaShell_RollFade(self, w);
            break;
        case 5:
            KuppaShell_RollFade(self, w);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

