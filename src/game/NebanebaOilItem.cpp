/* The sticky oil (ITEM_NEBANEBA_OIL, it_c_07_neba_oil.dat). */

#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/ItemTimer.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemTracker.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/DrawEffect.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"

#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/Item.h"
#include "game/DrawEffectPool.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/DrawEffectScatter.h"
#include "game/ItemKartHoldInline.h"
#include "game/AngleTurnInline.h"

/* Defined below. */
static void NebanebaOilItem_SpawnHitSplash(Vec pos, KartDriver *driver);
static void NebanebaOilItem_SpawnDrops(Vec pos, ItemObject *self);
static void NebanebaOilItem_Whirl(ItemObject *self, ItemWorkCommon *work);
static void NebanebaOilItem_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_NebanebaOil_FallAndFade(ItemObject *self, ItemWorkCommon *work);
void Item_NebanebaOil_Active(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_NebanebaOil_FallAndFade(self, work);
        break;
    case ITEM_REACT_TETHER:
        NebanebaOilItem_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_NebanebaOil_FallAndFade(self, work);
        break;
    case ITEM_REACT_TORNADO:
        NebanebaOilItem_Whirl(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_NebanebaOil_FallAndFade(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_NebanebaOil_FallAndFade(self, work);
        break;
    }
}

/* The oil's states: held, thrown and flying (_Active), then its reaction: a
 * kart hit, an item hit, a fall or a time-out end in _HitResolve; caught by a
 * tornado, it whirls round it. */
void Item_Tick_NebanebaOil(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        self->sprite.Init(ITEMMODEL_IT_C_07_NEBA_OIL);
        self->sprite.SetMatrixSourceEnabled(1);
        work->matrixEnabled = 1;
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        Item_NebanebaOil_Active(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    if (work->matrixEnabled != 0) {
        float mtx[4][4];
        self->Place(mtx);
    }
    Timers_Tick(work->timers);
}

/* One frame of falling: `g` is added to the vertical speed. */
static void NebanebaOilItem_Fall(float *v, float g) {
    *v += g;
}

inline void ItemWorkCommon::DropChildren() {
    DrawEffect_FinishAndClear(&effect);
    ItemTracker_ReleaseLock(child);
    Item_FreeAndClear(&child);
}

/* The sub steps of a thrown oil blob (0 is ITEM_STEP_SETUP). */
enum NebanebaSubStep {
    NEBANEBA_FALL = 1,   /* spins down to the ground, where its pool appears */
    NEBANEBA_SETTLE = 2, /* rolls level with the ground */
    NEBANEBA_SLIDE = 3,  /* slides on until it stops */
    NEBANEBA_POOL = 4    /* at rest */
};

/* Where the oil touches the ground. */
static inline float RestingHeight(ItemObject *self, float groundY) {
    return 1.2f * self->scale + groundY;
}

static inline void KeepPoolBelow(ItemObject *self, ItemWorkCommon *work) {
    if (work->effect != 0) {
        Vec3_Copy(&work->effect->pos, &self->position);
    }
}

/* On landing the second object would become the wide pool that karts run into,
 * but nothing ever makes that object (docs/notes/original_bugs.md). */
static inline void SpreadPool(ItemWorkCommon *work) {
    if (work->child != 0) {
        work->child->common.SetAliased(work->aliased);
        work->child->kind = ITEM_NEBANEBA_OIL_HIT;
        work->child->sprite.modelIndex = ITEMMODEL_NONE_9B;
        work->child->common.active = 1;
        work->child->common.ownerSlot = work->ownerSlot;
        work->child->common.driver = work->driver;
        ItemTracker_AcquireLock(work->child);
        ItemTracker_SetTrackPhase(work->child, 1);
        work->child->scale = 25.0f;
    }
}

/* What the pool hit this frame. Never runs: nothing makes the pool's object
 * (docs/notes/original_bugs.md). */
static inline void CheckPool(ItemObject *self, ItemWorkCommon *work) {
    int hit = work->child->CheckCollision();
    switch (hit) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 1);
        /* fall through */
    case ITEMCOLL_BLOCKED:
        if (hit == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(self));
        }
        /* fall through */
    case ITEMCOLL_DEFLECTED:
        if (hit == ITEMCOLL_DEFLECTED) {
            RaceVoice_OnItemDeflected(work->driver, ItemTracker_GetTargetKart(self));
        }
        /* fall through */
    case ITEMCOLL_HELD:
        if (hit == ITEMCOLL_HELD) {
            RaceVoice_OnItemHeld(work->driver, ItemTracker_GetTargetKart(self));
        }
        /* fall through */
    case ITEMCOLL_NO_HIT:
        if (hit == ITEMCOLL_HIT) {
            work->child->DispatchHit(0, &self->position, 0);
        }
        ItemTracker_SetTrackPhase(work->child, 0);
        work->child->common.timers[0] = 5;
        break;
    }
    work->child->BackOnTrackAfter(work->child->common.timers[0]);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        work->matrixEnabled = 0;
        self->BeginFadeIn();
        self->subStep++;
        /* fall through */
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 1.2f, DEG_TO_RAD(-15.0f), 2.0f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            work->matrixEnabled = 1;
            Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        }
        break;
    }
}

/* In the hand until thrown or dropped; thrown, it falls to the ground (bouncing
 * off walls, SE_OIL_HIT), shows its pool there and lies until the hit registry
 * drops it. A kart that touches the blob is hit and ends it. */
void Item_NebanebaOil_Active(ItemObject *self, ItemWorkCommon *work) {
    int hit;
    ItemObject *child;
    float groundY;
    float pitch;
    float excess;
    Vec wallNormal;
    Vec sum;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
        /* fall through */
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            Timers_Start(work->timers, 900);
            work->timers[2] = 0;
            self->subStep++;
            self->AddHitEntry();
            /* fall through */
        case NEBANEBA_FALL:
            NebanebaOilItem_Fall(&self->velocity.y, -0.1f);
            Angle_TurnBy(self->rotation.x, 20.0f);
            self->HomingScanAndSteer(&self->rotation.y, 1);
            break;
        case NEBANEBA_SETTLE:
            break;
        }
        self->EaseScale(3.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind));
            /* fall through */
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(self));
            }
            /* fall through */
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(work->driver, ItemTracker_GetTargetKart(self));
            }
            if (self->subStep != NEBANEBA_POOL && hit == ITEMCOLL_DEFLECTED) {
                work->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                self->FlyFreeFor(&work->timers[2], 5);
                break;
            }
            self->StrikeAndEnd(hit, &work->target);
            self->PopUp(0.5f);
            SoundMgr_PlaySE_Positional(SE_OIL_HIT, self->position);
            NebanebaOilItem_SpawnHitSplash(self->position, work->target);
            work->DropChildren();
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&work->driver, &work->target);
            work->DropChildren();
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[2]);
        if (work->child != 0) {
            CheckPool(self, work);
        }
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            DrawEffect_FinishAndClear(&work->effect);
            ItemTracker_ReleaseLock(work->child);
            work->child->FreeToPool();
            work->child = 0;
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                SoundMgr_PlaySE_Positional(SE_OIL_HIT, self->position);
                NebanebaOilItem_SpawnDrops(self->position, 0);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            NebanebaOilItem_SpawnDrops(self->position, self->hitBy);
            self->React(ITEM_REACT_TORNADO);
            return;
        }
        if (self->subStep != NEBANEBA_POOL && self->CheckWallCollision(&wallNormal) != 0) {
            Item_BounceOffWall(0.2f, 0.0f, self, wallNormal, SE_OIL_HIT, HITFX_MEDIUM);
            self->FaceVelocity();
        }
        Vec3_Add_DestFirst(&sum, &self->position, &self->velocity);
        if (ItemObject_GetGroundTypeAt(sum, &groundY) != 0) {
            switch (self->subStep) {
            case NEBANEBA_FALL:
                if (sum.y < RestingHeight(self, groundY)) {
                    SoundMgr_PlaySE_Positional(SE_OIL_HIT, self->position);
                    self->position.y = RestingHeight(self, groundY);
                    Vec3_ScaleXZ(&self->velocity, &self->velocity, 0.5f);
                    self->velocity.y = 0.0f;
                    work->effect = DrawEffect_SpawnDirect(Effect_OilPool_Update);
                    KeepPoolBelow(self, work);
                    SpreadPool(work);
                    self->subStep = NEBANEBA_SETTLE;
                }
                break;
            case NEBANEBA_SETTLE:
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_MEDIUM);
                    work->timers[1] = 3;
                }
                self->position.y = RestingHeight(self, groundY);
                KeepPoolBelow(self, work);
                pitch = Angle_Wrap(
                    DEG_TO_RAD(90.0f) +
                    Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 2.0f, 1.2f * self->scale));
                self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, pitch, DEG_TO_RAD(20.0f));
                if (Math_FAbs(Angle_Wrap(self->rotation.x - pitch)) < DEG_TO_RAD(1.0f)) {
                    self->subStep = NEBANEBA_SLIDE;
                }
                break;
            case NEBANEBA_SLIDE:
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_MEDIUM);
                    work->timers[1] = 3;
                }
                self->position.y = RestingHeight(self, groundY);
                self->rotation.x = Angle_Wrap(
                    DEG_TO_RAD(90.0f) +
                    Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 2.0f, 1.2f * self->scale));
                KeepPoolBelow(self, work);
                excess = Vec3_Magnitude(&self->velocity) - 0.3f;
                if (0.0f < excess) {
                    Vec3_SetLength(&self->velocity, &self->velocity, excess);
                } else {
                    self->Stop();
                    self->subStep = NEBANEBA_POOL;
                }
                break;
            }
        } else {
            self->HitOff();
            work->DropChildren();
            self->React(ITEM_REACT_FELL);
            return;
        }
        if (self->RemoveHitEntry(work->timers[0]) != 0) {
            self->HitOff();
            DrawEffect_FreeIfAny(&work->effect);
            ItemTracker_ReleaseLock(work->child);
            Item_FreeAndClear(&work->child);
            self->Dispose();
            return;
        }
        child = work->child;
        if (child != 0) {
            Timer_Tick(&child->common.timers[0]);
            Vec3_Copy(&work->child->position, &self->position);
            work->child->position.y -= 1.2f * self->scale;
        }
        break;
    }
}

/* The end: stops, falls (not on a time-out) and fades. */
void Item_NebanebaOil_FallAndFade(ItemObject *self, ItemWorkCommon *work) {
    Vec kartTrans;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->SetFadeDelay(&work->timers[0]);
        if (work->target != 0) {
            self->HoldToKart(work, &kartTrans);
        }
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->EaseScale(3.0f);
    switch (self->mode) {
    case ITEM_REACT_TIMEOUT:
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 5.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 5.0f);
        break;
    case ITEM_REACT_HIT_KART:
        Angle_TurnBackBy(self->rotation.x, 5.0f);
        break;
    }
    if (work->target == 0) {
        float groundY;
        if (self->mode != ITEM_REACT_TIMEOUT) {
            NebanebaOilItem_Fall(&self->velocity.y, -0.1f);
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY) != 0) {
            self->RideGround(groundY, work->groundY);
        }
    } else {
        Vec anchorTrans;
        NebanebaOilItem_Fall(&work->vel.y, -0.1f);
        self->MoveWithKart(work, &anchorTrans);
    }
    self->HideInFirstPerson(work->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void NebanebaOilItem_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->t, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void NebanebaOilItem_Whirl(ItemObject *self, ItemWorkCommon *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 3.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* The oil drop burst of NebanebaOilItem_SpawnHitSplash (below), held on
 * `item` when there is one; only a burst without an item flies apart. */
static void NebanebaOilItem_SpawnDrops(Vec pos, ItemObject *self) {
    for (int i = 0; i < 8; i++) {
        DrawEffect *fx = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->pos, &pos);
            if (self == 0) {
                Vec3_Set(&fx->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
                fx->Scatter(-90.0f, -30.0f);
            }
            fx->variant = HITSPLASH_OIL;
            fx->work.driver = 0;
            fx->work.item = self;
        }
    }
}

/* Eight oil drops (Effect_HitSplash_Update variant 0) thrown up from pos,
 * belonging to driver. */
static void NebanebaOilItem_SpawnHitSplash(Vec pos, KartDriver *driver) {
    for (int i = 0; i < 8; i++) {
        DrawEffect *fx = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->pos, &pos);
            Vec3_Set(&fx->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
            fx->Scatter(-90.0f, -30.0f);
            fx->variant = HITSPLASH_OIL;
            fx->work.driver = driver;
            fx->work.item = 0;
        }
    }
}
