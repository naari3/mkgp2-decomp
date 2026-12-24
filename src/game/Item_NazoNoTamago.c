#include "game/voice/RaceVoice.h"
#include "game/types/HSD_JObj.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/MathLib.h"
#include "game/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
extern void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, int kind);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue


extern void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

extern int g_tamagoPickCursor;

static void Item_NazoNoTamago_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Item_NazoNoTamago_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->u14.tether = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.tether)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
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
                self->state = ITEM_STATE_DONE;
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
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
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
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 0;
            } else {
                self->state = ITEM_STATE_REACT;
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
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 4;
                return;
            }
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0xCB, 2);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (Item_AdvanceFallingDrop(self, 4.0f, &landed, 0)) {
                if (landed != 0) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    self->subStep = 2;
                }
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = ITEM_STATE_REACT;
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

static inline void Item_ResolveHit(ItemObject *self, ItemWorkCommon *sub)
{
    ItemObject *e;

    if (self->mode == 0 && sub->directHit != 0) {
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        switch (sub->u00.directHit) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", JOBJ_HIDDEN, 1);
            break;
        case 1:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", JOBJ_HIDDEN, 1);
            e = ItemObject_SpawnWithAlias(0x2B, 0xFF);
            if (e != 0) {
                e->variant = 1;
                Vec3_Copy(&e->position, &self->position);
                e->common.owner = sub->owner;
                e->common.driver = sub->driver;
                e->common.target = sub->target;
            }
            break;
        case 2:
            e = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (e != 0) {
                *(unsigned char *)&e->common.aliased = sub->aliased; /* stored as a plain byte: the target reloads after it */
                e->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&e->position, &self->position);
                e->common.owner = sub->owner;
                e->common.driver = sub->driver;
            }
            break;
        }
    } else {
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", JOBJ_HIDDEN, 1);
    }
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
    self->step = 0;
}

void Item_Tick_NazoNoTamago(ItemObject *self)
{
    int i;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x72);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_mystery_egg_top_joint", JOBJ_HIDDEN, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_hahen_joint", JOBJ_HIDDEN, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        {
            /* Outcome of the egg (0 = direct hit, 1 = hit and explosion,
             * 2 = item): in battle the fixed sequence, in turn. */
            unsigned char tbl[9] = { 0, 2, 1, 2, 0, 1, 2, 0, 1 };

            if (g_gameMode == GAMEMODE_VS) {
                sub->u00.directHit = tbl[g_tamagoPickCursor++ % 9];
            } else {
                sub->u00.directHit = Rand_RangeIntMax(15) % 3;
            }
        }
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        Item_NazoNoTamago_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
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
    case ITEM_STATE_DONE:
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

        SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    }
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&sub->timers[i]);
    }
}

