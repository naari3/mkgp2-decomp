#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float a, float b, ItemObject *self, int flag);
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern int Item_AdvanceFallingDrop(ItemObject *self, float k, int *landed, int flag);
extern void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, int kind);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

typedef struct ItemPickTable { unsigned char b[9]; } ItemPickTable;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern int Rand_RangeIntMax(int max);
extern void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *kart);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

extern int g_gameMode;
extern int g_tamagoPickCursor;

static void Item_NazoNoTamago_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Item_NazoNoTamago_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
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
}

static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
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
            return;
        }
    }
    if (self->mode == 9) {
        self->velocity.y += -0.1f;
    }
    if (self->mode == 9) {
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
    }
    Item_DecayVelocityScalar(self, 3.0f);
}

void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec apPos;
    Vec apVel;
    Vec wall;
    Vec bpos;
    Vec bvel;
    int landed;
    int hit;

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
            GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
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
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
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
            sub->timers[0] = 900;
            ItemHitRegistry_AddEntry(self);
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }

        Item_DecayVelocityScalar(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1: {
            int alias;
            int last;
            last = self->subStep == 2;
            alias = ItemAlias_HitRemapLookup(self->kind);
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, !!last);
        }
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 3:
            if (hit == 3) {
                RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (hit == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 3 && self->subStep == 1) {
                sub->homing = 0;
                apVel = self->velocity;
                apPos = self->position;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                sub->timers[1] = 5;
                break;
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                sub->directHit = 1;
            } else {
                sub->directHit = 0;
            }
            if (hit != 4) {
                self->state = 2;
                self->step = 0;
                self->mode = 0;
            } else {
                self->state = 2;
                self->step = 0;
                self->mode = 3;
            }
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
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                wall = n;
                Item_BounceOffWall(0.2f, 0.0f, self, &wall, 0xCB, 2);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (Item_AdvanceFallingDrop(self, 4.0f, &landed, 0)) {
                if (landed != 0) {
                    bvel = self->velocity;
                    bpos = self->position;
                    DrawEffect_ItemHitBurst_Spawn(&bpos, &bvel, 2);
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    self->subStep = 2;
                }
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 9;
                return;
            }
        }
        if (ItemHitRegistry_RemoveEntry(self, (int)sub->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_ResolveHit(ItemObject *self, ItemWorkCommon *sub)
{
    unsigned char *e;

    if (self->mode == 0 && sub->directHit != 0) {
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        switch (sub->u00.directHit) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", 0x10, 1);
            break;
        case 1:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", 0x10, 1);
            e = ItemObject_SpawnWithAlias(0x2B, 0xFF);
            if (e != 0) {
                *(int *)(e + 0x10) = 1;
                Vec3_Copy(e + 0xA0, &self->position);
                *(void **)(e + 0x180) = sub->owner;
                *(void **)(e + 0x184) = sub->driver;
                *(void **)(e + 0x188) = sub->target;
            }
            break;
        case 2:
            e = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (e != 0) {
                e[0x1DC] = sub->aliased;
                *(int *)(e + 0x1E0) = sub->aliasKind;
                Vec3_Copy(e + 0xA0, &self->position);
                *(void **)(e + 0x180) = sub->owner;
                *(void **)(e + 0x184) = sub->driver;
            }
            break;
        }
    } else {
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", 0x10, 1);
    }
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

void Item_Tick_NazoNoTamago(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case 0:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x72);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_hahen_joint", 0x10, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        {
            /* Outcome of the egg (0 = direct hit, 1 = hit and explosion,
             * 2 = item): in battle the fixed sequence, in turn. */
            ItemPickTable tbl = { { 0, 2, 1, 2, 0, 1, 2, 0, 1 } };

            if (g_gameMode == 2) {
                sub->u00.directHit = tbl.b[g_tamagoPickCursor++ % 9];
            } else {
                sub->u00.directHit = Rand_RangeIntMax(15) % 3;
            }
        }
        self->state = 1;
        self->step = 0;
    case 1:
        Item_NazoNoTamago_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_ResolveHit(self, sub);
            break;
        case 3:
            Item_NazoNoTamago_TetherToKart(self, sub);
            break;
        case 4:
            Item_ResolveHit(self, sub);
            break;
        case 6:
            Item_NazoNoTamago_OrbitBack(self, sub);
            break;
        case 9:
            Item_TickFall(self, sub);
            break;
        case 5:
            Item_TickFall(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    {
        Vec pos;
        Vec rot;

        rot = self->rotation;
        pos = self->position;

        SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

