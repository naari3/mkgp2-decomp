/* 0x80115474..0x80116120: the rabbit ears (ITEM_USA_MIMI,
 * it_w_02_rabbit_jump.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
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

#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The usa mimi (ITEM_USA_MIMI, it_w_02_rabbit_jump.dat), the rabbit ears.
 * Held in the hand until used, then thrown (speed 10) and flying for 300
 * frames, steering by ItemObject::HomingScanAndSteer (Item_UsaMimi_Homing).
 * On a kart it rides along it; when the rebound ends it gives the hit and
 * puts the rabbit ears on the driver's head (Item_UsaMimiEars_Update) if it
 * struck directly, puffs smoke at the head and fades
 * (Item_UsaMimi_HitRebound). A blocking kart, an item, a wall or its time
 * running out make it drop and fade; pushed, it circles the pusher. */
static void Item_UsaMimi_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub);
void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub);
void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub);

/* The rabbit ears' states: held, then thrown (speed 10) and homing; by the
 * reaction its flight ends in. */
void Item_Tick_UsaMimi(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_02_RABBIT_JUMP);
        Item_StartActiveWithPriority(self, 2);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                self->sprite.SetAnim(0, 0.0f);
                Item_ShowFadingIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(3.0f, DEG_TO_RAD(160.0f), 1.5f, self, 1);
                Item_HideInFirstPerson(self, sub->driver);
                switch (sub->launch) {
                case ITEM_LAUNCH_RELEASE:
                    Item_Throw(self, &sub->launch, 10.0f, 0.0f, 0);
                    break;
                case ITEM_LAUNCH_DISCARD:
                    Item_Discard(self, &sub->launch);
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_LET_GO:
            Item_UsaMimi_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_UsaMimi_HitRebound(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_UsaMimi_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_UsaMimi_DropAndFade(self, sub);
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

/* Hops at its target, bouncing off walls (SE_ITEM_HIT), and turns into the
 * reaction its collision gives. */
void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallResult;
    int collision;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(1, 0.0f);
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->HomingScanAndSteer(&self->rotation.y, 0);
    Item_AccelForClass(self, 17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    self->EaseScale(2.0f);
    collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
        Item_HitOffKeepTarget(self, &sub->target);
        Item_NoteDirectHit(&sub->u00.directHit, collision);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        Item_HitOff(self);
        self->velocity.x *= 0.6f;
        self->velocity.z *= 0.6f;
        self->velocity.y = 2.0f;
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
        Item_React(self, ITEM_REACT_BLOCKED);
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
    if (self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_KnockUp(self, 0.1f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(&wallResult, 0) != 0) {
        Item_HitOff(self);
        Item_BounceOffWall(0.1f, 2.0f, self, wallResult, SE_ITEM_HIT, HITFX_MEDIUM);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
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
    Item_HitOff(self);
    Item_PopUp(self, 0.1f);
    Item_React(self, ITEM_REACT_TIMEOUT);
}

static void SetForward(Vec *p, float z) {
    Vec3_Set(p, 0.0f, 0.0f, z);
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it (SE_ITEM_BURST, a puff of smoke) and fades. */
void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec root;
    Vec head;

    Mtx44_GetTranslation_RowMajor(&root, sub->target->GetKartRootMtx());
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        if (sub->timers[0] == 0) {
            if (sub->u00.directHit) {
                self->DispatchHit(0, &self->position, sub->target);
                ItemObject *ears = ItemObject_AllocFromPool(Item_UsaMimiEars_Update);
                ears->common.target = sub->target;
            }
            Mtx44_GetTranslation_RowMajor(&head, KartDriver_GetJointByIdx(sub->target, KARTJOINT_HEAD));
            for (int i = 0; i < 5; i++) {
                DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (e) {
                    Vec3_Copy(&e->pos, &head);
                    SetForward(&e->vel, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-60.0f, 0.0f)));
                    Vec2_RotateY(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                    e->work.smoke.grows = 0;
                    e->work.smoke.size = SMOKE_SMALL;
                    e->work.driver = sub->target;
                    e->work.smoke.kind = SMOKE_SIRATAMA;
                    Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
                    e->work.smoke.shade = SMOKE_FULL;
                }
            }
            SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position, 0);
            self->step++;
        }
        break;
    case ITEM_REBOUND_FADE:
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
        break;
    }
    Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
    Vec3_Add_DestFirst(&self->position, &root, &sub->vel);
    self->EaseScale(2.0f);
}

/* The steps of the rabbit ears' drop (0 is ITEM_STEP_SETUP). */
enum UsaMimiDropStep {
    USAMIMI_DROP_FALL = 1,
    USAMIMI_DROP_SPIN = 2,     /* on the ground: spins, fading after 10 frames */
    USAMIMI_DROP_FALL_OFF = 3  /* no ground: fades as it falls */
};

/* Blocked, hit by an item, against a wall or out of time: drops to the
 * ground, spins there and fades after 10 frames; with no ground under it it
 * fades as it falls. */
void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->step++;
    case USAMIMI_DROP_FALL:
        self->velocity.y += -0.1f;
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            if (self->position.y - 3.0f * self->scale < groundY) {
                self->position.y = groundY + 3.0f * self->scale;
                Item_Stop(self);
                sub->timers[0] = 10;
                self->step++;
            }
        } else {
            self->step = USAMIMI_DROP_FALL_OFF;
        }
        break;
    case USAMIMI_DROP_SPIN:
        self->rotation.y = Angle_Wrap(DEG_TO_RAD(20.0f) + self->rotation.y);
        if (sub->timers[0] == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = ITEM_STEP_SETUP;
                return;
            }
        }
        break;
    case USAMIMI_DROP_FALL_OFF:
        self->velocity.y += -0.1f;
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
        break;
    }
    self->EaseScale(2.0f);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_UsaMimi_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
