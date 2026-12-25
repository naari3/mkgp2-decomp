#include "game/SoundMgr_SE.h"
#include "game/ItemPlaceSprite.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/voice/RaceVoice.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"

#include "game/ItemObjectManager.h"
#include "game/byvalue/ItemObject_GetGroundTypeAt.h"
#include "game/byvalue/Vec3_AddNormalizedXZ.h"
#include "game/ItemFinish.h"

static void Item_TickGroundFade(ItemObject *self, ItemWorkCommon *sub)
{

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        self->step++;
    case ITEM_STEP_RUN:
        Item_DecayVelocityScalar(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY);
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            Item_Finish(self);
        }
        break;
    }
}

static void Item_TibikkoGusuri_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec t;
    Vec pos;
    int i;
    float r;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
    Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        for (i = 0; i < 3; i++) {
            e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e) {
                Vec3_Copy(&e->pos, &self->position);
                r = 0.6f * Rand_RangeFloat(0.7f, 1.3f);
                GetSpawnPosition(&e->vel, 0.0f, 0.0f, r);
                Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat((-60.0f), 0.0f));
                Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                e->flags[0] = 1;
                e->flags[1] = 3;
                e->driver = sub->target;
                e->flags[2] = 0;
                GetSpawnPosition(&e->offset, 0.5f, 1.0f, 1.0f);
                e->flags[3] = 1;
            }
            SoundMgr_PlaySE_Positional(0x87, self->position, 0);
        }
        Item_Finish(self);
    }
}

#include "game/ItemAlias.h"
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"

void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    int collision;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    Item_AccelForClass(self, 17.0f, 22.0f);
    Item_DecayVelocityScalar(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case ITEMCOLL_BLOCKED:
        if (collision == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        Item_HitOffKeepTarget(self, &sub->target);
        if (collision == ITEMCOLL_HIT) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
        Item_FlyFreeFor(self, &sub->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_Stop(self);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOff(self);
        Item_Finish(self);
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
}

extern void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub);

static inline void Item_Explode(ItemObject *self)
{
    int i;
    DrawEffect *e;

    for (i = 0; i < 3; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->position);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f,
                             0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->flags[0] = 1;
            e->flags[1] = 3;
            e->flags[2] = 0;
            GetSpawnPosition(&e->offset, 0.5f, 1.0f, 1.0f);
            e->flags[3] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    Item_Finish(self);
}

void Item_Tick_TibikkoGusuri(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x89);
        Item_StartActiveWithPriority(self, 3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                Item_BeginFadeIn(self);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->subStep++;
            case ITEM_STEP_RUN:
                GabyouItem_BuildLocalTransformFromHandJoint(2.0f, 2.9670591f, 1.2f, self, 1);
                Item_HideDuringCoinJump(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    self->sprite.alpha = 0.0f;
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                    Item_NextStep(self);
                    break;
                case 2:
                    Item_Discard(self, &sub->launch);
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_RUN:
            Item_TibikkoGusuri_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_TibikkoGusuri_HitRebound(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Explode(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_TibikkoGusuri_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_Explode(self);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickGroundFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSpriteVia(self, &pos, &rot);
    ItemObject_TickTimers(sub->timers);
}

