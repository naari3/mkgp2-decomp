#include "game/voice/RaceVoice.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

extern void EffectVfx88_DustHelix_Tick(struct DrawEffect *);
#include "game/DrawEffectSpawn.h"
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);


static void Item_PrincessBird_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Item_PrincessBird_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->u14.tether = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.26179934f, 0.26179934f, self, &sub->u14.tether)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec t;
    Vec dir;
    Vec pos;
    int i;
    DrawEffect *e;

    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        if (sub->target) {
            Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
            self->step = 1;
            self->subStep = 0;
        } else {
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 1:
        dir = sub->anchor;
        Vec3_AddNormalizedXZ(self, &sub->vel, &dir);
        Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
        if (sub->timers[0] == 0) {
            if (sub->u00.directHit) {
                ItemHit_Dispatch(self, 0, 0, sub->target);
            }
            Vec3_Copy(&self->velocity, &sub->anchor);
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(EffectVfx88_DustHelix_Tick);
                if (e) {
                    Vec3_Copy(&e->pos, &self->position);
                    e->driver = sub->target;
                }
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0xAE, &pos, 0);
            sub->timers[0] = 60;
            self->subStep++;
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
        self->velocity.y += 0.1f;
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

#include "game/ItemAlias.h"
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);


void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec g;
    Vec snd1;
    Vec apPos;
    Vec apVel;
    Vec snd2;
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(2.0f, -0.6108651f, 1.0f, self, 1);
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
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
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
            SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_null47_1_joint", JOBJ_HIDDEN, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_null47_joint", JOBJ_HIDDEN, 0);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            g = self->position;
            ItemObject_GetGroundTypeAt(&g, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            snd1 = self->position;
            SoundMgr_PlaySE_Positional(0xAE, &snd1, 0);
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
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
        case 4:
            if (hit == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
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
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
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
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 0.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                snd2 = self->position;
                SoundMgr_PlaySE_Positional(0xAE, &snd2, 0);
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
        if (Item_CheckWallCollision(self, &n, 0)) {
            Item_BounceOffWall(0.2f, 0.0f, self, n, 0xAE, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &sub->u14.groundY) &&
            self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

extern void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *sub);

void Item_Tick_PrincessBird(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x73);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_null47_1_joint", JOBJ_HIDDEN, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_null47_joint", JOBJ_HIDDEN, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        Item_PrincessBird_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 3:
            Item_PrincessBird_TetherToKart(self, sub);
            break;
        case 4:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 6:
            Item_PrincessBird_OrbitBack(self, sub);
            break;
        case 7:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 9:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 5:
            Item_PrincessBird_HitRebound(self, sub);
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

