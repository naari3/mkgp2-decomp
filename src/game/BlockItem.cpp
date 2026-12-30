/* The L and M blocks (ITEM_BLOCK_L / ITEM_BLOCK_M, it_l_03_l_block.dat and
 * it_l_03_m_block.dat), 0x800F2D60..0x800F38F8: held in the hand, thrown
 * ahead, they home on a kart and bounce off walls; a kart or item hit breaks
 * them into pieces (Item_ShellPile_Spawn); at the end of their time they fade
 * out, and one that drops off the course falls on while it fades. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTracker.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/speed_curves.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ShellPile.h"
#include "game/ItemHitVoice.h"

/* This unit's .rodata, 0x8032F598..0x8032F994. */

static void TetherToKart(ItemObject *self, ItemWorkCommon *work);
static void TickExpiry(ItemObject *self, ItemWorkCommon *work, int reactMode);
void Item_Block_Active(ItemObject *self, ItemWorkCommon *work);
static void BlockItem_Shatter(ItemObject *self, ItemWorkCommon *work);

/* The block's tick: held and thrown, then its reaction (shatter on a kart
 * or item, else fade). */
void Item_Tick_Block(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        if (self->kind == ITEM_BLOCK_L) {
            self->sprite.Init(ITEMMODEL_IT_L_03_L_BLOCK);
        } else {
            self->sprite.Init(ITEMMODEL_IT_L_03_M_BLOCK);
        }
        self->sprite.SetMatrixSourceEnabled(1);
        work->matrixEnabled = 1;
        if (self->kind == ITEM_BLOCK_L) {
            self->sprite.ShowJoint("item2_l_block_joint");
            self->sprite.HideJoint("item2_hahen_joint");
        } else {
            self->sprite.ShowJoint("item_m_block_joint");
            self->sprite.HideJoint("item_hahen_joint");
        }
        self->StartActiveWithPriority(ITEMPRI_HEAVY);
        /* fall through */
    case ITEM_STATE_ACTIVE:
        Item_Block_Active(self, work);
        break;
    case ITEM_STATE_REACT:
        switch ((signed char)self->mode) {
        case ITEM_REACT_HIT_KART:
            BlockItem_Shatter(self, work);
            break;
        case ITEM_REACT_TETHER:
            TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            BlockItem_Shatter(self, work);
            break;
        case ITEM_REACT_FELL:
            TickExpiry(self, work, self->mode);
            break;
        case ITEM_REACT_TIMEOUT:
            TickExpiry(self, work, self->mode);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    if (work->matrixEnabled != 0) {
        float matrix[4][4];
        Matrix4_FromScale(matrix, self->scale);
        Matrix4_RotateZXY(matrix, self->rotation);
        Mtx44_Translate(matrix, matrix, self->position);
        self->sprite.SetMatrix(matrix);
    }
    Timers_Tick(work->timers);
}

static void BlockItem_Shatter(ItemObject *self, ItemWorkCommon *work) {
    Item_ShellPile_Spawn(self, work);
    SoundMgr_PlaySE_Positional(SE_BLOCK_SHATTER, self->position);
    self->Finish();
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        work->launched = 0;
        self->BeginFadeIn();
        ++self->subStep;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.0f, DEG_TO_RAD(-15.0f), 1.0f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            work->launched = 1;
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

/* In the hand until thrown or discarded; then it homes and reacts to karts,
 * items, walls and falls, until the item-hit registry drops it. */
void Item_Block_Active(ItemObject *self, ItemWorkCommon *work) {
    Vec jointPosition;
    Vec wallNormal;
    int landed;
    float groundHeight;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
        /* Initialization continues through the holding state. */
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            Timers_Start(work->timers, 900);
            ++self->subStep;
            self->AddHitEntry();
        case ITEM_TOSS_FLY:
            self->HomingScanAndSteer(&self->rotation.y, 1);
            break;
        case ITEM_TOSS_LANDED:
            break;
        }
        if (self->kind == ITEM_BLOCK_L) {
            JointByName_GetWorldPosition(&jointPosition, &self->sprite, "item2_l_center_joint");
        } else {
            JointByName_GetWorldPosition(&jointPosition, &self->sprite, "item_m_center_joint");
        }
        self->velocity.y += -0.1f;
        self->EaseScale(3.0f);
        int collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT: {
            self->SayHit(work->driver);
        }
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, collision);
        case ITEMCOLL_DEFLECTED:
            if (collision == ITEMCOLL_DEFLECTED) {
                self->SayDeflected(work->driver);
            }
            if (self->subStep == ITEM_TOSS_FLY && collision == ITEMCOLL_DEFLECTED) {
                work->counter = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                self->FlyFreeFor(&work->timers[1], 5);
                break;
            } else {
                self->StrikeAndEnd(collision, &work->target);
                self->React(ITEM_REACT_HIT_KART);
                return;
            }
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
            self->KnockUp(0.2f);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        if (self->CheckWallCollision(&wallNormal)) {
            Item_BounceOffWall(0.2f, 0.0f, self, wallNormal, SE_ITEM_LAND, HITFX_LARGE);
        }
        if (self->AdvanceFallingDrop(0.0f, &landed, &groundHeight)) {
            if (landed) {
                if (self->subStep == ITEM_TOSS_FLY) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_LARGE);
                    SoundMgr_PlaySE_Positional(SE_ITEM_LAND, self->position);
                    self->subStep = ITEM_TOSS_LANDED;
                }
                self->Stop();
                float groundPitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
                self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, groundPitch, DEG_TO_RAD(5.0f));
                float lateralPitch = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
                self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, lateralPitch, DEG_TO_RAD(5.0f));
            }
        } else {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        if (self->RemoveHitEntry(work->timers[0])) {
            self->HitOff();
            self->Dispose();
        }
        break;
    }
}

static bool DecayLifetime(ItemObject *self, float decay)
{
    self->sprite.alpha -= decay;
    if (self->sprite.alpha < 0.0f)
        return true;
    return false;
}

static void ApplyGravityAndTurn(ItemObject *self, float turn) {
    self->velocity.y += -0.1f;
    self->rotation.x = Angle_Wrap(turn + self->rotation.x);
}

/* Fades out (after 10 frames unless it timed out) at three times its size,
 * tumbling down when it fell off the course. */
static void TickExpiry(ItemObject *self, ItemWorkCommon *work, int reactMode) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (reactMode != ITEM_REACT_TIMEOUT) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        ++self->step;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (DecayLifetime(self, 0.05f)) {
            self->Finish();
            return;
        }
    }
    self->EaseScale(3.0f);
    if (self->mode == ITEM_REACT_FELL) {
        ApplyGravityAndTurn(self, DEG_TO_RAD(5.0f));
    }
}

/* Plain static helpers of Item_Tick_Block, inlined there: defined here,
 * in front of Item_Block_Active, their constants open the unit's pool. */
static void TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}
