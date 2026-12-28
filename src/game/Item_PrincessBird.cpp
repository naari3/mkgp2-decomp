/* 0x80111124..0x80111D8C: the princess bird (ITEM_PRINCESS_BIRD,
 * it_m_01_princess_bird.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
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
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/DrawEffectSmokeFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The princess bird (ITEM_PRINCESS_BIRD, it_m_01_princess_bird.dat).
 * Held until used, then thrown (speed 5); after its take-off animation it
 * flies on for 300 frames at the height it started at over the ground,
 * slower at 50 cc (Item_PrincessBird_HeldThrown). Whatever stops it ends in
 * Item_PrincessBird_HitRebound: with a kart hit it rides along that kart
 * and delivers the hit at the end of the rebound if it struck directly;
 * then it flies up in a burst of feathers and fades. Pushed, it circles the
 * pusher. */
static void Item_PrincessBird_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_PrincessBird_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *sub);
void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* The princess bird's tick: held and thrown, then its reaction (circle
 * back when pushed, else the hit rebound); moves and places the sprite. */
void Item_Tick_PrincessBird(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_M_01_PRINCESS_BIRD);
        self->sprite.SetJointVisibilityByName("item_null47_1_joint", JOBJ_HIDDEN, 0);
        self->sprite.SetJointVisibilityByName("item_null47_joint", JOBJ_HIDDEN, 1);
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        Item_PrincessBird_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_PrincessBird_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_PrincessBird_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_PrincessBird_HitRebound(self, sub);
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

/* In the hand (wings folded) until thrown; then it flies out with sound
 * 0xAE, wings open, at speed 17 (50cc) or 22 for up to 300 frames, at
 * twice its size, and reacts like the other thrown items. */
void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    Vec n;
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(self, 2);
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(2.0f, -0.6108651f, 1.0f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Finish(self);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            self->sprite.SetJointVisibilityByName("item_null47_1_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("item_null47_joint", JOBJ_HIDDEN, 0);
            Item_StartSpriteAnim(self, 0);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            SoundMgr_PlaySE_Positional(0xAE, self->position, 0);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(self, 1);
                self->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            Item_NoteDirectHit(&sub->u00.directHit, hit);
            Item_ReactToKart(self, hit);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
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
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_ApplyHitImpulse(self);
                self->velocity.y = 0.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(0xAE, self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            Item_BounceOffWall(0.2f, 0.0f, self, n, 0xAE, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            Item_HitOffAndReact(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &sub->u14.groundY) && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Bounces off the kart it struck (the hit lands when the rebound ends) or
 * starts away at once, then sheds six feathers with sound 0xAE, rises, and
 * fades out after 60 frames. */
void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec t;
    int i;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 1);
        if (sub->target) {
            Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
            self->step = ITEM_REBOUND_SLIDE;
            self->subStep = 0;
        } else {
            self->step = ITEM_REBOUND_FADE;
            self->subStep = 0;
        }
        break;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
        if (sub->timers[0] == 0) {
            if (sub->u00.directHit) {
                ItemHit_Dispatch(self, 0, 0, sub->target);
            }
            Vec3_Copy(&self->velocity, &sub->anchor);
            self->step = ITEM_REBOUND_FADE;
            self->subStep = 0;
        }
        break;
    case ITEM_REBOUND_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(Effect_PeachFeather_Tick);
                if (e) {
                    Vec3_Copy(&e->pos, &self->position);
                    e->work.driver = sub->target;
                }
            }
            SoundMgr_PlaySE_Positional(0xAE, self->position, 0);
            sub->timers[0] = 60;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        if (sub->timers[0] == 0) {
            if (Item_FadeStep(self, 0.05f)) {
                Item_Finish(self);
                return;
            }
        }
        self->velocity.y += 0.1f;
        break;
    }
    Item_EaseScale(self, 2.0f);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's teresa joint (KARTJOINT_TERESA), and the target gets the item. */
static void Item_PrincessBird_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 1);
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.26179934f, 0.26179934f, self, &sub->u14.tether)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_PrincessBird_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 1);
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
