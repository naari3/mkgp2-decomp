#include "game/DrawEffectCallbacks.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/clGame.h"

#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/KartItem.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/AngleTurnInline.h"

/* The tarai and the gold tarai (ITEM_TARAI, it_b_03_tarai.dat; ITEM_GOLD_TARAI,
 * it_b_05_gold_tarai.dat), wash basins. Held until used, then thrown
 * (ITEMORIGIN_LOOSE: put straight on the road) and homing for 300 frames
 * (Item_Tarai_Active). The first kart within 30 units and 45 degrees of its
 * heading gets it on the head (Item_Tarai_DropOnKart): it rises above the kart,
 * spinning, and drops on it once (three times for the gold one), then slides
 * off and fades; a kart that catches it pulls it in. An item, a wall, a fall or
 * the end of its time make it fall and fade; caught by a tornado, it whirls
 * round it. */

/* Defined below. */
static void TaraiItem_Whirl(ItemObject *self, ItemWorkCommon *work);
void Item_Tarai_DropOnKart(ItemObject *self, ItemWorkCommon *work);
void Item_Tarai_Active(ItemObject *self, ItemWorkCommon *work);

/* The tub's end: it falls and tips over (unless it timed out, then it
 * stays put), following the ground's height, its scale easing to 3,
 * and after 10 frames fades out. */
static void TaraiItem_FallAndFade(ItemObject *self, ItemWorkCommon *work)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        {
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        }
        if (self->mode != ITEM_REACT_TIMEOUT) work->timers[0] = 10;
        else work->timers[0] = 0;
        if (self->mode == ITEM_REACT_TIMEOUT) self->velocity.y = 0.0f;
        self->step++;
    case ITEM_STEP_RUN:
    default:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->FallUnlessTimeout(-0.1f);
    float height;
    if (ItemObject_GetGroundTypeAt(self->position, &height)) {
        self->RideGround(height, work->groundY);
    }
    if (self->mode != ITEM_REACT_TIMEOUT) Angle_TurnBy(self->rotation.x, 3.0f);
    self->EaseScale(3.0f);
}

/* The tub's (and gold tub's) frame: _Active while it is active; on a kart it
 * drops onto it, caught by a tornado it whirls round it, anything else makes it
 * fall and fade. */
void Item_Tick_Tarai(ItemObject *self)
{
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (self->kind == ITEM_TARAI) self->sprite.Init(ITEMMODEL_IT_B_03_TARAI);
        else self->sprite.Init(ITEMMODEL_IT_B_05_GOLD_TARAI);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_Tarai_Active(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Tarai_DropOnKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            TaraiItem_FallAndFade(self, work);
            break;
        case ITEM_REACT_TORNADO:
            TaraiItem_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            TaraiItem_FallAndFade(self, work);
            break;
        case ITEM_REACT_FELL:
            TaraiItem_FallAndFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            TaraiItem_FallAndFade(self, work);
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

/* Held at the hand until used (with variant set it skips the hand and
 * starts running); thrown, it homes in on karts for 300 frames
 * (17 at 50cc, else 22) and reacts to a kart hit, an item, a tornado, a wall,
 * falling off the course or the time-out. */
void Item_Tarai_Active(ItemObject *self, ItemWorkCommon *work)
{
    Vec bind;
    Vec wall;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->variant != ITEMORIGIN_HAND) {
            float speed = g_ccClass == CCCLASS_50 ? 17.0f : 22.0f;
            Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y,
                speed, 0.0f);
            KartDriver_TransformWorldToLocalY0(&self->position, self->position, work->driver);
            self->scale = 3.0f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 1;
            self->SetStep(ITEM_STEP_THROWN);
            break;
        }
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->ShowFadingIn();
            self->subStep++;
        case ITEM_STEP_RUN: {
            self->HideInFirstPerson(work->driver);
            Vec bind = { 0.0f, 0.0f, -0.8f };
            bind.x = 1.8f + work->driver->GetVfxBindHeightOffset();
            Vec rotation = { DEG_TO_RAD(110.0f), 0.0f, 0.0f };
            self->HoldInHandEuler(bind, rotation, ITEMHOLD_FADE_IN, 3.0f);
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
        break;
    case ITEM_STEP_THROWN: {
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->hitState = ITEMHIT_ACTIVE;
            self->sprite.castShadow = 1;
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            work->timers[0] = 300;
            work->lift = 0.0f;
            self->NextSubStep();
        case ITEM_STEP_RUN:
        default:
            break;
        }
        self->HomingScanAndSteer(0, 0);
        self->RunOn();
        Angle_TurnBy(self->rotation.y, 20.0f);
        Angle_TurnBy(work->lift, 30.0f);
        self->rotation.x = DEG_TO_RAD(15.0f) * sinf(work->lift);
        self->EaseScale(3.0f);
        work->target = FindNearestDriverWithinConeAndRadius(self->position, work->driver, 0,
            Vec3_ToYaw(&self->velocity), DEG_TO_RAD(45.0f), 30.0f);
        if (work->target != 0) {
            self->hitState = ITEMHIT_OFF;
            self->React(ITEM_REACT_HIT_KART);
            break;
        }
        if (self->hitState == ITEMHIT_HIT) {
            self->hitState = ITEMHIT_OFF;
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                SoundMgr_PlaySE_Positional(SE_TARAI_KNOCKED, self->position);
                self->KnockUp(0.1f);
                self->React(ITEM_REACT_ITEM_HIT);
            } else {
                self->React(ITEM_REACT_TORNADO);
            }
            break;
        }
        Vec wall;
        if (self->CheckWallCollision(&wall)) {
            self->hitState = ITEMHIT_OFF;
            Item_BounceOffWall(0.2f, 2.0f, self, wall, SE_TARAI_KNOCKED, HITFX_MEDIUM);
            Angle_TurnBy(self->rotation.x, 10.0f);
            self->React(ITEM_REACT_WALL);
            break;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->groundY)) {
            self->hitState = ITEMHIT_OFF;
            self->React(ITEM_REACT_FELL);
            break;
        }
        if (work->timers[0] == 0) {
            self->hitState = ITEMHIT_OFF;
            self->React(ITEM_REACT_TIMEOUT);
        }
        break;
    }
    }
}

/* The steps of the washtub on the kart it hit after ITEM_STEP_RUN, and the
 * sub steps of that one (0 is ITEM_STEP_SETUP in both). */
enum TaraiStep {
    TARAI_RETREAT = 2, /* falls off the kart and fades */
    TARAI_TETHER = 3   /* ITEMCOLL_HELD: shrinks into the kart's teresa joint (KARTJOINT_TERESA) */
};
enum TaraiDropSubStep {
    TARAI_WOBBLE = 1, /* 20 frames over the head */
    TARAI_DROP = 2    /* falls onto it */
};

/* The tarai leaves the kart (TARAI_RETREAT); with a count of 0, so after its
 * last drop, it first hops up. */
static void TaraiItem_BeginRetreat(ItemObject *self, ItemWorkCommon *work, unsigned char count)
{
    self->SetStep(TARAI_RETREAT);
    work->count = count;
}

static inline void SpawnRing(ItemObject *self, ItemWorkCommon *work)
{
    DrawEffect *fx = DrawEffect_SpawnDirect(Effect_BombRing_Update);
    if (fx != 0) {
        Vec3_Copy(&fx->pos, &self->position);
        fx->scale = self->scale;
        fx->work.driver = work->target;
    }
}

/* ITEMCOLL_HELD: pulled into the kart, then gone. */
static inline void TickTether(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        work->t = 0.0f;
        work->lift = self->scale;
        self->subStep++;
    case ITEM_STEP_RUN:
    default:
        break;
    }
    self->PullBackThenFinish(&work->t, work->lift, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* On the kart it hit: wobbles over the driver's head for 20 frames and
 * drops on it; at the bottom the hit is applied (voice, SE_TARAI_HIT, the
 * ring effect on a hit). The tarai drops once, the gold tarai three times,
 * unless one misses (ITEMCOLL_NO_HIT); then it falls off the kart and
 * fades. ITEMCOLL_HELD shrinks it into the kart instead. */
void Item_Tarai_DropOnKart(ItemObject *self, ItemWorkCommon *work)
{
    Vec root, joint;
    work->target->GetRootPosition(&root);
    self->HideInFirstPerson(work->target);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->Stop();
        if (self->kind == ITEM_TARAI) work->count = 1;
        else work->count = 3;
        self->NextStep();
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            work->timers[0] = 20;
            work->t = 0.0f;
            work->lift = 11.0f;
            work->gravity = 0.0f;
            work->wobble = 0.0f;
            self->subStep++;
        case TARAI_WOBBLE:
            Angle_TurnBy(self->rotation.y, 20.0f);
            Angle_TurnBy(work->wobble, 30.0f);
            self->rotation.x = DEG_TO_RAD(15.0f) * sinf(work->wobble);
            if (work->timers[0] == 0) self->subStep++;
            break;
        case TARAI_DROP:
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, DEG_TO_RAD(5.0f));
            work->gravity += -0.1f;
            break;
        }
        work->lift += work->gravity;
        if (work->lift <= 0.0f) work->lift = 0.0f;
        {
            /* How far above the head joint it rides, by character; the last
             * two have no entry (docs/notes/original_bugs.md). */
            float heights[11] = {
                2.5f, 3.0f, 1.5f, 2.0f, 0.5f, 2.0f, 1.0f, 2.0f, 3.0f, 3.0f, 1.0f
            };
            work->target->GetJointTranslation(KARTJOINT_HEAD, &joint);
            joint.y += work->lift + heights[work->target->GetCharaIndex()];
        }
        Float_StepUp(&work->t, 0.2f, 1.0f);
        Vec3_Lerp(&self->position, joint, self->position, work->t);
        if (work->lift <= 0.0f) {
            int effect = work->target->GetItemCollision();
            self->ApplyEffectToTarget(work->target, effect);
            switch (effect) {
            case ITEMCOLL_HIT:
                RaceVoice_OnItemHitKart(work->driver, work->target, ItemAlias_HitRemapLookup(self->kind));
                self->DispatchHit(0, &self->position, work->target);
                SoundMgr_PlaySE_Positional(SE_TARAI_HIT, self->position);
                SpawnRing(self, work);
                break;
            case ITEMCOLL_BLOCKED:
                RaceVoice_OnItemBlocked(work->driver, work->target);
            case ITEMCOLL_DEFLECTED:
                if (effect == ITEMCOLL_DEFLECTED) RaceVoice_OnItemDeflected(work->driver, work->target);
                SoundMgr_PlaySE_Positional(SE_TARAI_HIT, self->position);
                break;
            case ITEMCOLL_HELD:
                RaceVoice_OnItemHeld(work->driver, work->target);
                self->SetStep(TARAI_TETHER);
                return;
            case ITEMCOLL_NO_HIT:
                TaraiItem_BeginRetreat(self, work, 1);
                work->vy = work->gravity;
                Vec3_Subtract_DestFirst(&work->anchor, &self->position, &root);
                return;
            }
            if (work->count != 0) work->count--;
            if (work->count != 0) self->subStep = 0;
            else {
                TaraiItem_BeginRetreat(self, work, 0);
                Vec3_Subtract_DestFirst(&work->anchor, &self->position, &root);
                return;
            }
        }
        self->EaseScale(3.0f * work->target->GetItemSizeFactor());
        break;
    case TARAI_RETREAT:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            if (work->count == 0) work->vy = 2.0f;
            Angle_TurnBy(self->rotation.x, 10.0f);
            work->timers[0] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
        default:
            break;
        }
        if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
        work->vy += -0.1f;
        work->anchor.y += work->vy;
        Vec3_Add_DestFirst(&self->position, &root, &work->anchor);
        Angle_TurnBy(self->rotation.x, 3.0f);
        self->EaseScale(3.0f * work->target->GetItemSizeFactor());
        break;
    case TARAI_TETHER:
        TickTether(self, work);
        break;
    }
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void TaraiItem_Whirl(ItemObject *self, ItemWorkCommon *work)
{
    self->WhirlReaction(&work->anchor, &work->timers[0], 3.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
