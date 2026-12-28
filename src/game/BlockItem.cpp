/* The L and M blocks (ITEM_BLOCK_L / ITEM_BLOCK_M, it_l_03_l_block.dat and
 * it_l_03_m_block.dat), 0x800F2D60..0x800F38F8: held in the hand, thrown
 * ahead, they home on a kart and bounce off walls; a kart or item hit breaks
 * them into pieces (ShellPile_Spawn); at the end of their time they fade out,
 * and one that drops off the course falls on while it fades. */
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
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
#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ShellPile.h"
struct KartDriver;

/* --- owned .rodata 0x8032F598..0x8032F994 (tools/own_data.py) --- */

static void TetherToKart(ItemObject *item, ItemWorkCommon *context);
static void TickExpiry(ItemObject *item, ItemWorkCommon *context, int reactMode);
extern "C" void BlockItem_TickActive(ItemObject *item, ItemWorkCommon *context);
static void BlockItem_Shatter(ItemObject *item, ItemWorkCommon *context);

/* The block's tick: held and thrown, then its reaction (shatter on a kart
 * or item, else fade). */
extern "C" void BlockItem_Update(ItemObject *item) {
    ItemWorkCommon *context = &item->common;
    float matrix[4][4];
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        context->active = 1;
        if (item->kind == ITEM_BLOCK_L) {
            item->sprite.Init(ITEMMODEL_IT_L_03_L_BLOCK);
        } else {
            item->sprite.Init(ITEMMODEL_IT_L_03_M_BLOCK);
        }
        item->sprite.SetMatrixSourceEnabled(1);
        context->u00.matrixEnabled = 1;
        if (item->kind == ITEM_BLOCK_L) {
            item->sprite.SetJointVisibilityByName("item2_l_block_joint", JOBJ_HIDDEN, 0);
            item->sprite.SetJointVisibilityByName("item2_hahen_joint", JOBJ_HIDDEN, 1);
        } else {
            item->sprite.SetJointVisibilityByName("item_m_block_joint", JOBJ_HIDDEN, 0);
            item->sprite.SetJointVisibilityByName("item_hahen_joint", JOBJ_HIDDEN, 1);
        }
        Item_StartActiveWithPriority(item, 4);
        /* fall through */
    case ITEM_STATE_ACTIVE:
        BlockItem_TickActive(item, context);
        break;
    case ITEM_STATE_REACT:
        switch ((signed char)item->mode) {
        case ITEM_REACT_HIT_KART:
            BlockItem_Shatter(item, context);
            break;
        case ITEM_REACT_TETHER:
            TetherToKart(item, context);
            break;
        case ITEM_REACT_ITEM_HIT:
            BlockItem_Shatter(item, context);
            break;
        case ITEM_REACT_FELL:
            TickExpiry(item, context, (signed char)item->mode);
            break;
        case ITEM_REACT_TIMEOUT:
            TickExpiry(item, context, (signed char)item->mode);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    if (context->u00.matrixEnabled != 0) {
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(item->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(item->rotation.z, matrix, matrix);
        Matrix4_PreMultiplyRotX(item->rotation.x, matrix, matrix);
        Matrix4_PreMultiplyRotY(item->rotation.y, matrix, matrix);
        Mtx44_Translate(matrix, matrix, item->position);
        Mtx_TransposeFromMtx44(item->sprite.matrix, matrix);
    }
    ItemObject_TickTimers(context->timers);
}

static void BlockItem_Shatter(ItemObject *item, ItemWorkCommon *context) {
    ShellPile_Spawn(item, context);
    SoundMgr_PlaySE_Positional(0xC9, item->position, 0);
    Item_Finish(item);
}

/* In the hand until thrown or discarded; then it homes for up to 900
 * frames (counted in the item-hit registry) and reacts to karts, items,
 * walls and falls. */
void BlockItem_TickActive(ItemObject *item, ItemWorkCommon *context) {
    Vec jointPosition;
    Vec wallNormal;
    int landed;
    float groundHeight;
    int collision;
    float groundPitch;
    float lateralPitch;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ++item->step;
        item->subStep = 0;
        /* Initialization continues through the holding state. */
    case ITEM_STEP_HELD:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            context->u00.launched = 0;
            Item_BeginFadeIn(item);
            ++item->subStep;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1);
            Item_HideInFirstPerson(item, context->driver);
            switch (context->launch) {
            case ITEM_LAUNCH_RELEASE:
                item->sprite.animated = 1;
                context->launch = 0;
                context->u00.launched = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, item, 0);
                ++item->step;
                item->subStep = 0;
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(item, &context->launch);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(item);
            context->timers[0] = 900;
            context->timers[1] = 0;
            ++item->subStep;
            ItemHitRegistry_AddEntry(item);
        case ITEM_TOSS_FLY:
            Item_HomingScanAndSteer(item, &item->rotation.y, 1);
            break;
        case ITEM_TOSS_LANDED:
            break;
        default:
            break;
        }
        if (item->kind == ITEM_BLOCK_L) {
            JointByName_GetWorldPosition(&jointPosition, &item->sprite, "item2_l_center_joint");
        } else {
            JointByName_GetWorldPosition(&jointPosition, &item->sprite, "item_m_center_joint");
        }
        item->velocity.y += -0.1f;
        Item_EaseScale(item, 3.0f);
        collision = ItemCollision_Check(item);
        switch (collision) {
        case ITEMCOLL_HIT: {
            RaceVoice_OnItemHitKart(context->driver, ItemTracker_GetTargetKart(item),
                                    ItemAlias_HitRemapLookup(item->kind), 0);
        }
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(context->driver, ItemTracker_GetTargetKart(item));
            }
        case ITEMCOLL_DEFLECTED:
            if (collision == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(context->driver, ItemTracker_GetTargetKart(item));
            }
            if (item->subStep == ITEM_TOSS_FLY && collision == ITEMCOLL_DEFLECTED) {
                context->counter = 0;
                Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item),
                                                item->position, item->velocity);
                Item_FlyFreeFor(item, &context->timers[1], 5);
                break;
            } else {
                if (collision == ITEMCOLL_HIT) {
                    ItemHit_Dispatch(item, 0, 0, 0);
                }
                Item_HitOffKeepTarget(item, &context->target);
                Item_React(item, ITEM_REACT_HIT_KART);
                return;
            }
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(item, &context->driver, &context->target);
            Item_React(item, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (context->timers[1] == 0) {
            ItemTracker_SetTrackPhase(item, 1);
        }
        if ((int)item->hitState == ITEMHIT_HIT) {
            Item_HitOff(item);
            Item_KnockUp(item, 0.2f);
            Item_React(item, ITEM_REACT_ITEM_HIT);
            return;
        }
        if (Item_CheckWallCollision(item, &wallNormal, 0)) {
            Item_BounceOffWall(0.2f, 0.0f, item, wallNormal, 0xAA, 3);
        }
        if (Item_AdvanceFallingDrop(item, 0.0f, &landed, &groundHeight)) {
            if (landed) {
                if (item->subStep == ITEM_TOSS_FLY) {
                    DrawEffect_ItemHitBurst_Spawn(item->position, item->velocity, 3);
                    SoundMgr_PlaySE_Positional(0xAA, item->position, 0);
                    item->subStep = ITEM_TOSS_LANDED;
                }
                Item_Stop(item);
                groundPitch = Item_ProbeForwardGroundPitch(item->position, item->rotation.y, 5.0f, 0.0f);
                item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, groundPitch, 0.087266445f);
                lateralPitch = Item_ProbeLateralGroundPitch(item->position, item->rotation.y, 5.0f, 0.0f);
                item->rotation.z = AngleStepTowards_Shortest(item->rotation.z, lateralPitch, 0.087266445f);
            }
        } else {
            Item_HitOffAndReact(item, ITEM_REACT_FELL);
            return;
        }
        if (ItemHitRegistry_RemoveEntry(item, context->timers[0], 0)) {
            Item_HitOff(item);
            Item_Dispose(item);
        }
        break;
    }
}

static inline bool DecayLifetime(ItemObject *item, float decay)
{
    item->sprite.alpha -= decay;
    if (item->sprite.alpha < 0.0f)
        return true;
    return false;
}

static inline void ApplyGravityAndTurn(ItemObject *item, float turn) {
    item->velocity.y += -0.1f;
    item->rotation.x = Angle_Wrap(turn + item->rotation.x);
}

/* Fades out (after 10 frames unless it timed out) at three times its size,
 * tumbling down when it fell off the course. */
static void TickExpiry(ItemObject *item, ItemWorkCommon *context, int reactMode) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (reactMode != ITEM_REACT_TIMEOUT) {
            context->timers[0] = 10;
        } else {
            context->timers[0] = 0;
        }
        ++item->step;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (context->timers[0] == 0) {
        if (DecayLifetime(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    Item_EaseScale(item, 3.0f);
    if ((int)item->mode == ITEM_REACT_FELL) {
        ApplyGravityAndTurn(item, 0.087266445f);
    }
}

/* Plain static helpers of BlockItem_Update, inlined there: defined here,
 * in front of BlockItem_TickActive, their constants open the unit's pool. */
static void TetherToKart(ItemObject *item, ItemWorkCommon *context) {
    Item_ReturnToOwner(item, &context->u14.tether, &context->u18.tetherScale, 0.087266445f, 0.087266445f);
}
