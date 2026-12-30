/* 0x800E3C30..0x800E4F18: the Teresa (Boo) item (ITEM_TERESA,
 * it_c_00_teresa.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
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
#include "game/types/SpriteSlot.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemFinish.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"

/* The animations of the Boo's model. */
enum TeresaAnim {
    TERESAANIM_TAKE_OFF = 0,
    TERESAANIM_FLY = 1,
    TERESAANIM_CATCH = 2,
    TERESAANIM_LAUGH = 3,
    TERESAANIM_VANISH = 4,
    TERESAANIM_HELD = 5
};

/* Defined below. */
static void Teresa_Burst(ItemObject *self, TeresaWork *work);
static void Teresa_OrbitBack(ItemObject *self, TeresaWork *work);
static void Teresa_TetherToKart(ItemObject *self, TeresaWork *work);
void ItemObject_Teresa_BoundToVictimTick(ItemObject *self, TeresaWork *work);
static void Teresa_Fade(ItemObject *self, TeresaWork *work);
void ItemObject_Teresa_Tick_HeldAndHoming(ItemObject *self, TeresaWork *work);

/* Teresa (Boo) item. ITEM_STATE_ACTIVE runs
 * ItemObject_Teresa_Tick_HeldAndHoming; ITEM_STATE_REACT plays the ending
 * picked by the ItemReaction in mode: track the robbed kart, burst into
 * pieces, tether back to the owner, orbit the kart or fade away. */
void Item_Tick_Teresa(ItemObject *self) {
    TeresaWork *work = (TeresaWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_00_TERESA);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        ItemObject_Teresa_Tick_HeldAndHoming(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            ItemObject_Teresa_BoundToVictimTick(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Teresa_Burst(self, work);
            break;
        case ITEM_REACT_TETHER:
            Teresa_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Teresa_Burst(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Teresa_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Teresa_Burst(self, work);
            break;
        case ITEM_REACT_FELL:
            Teresa_Fade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Teresa_Fade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }

    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, TeresaWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowOnHand(TERESAANIM_HELD);
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(-0.5f, DEG_TO_RAD(-15.0f), 0.7f, self, ITEMHOLD_FADE_IN);
        if (work->driver->IsFirstPersonViewer()) {
            self->sprite.flags |= SPRITE_HIDDEN;
        } else {
            self->sprite.flags &= ~SPRITE_HIDDEN;
        }
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            work->launch = 0;
            self->sprite.flags &= ~SPRITE_HIDDEN;
            self->DetachAndLaunch(5.0f, 0.0f, &work->anchor);
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
        }
    }
}

/* Teresa (Boo) item held in the character's hand, then thrown. Once thrown it
 * homes in on the tracked target and, on a hit, steals that kart's item (the
 * ItemCollision result picks the outcome) and switches to the track-to-kart
 * state. Wall hits, landing and timeouts end it with their own end codes in
 * mode. */
void ItemObject_Teresa_Tick_HeldAndHoming(ItemObject *self, TeresaWork *work) {
    Vec kartPos;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->variant != ITEMORIGIN_HAND) {
            work->target->GetRootPosition(&kartPos);
            self->rotation.y = Vec3_HorizontalYawTo(&self->position, &kartPos);
            self->scale = 1.0f;
            self->sprite.alpha = 1.0f;
            self->React(ITEM_REACT_HIT_KART);
            return;
        }
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            self->sprite.SetAnim(TERESAANIM_TAKE_OFF);
            self->sprite.SetSpeed(1.5f);
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            self->StartAnimAfter(TERESAANIM_FLY);
            break;
        case ITEM_CHASE_RUN:
            self->AccelClampVelocity((g_ccClass == CCCLASS_50) ? 17.0f : 22.0f,
                                    (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }

        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->EaseScale(1.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            self->HitKart(work);
            return;
        case ITEMCOLL_BLOCKED:
            self->SayBlockedHitOff(work);
            self->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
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
            self->HitOffAndStop();
            self->ReactToHit();
            return;
        }
        if (self->CheckWallCollision() != 0) {
            self->StopAndReact(ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->groundY) == 0 && self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Plays animation 4, slows down, and fades out after 40 frames. */
static void Teresa_Fade(ItemObject *self, TeresaWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(TERESAANIM_VANISH);
        work->timers[0] = 40;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.0f);
    Vec3_Scale(0.9f, &self->velocity, &self->velocity);
    if (work->timers[0] == 0) {
        self->FadeOut(0.05f);
    }
}

/* The steps of a Boo on the kart it hit (0 is ITEM_STEP_SETUP). */
enum TeresaBoundStep {
    TERESA_BOUND_LAUGH = 1, /* laughs for up to 1800 frames */
    TERESA_BOUND_FADE = 2   /* 40 frames, then fades out */
};

/* Teresa (Boo) item that flies to the target kart's teresa joint
 * (KARTJOINT_TERESA) and follows it. It plays its laugh animations, then
 * fades out. If the target becomes invincible (status flag 0x10000) it bursts
 * into six pieces and vanishes; while the target is not in the stolen state
 * its lifetime is cut short. */
void ItemObject_Teresa_BoundToVictimTick(ItemObject *self, TeresaWork *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        self->StartSpriteAnim(TERESAANIM_CATCH);
        work->timers[0] = 1800;
        work->timers[2] = 10;
        work->blend = 0.0f;
        SoundMgr_PlaySE_Positional(SE_TERESA_LAUGH, self->position);
        self->step++;
    case TERESA_BOUND_LAUGH:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->StartSpriteAnim(TERESAANIM_LAUGH);
        }
        if (work->timers[0] == 0 && self->sprite.state == SPRITE_ANIM_WRAP) {
            SoundMgr_PlaySE_Positional(SE_TERESA_LAUGH, self->position);
            self->StartSpriteAnim(TERESAANIM_VANISH);
            work->timers[1] = 40;
            self->step++;
        }
        break;
    case TERESA_BOUND_FADE:
        if (work->timers[1] == 0) {
            if (self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
        }
        break;
    }

    if (work->target->IsFirstPersonViewer()) {
        self->sprite.flags |= SPRITE_HIDDEN;
    } else {
        self->sprite.flags &= ~SPRITE_HIDDEN;
    }
    if (work->target != 0 && work->timers[2] == 0) {
        ItemEffectBus *items = work->target->itemBus;
        if (items->HasFlag(ITEMFX_ITEM_STRUCK)) {
            Teresa_Burst(self, work);
            return;
        } else if (!items->HasFlag(ITEMFX_TERESA)) {
            work->timers[0] = 0;
        }
    }
    if (work->target != 0) {
        float root[4][4];
        Vec trans;
        Vec target;
        work->target->GetJointMatrix44(KARTJOINT_TERESA, root);
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Vec3_Set(&target, 0.0f, 0.0f, -0.1f);
        Mtx44_TransformVec3(&target, root, target);
        Float_StepUp(&work->blend, 0.05f, 1.0f);
        if (work->blend == 1.0f) {
            Vec3_Copy(&self->position, &target);
        } else {
            Vec diff;
            Vec3_Subtract_DestFirst(&diff, &target, &self->position);
            Vec3_Scale(work->blend, &diff, &diff);
            Vec3_Add_DestFirst(&self->position, &self->position, &diff);
        }
        self->rotation.y = AngleStepTowards_Shortest(
            self->rotation.y, Vec3_HorizontalYawTo(&self->position, &trans), DEG_TO_RAD(45.0f));
    }
    self->EaseScale(0.6f * work->target->GetItemSizeFactor());
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Teresa_TetherToKart(ItemObject *self, TeresaWork *work) {
    self->ReturnToOwnerStopAnim(&work->tether, &work->tetherScale, 1, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Teresa_OrbitBack(ItemObject *self, TeresaWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        self->StartSpriteAnim(TERESAANIM_FLY);
        Vec3_Subtract_DestFirst(&work->anchor, &self->position, &self->hitBy->position);
        work->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], 0.0f, DEG_TO_RAD(15.0f));
}

/* Bursts into six smoke puffs from the centre joint with SE_ITEM_BURST and
 * ends. */
static void Teresa_Burst(ItemObject *self, TeresaWork *work) {
    Vec jpos;

    JointByName_GetWorldPosition(&jpos, &self->sprite, "teresa_4_center_joint");
    for (int i = 0; i < 6; i++) {
        DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (smoke != 0) {
            smoke->ThrowFrom(&jpos, 0.6f, -180.0f, 180.0f);
            smoke->SetSmoke(SMOKE_NORMAL, SMOKE_SIRATAMA, work->target, 1.0f, 1.0f, 1.0f, SMOKE_FULL);
        }
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
    self->Finish();
}
