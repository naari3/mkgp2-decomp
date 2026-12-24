#include "game/voice/RaceVoice.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/TeresaWork.h"
#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

/* ItemObject_Teresa_TrackToKart_Sub (0x800E3C30): Teresa (Boo) item that
 * flies to the target kart's joint 13 and follows it. It plays its laugh
 * animations, then fades out. If the target becomes invincible (status
 * flag 0x10000) it bursts into six pieces and vanishes; while the target
 * is not in the stolen state its lifetime is cut short. */

struct SpriteSlot;
extern void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int frame, float f);
extern void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
#include "game/DrawEffectSpawn.h"
extern void Effect_ExplosionPiece_Update(struct DrawEffect *);
#include "game/Mtx_TransposeToMtx44.h"

static inline unsigned char has_flag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char result;

    if ((st->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}


static void Teresa_Burst(ItemObject *self, TeresaWork *sub)
{
    Vec jpos;
    Vec se;
    DrawEffect *e;
    int i;

    JointByName_GetWorldPosition(&jpos, &self->sprite, "teresa_4_center_joint");
    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &jpos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->flags[0] = 1;
            e->flags[1] = 2;
            e->flags[2] = 1;
            e->driver = sub->target;
            GetSpawnPosition(&e->offset, 1.0f, 1.0f, 1.0f);
            e->flags[3] = 1;
        }
    }
    se = self->position;
    SoundMgr_PlaySE_Positional(0x87, &se, 0);
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
    self->step = 0;
}

static void Teresa_OrbitBack(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.26179934f) != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Teresa_TetherToKart(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->u14.groundY = 0.0f;
        sub->tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.groundY) != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

void ItemObject_Teresa_TrackToKart_Sub(ItemObject *self, TeresaWork *sub)
{
    float root[4][4];
    Vec trans;
    Vec target;
    Vec diff;
    Vec se1;
    Vec se2;
    Vec local;
    Vec se3;
    Vec jpos;
    DrawEffect *e;
    int i;

    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timers[0] = 1800;
        sub->timers[2] = 10;
        sub->u14.groundY = 0.0f;
        se1 = self->position;
        SoundMgr_PlaySE_Positional(0x88, &se1, 0);
        self->step++;
    case 1:
        if (self->sprite.state == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
        }
        if (sub->timers[0] == 0 && self->sprite.state == 2) {
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0x88, &se2, 0);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            sub->timers[1] = 40;
            self->step++;
        }
        break;
    case 2:
        if (sub->timers[1] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                return;
            }
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.flags |= 2;
    } else {
        self->sprite.flags &= ~2;
    }
    if (sub->target != 0 && sub->timers[2] == 0) {
        ItemEffectBus *st = sub->target->itemBus;
        if (has_flag(st, 0x10000ULL)) {
            JointByName_GetWorldPosition(&jpos, &self->sprite, "teresa_4_center_joint");
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e != 0) {
                    Vec3_Copy(&e->pos, &jpos);
                    GetSpawnPosition(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    e->flags[0] = 1;
                    e->flags[1] = 2;
                    e->flags[2] = 1;
                    e->driver = sub->target;
                    GetSpawnPosition(&e->offset, 1.0f, 1.0f, 1.0f);
                    e->flags[3] = 1;
                }
            }
            se3 = self->position;
            SoundMgr_PlaySE_Positional(0x87, &se3, 0);
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        } else if (!(st->mask & 2ULL)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->target != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(sub->target, 13));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        GetSpawnPosition(&target, 0.0f, 0.0f, -0.1f);
        local = target;
        Mtx44_TransformVec3(&target, root, &local);
        sub->u14.groundY += 0.05f;
        if (1.0f < sub->u14.groundY) {
            sub->u14.groundY = 1.0f;
        }
        if (1.0f == sub->u14.groundY) {
            Vec3_Copy(&self->position, &target);
        } else {
            Vec3_Subtract_DestFirst(&diff, &target, &self->position);
            Vec3_Scale(sub->u14.groundY, &diff, &diff);
            Vec3_Add_DestFirst(&self->position, &self->position, &diff);
        }
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&self->position, &trans), 0.785398f);
    }
    Item_DecayVelocityScalar(self, 0.6f * KartFxParam_GetConst1p5(sub->target));
}

/* ItemObject_Teresa_GrabAndArc_Sub (0x800E40C8): Teresa (Boo) item held in
 * the character's hand, then thrown. Once thrown it homes in on the
 * tracked target and, on a hit, steals that kart's item (the ItemCollision
 * result picks the outcome) and switches to the track-to-kart state. Wall
 * hits, landing and timeouts end it with their own end codes in mode. */

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, int en);
#include "game/ItemAlias.h"
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue

static void Teresa_Fade(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timers[0] = 40;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    Vec3_Scale(0.9f, &self->velocity, &self->velocity);
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
        }
    }
}

void ItemObject_Teresa_GrabAndArc_Sub(ItemObject *self, TeresaWork *sub)
{
    Vec kartPos;
    int alias;

    switch (self->step) {
    case 0:
        if (self->variant != 0) {
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
            self->rotation.y = Vec3_HorizontalYawTo(&self->position, &kartPos);
            self->scale = 1.0f;
            self->sprite.alpha = 1.0f;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            return;
        }
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 5, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(-0.5f, -0.26179934f, 0.7f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                self->sprite.flags |= 2;
            } else {
                self->sprite.flags &= ~2;
            }
            switch (sub->launch) {
            case 1:
                sub->launch = 0;
                self->sprite.flags &= ~2;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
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
            }
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.5f);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, (g_ccClass == CCCLASS_50) ? 17.0f : 22.0f, (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }

        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_DecayVelocityScalar(self, 1.0f);
        switch (ItemCollision_Check(self)) {
        case 1:
            alias = ItemAlias_HitRemapLookup(self->kind);
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, 0);
            sub->target = ItemTracker_GetTargetKart(self);
            ItemHit_Dispatch(self, 0, 0, 0);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            return;
        case 2:
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            sub->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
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
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            if ((int)self->hitSource == 1) {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 4;
            } else {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 6;
            }
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u14.groundY) == 0 && self->subStep == 2) {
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

/* ItemObject_Tick_Kind2b_Teresa (0x800E4760): Teresa (Boo) item. State 1
 * runs the hold/throw/homing logic (ItemObject_Teresa_GrabAndArc_Sub);
 * state 2 plays the ending picked by the end code in mode: track the
 * robbed kart, burst into pieces, tether back to the owner, orbit the kart
 * or fade away. */

extern void SpriteSlot_InitNonLoop(struct SpriteSlot *slot, int animId);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(struct SpriteSlot *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void ItemObject_Teresa_GrabAndArc_Sub(ItemObject *self, TeresaWork *sub);
extern void ItemObject_Teresa_TrackToKart_Sub(ItemObject *self, TeresaWork *sub);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif

void ItemObject_Tick_Kind2b_Teresa(ItemObject *self)
{
    TeresaWork *sub = (TeresaWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2B);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        ItemObject_Teresa_GrabAndArc_Sub(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            ItemObject_Teresa_TrackToKart_Sub(self, sub);
            break;
        case 1:
            Teresa_Burst(self, sub);
            break;
        case 3:
            Teresa_TetherToKart(self, sub);
            break;
        case 4:
            Teresa_Burst(self, sub);
            break;
        case 6:
            Teresa_OrbitBack(self, sub);
            break;
        case 7:
            Teresa_Burst(self, sub);
            break;
        case 9:
            Teresa_Fade(self, sub);
            break;
        case 5:
            Teresa_Fade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

