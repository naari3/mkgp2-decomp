/* 0x800E9E94..0x800EADB4: the barrel item (ITEM_TARU, it_r_01_taru.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemTracker.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/clGame.h"

#include "game/Item.h"

#include "game/KartItem.h"
#include "game/SoundMgr_SE.h"
#include "game/ShellPile.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* Defined below. */
static void TaruItem_Shatter(ItemObject *self, ItemWorkCommon *work);
static void TaruItem_TetherToKart(ItemObject *self, ItemWorkCommon *work);
static void TaruItem_ReboundHit(ItemObject *self, ItemWorkCommon *work);
void Item_Taru_OnGroundDrift(ItemObject *self, ItemWorkCommon *work);
void Item_Taru_HeldAndHoming(ItemObject *self, ItemWorkCommon *work);
static void TaruItem_HitByItem(ItemObject *self, ItemWorkCommon *work);
static void TaruItem_HitWall(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (item->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        TaruItem_ReboundHit(self, work);
        break;
    case ITEM_REACT_TETHER:
        TaruItem_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        TaruItem_HitByItem(self, work);
        break;
    case ITEM_REACT_WALL:
        TaruItem_HitWall(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_Taru_OnGroundDrift(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_Taru_OnGroundDrift(self, work);
        break;
    case ITEM_REACT_BLOCKED:
    case ITEM_REACT_UNUSED:
    case ITEM_REACT_PUSHED:
    case ITEM_REACT_LANDED:
        break;
    }
}

/* The barrel's tick: held and homing, then its reaction (rebound off a kart,
 * break on an item or a wall, drift on the ground). */
void Item_Tick_Taru(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_R_01_TARU);
        self->sprite.ShowJoint("item_taru_joint");
        self->sprite.HideJoint("item_hahen_taru_joint");
        self->sprite.SetMatrixSourceEnabled(1);
        work->matrixEnabled = 1;
        self->StartActiveWithPriority(ITEMPRI_HEAVY);
    case ITEM_STATE_ACTIVE:
        Item_Taru_HeldAndHoming(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    if (work->matrixEnabled) {
        float matrix[4][4];
        Matrix4_FromScale(matrix, self->scale);
        Matrix4_PreMultiplyRotX(self->rotation.x, matrix, matrix);
        Matrix4_PreMultiplyRotZ(self->rotation.z, matrix, matrix);
        Matrix4_PreMultiplyRotY(self->rotation.y, matrix, matrix);
        Mtx44_Translate(matrix, matrix, self->position);
        self->sprite.SetMatrix(matrix);
    }
    Timers_Tick(work->timers);
}

static void TaruItem_HitWall(ItemObject *self, ItemWorkCommon *work) {
    TaruItem_Shatter(self, work);
}

static void TaruItem_HitByItem(ItemObject *self, ItemWorkCommon *work) {
    TaruItem_Shatter(self, work);
}

inline void ItemWorkCommon::StopBarrelRollSE() {
    SoundMgr_EndSE(SE_TARU_ROLL, rollSeCh);
}

/* The barrel while held on the kart (ITEM_STEP_HELD) and while rolling and
 * homing after launch (ITEM_STEP_THROWN). Structural twin of
 * Item_Egg_HeldAndHoming. work is an ItemWorkCommon: timers[0]
 * life, timers[1] landing burst, timers[2] track timer, bounces = wall
 * bounces left, rollSeCh = SE_TARU_ROLL channel. */
void Item_Taru_HeldAndHoming(ItemObject *self, ItemWorkCommon *work) {
    Vec wallResult;
    int landed;
    float groundY;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
        /* fallthrough */
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            work->launched = 0;
            self->BeginFadeIn();
            self->subStep++;
            /* fallthrough */
        case ITEM_STEP_RUN: {
            Vec offset = { 1.0f, 1.5f, 0.0f };
            Vec rotation = { 0.0f, DEG_TO_RAD(-45.0f), 0.0f };
            self->HoldInHandEuler(offset, rotation, ITEMHOLD_FADE_IN, 2.5f);
        }
            self->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.animated = 1;
                work->launch = 0;
                work->launched = 1;
                Item_InitLaunchFromKart(5.0f, DEG_TO_RAD(-10.0f), self, &work->anchor);
                self->NextStep();
                return;
            case ITEM_LAUNCH_DISCARD:
                self->Discard(&work->launch);
                return;
            }
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            work->timers[0] = 600;
            work->timers[2] = 0;
            work->timers[1] = 0;
            work->reboundHit = 0;
            work->bounces = 8;
            work->rollSeCh = -1;
            self->subStep++;
            /* fallthrough */
        case ITEM_STEP_RUN:
            break;
        }
        self->RollOn();
        self->EaseScale(5.0f);
        collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
            /* fallthrough */
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, collision);
            self->HitOffKeepTarget(&work->target);
            work->StopBarrelRollSE();
            Item_NoteDirectHit(&work->reboundHit, collision);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[2], 5);
            break;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&work->driver, &work->target);
            work->StopBarrelRollSE();
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[2]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOffAndStop();
            work->StopBarrelRollSE();
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        if (self->CheckWallCollision(&wallResult) != 0) {
            Item_UseBounce(work->bounces);
            if (work->bounces != 0) {
                Item_BounceOffWall(0.8f, 0.0f, self, wallResult, 0, HITFX_LARGE);
            } else {
                self->HitOffAndStop();
                work->StopBarrelRollSE();
                self->React(ITEM_REACT_WALL);
                return;
            }
        }
        if (self->AdvanceFallingDrop(1.6f, &landed, &groundY) != 0) {
            if (landed != 0) {
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_LARGE);
                    work->timers[1] = 3;
                }
                if (work->reboundHit != 0) {
                    self->velocity.y *= -0.2f;
                } else {
                    self->velocity.y *= -0.3f;
                }
                work->reboundHit = 1;
                self->rotation.z = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f,
                                                                self->position.y - groundY);
                Item_TurnDownSlope(self, self->rotation.z);
                SoundMgr_LoopSE(SE_TARU_ROLL, self->position, work->rollSeCh);
            } else {
                work->StopBarrelRollSE();
            }
        } else {
            self->HitOff();
            work->StopBarrelRollSE();
            self->React(ITEM_REACT_FELL);
            return;
        }
        if (work->timers[0] != 0) {
            return;
        }
        self->HitOff();
        work->StopBarrelRollSE();
        self->React(ITEM_REACT_TIMEOUT);
        return;
    }
}

/* The barrel rolling loose on the ground. After an optional linger time (none
 * after ITEM_REACT_TIMEOUT) it fades out and hands over to state 3. Otherwise
 * it falls, accelerates (by class), spins, steers its yaw towards the
 * velocity, bounces off walls and, on landing, tilts with the ground and
 * veers down steep slopes. */
void Item_Taru_OnGroundDrift(ItemObject *self, ItemWorkCommon *work) {
    Vec normal;
    int landed;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_TIMEOUT) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }

    if (work->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
    }

    self->velocity.y += -0.2f;
    self->AccelForClass(12.0f, 17.0f);
    Angle_TurnBy(self->rotation.x, 15.0f);
    self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity), DEG_TO_RAD(10.0f));
    self->EaseScale(5.0f);
    if (self->CheckWallCollision(&normal)) {
        Item_BounceOffWall(0.8f, 0.0f, self, normal, 0, HITFX_NONE);
    }
    if (self->AdvanceFallingDrop(1.6f, &landed, &groundY) && landed != 0) {
        self->velocity.y *= -0.2f;
        self->rotation.z =
            Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - groundY);
        if (DEG_TO_RAD(15.0f) < Math_FAbs(self->rotation.z)) {
            if (0.0f < self->rotation.z) {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(self->rotation.z - DEG_TO_RAD(15.0f)));
            } else {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(DEG_TO_RAD(15.0f) + self->rotation.z));
            }
        }
    }
}

/* Bounces off the kart it struck, tumbling and growing to 5; when the
 * rebound ends the hit lands (for a direct hit) and the barrel breaks. */
static void TaruItem_ReboundHit(ItemObject *self, ItemWorkCommon *work) {
    Vec base;
    work->target->GetRootPosition(&base);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (work->reboundHit) {
            self->DispatchHit(0, 0, work->target);
        }
        TaruItem_Shatter(self, work);
    } else {
        Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
        Vec3_Add_DestFirst(&self->position, &base, &work->vel);
        self->EaseScale(5.0f);
        Angle_TurnBy(self->rotation.x, 15.0f);
    }
}

/* Plain static helpers of Item_Tick_Taru, inlined there: defined here,
 * their constants open the unit's pool. */
static void TaruItem_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

static void TaruItem_Shatter(ItemObject *self, ItemWorkCommon *work) {
    Item_ShellPile_Spawn(self, work);
    SoundMgr_PlaySE_Positional(SE_TARU_SHATTER, self->position);
    self->Finish();
}
