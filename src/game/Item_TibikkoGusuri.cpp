/* 0x8011C008..0x8011CC34: the shrinking medicine (ITEM_TIBIKKO_GUSURI,
 * it_v_05_chibi.dat). */
#include "game/DegToRad.h"
#include "game/ItemLaunchInline.h"
#include "game/SoundIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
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
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"
#include "game/RandAngleInline.h"

/* The tibikko gusuri (ITEM_TIBIKKO_GUSURI, it_v_05_chibi.dat), the
 * shrinking potion. Held in the hand until used, then thrown (speed 5) and
 * flying for 300 frames, steering by ItemObject::HomingScanAndSteer
 * (Item_TibikkoGusuri_Homing). On a kart it rides along it and, when the
 * rebound ends, bursts in smoke and delivers the hit if it struck directly
 * (Item_TibikkoGusuri_HitRebound); an item or a wall make it burst; pushed,
 * it circles the pusher; its time up, it fades on the ground. */
static void Item_TickGroundFade(ItemObject *self, ItemWorkCommon *work);
static void Item_TibikkoGusuri_OrbitBack(ItemObject *self, ItemWorkCommon *work);
void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *work);
void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *work);

/* Bursts into three puffs of pale smoke with SE_ITEM_BURST and is gone. */
static void Item_Explode(ItemObject *self) {
    for (int i = 0; i < 3; i++) {
        DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (smoke != 0) {
            smoke->ThrowFrom(&self->position, 0.6f, -60.0f, 0.0f);
            smoke->work.smoke.grows = 1;
            smoke->work.smoke.size = SMOKE_LARGE;
            smoke->work.smoke.kind = SMOKE_WHITE;
            Vec3_Set(&smoke->work.offset, 0.5f, 1.0f, 1.0f);
            smoke->work.smoke.shade = SMOKE_FULL;
        }
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
    self->Finish();
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->BeginFadeIn();
        self->sprite.SetMatrixSourceEnabled(1);
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 2.0f, DEG_TO_RAD(170.0f), 1.2f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            self->sprite.SetMatrixSourceEnabled(0);
            self->sprite.alpha = 0.0f;
            work->launch = 0;
            self->Launch(5.0f, 0.0f, work->anchor);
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

/* The shrinking medicine: homes in; it rebounds off and shrinks the kart
 * it hits, bursts on an item or a wall, circles a kart that pushes it, or
 * sinks when its time is up. */
void Item_Tick_TibikkoGusuri(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_V_05_CHIBI);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, work);
            break;
        case ITEM_STEP_LET_GO:
            Item_TibikkoGusuri_Homing(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_TibikkoGusuri_HitRebound(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Explode(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_TibikkoGusuri_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_Explode(self);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickGroundFade(self, work);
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

/* Flies at its target for 300 frames and turns into the reaction its
 * collision gives. */
void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *work) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        Timers_Start(work->timers, 300);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->HomingScanAndSteer(&self->rotation.y, 0);
    self->AccelForClass(17.0f, 22.0f);
    self->EaseScale(2.0f);
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
    case ITEMCOLL_BLOCKED:
        self->EndKartHit(work, collision);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        work->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FlyFreeFor(&work->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (self->hitState == ITEMHIT_HIT) {
        self->HitOff();
        self->ReactToHitStopping();
        return;
    }
    if (self->CheckWallCollision(&wallResult) != 0) {
        self->StopAndReact(ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOff();
        self->Finish();
        return;
    }
    if (work->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* After a kart hit: bounces off that kart, hits it, and bursts in smoke
 * with SE_ITEM_BURST. */
void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *work) {
    Vec t;
    Vec pos;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
    work->target->GetRootPosition(&t);
    Vec3_Add_DestFirst(&self->position, &t, &work->vel);
    if (work->timers[0] == 0) {
        if (work->directHit) {
            self->DispatchHit(0, &self->position, work->target);
        }
        for (int i = 0; i < 3; i++) {
            DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (smoke) {
                Vec3_Copy(&smoke->pos, &self->position);
                float speed = 0.6f * Rand_RangeFloat(0.7f, 1.3f);
                Vec3_Set(&smoke->vel, 0.0f, 0.0f, speed);
                Vec2_RotateX(&smoke->vel, &smoke->vel, Rand_Angle(-60.0f, 0.0f));
                Vec2_RotateY(&smoke->vel, &smoke->vel, Rand_Angle(-180.0f, 180.0f));
                smoke->work.smoke.grows = 1;
                smoke->work.smoke.size = SMOKE_LARGE;
                smoke->work.driver = work->target;
                smoke->work.smoke.kind = SMOKE_WHITE;
                Vec3_Set(&smoke->work.offset, 0.5f, 1.0f, 1.0f);
                smoke->work.smoke.shade = SMOKE_FULL;
            }
            SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
        }
        self->Finish();
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_TibikkoGusuri_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: settles on the ground and fades. */
static void Item_TickGroundFade(ItemObject *self, ItemWorkCommon *work) {
    self->DropAndFade(&work->groundY, 2.0f, 7.0f);
}
