/* The rolling mushrooms. ITEM_DOKU_KINOKO (it_q_01_poison_kinoko.dat) and
 * ITEM_GENKAKU_KINOKO (it_q_05_magic_kinoko.dat) are held over the kart's
 * item-set effect, then thrown ahead (speed 10) and roll for 300 frames, the
 * genkaku one homing and slower. ITEM_KINOKO_HOU_2_HIT
 * (it_f_00_dash_kinoko.dat, the dash mushroom cannon's shot) starts already
 * rolling, homing and slowing as it nears its kart. A kart hit rides along with
 * the kart and hits it (Item_DokuKinoko_ReboundOrCarry); an item, a wall, a
 * fall or the end of its time make it fall and fade; caught by a tornado, it
 * whirls round it. */

#include "game/ItemLaunchInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemMotionInline.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/Item.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* Defined below. */
static void DokuKinokoItem_Whirl(ItemObject *self, ItemWorkCommon *work);
static void DokuKinokoItem_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_DokuKinoko_ReboundOrCarry(ItemObject *self, ItemWorkCommon *work);
void Item_DokuKinoko_FallAndFade(ItemObject *self, ItemWorkCommon *work);
void Item_DokuKinoko_Active(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_DokuKinoko_ReboundOrCarry(self, work);
        break;
    case ITEM_REACT_TETHER:
        DokuKinokoItem_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_DokuKinoko_FallAndFade(self, work);
        break;
    case ITEM_REACT_TORNADO:
        DokuKinokoItem_Whirl(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_DokuKinoko_FallAndFade(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_DokuKinoko_FallAndFade(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_DokuKinoko_FallAndFade(self, work);
        break;
    }
}

/* The mushroom's states, by the reaction its roll ends in. */
void Item_Tick_DokuKinoko(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_DOKU_KINOKO:
            self->sprite.Init(ITEMMODEL_IT_Q_01_POISON_KINOKO);
            break;
        case ITEM_GENKAKU_KINOKO:
            self->sprite.Init(ITEMMODEL_IT_Q_05_MAGIC_KINOKO);
            break;
        case ITEM_KINOKO_HOU_2_HIT:
            self->sprite.Init(ITEMMODEL_IT_F_00_DASH_KINOKO);
            break;
        }
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        Item_DokuKinoko_Active(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        if (self->kind != ITEM_KINOKO_HOU_2_HIT) {
            self->DecrementCategoryBudget();
        }
        self->FreeToPool();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* Held, then thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD); rolls for 300 frames, until a kart, an item,
 * a wall (SE_ITEM_HIT) or a fall ends it. The cannon's shot runs at 30 (50cc)
 * or 40, and no farther than its target in one frame. */
void Item_DokuKinoko_Active(ItemObject *self, ItemWorkCommon *work) {
    float inverseSpeed;
    float speedRatio;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->kind == ITEM_KINOKO_HOU_2_HIT) {
            self->SpawnGroundExplosionAndFX();
            self->scale = 2.0f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 0;
            self->SetStep(ITEM_STEP_THROWN);
            return;
        }
        self->NextStep();
        /* fallthrough */
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            work->child = ItemObject_AllocItemSetEffect();
            self->BeginFadeIn();
            self->subStep++;
            /* fallthrough */
        case ITEM_STEP_RUN:
            self->HoldOnItemSetHand(work->child, ITEMHOLD_FADE_IN, 0.5f, DEG_TO_RAD(165.0f), 1.0f);
            self->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->LetGo(&work->launch);
                Item_FreeAndClear(&work->child);
                self->Launch(10.0f, 0.0f, work->anchor);
                return;
            case ITEM_LAUNCH_DISCARD:
                work->launch = 0;
                Item_FreeAndClear(&work->child);
                self->Finish();
                return;
            }
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    case ITEM_STEP_THROWN: {
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            self->subStep = ITEM_STEP_RUN;
            /* fallthrough */
        case ITEM_STEP_RUN:
            break;
        }
        Angle_TurnBy(self->rotation.x, 20.0f);
        switch (self->kind) {
        case ITEM_DOKU_KINOKO:
            self->RunOn();
            break;
        case ITEM_GENKAKU_KINOKO:
            self->HomingScanAndSteer(&self->rotation.y, 1);
            self->AccelForClass(12.0f, 17.0f);
            break;
        case ITEM_KINOKO_HOU_2_HIT:
            self->HomingScanAndSteer(&self->rotation.y, 1);
            inverseSpeed = 1.0f / Vec3_HorizontalMagnitude(&self->velocity);
            speedRatio = inverseSpeed * ((g_ccClass == CCCLASS_50) ? 30.0f : 40.0f);
            if (work->homing != 0) {
                Vec kartPos;
                work->homing->GetRootPosition(&kartPos);
                Vec relPos = { 0.0f, 0.0f, 0.0f };
                relPos.x = kartPos.x - self->position.x;
                relPos.z = kartPos.z - self->position.z;
                float dist = Vec3_HorizontalMagnitude(&relPos);
                if (dist < ((g_ccClass == CCCLASS_50) ? 30.0f : 40.0f)) {
                    speedRatio = inverseSpeed * dist;
                }
            }
            Vec3_ScaleXZ(&self->velocity, &self->velocity, speedRatio);
            break;
        }
        self->EaseScale(2.0f);
        int collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
            /* fallthrough */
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
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_TORNADO);
            return;
        }
        Vec wallResult;
        if (self->CheckWallCollision(&wallResult) != 0) {
            self->HitOff();
            Item_BounceOffWall(0.2f, 2.0f, self, wallResult, SE_ITEM_HIT, HITFX_MEDIUM);
            self->FaceVelocity();
            self->React(ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
            self->HitOff();
            self->sprite.castShadow = 0;
            self->React(ITEM_REACT_FELL);
            return;
        }
        if (work->timers[0] != 0) {
            return;
        }
        self->HitOffAndReact(ITEM_REACT_TIMEOUT);
        return;
    }
    }
}

static void DokuKinokoItem_Fall(float *v, float g) {
    *v += g;
}

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out), tumbling, and fades after 10 frames. */
void Item_DokuKinoko_FallAndFade(ItemObject *self, ItemWorkCommon *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        if (self->mode != ITEM_REACT_TIMEOUT) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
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
    if (self->mode != ITEM_REACT_TIMEOUT) {
        DokuKinokoItem_Fall(&self->velocity.y, -0.1f);
    }
    if (ItemObject_GetGroundTypeAt(self->position, &groundY) != 0) {
        self->position.y += groundY - work->groundY;
        work->groundY = groundY;
    }
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBy(self->rotation.x, -3.0f);
        break;
    case ITEM_REACT_WALL:
        Angle_TurnBy(self->rotation.x, -3.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 20.0f);
        break;
    case ITEM_REACT_TIMEOUT:
        Angle_TurnBy(self->rotation.x, 20.0f);
        break;
    }
    self->EaseScale(2.0f);
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it if it struck directly (SE_ITEM_HIT), pops up and fades. */
void Item_DokuKinoko_ReboundOrCarry(ItemObject *self, ItemWorkCommon *work) {
    Vec kartPos;

    work->target->GetRootPosition(&kartPos);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        self->step++;
        /* fallthrough */
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
        if (work->timers[0] == 0) {
            self->SetStep(ITEM_REBOUND_FADE);
        }
        break;
    case ITEM_REBOUND_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            if (work->directHit != 0) {
                self->DispatchHit(0, &self->position, work->target);
            }
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            work->anchor.y = 2.0f;
            work->anchor.x *= 0.2f;
            work->anchor.z *= 0.2f;
            work->timers[0] = 10;
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        DokuKinokoItem_Fall(&work->anchor.y, -0.1f);
        Vec3_Add_DestFirst(&work->vel, &work->vel, &work->anchor);
        if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
        break;
    }
    Vec3_Add_DestFirst(&self->position, &kartPos, &work->vel);
    Angle_TurnBy(self->rotation.x, 3.0f);
    self->EaseScale(2.0f);
    self->HideInFirstPerson(work->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void DokuKinokoItem_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->t, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void DokuKinokoItem_Whirl(ItemObject *self, ItemWorkCommon *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
