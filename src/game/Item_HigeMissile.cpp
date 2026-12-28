/* 0x80113114..0x80113F30: the moustache missile (ITEM_HIGE_MISSILE,
 * it_u_01_hige.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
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
 * smoke and flies with a fire trail, steering by Item_HomingScanAndSteer
 * (Item_HigeMissile_Homing), for 300 frames at the height it started at
 * over the ground. A kart, an item or a wall makes it burst in smoke
 * (Item_Explode); pushed it circles the pusher; when its time is up, or
 * Item_AdvanceProjectileSimple gives up, it sinks and fades (Item_TickFall). */
struct Mtx34 { float m[3][4]; };

struct DrawEffect;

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
    Mtx34 m34;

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
        Mtx_TransposeFromMtx44(m34.m, m);
        Effect_KillerFire_FollowItem(sub->fx, m34.m);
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
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
    Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit != 0) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        Item_Explode(self, sub);
    }
}

/* Waits for the driver: fired (launch 1, with a puff of smoke) it starts
 * homing, dropped (launch 2) it is gone. */
void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *sub) {
    int i;
    DrawEffect *e;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        sub->child = ItemObject_AllocItemSetEffect();
        Item_BeginFadeIn(self);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_RenderFlyingFromKart(self, sub->child, 1, 1.0f, 2.6179934f, 1.5f);
    Item_HideInFirstPerson(self, sub->driver);
    switch (sub->launch) {
    case 1:
        self->sprite.animated = 1;
        sub->launch = 0;
        Item_FreeAndClear(&sub->child);
        for (i = 0; i < 6; i++) {
            e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (e) {
                Vec3_Copy(&e->pos, &self->position);
                Vec3_Set(&e->vel, 0.0f, 0.0f, 1.0f);
                Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                e->work.flags[1] = 1;
                e->work.driver = sub->driver;
                Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
            }
        }
        Item_DetachAndLaunch(self, 5.0f, 0.0f, &sub->anchor);
        Item_NextStep(self);
        break;
    case 2:
        sub->launch = 0;
        Item_FreeAndClear(&sub->child);
        self->sprite.alpha = 0.0f;
        Item_SetState(self, ITEM_STATE_DONE);
        break;
    default:
        Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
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
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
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
    if (Item_CheckWallCollision(self, 0, 0) != 0) {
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
        self->position.y = self->position.y + (gy - sub->u14.groundY);
        sub->u14.groundY = gy;
    }
    Item_EaseScale(self, 2.0f);
}

/* Bursts into smoke with sound 0x87 and is gone. */
static void Item_Explode(ItemObject *self, ItemWorkCommon *sub) {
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
            e->work.driver = sub->target;
            Vec3_Set(&e->work.offset, 0.7f, 0.7f, 0.7f);
            e->work.flags[3] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    Item_Finish(self);
}
