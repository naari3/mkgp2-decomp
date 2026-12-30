/* ITEM_KILLER_2_HIT: the shot ITEM_KILLER_2 (Item_Tick_Hou2) turns into
 * when fired (g_itemAliasTable). Item_Killer2Shot_Fly is its homing flight
 * step: lock on, fly at 30 (40 above 50 cc), report the hit. */
#include "game/DegToRad.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectItemFx.h"
#include "game/types/SpriteSlot.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* Defined below. */
static void Item_Killer2Shot_TetherToKart(ItemObject *self, ItemWorkCommon *work);
static void Item_Killer2Shot_Fade(ItemObject *self, ItemWorkCommon *work);
void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *work);
static void Item_Killer2Shot_Shatter(ItemObject *self, ItemWorkCommon *work);
static void Item_Killer2Shot_Rebound(ItemObject *self, ItemWorkCommon *work);

/* The shot's states: flies; it rebounds off the kart it hits, shatters on
 * an item or a wall, and fades when it leaves the course. Its fire trail
 * follows item_center_joint. */
void Item_Tick_Killer2Shot(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    float m[3][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_KILLER_2_HIT;
        self->sprite.Init(ITEMMODEL_IT_N_03_KILLER);
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->StartActiveWithPriority(ITEMPRI_HEAVY);
    case ITEM_STATE_ACTIVE:
        Item_Killer2Shot_Fly(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Killer2Shot_Rebound(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_Killer2Shot_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Killer2Shot_Shatter(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_Killer2Shot_Shatter(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_Killer2Shot_Fade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FreeAndClear(&work->fx);
        self->FreeToPool();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    JointByName_GetMatrix(m, &self->sprite, "item_center_joint");
    work->fx->KillerFire_FollowItem(m);
    Timers_Tick(work->timers);
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it if it struck directly and shatters. */
static void Item_Killer2Shot_Rebound(ItemObject *self, ItemWorkCommon *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        self->HitIfDirect(work);
        Item_Killer2Shot_Shatter(self, work);
    } else {
        Vec kartPos;
        Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
        work->target->GetRootPosition(&kartPos);
        Vec3_Add_DestFirst(&self->position, &kartPos, &work->vel);
    }
}

static void Item_Killer2Shot_Shatter(ItemObject *self, ItemWorkCommon *work) {
    self->LeaveItem(ITEM_SMALL_EXPLOSION, *work);
    self->Finish();
}

/* Locks on, flies at 30 (40 above 50 cc) close over the ground with its
 * fire trail (Effect_KillerFire_Init), and turns into the reaction its
 * collision gives; it can be hit by items after 3 frames. */
void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *work) {
    float speed;
    float mag;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginTracking();
        self->hitState = ITEMHIT_OFF;
        self->sprite.castShadow = 1;
        self->SpawnGroundExplosionAndFX();
        speed = (g_ccClass == CCCLASS_50) ? 30.0f : 40.0f;
        mag = 1.0f / Vec3_Magnitude(&self->velocity);
        Vec3_Scale(mag * speed, &self->velocity, &self->velocity);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 1.5f;
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        work->timers[0] = 0;
        work->timers[1] = 3;
        work->fx = DrawEffect_SpawnDirect(Effect_KillerFire_Init);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->rotation.x = Vec3_ToPitch(&self->velocity);
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
    case ITEMCOLL_BLOCKED:
        self->SayIfBlocked(work, collision);
    case ITEMCOLL_HELD:
        if (collision == ITEMCOLL_HELD) {
            self->SayHeld(work->driver);
        }
        self->EndHit(&work->target, &work->directHit, collision);
        if (collision != ITEMCOLL_HELD) {
            self->React(ITEM_REACT_HIT_KART);
            return;
        }
        self->React(ITEM_REACT_TETHER);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FlyFreeFor(&work->timers[0], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[0]);
    if (work->timers[1] == 0 && self->hitState == ITEMHIT_OFF) {
        self->hitState = ITEMHIT_ACTIVE;
    }
    if (self->hitState == ITEMHIT_HIT) {
        self->StopAndReact(ITEM_REACT_ITEM_HIT);
        return;
    }
    if (self->CheckWallCollision() != 0) {
        self->StopAndReact(ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOffAndReact(ITEM_REACT_FELL);
    }
}

/* Off the course: fades after 10 frames. */
static void Item_Killer2Shot_Fade(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        self->FadeOut(0.05f);
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_Killer2Shot_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}
