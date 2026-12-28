/* 0x8011C008..0x8011CC34: the shrinking medicine (ITEM_TIBIKKO_GUSURI,
 * it_v_05_chibi.dat). */
#include "game/SoundMgr_SE.h"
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
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"

#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The tibikko gusuri (ITEM_TIBIKKO_GUSURI, it_v_05_chibi.dat), the
 * shrinking potion. Held in the hand until used, then thrown (speed 5) and
 * flying for 300 frames, steering by Item_HomingScanAndSteer
 * (Item_TibikkoGusuri_Homing). On a kart it rides along it and, when the
 * rebound ends, bursts in smoke and delivers the hit if it struck directly
 * (Item_TibikkoGusuri_HitRebound); an item or a wall make it burst; pushed,
 * it circles the pusher; its time up, it fades on the ground. */
static void Item_TickGroundFade(ItemObject *self, ItemWorkCommon *sub);
static void Item_TibikkoGusuri_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub);
void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *sub);

/* Bursts into three puffs of pale smoke with sound 0x87 and is gone. */
static inline void Item_Explode(ItemObject *self) {
    int i;
    DrawEffect *e;

    for (i = 0; i < 3; i++) {
        e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->work.flags[0] = 1;
            e->work.flags[1] = 3;
            e->work.flags[2] = 0;
            Vec3_Set(&e->work.offset, 0.5f, 1.0f, 1.0f);
            e->work.flags[3] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    Item_Finish(self);
}

/* The shrinking medicine: homes in; it rebounds off and shrinks the kart
 * it hits, bursts on an item or a wall, circles a kart that pushes it, or
 * sinks when its time is up. */
void Item_Tick_TibikkoGusuri(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_V_05_CHIBI);
        Item_StartActiveWithPriority(self, 3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                Item_BeginFadeIn(self);
                self->sprite.SetMatrixSourceEnabled(1);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(2.0f, 2.9670591f, 1.2f, self, 1);
                Item_HideInFirstPerson(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    self->sprite.SetMatrixSourceEnabled(0);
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
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* Flies at its target for 300 frames and turns into the reaction its
 * collision gives. */
void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *sub) {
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
    Item_EaseScale(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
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
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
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

/* After a kart hit: bounces off that kart, hits it, and bursts in smoke
 * with sound 0x87. */
void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub) {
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
    Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        for (i = 0; i < 3; i++) {
            e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (e) {
                Vec3_Copy(&e->pos, &self->position);
                r = 0.6f * Rand_RangeFloat(0.7f, 1.3f);
                Vec3_Set(&e->vel, 0.0f, 0.0f, r);
                Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
                Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                e->work.flags[0] = 1;
                e->work.flags[1] = 3;
                e->work.driver = sub->target;
                e->work.flags[2] = 0;
                Vec3_Set(&e->work.offset, 0.5f, 1.0f, 1.0f);
                e->work.flags[3] = 1;
            }
            SoundMgr_PlaySE_Positional(0x87, self->position, 0);
        }
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_TibikkoGusuri_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

/* Out of time: settles on the ground and fades. */
static void Item_TickGroundFade(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        self->step++;
    case ITEM_STEP_RUN:
        Item_EaseScale(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY);
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
        }
        break;
    }
}
