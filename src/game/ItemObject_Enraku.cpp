/* 0x800F091C..0x800F17F4: the smoke screen item (ITEM_ENRAKU,
 * it_b_04_enmaku.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/EnrakuWork.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

struct SpriteSlot;
struct KartDriver;
struct Vec;

static const Vec sHeldOffset = { 0.0f, 1.0f, 0.0f };
static const Vec sHeldRotation = { 0.0f, 0.0f, -1.570796f };

/* Defined below. */
static void Enraku_OrbitBack(ItemObject *self, EnrakuWork *w);
static void Enraku_TetherToKart(ItemObject *self, EnrakuWork *w);
static void Enraku_SpawnAndFade(ItemObject *self, EnrakuWork *w);
static void Enraku_Fall(ItemObject *self, EnrakuWork *w);
void Item_Enraku_State1_Held(ItemObject *self, EnrakuWork *w);

inline void EnrakuWork::KillSmoke() {
    if (eff != 0) {
        eff->finished = 1;
    }
    eff = 0;
}

/* Item_Tick_Enraku (0x800F0EE0): per-frame tick of the
 * Enraku item. State 1 is held/flying, state 2 dispatches on how it left
 * the flying state: most endings spawn its hit form (ITEM_ENRAKU_HIT) and fade
 * out, others tether it back to the kart or orbit the hit kart. Its smoke
 * cloud effect follows the item's "enraku_smoke" joint. */
void Item_Tick_Enraku(ItemObject *self) {
    EnrakuWork *w = (EnrakuWork *)(self->work);
    Vec jp;
    Vec d;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_B_04_ENMAKU);
        self->sprite.flags = 4;
        Item_StartActiveWithPriority(self, 2);
    case ITEM_STATE_ACTIVE:
        Item_Enraku_State1_Held(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Enraku_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_TETHER:
            Enraku_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Enraku_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Enraku_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Enraku_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_LANDED:
            Enraku_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_FELL:
            Enraku_Fall(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Enraku_SpawnAndFade(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        w->KillSmoke();
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (w->eff != 0) {
        JointByName_GetWorldPosition(&jp, &self->sprite, "enmaku_effect_joint");
        Vec3_Subtract_DestFirst(&d, &jp, &self->position);
        Vec3_Scale(1.0f / Vec3_Magnitude(&d), &d, &d);
        if (self->sprite.animated) {
            Effect_SmokeCloud_DriveSubslots(w->eff, jp, d, self->sprite.alpha);
        } else {
            Effect_SmokeCloud_DriveSubslots(w->eff, jp, d, 0.0f);
        }
    }
    ItemObject_TickTimers(w->timers);
}

/* Item_Enraku_State1_Held: held and flying states of the Enraku item. Sub-state 1
 * holds it on the kart's hand joint (KARTJOINT_HAND) with a smoke cloud until it is thrown,
 * sub-state 2 flies it forward with homing and a spin, and leaves the flying
 * state on a kart hit, a wall, a landing or a timeout. */
void Item_Enraku_State1_Held(ItemObject *self, EnrakuWork *w) {
    int hit;
    int landed;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            w->eff = DrawEffect_SpawnDirect(Effect_SmokeCloud_Update);
            if (w->eff != 0) {
                Vec3_Copy(&w->eff->pos, &self->position);
            }
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_HoldInHandEuler(self, sHeldOffset, sHeldRotation, 1, 1.2f);
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(self, &w->launch, 1.0f, 0.0f, 0);
                break;
            case ITEM_LAUNCH_DISCARD:
                w->launch = 0;
                self->sprite.animated = 0;
                w->KillSmoke();
                Item_SetState(self, ITEM_STATE_DONE);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            w->timers[0] = 10;
            w->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        self->rotation.x = Angle_Wrap(0.34906578f + self->rotation.x);
        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            Item_HitOffAndReact(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            w->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &w->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0)) {
            Item_HitOffAndStop(self);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed != 0) {
                Item_HitOffAndStop(self);
                Item_React(self, ITEM_REACT_LANDED);
                return;
            }
        } else {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (w->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Drops its smoke, falls tumbling, and fades out after 10 frames. */
static void Enraku_Fall(ItemObject *self, EnrakuWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        w->timers[0] = 10;
        w->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->velocity.y += -0.1f;
    self->rotation.x = Angle_Wrap(0.34906578f + self->rotation.x);
    Item_EaseScale(self, 2.0f);
    if (w->timers[0] == 0) {
        Item_FadeOut(self, 0.05f);
    }
}

/* Leaves the swarm cloud (ITEM_ENRAKU_HIT) in its place, drops its smoke,
 * slows and fades out. */
static void Enraku_SpawnAndFade(ItemObject *self, EnrakuWork *w) {
    ItemObject *o;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        o = ItemObject_SpawnWithAlias(ITEM_ENRAKU_HIT, 0xFF);
        if (o != 0) {
            o->common.aliased = w->aliased;
            o->common.aliasKind = w->aliasKind;
            Vec3_Copy(&o->position, &self->position);
            Vec3_Copy(&o->velocity, &self->velocity);
            o->common.owner = w->owner;
            o->common.driver = w->driver;
        }
        w->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
    Item_FadeOut(self, 0.1f);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's teresa joint (KARTJOINT_TERESA), and the target gets the item. */
static void Enraku_TetherToKart(ItemObject *self, EnrakuWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        w->tether = 0.0f;
        w->tetherScale = self->scale;
        w->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->tether)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Enraku_OrbitBack(ItemObject *self, EnrakuWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
        w->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}
