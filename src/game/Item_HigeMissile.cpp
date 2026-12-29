/* 0x80113114..0x80113F30: the moustache missile (ITEM_HIGE_MISSILE,
 * it_u_01_hige.dat). */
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
#include "game/KartJointPosition.h"

/* The hige missile (ITEM_HIGE_MISSILE, it_u_01_hige.dat). Held up by the
 * kart until used (Item_HigeMissile_Launch); used, it leaves in a puff of
 * smoke and flies with a fire trail, steering by ItemObject::HomingScanAndSteer
 * (Item_HigeMissile_Homing), for 300 frames at the height it started at
 * over the ground. A kart, an item or a wall makes it burst in smoke
 * (Item_Explode); pushed it circles the pusher; when its time is up, or
 * Item_AdvanceProjectileSimple gives up, it sinks and fades (Item_TickFall). */

/* Defined below. */
static void Item_Explode(ItemObject *self, ItemWorkCommon *sub);
static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub);
static void Item_HigeMissile_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *sub);
void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *sub);
static void Item_HigeMissile_Rebound(ItemObject *self, ItemWorkCommon *sub);
static void Item_HigeMissile_HitByItem(ItemObject *self, ItemWorkCommon *sub);
static void Item_HigeMissile_HitWall(ItemObject *self, ItemWorkCommon *sub);

/* The moustache missile: launched and homing; it rebounds off the kart it
 * hits, bursts on an item or a wall, circles a kart that pushes it, or
 * falls when its time is up. */
void Item_Tick_HigeMissile(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;
    Mtx44 m;
    Mtx m34;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_01_HIGE);
        self->StartActiveWithPriority(3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_HigeMissile_Launch(self, sub);
            break;
        case ITEM_STEP_RUN:
            Item_HigeMissile_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_HigeMissile_Rebound(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_HigeMissile_HitByItem(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_HigeMissile_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_HigeMissile_HitWall(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFall(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (sub->fx != 0) {
            sub->fx->Free();
        }
        sub->fx = 0;
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    if (sub->fx != 0) {
        Matrix4_Identity(m);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 0.5f, m, m);
        Mtx44_Scale_PerAxis(m, m, self->scale, self->scale, self->scale);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        Mtx_TransposeFromMtx44(m34, m);
        sub->fx->KillerFire_FollowItem(m34);
    }
    ItemObject_TickTimers(sub->timers);
}

static void Item_HigeMissile_HitWall(ItemObject *self, ItemWorkCommon *sub) {
    Item_Explode(self, sub);
}

static void Item_HigeMissile_HitByItem(ItemObject *self, ItemWorkCommon *sub) {
    Item_Explode(self, sub);
}

/* After a kart hit: bounces off that kart, hits it and bursts. */
static void Item_HigeMissile_Rebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        self->PrepareHitRebound(&sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
    Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    if (sub->timers[0] == 0) {
        if (sub->directHit != 0) {
            self->DispatchHit(0, &self->position, sub->target);
        }
        Item_Explode(self, sub);
    }
}

/* Waits for the driver: fired (ITEM_LAUNCH_RELEASE, with a puff of smoke) it
 * starts homing, taken away (ITEM_LAUNCH_DISCARD) it is gone. */
void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        sub->child = ItemObject_AllocItemSetEffect();
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->HoldOnItemSetHand(sub->child, ITEMHOLD_FADE_IN, 1.0f, DEG_TO_RAD(150.0f), 1.5f);
    self->HideInFirstPerson(sub->driver);
    switch (sub->launch) {
    case ITEM_LAUNCH_RELEASE:
        self->sprite.animated = 1;
        sub->launch = 0;
        Item_FreeAndClear(&sub->child);
        for (int i = 0; i < 6; i++) {
            DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (e) {
                Vec3_Copy(&e->pos, &self->position);
                Vec3_Set(&e->vel, 0.0f, 0.0f, 1.0f);
                DrawEffect_Scatter(e, -180.0f, 180.0f);
                e->work.smoke.size = SMOKE_SMALL;
                e->work.driver = sub->driver;
                Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
            }
        }
        self->DetachAndLaunch(5.0f, 0.0f, &sub->anchor);
        self->NextStep();
        break;
    case ITEM_LAUNCH_DISCARD:
        sub->launch = 0;
        Item_FreeAndClear(&sub->child);
        self->sprite.alpha = 0.0f;
        self->SetState(ITEM_STATE_DONE);
        break;
    default:
        KartDriver_GetJointPosition(&sub->anchor, sub->driver, KARTJOINT_HAND);
        break;
    }
}

/* Flies at its target for 300 frames with its flame (Effect_KillerFire_Init)
 * and turns into the reaction its collision gives. */
void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &sub->groundY);
        sub->groundY = self->position.y - sub->groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        sub->fx = DrawEffect_SpawnDirect(Effect_KillerFire_Init);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->AccelForClass(17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    self->HomingScanAndSteer(&self->rotation.y, 0);
    self->EaseScale(2.0f);
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        Item_SayHit(self, sub->driver);
    case ITEMCOLL_BLOCKED:
        if (collision == ITEMCOLL_BLOCKED) {
            Item_SayBlocked(self, sub->driver);
        }
        self->EndHit(&sub->target, &sub->directHit, collision);
        self->React(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        Item_SayDeflected(self, sub->driver);
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FlyFreeFor(&sub->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(sub->timers[1]);
    if (self->hitState == ITEMHIT_HIT) {
        self->HitOff();
        self->ReactToHitStopping();
        return;
    }
    if (self->CheckWallCollision() != 0) {
        self->StopAndReact(ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->groundY) == 0) {
        self->HitOffAndReact(ITEM_REACT_TIMEOUT);
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_HigeMissile_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    self->OrbitHitter(&sub->anchor, &sub->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: stops, follows the ground and fades. */
static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->groundY);
        self->velocity.y = 0.0f;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (self->FadeStep(0.1f)) {
        self->Finish();
        return;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy)) {
        self->position.y += gy - sub->groundY;
        sub->groundY = gy;
    }
    self->EaseScale(2.0f);
}

/* Bursts into smoke with SE_ITEM_BURST and is gone. */
static void Item_Explode(ItemObject *self, ItemWorkCommon *sub) {
    Item_SmokeBurst(3, self, -60.0f, 0.0f, SMOKE_LARGE, SMOKE_WHITE, sub, 0.7f, 0.7f, 0.7f);
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
    self->Finish();
}
