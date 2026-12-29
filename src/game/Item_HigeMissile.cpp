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
#include "game/types/MtxTypes.h"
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
        Item_StartActiveWithPriority(self, 3);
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
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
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
        if (sub->u00.directHit != 0) {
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
        Item_BeginFadeIn(self);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->HoldOnItemSetHand(sub->child, 1, 1.0f, DEG_TO_RAD(150.0f), 1.5f);
    Item_HideInFirstPerson(self, sub->driver);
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
                Vec2_RotateX(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                Vec2_RotateY(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                e->work.smoke.size = SMOKE_SMALL;
                e->work.driver = sub->driver;
                Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
            }
        }
        Item_DetachAndLaunch(self, 5.0f, 0.0f, &sub->anchor);
        Item_NextStep(self);
        break;
    case ITEM_LAUNCH_DISCARD:
        sub->launch = 0;
        Item_FreeAndClear(&sub->child);
        self->sprite.alpha = 0.0f;
        Item_SetState(self, ITEM_STATE_DONE);
        break;
    default:
        Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
        break;
    }
}

/* Flies at its target for 300 frames with its flame (Effect_KillerFire_Init)
 * and turns into the reaction its collision gives. */
void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *sub) {
    int collision;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        sub->fx = DrawEffect_SpawnDirect(Effect_KillerFire_Init);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_AccelForClass(self, 17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    self->HomingScanAndSteer(&self->rotation.y, 0);
    self->EaseScale(2.0f);
    collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
    case ITEMCOLL_BLOCKED:
        if (collision == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        Item_HitOffKeepTarget(self, &sub->target);
        Item_NoteDirectHit(&sub->u00.directHit, collision);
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
    if (self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_Stop(self);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(0, 0) != 0) {
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_HigeMissile_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: stops, follows the ground and fades. */
static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        self->velocity.y = 0.0f;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_FadeStep(self, 0.1f)) {
        Item_Finish(self);
        return;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y += (gy - sub->u14.groundY);
        sub->u14.groundY = gy;
    }
    self->EaseScale(2.0f);
}

/* Bursts into smoke with SE_ITEM_BURST and is gone. */
static void Item_Explode(ItemObject *self, ItemWorkCommon *sub) {
    for (int i = 0; i < 3; i++) {
        DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-60.0f, 0.0f)));
            Vec2_RotateY(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
            e->work.smoke.grows = 1;
            e->work.smoke.size = SMOKE_LARGE;
            e->work.smoke.kind = SMOKE_WHITE;
            e->work.driver = sub->target;
            Vec3_Set(&e->work.offset, 0.7f, 0.7f, 0.7f);
            e->work.smoke.shade = SMOKE_FULL;
        }
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position, 0);
    Item_Finish(self);
}
