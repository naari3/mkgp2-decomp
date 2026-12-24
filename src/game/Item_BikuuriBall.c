/* ---- Item_BikuuriBall.c ---- */
#include "game/voice/RaceVoice.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"

#include "game/ItemAlias.h"
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue



static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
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
    Item_DecayVelocityScalar(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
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

void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    int landed;
    int collision;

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
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.0f, self, 1);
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
                Item_InitLaunchFromKart(1.0f, -0.034906577f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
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
        case ITEM_STEP_SETUP:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            sub->timers[0] = 60;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        Item_DecayVelocityScalar(self, 1.0f);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (collision == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (collision == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (collision == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (collision != 4) {
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 0;
                return;
            }
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 3;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((int)self->hitSource == 1) {
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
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
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0) && landed) {
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 8;
            return;
        }
        if (sub->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

extern void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

void Item_Tick_BikuuriBall(ItemObject *self)
{
    int i;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x74);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        Item_BikuuriBall_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                *(unsigned char *)&o->common.aliased = sub->aliased; /* stored as a plain byte: the target reloads after it */
                o->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            break;
        case 3:
            Item_BikuuriBall_TetherToKart(self, sub);
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                *(unsigned char *)&o->common.aliased = sub->aliased; /* stored as a plain byte: the target reloads after it */
                o->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            break;
        case 6:
            Item_BikuuriBall_OrbitBack(self, sub);
            break;
        case 7:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                *(unsigned char *)&o->common.aliased = sub->aliased; /* stored as a plain byte: the target reloads after it */
                o->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            break;
        case 8:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                *(unsigned char *)&o->common.aliased = sub->aliased; /* stored as a plain byte: the target reloads after it */
                o->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            break;
        case 5:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                *(unsigned char *)&o->common.aliased = sub->aliased; /* stored as a plain byte: the target reloads after it */
                o->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&sub->timers[i]);
    }
}
