/* 0x800EE120..0x800EF2DC: the tone-deaf speaker item (ITEM_ONCHI_SPEAKER,
 * it_j_02_onchi_speaker.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemTimer.h"
#include "game/ItemReactInline.h"
#include "game/MathLib.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemMotionInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/JointByName.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"

#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/KartItem.h"
#include "game/clGame.h"

#include "game/DrawEffectPool.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/types/SpriteSlot.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemAlias.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/ItemKartHoldInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/Lerp.h"

/* The animations of the speaker's model. */
enum OnchiAnim {
    ONCHIANIM_IDLE = 0,
    ONCHIANIM_THROWN = 1,
    ONCHIANIM_SING = 2
};

/* Defined below. */
static void OnchiSpeaker_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void OnchiSpeaker_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_OnchiSpeaker_HauntHitKart(ItemObject *self, ItemWorkCommon *work);
void Item_OnchiSpeaker_StickAndFade(ItemObject *self, ItemWorkCommon *work);
void Item_OnchiSpeaker_HeldThrown(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (item->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_OnchiSpeaker_HauntHitKart(self, work);
        break;
    case ITEM_REACT_BLOCKED:
        Item_OnchiSpeaker_StickAndFade(self, work);
        break;
    case ITEM_REACT_TETHER:
        OnchiSpeaker_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_OnchiSpeaker_StickAndFade(self, work);
        break;
    case ITEM_REACT_PUSHED:
        OnchiSpeaker_OrbitBack(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_OnchiSpeaker_StickAndFade(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_OnchiSpeaker_StickAndFade(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_OnchiSpeaker_StickAndFade(self, work);
        break;
    }
}

/* The speaker's states: held, then thrown and homing; on the kart it hits
 * it stays and blares (Item_OnchiSpeaker_HauntHitKart), pushed it circles the
 * pusher, and else it fades (Item_OnchiSpeaker_StickAndFade). */
void Item_Tick_OnchiSpeaker(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_J_02_ONCHI_SPEAKER);
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_OnchiSpeaker_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (self->sprite.animated) {
        work->effect->OnchiSoundWave_FollowItem(self->position, self->scale, self->sprite.alpha);
    } else {
        work->effect->OnchiSoundWave_FollowItem(self->position, self->scale, 0.0f);
    }
    Timers_Tick(work->timers);
}

/* Held/launch/homing state for the Onchi Speaker item. */
static void PlayImpactSound(ItemObject *self) {
    SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
}

static void BounceSpeaker(ItemObject *self, Vec *wall) {
    Item_BounceOffWall(0.2f, 2.0f, self, *wall, SE_ITEM_HIT, HITFX_MEDIUM);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowOnHand(ONCHIANIM_IDLE);
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 3.0f, DEG_TO_RAD(165.0f), 1.2f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls, and turns into the reaction its collision gives. */
void Item_OnchiSpeaker_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    Vec wall;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            self->StartSpriteAnim(ONCHIANIM_THROWN);
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->AccelForClass(17.0f, 22.0f);
        self->EaseScale(3.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            self->HitKart(work);
            return;
        case ITEMCOLL_BLOCKED:
            self->SayBlockedHitOff(work);
            self->PopUp(0.1f);
            self->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->counter = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                PlayImpactSound(self);
                self->KnockUp(0.2f);
                self->React(ITEM_REACT_ITEM_HIT);
            } else {
                self->React(ITEM_REACT_PUSHED);
            }
            return;
        }
        if (self->CheckWallCollision(&wall)) {
            self->HitOff();
            BounceSpeaker(self, &wall);
            self->React(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->groundY)) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOut(work->timers[0]);
        break;
    }
}

/* Blocked, hit by an item, against a wall, off the course or out of time:
 * fades after 10 frames (at once on a time-out), riding along with the kart
 * that blocked it, tumbling (forwards on a fall, backwards otherwise). */
void Item_OnchiSpeaker_StickAndFade(ItemObject *self, ItemWorkCommon *work) {
    Vec initialRoot;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(ONCHIANIM_IDLE);
        ItemObject_GetGroundTypeAt(self->position, &work->height);
        self->BeginFallFade(&work->timers[0]);
        if (work->target) {
            self->HoldToKart(work, &initialRoot);
        }
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->EaseScale(3.0f);
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_WALL:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 3.0f);
        break;
    }
    if (work->target == 0) {
        float height;
        self->FallUnlessTimeout(-0.1f);
        if (ItemObject_GetGroundTypeAt(self->position, &height)) {
            self->RideGround(height, work->height);
        }
    } else {
        Vec root;
        work->vel.y += -0.1f;
        self->MoveWithKart(work, &root);
    }
}

/* On the kart it hit: moves to (0, 20, 15) in kart space, swaying 60
 * degrees each way, with its sound waves (Effect_OnchiSoundWave_Update)
 * and a note every 10 frames, for up to 1800 frames or until
 * ITEMFX_ONCHI_HIT ends; an item striking the kart knocks it off. */
void Item_OnchiSpeaker_HauntHitKart(ItemObject *self, ItemWorkCommon *work) {
    float m[4][4];
    Vec root;
    Vec kart;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_RUN: {
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(ONCHIANIM_SING);
            self->StopNoShadow();
            work->t = 0.0f;
            work->phase = 0.0f;
            work->timers[0] = 1800;
            work->timers[1] = 10;
            work->timers[2] = 0;
            work->effect = DrawEffect_SpawnDirect(Effect_OnchiSoundWave_Update);
            if (work->effect) {
                work->effect->work.driver = work->target;
                work->effect->work.item = self;
            }
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        self->HideInFirstPerson(work->target);
        if (work->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->sprite.animated = 0;
                DrawEffect_FreeAndClear(&work->effect);
                self->SetState(ITEM_STATE_DONE);
                break;
            }
        } else if (work->timers[2] == 0) {
            DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_KlaxonNote_Update);
            if (smoke) {
                JointByName_GetWorldPosition(&smoke->pos, &self->sprite, "item_speaker2_joint");
                smoke->work.driver = work->target;
            }
            work->timers[2] = 10;
        }
        self->EaseScale(1.5f * work->target->GetItemSizeFactor());
        Float_StepUp(&work->t, 0.05f, 1.0f);
        Angle_TurnBy(work->phase, 2.0f);
        work->target->GetRootMatrix44(m, &root);
        Vec local = { 0.0f, 20.0f, 15.0f };
        Vec2_RotateY(&local, &local, DEG_TO_RAD(60.0f) * sinf(work->phase));
        Mtx44_TransformVec3(&local, m, local);
        float yaw = Vec3_HorizontalYawTo(&self->position, &root);
        Vec3_Lerp(&self->position, local, self->position, work->t);
        self->rotation.x = Angle_Wrap(BlendTo(0.0f, self->rotation.x, work->t));
        self->rotation.y =
            Angle_Wrap(BlendTo(yaw, self->rotation.y, work->t));
        if (work->timers[1] == 0) {
            ItemEffectBus *input = work->target->itemBus;
            if (!input->HasFlag(ITEMFX_ONCHI_HIT)) {
                work->timers[0] = 0;
            }
            if (input->HasFlag(ITEMFX_ITEM_STRUCK)) {
                DrawEffect_FreeAndClear(&work->effect);
                self->SetStep(ITEM_CLING_KNOCKED_OFF);
            }
        }
        break;
    }
    case ITEM_CLING_KNOCKED_OFF: {
        Vec kart;
        work->target->GetRootPosition(&kart);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(ONCHIANIM_IDLE);
            Vec3_Subtract_DestFirst(&work->anchor, &self->position, &kart);
            Vec3_Set(&work->vel, 0.0f, 2.0f, 0.0f);
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (self->FadeStep(0.05f)) {
            self->Finish();
            break;
        }
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        self->EaseScale(1.5f * work->target->GetItemSizeFactor());
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Vec3_Add_DestFirst(&self->position, &kart, &work->anchor);
        break;
    }
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void OnchiSpeaker_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwnerStopAnim(&work->height, &work->lift, 0, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* DrawEffectItemFx.h declares these two, but it gives
 * DrawEffect::OnchiSoundWave_FollowItem the pointer form, against this
 * unit's by-value view further down. */
static void OnchiSpeaker_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        self->StartSpriteAnim(ONCHIANIM_IDLE);
        Vec3_Subtract_DestFirst(&work->anchor, &self->position, &self->hitBy->position);
        work->timers[0] = 30;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(3.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
