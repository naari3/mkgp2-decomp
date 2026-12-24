#include "game/voice/RaceVoice.h"
#include "game/Mtx_TransposeToMtx44.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"

static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3((Vec *)out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue


static void Hanakuso_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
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
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.0f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Hanakuso_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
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
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.0f, self, &sub->u14.tether)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    float m1[4][4];
    float inv[4][4];
    float m[4][4];

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->timers[0] = 10;
        if (sub->target) {
            Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
            Mtx_TransposeToMtx44(m1, KartDriver_GetKartRootMtx(sub->target));
            Mtx44_Inverse_GaussJordan(inv, m1);
            Mtx44_TransformVec3(&sub->anchor, inv, self->position);
            Vec3_ScaleXZ(&sub->anchor, &sub->anchor, 6.0f * (1.0f / Vec3_HorizontalMagnitude(&sub->anchor)));
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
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
    if (sub->target == 0) {
        if (self->mode == 4 || self->mode == 9) {
            self->velocity.y += (-0.1f);
        }
    } else {
        if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
        Mtx44_TransformVec3(&self->position, m, sub->anchor);
    }
    Item_DecayVelocityScalar(self, 1.0f);
}

#include "game/ItemAlias.h"
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue

void Item_HanakusoBakudan_Dropped(ItemObject *self, ItemWorkCommon *sub)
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
            self->sprite.animated = 0;
            self->subStep++;
        case 1:
            switch (sub->launch) {
            case 1:
                sub->launch = 0;
                Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 12));
                Item_InitLaunchFromKart(1e+01f, 0.0f, self, &sub->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 12));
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
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 1.0f;
            sub->timers[0] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.05f;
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
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[0] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[0] == 0) {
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
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed) {
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 8;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 9;
        }
        break;
    }
}

extern void Item_HanakusoBakudan_Dropped(ItemObject *self, ItemWorkCommon *sub);
extern void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub);

void Item_Tick_HanakusoBakudan(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x70);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        Item_HanakusoBakudan_Dropped(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 3:
            Hanakuso_TetherToKart(self, sub);
            break;
        case 4:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 6:
            Hanakuso_OrbitBack(self, sub);
            break;
        case 7:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 8:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 9:
            Item_HanakusoBakudan_StickAndFade(self, sub);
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
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

