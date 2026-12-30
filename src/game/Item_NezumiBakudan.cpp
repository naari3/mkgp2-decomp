/* 0x80117494..0x80117E08: the mouse bomb (ITEM_NEZUMI_BAKUDAN,
 * it_w_03_nezumi.dat). */
#include "game/DegToRad.h"
#include "game/types/ItemObject.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/ItemTimer.h"
#include "game/types/OrbitItemWork.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"

#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/DrawEffectFreeInline.h"

/* The animations of the mouse's model that the item uses. */
enum NezumiAnim {
    NEZUMIANIM_HELD = 0,
    NEZUMIANIM_RUN = 3
};

void Item_NezumiBakudan_CircleOnGround(ItemObject *self, OrbitItemWork *work);

static void Item_NezumiBakudan_OrbitBack(ItemObject *self, OrbitItemWork *work);

/* Leaves a small explosion where the item is. */
static void SpawnSmallExplosion(ItemObject *self, OrbitItemWork *work) {
    self->LeaveItem(ITEM_SMALL_EXPLOSION, *work);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, OrbitItemWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.SetAnim(NEZUMIANIM_HELD);
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.5f, DEG_TO_RAD(120.0f), 1.0f);
        self->ThrowOrDiscard(&work->launch, 1.0f, 0.0f);
        break;
    }
}

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, OrbitItemWork *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        SpawnSmallExplosion(self, work);
        self->Finish();
        break;
    case ITEM_REACT_ITEM_HIT:
        SpawnSmallExplosion(self, work);
        self->Finish();
        break;
    case ITEM_REACT_PUSHED:
        Item_NezumiBakudan_OrbitBack(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        SpawnSmallExplosion(self, work);
        self->Finish();
        break;
    }
}

/* The mouse bomb's tick: in the hand, then dropped and circling on the
 * ground; a kart that runs into it sets off a small explosion there. */
void Item_Tick_NezumiBakudan(ItemObject *self) {
    OrbitItemWork *work = (OrbitItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        self->sprite.Init(ITEMMODEL_IT_W_03_NEZUMI);
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, work);
            break;
        case ITEM_STEP_LET_GO:
            Item_NezumiBakudan_CircleOnGround(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FinishAndClear(&work->fx);
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (work->fx) {
        Vec jointPos;
        JointByName_GetWorldPosition(&jointPos, &self->sprite, "item_spark_joint");
        work->fx->TipSparkPair_FollowItem(jointPos, self->scale, self->sprite.alpha);
        DrawEffect *fx = DrawEffect_SpawnDirect(Effect_TipSparkBurst_Update);
        Vec3_Copy(&fx->pos, &jointPos);
        Effect_TipSparkBurst_Update(fx);
    }
    Timers_Tick(work->timers);
}

static void PullToRadius(Vec *pos, Vec *centre, float distance, float radius) {
    float dx = pos->x - centre->x;
    float dz = pos->z - centre->z;
    dx = radius * (dx / distance);
    dz = radius * (dz / distance);
    pos->x = centre->x + dx;
    pos->z = centre->z + dz;
}

/* The mouse bomb let go: it slides on for 10 frames, then scurries around
 * in wavy circles, at most 100 from where it stopped and turning at walls,
 * until the item-hit registry drops it. A kart it touches is hit (or
 * blocked); a reflector shield turns it around. A two-child effect follows
 * it and goes with it. The hit call's last parameter is a bool, so the int
 * ternary argument is normalised (neg/or/srwi) at the call. */
void Item_NezumiBakudan_CircleOnGround(ItemObject *self, OrbitItemWork *work)
{
    int landed;
    Vec normal;
    Vec pos;
    float dist;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        self->sprite.SetAnim(NEZUMIANIM_RUN);
        work->fx = DrawEffect_SpawnDirect(Effect_TipSparkPair_Update);
        Timers_Start(work->timers, 900);
        work->timers[2] = 10;
        self->subStep++;
        self->AddHitEntry();
    case ITEM_DROPPED_SLIDE:
        if (work->timers[2] == 0) {
            work->yaw = 0.0f;
            work->wobble = 0.0f;
            work->anchor.x = self->position.x;
            work->anchor.z = self->position.z;
            self->subStep++;
        }
        break;
    case ITEM_DROPPED_SETTLED:
        Angle_TurnBy(work->yaw, 6.0f);
        Angle_TurnBy(work->wobble, 3.0f);
        self->rotation.y = DEG_TO_RAD(20.0f) * sinf(work->wobble) + work->yaw;
        self->velocity.x = 3.0f * sinf(self->rotation.y);
        self->velocity.z = 3.0f * cosf(self->rotation.y);
        dist = Vec3_HorizontalDistance(&self->position, &work->anchor);
        if (100.0f < dist) {
            PullToRadius(&self->position, &work->anchor, dist, 100.0f);
            Angle_TurnBy(work->yaw, 90.0f);
        }
        break;
    }
    self->velocity.y += -0.1f;
    self->EaseScale(3.0f);
    int hit = self->CheckCollision();
    switch (hit) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver, self->subStep == ITEM_DROPPED_SETTLED ? 1 : 0);
    case ITEMCOLL_BLOCKED:
        self->HitOrBlockedHere(work->driver, hit);
        self->StopAndReact(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        Angle_TurnBy(work->yaw, 180.0f);
        ItemTracker_SetTrackPhase(self, 0);
        work->timers[1] = 5;
        break;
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
    if (self->CheckWallCollision(&normal, &pos)) {
        Angle_TurnBy(work->yaw, 10.0f);
        self->position.x = pos.x;
        self->position.z = pos.z;
    }
    if (self->AdvanceFallingDrop(0.0f, &landed, 0) && landed != 0) {
        self->velocity.y = 0.0f;
    }
    if (self->RemoveHitEntry(work->timers[0])) {
        self->HitOffAndStop();
        DrawEffect_FinishAndClear(&work->fx);
        self->Dispose();
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_NezumiBakudan_OrbitBack(ItemObject *self, OrbitItemWork *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 3.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
