/* The thrown shells (ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA). */
#include "game/ItemLaunchInline.h"
#include "game/ItemPlaceInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/DrawEffect.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/GreenShellWork.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/clGame.h"
#include "game/Item.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectFollowFx.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/RandAngleInline.h"

/* Defined below. */
extern void Item_GreenShell_HeldThrown(ItemObject *self, GreenShellWork *work);

static void GreenShell_Break(ItemObject *self, GreenShellWork *work);
static void GreenShell_Whirl(ItemObject *self, GreenShellWork *work);
static void GreenShell_TetherToKart(ItemObject *self, GreenShellWork *work);
static void GreenShell_Rebound(ItemObject *self, GreenShellWork *work);
static void GreenShell_FadeOnGround(ItemObject *self, GreenShellWork *work);

/* Picks the green, black or gold shell's model; the gold one gets sparks. */
static inline void Spawn(ItemObject *self, GreenShellWork *work) {
    switch (self->kind) {
    case ITEM_MIDORI_KOURA:
        self->sprite.Init(ITEMMODEL_IT_A_00_GREEN_SHELL);
        break;
    case ITEM_BLACK_KOURA:
        self->sprite.Init(ITEMMODEL_IT_A_03_BLACK_SHELL);
        break;
    case ITEM_GOLD_KOURA:
        self->sprite.Init(ITEMMODEL_IT_A_05_GOLD_SHELL);
        break;
    }
    self->hitPriority = ITEMPRI_MEDIUM;
    self->hitState = ITEMHIT_OFF;
    if (self->kind == ITEM_GOLD_KOURA) {
        work->spark = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
    }
    self->SetState(ITEM_STATE_ACTIVE);
}

/* Per-frame tick of the thrown shells (ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA,
 * ITEM_GOLD_KOURA). While ITEM_STATE_ACTIVE it is held or flying;
 * ITEM_STATE_REACT goes by how the shell stopped flying: hit rebound, tether
 * back to the kart, shatter, whirl round a tornado, or a fade on the ground.
 * ITEM_GOLD_KOURA also drives a spark spray, and the shell's trail effect
 * follows it. */
void Item_Tick_Shell(ItemObject *self) {
    GreenShellWork *work = (GreenShellWork *)(self->work);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Spawn(self, work);
    case ITEM_STATE_ACTIVE:
        Item_GreenShell_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            GreenShell_Rebound(self, work);
            break;
        case ITEM_REACT_TETHER:
            GreenShell_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            GreenShell_Break(self, work);
            break;
        case ITEM_REACT_TORNADO:
            GreenShell_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            GreenShell_Break(self, work);
            break;
        case ITEM_REACT_FELL:
            GreenShell_FadeOnGround(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            GreenShell_FadeOnGround(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (work->trail != 0) {
            work->trail->finished = 1;
        }
        if (work->spark != 0) {
            work->spark->finished = 1;
        }
        work->trail = 0;
        work->spark = 0;
        self->Dispose();
        return;
    }
    self->Move();
    if (work->trail != 0) {
        Vec3_Copy(&work->trail->pos, &self->position);
        work->trail->scale = 0.7f * self->scale;
        work->trail->slot.alpha = self->sprite.alpha;
        work->trail->slot.SetVisible(self->sprite.animated);
    }
    if (work->spark != 0) {
        if (self->sprite.animated) {
            work->spark->SparkSpray_PlaceChildren(self->position, 3.0f * self->scale, self->sprite.alpha);
        } else {
            work->spark->SparkSpray_PlaceChildren(self->position, 3.0f * self->scale, 0.0f);
        }
    }
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

inline void GreenShellWork::StopRollSE() {
    SoundMgr_EndSE(SE_GREEN_SHELL_ROLL, seCh);
}

static void GreenShell_Spin(ItemObject *self, GreenShellWork *work) {
    Angle_Turn(self->rotation.y, work->spin);
    Angle_TurnBy(work->phase, 30.0f);
    self->rotation.x = DEG_TO_RAD(45.0f) * sinf(work->phase);
    self->EaseScale(1.75f);
}

/* Each kind of shell has a trail of its own colour. */
static inline void ColourTrail(ItemObject *self, GreenShellWork *work) {
    if (work->trail != 0) {
        switch (self->kind) {
        case ITEM_MIDORI_KOURA:
            work->trail->variant = GLOWTRAIL_BLUR;
            break;
        case ITEM_BLACK_KOURA:
            work->trail->variant = GLOWTRAIL_AURA;
            break;
        case ITEM_GOLD_KOURA:
            work->trail->variant = GLOWTRAIL_BLUR;
            break;
        }
        switch (self->kind) {
        case ITEM_MIDORI_KOURA:
            Vec3_Set(&work->trail->slot.color, 0.0f, 1.0f, 0.0f);
            break;
        case ITEM_BLACK_KOURA:
            Vec3_Set(&work->trail->slot.color, 0.2f, 0.0f, 1.0f);
            break;
        case ITEM_GOLD_KOURA:
            Vec3_Set(&work->trail->slot.color, 1.0f, 1.0f, 0.0f);
            break;
        }
    }
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, GreenShellWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        work->setEffect = ItemObject_AllocItemSetEffect();
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnItemSetHand(work->setEffect, ITEMHOLD_FADE_IN, 0.8f, DEG_TO_RAD(30.0f), 1.0f);
        self->HideInFirstPerson(work->driver);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->LetGo(&work->launch);
            Item_FreeAndClear(&work->setEffect);
            work->driver->GetJointTranslation(KARTJOINT_HAND, &self->position);
            self->Launch(5.0f, 0.0f, work->launchPos);
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            Item_FreeAndClear(&work->setEffect);
            self->Finish();
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->launchPos);
            break;
        }
        break;
    }
}

/* The thrown shells (ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA)
 * held and flying. ITEM_STEP_HELD keeps the shell in the kart's hand until
 * it is thrown; ITEM_STEP_THROWN rolls it along the ground with a spin,
 * bouncing off walls a few times, until a kart hit, a wall stop, a fall or
 * a timeout. */
void Item_GreenShell_HeldThrown(ItemObject *self, GreenShellWork *work) {
    Vec normal;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->variant != ITEMORIGIN_HAND) {
            Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y,
                                           g_ccClass == CCCLASS_50 ? 17.0f : 22.0f, 0.0f);
            KartDriver_TransformWorldToLocalY0(&self->position, self->position, work->driver);
            self->scale = 1.75f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 1;
            self->SetStep(ITEM_STEP_THROWN);
            break;
        }
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            if (self->kind != ITEM_BLACK_KOURA) {
                work->bounces = 8;
            } else {
                work->bounces = 1;
            }
            work->spin = DEG_TO_RAD(5.0f);
            work->phase = 0.0f;
            Timers_Start(work->timers, 300);
            work->trail = DrawEffect_SpawnDirect(Effect_GlowTrail_Update);
            ColourTrail(self, work);
            work->seCh = -1;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->RunOn();
        Float_StepUp(&work->spin, DEG_TO_RAD(2.0f), DEG_TO_RAD(60.0f));
        GreenShell_Spin(self, work);
        int hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
            self->EndHit(&work->target, &work->bounces, hit);
            work->StopRollSE();
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[1] = 5;
            break;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&work->driver, &work->target);
            work->StopRollSE();
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.1f);
                work->StopRollSE();
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            work->StopRollSE();
            self->React(ITEM_REACT_TORNADO);
            return;
        }
        if (self->CheckWallCollision(&normal)) {
            Item_UseBounce(work->bounces);
            if (work->bounces != 0) {
                Item_BounceOffWall(0.8f, 0.0f, self, normal, SE_ITEM_HIT, HITFX_MEDIUM);
            } else {
                self->HitOff();
                Item_BounceOffWall(0.8f, 0.0f, self, normal, 0, HITFX_NONE);
                work->StopRollSE();
                self->React(ITEM_REACT_WALL);
                return;
            }
        }
        if (!self->AdvanceProjectileGravity(&work->groundY, 7.0f, 1.0f, -0.2f)) {
            self->StopRolling(work, ITEM_REACT_FELL);
            return;
        }
        if (work->timers[0] == 0) {
            self->StopRolling(work, ITEM_REACT_TIMEOUT);
            return;
        }
        SoundMgr_LoopSE(SE_GREEN_SHELL_ROLL, self->position, work->seCh);
        break;
    }
}

/* Spins on the ground (falling unless it timed out) and fades out once its
 * fade delay is up. */
static void GreenShell_FadeOnGround(ItemObject *self, GreenShellWork *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->FallUnlessTimeout(-0.2f);
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->groundY);
    }
    GreenShell_Spin(self, work);
}

/* Ends the shell: the green and gold ones burst into 15 shards, the black
 * one sets off a bomb explosion (owned by its thrower; keepAliasKind passes its
 * alias kind on). */
static void GreenShell_Shatter(ItemObject *self, GreenShellWork *work, int keepAliasKind) {
    ItemObject *blast;
    Vec scatter;
    Vec carried;

    switch (self->kind) {
    case ITEM_MIDORI_KOURA:
    case ITEM_GOLD_KOURA:
        for (int i = 0; i < 15; i++) {
            DrawEffect *shard = DrawEffect_SpawnDirect(Effect_ShellShard_Update);
            if (shard != 0) {
                shard->variant = self->kind;
                Vec3_Copy(&shard->pos, &self->position);
                Vec3_Set(&scatter, 0.0f, 0.0f, Rand_RangeFloatMax(7.0f));
                Vec2_RotateX(&scatter, &scatter, Rand_Angle(-90.0f, -30.0f));
                Vec2_RotateY(&scatter, &scatter, Rand_Angle(-180.0f, 180.0f));
                Vec3_Scale(0.2f, &carried, &self->velocity);
                Vec3_Lerp(&shard->vel, scatter, carried, 0.5f);
                shard->scale = 0.4f * self->scale;
                shard->work.driver = work->target;
            }
        }
        break;
    case ITEM_BLACK_KOURA:
        blast = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION);
        if (blast != 0) {
            blast->common.SetAliased(work->aliased);
            if (keepAliasKind) {
                blast->common.aliasKind = work->aliasKind;
            }
            Vec3_Copy(&blast->position, &self->position);
            blast->common.SetUserFrom(*work);
        }
        break;
    }
    self->Finish();
}

/* Bounces off the kart it struck; when the rebound ends the hit lands
 * (`bounces` is 1 now when it struck the kart, 0 when the kart blocked it)
 * and the shell shatters. */
static void GreenShell_Rebound(ItemObject *self, GreenShellWork *work) {
    Vec root;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->rebound, &work->launchPos, &work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (work->bounces != 0) {
            self->DispatchHit(0, &self->position, work->target);
        }
        GreenShell_Shatter(self, work, 1);
        return;
    }
    Vec3_AddNormalizedXZ(self, &work->rebound, work->launchPos);
    Item_StayBesideKart(self, work->target, work->rebound, root);
    GreenShell_Spin(self, work);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void GreenShell_TetherToKart(ItemObject *self, GreenShellWork *work) {
    self->ReturnToOwner(&work->groundY, &work->spin, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void GreenShell_Whirl(ItemObject *self, GreenShellWork *work) {
    self->WhirlReaction(&work->launchPos, &work->timers[0], 1.75f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

static void GreenShell_Break(ItemObject *self, GreenShellWork *work) {
    GreenShell_Shatter(self, work, 0);
}
