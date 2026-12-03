#include "game/types/ItemObject.h"
#include "game/types/EnrakuWork.h"
#include "game/types/Vec.h"

/* Enraku_State1_Held (0x800F091C): held and flying states of the Enraku
 * item. Sub-state 1 holds it on the kart's joint 12 with a smoke cloud
 * until it is thrown, sub-state 2 flies it forward with homing and a spin,
 * and leaves the flying state on a kart hit, a wall, a landing or a
 * timeout. */

extern const Vec Enraku_State1_Held_rodata_8032F518;
extern const Vec Enraku_State1_Held_rodata_8032F524;
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Effect_SmokeCloud_Update(unsigned char *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Vec3_Copy(void *dst, void *src);
extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, Vec ofs, Vec rot, int c, float scale);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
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
extern float Vec3_ToYaw(const void *v);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);

void Enraku_State1_Held(ItemObject *self, EnrakuWork *w)
{
    int hit;
    int landed;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            w->eff = DrawEffect_SpawnDirect(Effect_SmokeCloud_Update);
            if (w->eff != 0) {
                Vec3_Copy(w->eff + 0x8C, &self->position);
            }
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            Item_RenderCharacterScaledFromJoint12(self, Enraku_State1_Held_rodata_8032F518, Enraku_State1_Held_rodata_8032F524, 1, 1.2f);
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
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                if (w->eff != 0) {
                    w->eff[0xC9] = 1;
                }
                w->eff = 0;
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
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            w->timers[0] = 10;
            w->timers[1] = 0;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            w->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[1] = 5;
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
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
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
        if (Item_CheckWallCollision(self, 0, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed != 0) {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->state = 2;
                self->step = 0;
                self->mode = 8;
                return;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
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

/* ItemObject_Tick_Kind40_Enraku (0x800F0EE0): per-frame tick of the
 * Enraku item. State 1 is held/flying, state 2 dispatches on how it left
 * the flying state: most endings drop a shell object (alias 0x65) and fade
 * out, others tether it back to the kart or orbit the hit kart. Its smoke
 * cloud effect follows the item's "enraku_smoke" joint. */

extern const char lbl_8032F530[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Enraku_State1_Held(ItemObject *self, EnrakuWork *w);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Scale(float s, void *out, void *in);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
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
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(void *out, void *slot, const char *name);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Effect_SmokeCloud_DriveSubslots(unsigned char *e, Vec pos, Vec dir, float alpha);

static inline void Enraku_KillSmoke(EnrakuWork *w)
{
    if (w->eff != 0) {
        w->eff[0xC9] = 1;
    }
    w->eff = 0;
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_Kind40_Enraku(ItemObject *self)
{
    EnrakuWork *w = (EnrakuWork *)(self->work);
    unsigned char *o;
    Vec jp;
    Vec d;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x44);
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Enraku_State1_Held(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(0.5f, &self->velocity, &self->velocity);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->tether = 0.0f;
                w->tetherScale = self->scale;
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(0.5f, &self->velocity, &self->velocity);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(0.5f, &self->velocity, &self->velocity);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 8:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(0.5f, &self->velocity, &self->velocity);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            switch (self->step) {
            case 0:
                w->timers[0] = 10;
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            self->velocity.y += -0.1f;
            self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
            Item_DecayVelocityScalar(self, 2.0f);
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
            }
            break;
        case 5:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(0.5f, &self->velocity, &self->velocity);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        }
        break;
    case 3:
        Enraku_KillSmoke(w);
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    if (w->eff != 0) {
        JointByName_GetWorldPosition(&jp, &self->sprite, lbl_8032F530);
        Vec3_Subtract_DestFirst(&d, &jp, &self->position);
        Vec3_Scale(1.0f / Vec3_Magnitude_Wrapper(&d), &d, &d);
        if (self->sprite.animated) {
            Effect_SmokeCloud_DriveSubslots(w->eff, jp, d, self->sprite.alpha);
        } else {
            Effect_SmokeCloud_DriveSubslots(w->eff, jp, d, 0.0f);
        }
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

