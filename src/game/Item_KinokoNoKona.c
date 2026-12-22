#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void *ItemObject_AllocGabyou(void);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *gabyou, int flag, float a, float b, float c);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void SpriteSlot_Container_Free(void *self);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int kind, void *pos, void *kart);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern int Item_AdvanceFallingDrop(ItemObject *self, float k, int *landed, int flag);

extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_Scale(float s, void *dst, void *src);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);

static void Item_KinokoNoKona_OrbitBack(ItemObject *self, ItemWorkCommon *w)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
        w->timers[0] = 30;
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
}

static void Item_KinokoNoKona_TetherToKart(ItemObject *self, ItemWorkCommon *w)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        w->u14.tether = 0.0f;
        w->u18.tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.087266445f, 0.087266445f, self, &w->u14.tether)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Item80100828_SpawnAndFade(ItemObject *self, ItemWorkCommon *w)
{
    unsigned char *p;

    switch (self->step) {
    case 0:
        p = ItemObject_SpawnWithAlias(0x66, 0xFF);
        if (p != 0) {
            p[0x1DC] = w->aliased;
            *(unsigned int *)(p + 0x1E0) = (unsigned int)w->aliasKind;
            Vec3_Copy(p + 0xA0, &self->position);
            Vec3_Copy(p + 0xB8, &self->velocity);
            *(unsigned int *)(p + 0x180) = (unsigned int)w->owner;
            *(unsigned int *)(p + 0x184) = (unsigned int)w->driver;
        }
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
}

static void Item_KinokoNoKona_Fall(ItemObject *self, ItemWorkCommon *w)
{
    switch (self->step) {
    case 0:
        w->timers[0] = 10;
        self->step++;
    case 1:
        break;
    }
    self->velocity.y += -0.1f;
    self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
    Item_DecayVelocityScalar(self, 2.0f);
    if (w->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
        }
    }
}

void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec apPos;
    Vec apVel;
    int landed;
    int hit;
    ItemObject *g;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            sub->child = ItemObject_AllocGabyou();
            SpriteSlot_SetScale(&self->sprite, 0.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            Item_RenderFlyingFromKart(self, sub->child, 1, -0.8f, 2.356194f, 1.2f);
            g = (ItemObject *)sub->child;
            if (g != 0) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, (unsigned char)self->sprite.anim, g->sprite.frame);
            }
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
                SpriteSlot_Container_Free(sub->child);
                sub->child = 0;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                SpriteSlot_Container_Free(sub->child);
                sub->child = 0;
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
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            sub->timers[0] = 10;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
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
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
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
            if (landed) {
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
extern void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *w);
extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_Scale(float s, void *dst, void *src);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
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

void Item_Tick_KinokoNoKona(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x57);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 8, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_KinokoNoKona_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item80100828_SpawnAndFade(self, w);
            break;
        case 3:
            Item_KinokoNoKona_TetherToKart(self, w);
            break;
        case 4:
            Item80100828_SpawnAndFade(self, w);
            break;
        case 6:
            Item_KinokoNoKona_OrbitBack(self, w);
            break;
        case 7:
            Item80100828_SpawnAndFade(self, w);
            break;
        case 8:
            Item80100828_SpawnAndFade(self, w);
            break;
        case 9:
            Item_KinokoNoKona_Fall(self, w);
            break;
        case 5:
            Item80100828_SpawnAndFade(self, w);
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

