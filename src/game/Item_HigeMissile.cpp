/* 0x80113114..0x80113F30: the moustache missile (ITEM_HIGE_MISSILE,
 * it_u_01_hige.dat). */
#include "game/DrawEffectFreeInline.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include <dolphin/mtx.h>
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/ItemObjectManager.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectItemFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectPool.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
#include "game/ItemSmokeInline.h"
#include "game/ItemHitVoice.h"

/* The hige missile (ITEM_HIGE_MISSILE, it_u_01_hige.dat). Held up by the
 * kart until used (Item_HigeMissile_Launch); used, it leaves in a puff of
 * smoke and flies with a fire trail, steering by ItemObject::HomingScanAndSteer
 * (Item_HigeMissile_Homing), for 300 frames at the height it started at
 * over the ground. A kart, an item or a wall makes it burst in smoke
 * (Item_Explode); pushed it circles the pusher; when its time is up, or
 * Item_AdvanceProjectileSimple gives up, it sinks and fades (Item_TickFall). */

/* Defined below. */
static void Item_Explode(ItemObject *self, ItemWorkCommon *work);
static void Item_TickFall(ItemObject *self, ItemWorkCommon *work);
static void Item_HigeMissile_OrbitBack(ItemObject *self, ItemWorkCommon *work);
void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *work);
void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *work);
static void Item_HigeMissile_Rebound(ItemObject *self, ItemWorkCommon *work);
static void Item_HigeMissile_HitByItem(ItemObject *self, ItemWorkCommon *work);
static void Item_HigeMissile_HitWall(ItemObject *self, ItemWorkCommon *work);

/* The moustache missile: launched and homing; it rebounds off the kart it
 * hits, bursts on an item or a wall, circles a kart that pushes it, or
 * falls when its time is up. */
void Item_Tick_HigeMissile(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_01_HIGE);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_HigeMissile_Launch(self, work);
            break;
        case ITEM_STEP_RUN:
            Item_HigeMissile_Homing(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_HigeMissile_Rebound(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_HigeMissile_HitByItem(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_HigeMissile_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_HigeMissile_HitWall(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFall(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FreeIfAny(&work->fx);
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    if (work->fx != 0) {
        Mtx44 m;
        Mtx m34;
        Matrix4_Identity(m);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 0.5f, m, m);
        Mtx44_Scale_PerAxis(m, m, self->scale, self->scale, self->scale);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        Mtx_TransposeFromMtx44(m34, m);
        work->fx->KillerFire_FollowItem(m34);
    }
    Timers_Tick(work->timers);
}

static void Item_HigeMissile_HitWall(ItemObject *self, ItemWorkCommon *work) {
    Item_Explode(self, work);
}

static void Item_HigeMissile_HitByItem(ItemObject *self, ItemWorkCommon *work) {
    Item_Explode(self, work);
}

/* After a kart hit: bounces off that kart, hits it and bursts. */
static void Item_HigeMissile_Rebound(ItemObject *self, ItemWorkCommon *work) {
    Vec t;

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
        self->HitIfDirect(work);
        Item_Explode(self, work);
    }
}

/* Waits for the driver: fired (ITEM_LAUNCH_RELEASE, with a puff of smoke) it
 * starts homing, taken away (ITEM_LAUNCH_DISCARD) it is gone. */
void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        work->child = ItemObject_AllocItemSetEffect();
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->HoldOnItemSetHand(work->child, ITEMHOLD_FADE_IN, 1.0f, DEG_TO_RAD(150.0f), 1.5f);
    self->HideInFirstPerson(work->driver);
    switch (work->launch) {
    case ITEM_LAUNCH_RELEASE:
        self->sprite.animated = 1;
        work->launch = 0;
        Item_FreeAndClear(&work->child);
        for (int i = 0; i < 6; i++) {
            DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (smoke) {
                Vec3_Copy(&smoke->pos, &self->position);
                Vec3_Set(&smoke->vel, 0.0f, 0.0f, 1.0f);
                smoke->Scatter(-180.0f, 180.0f);
                smoke->work.smoke.size = SMOKE_SMALL;
                smoke->work.driver = work->driver;
                Vec3_Set(&smoke->work.offset, 1.0f, 1.0f, 1.0f);
            }
        }
        self->DetachAndLaunch(5.0f, 0.0f, &work->anchor);
        self->NextStep();
        break;
    case ITEM_LAUNCH_DISCARD:
        work->launch = 0;
        Item_FreeAndClear(&work->child);
        self->sprite.alpha = 0.0f;
        self->SetState(ITEM_STATE_DONE);
        break;
    default:
        work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
        break;
    }
}

/* Flies at its target for 300 frames with its flame (Effect_KillerFire_Init)
 * and turns into the reaction its collision gives. */
void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        Timers_Start(work->timers, 300);
        work->fx = DrawEffect_SpawnDirect(Effect_KillerFire_Init);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->RunOn();
    self->HomingScanAndSteer(&self->rotation.y, 0);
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
    if (self->CheckWallCollision() != 0) {
        self->StopAndReact(ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOffAndReact(ITEM_REACT_TIMEOUT);
        return;
    }
    if (work->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_HigeMissile_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: stops, follows the ground and fades. */
static void Item_TickFall(ItemObject *self, ItemWorkCommon *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->velocity.y = 0.0f;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (self->FadeStep(0.1f)) {
        self->Finish();
        return;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->groundY);
    }
    self->EaseScale(2.0f);
}

/* Bursts into smoke with SE_ITEM_BURST and is gone. */
static void Item_Explode(ItemObject *self, ItemWorkCommon *work) {
    Item_SmokeBurst(3, self, -60.0f, 0.0f, SMOKE_LARGE, SMOKE_WHITE, work, 0.7f, 0.7f, 0.7f);
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
    self->Finish();
}
