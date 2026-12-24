#include "game/voice/RaceVoice.h"
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTracker.h"
#include "game/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/DbgScene_CopyMatrix3x4Transpose.h"
#include "game/MathLib.h"
#include "game/speed_curves.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

/* ---- GabyouItemActive.cpp ---- */
/* Active held/flight/ground state, 0x800F2D60..0x800F33DC.
 * Reconstructed from the complete target and actual callee disassembly.
 * Ghidra was unavailable. Views are local and describe observed fields only.
 */
extern "C" {
void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, ItemObject *, int);
struct KartDriver;
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *);
void Item_InitLaunchFromKart(float, float, ItemObject *, const Vec *);
int ItemHitRegistry_AddEntry(ItemObject *);
unsigned char ItemHitRegistry_RemoveEntry(ItemObject *, unsigned int, int *);
void Item_HomingScanAndSteer(ItemObject *, float *, int);
void Item_DecayVelocityScalar(struct ItemObject *, float);
int ItemCollision_Check(ItemObject *);
short ItemAlias_HitRemapLookup(int);
#ifdef __MWERKS__
void Item_ComputeYawRelativeApproach(Vec *, struct KartDriver *, Vec, Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(Vec *, struct KartDriver *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(Vec *out, struct KartDriver *kart, Vec position, Vec direction) { Item_ComputeYawRelativeApproach(out, kart, &position, &direction); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
void ItemHit_Dispatch(ItemObject *, void *, int, int);
int Item_CheckWallCollision(ItemObject *, Vec *, Vec *);
#ifdef __MWERKS__
void Item_BounceOffWall(float, float, ItemObject *, Vec, unsigned int, signed char);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, unsigned int, signed char);
static inline void Item_BounceOffWall_ByValue(float horizontalScale, float verticalVelocity, ItemObject *item, Vec normal, unsigned int sound, signed char effect) { Item_BounceOffWall(horizontalScale, verticalVelocity, item, &normal, sound, effect); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
int Item_AdvanceFallingDrop(ItemObject *, float, int *, float *);
#ifdef __MWERKS__
void DrawEffect_ItemHitBurst_Spawn(Vec, Vec, signed char);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitBurst_Spawn(Vec *, Vec *, signed char);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, signed char strength) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, strength); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
#ifdef __MWERKS__
float Item_ProbeForwardGroundPitch(Vec, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment) { return Item_ProbeForwardGroundPitch(&origin, yaw, distance, heightAdjustment); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
float Item_ProbeLateralGroundPitch(Vec, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment) { return Item_ProbeLateralGroundPitch(&origin, yaw, distance, heightAdjustment); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
void ItemObject_DecrementCategoryBudget(struct ItemObject *);

}
/* Observed Gabyou item fields; no unobserved layout is asserted. */
extern "C" {
int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
static inline void Retire(ItemObject *item)
{
    item->sprite.animated = 0;
    item->state = ITEM_STATE_DONE;
    item->step = ITEM_STEP_SETUP;
}
static inline bool DecayLifetime(ItemObject *item, float decay)
{
    float minimum = 0.0f;
    item->sprite.alpha -= decay;
    if (item->sprite.alpha < minimum)
        return true;
    return false;
}
static inline void ApplyGravityAndTurn(ItemObject *item, float turn)
{
    item->velocity.y += -0.1f;
    item->rotation.x = BuildOrientationFromYaw(turn + item->rotation.x);
}
/* Plain static helpers of GabyouItem_Update, inlined there: defined here,
 * in front of GabyouItem_TickActive, their constants open the unit's pool. */
static void TetherToKart(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        context->u14.tether = 0.0f;
        context->u18.tetherScale = item->scale;
        ++item->step;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(context->u18.tetherScale, 0.087266445f, 0.087266445f, item, &context->u14.tether) != 0)
        Retire(item);
}
static void TickExpiry(ItemObject *item, ItemWorkCommon *context, int kind)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (kind != 5)
            context->timers[0] = 10;
        else
            context->timers[0] = 0;
        ++item->step;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (context->timers[0] == 0) {
        if (DecayLifetime(item, 0.05f)) {
            Retire(item);
            return;
        }
    }
    Item_DecayVelocityScalar(item, 3.0f);
    if ((int)item->mode == 9) {
        ApplyGravityAndTurn(item, 0.087266445f);
    }
}


void GabyouItem_TickActive(ItemObject *item, ItemWorkCommon *context)
{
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
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case 0:
            context->u00.launched = 0;
            item->sprite.animated = 1;
            item->sprite.alpha = 0.0f;
            ++item->subStep;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, (-0.26179934f), 1.0f, item, 1);
            if (FinalLapCoinJump_CheckActiveForObject(context->driver))
                item->sprite.animated = 0;
            else
                item->sprite.animated = 1;
            switch (context->launch) {
            case 1:
                item->sprite.animated = 1;
                context->launch = 0;
                context->u00.launched = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, item, 0);
                ++item->step;
                item->subStep = 0;
                break;
            case 2:
                context->launch = 0;
                item->sprite.animated = 0;
                item->state = ITEM_STATE_DONE;
                item->step = ITEM_STEP_SETUP;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (item->subStep) {
        case 0:
            ItemTracker_AcquireLock(item);
            ItemTracker_SetTrackPhase(item, 1);
            item->hitState = 1;
            item->sprite.castShadow = 1;
            context->timers[0] = 900;
            context->timers[1] = 0;
            ++item->subStep;
            ItemHitRegistry_AddEntry(item);
        case 1:
            Item_HomingScanAndSteer(item, &item->rotation.y, 1);
            break;
        case 2:
            break;
        default:
            break;
        }
        if (item->kind == ITEM_BLOCK_L)
            JointByName_GetWorldPosition(&jointPosition, &item->sprite, "item2_l_center_joint");
        else
            JointByName_GetWorldPosition(&jointPosition, &item->sprite, "item_m_center_joint");
        item->velocity.y += (-0.1f);
        Item_DecayVelocityScalar(item, 3.0f);
        collision = ItemCollision_Check(item);
        switch (collision) {
        case 1: {
            RaceVoice_OnItemHitKart(context->driver, ItemTracker_GetTargetKart(item),
                (short)ItemAlias_HitRemapLookup(item->kind), 0);
        }
        case 2:
            if (collision == 2)
                RaceVoice_OnItemBlocked(context->driver, ItemTracker_GetTargetKart(item));
        case 3:
            if (collision == 3)
                RaceVoice_OnItemResult3(context->driver, ItemTracker_GetTargetKart(item));
            if ((int)(unsigned char)item->subStep == 1 && collision == 3) {
                context->counter = 0;
                Item_ComputeYawRelativeApproach(&item->velocity,
                    ItemTracker_GetTargetKart(item), item->position, item->velocity);
                item->rotation.y = Vec3_ToYaw(&item->velocity);
                ItemTracker_SetTrackPhase(item, 0);
                context->timers[1] = 5;
                break;
            } else {
                if (collision == 1)
                    ItemHit_Dispatch(item, 0, 0, 0);
                context->target = ItemTracker_GetTargetKart(item);
                ItemTracker_ReleaseLock(item);
                item->hitState = 0;
                item->state = ITEM_STATE_REACT;
                item->step = ITEM_STEP_SETUP;
                item->mode = 0;
                return;
            }
        case 4:
            RaceVoice_OnItemResult4(context->driver, ItemTracker_GetTargetKart(item));
            context->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (context->timers[1] == 0)
            ItemTracker_SetTrackPhase(item, 1);
        if ((int)item->hitState == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->hitImpulse);
            item->velocity.y = 2.0f;
            item->velocity.x *= 0.2f;
            item->velocity.z *= 0.2f;
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(item, &wallNormal, 0))
            Item_BounceOffWall(0.2f, 0.0f, item, wallNormal, 0xAA, 3);
        if (Item_AdvanceFallingDrop(item, 0.0f, &landed, &groundHeight)) {
            if (landed) {
                if ((int)(unsigned char)item->subStep == 1) {
                    DrawEffect_ItemHitBurst_Spawn(item->position, item->velocity, 3);
                    SoundMgr_PlaySE_Positional(0xAA, item->position, 0);
                    item->subStep = 2;
                }
                GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
                groundPitch = Item_ProbeForwardGroundPitch(item->position, item->rotation.y, 5.0f, 0.0f);
                item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, groundPitch, 0.087266445f);
                lateralPitch = Item_ProbeLateralGroundPitch(item->position, item->rotation.y, 5.0f, 0.0f);
                item->rotation.z = AngleStepTowards_Shortest(item->rotation.z, lateralPitch, 0.087266445f);
            }
        } else {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 9;
            return;
        }
        if (ItemHitRegistry_RemoveEntry(item, context->timers[0], 0)) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            ItemObject_DecrementCategoryBudget(item);
            SpriteSlot_Container_Free(item);
        }
        break;
    }
}
}

/* ---- GabyouItemUpdate.cpp ---- */
/* --- owned .rodata 0x8032F598..0x8032F994 (tools/own_data.py) --- */
extern "C" {
void ShellPile_Spawn(ItemObject *, ItemWorkCommon *);

void GabyouItem_Update(ItemObject *item)
{
    ItemWorkCommon *context = (ItemWorkCommon *)item->work;
    float matrix[4][4];
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        context->active = 1;
        if (item->kind == ITEM_BLOCK_L)
            SpriteSlot_InitNonLoop(&item->sprite, 0x47);
        else
            SpriteSlot_InitNonLoop(&item->sprite, 0x48);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
        context->u00.matrixEnabled = 1;
        if (item->kind == ITEM_BLOCK_L) {
            SpriteSlot_SetJointVisibilityByName(&item->sprite, "item2_l_block_joint", JOBJ_HIDDEN, 0);
            SpriteSlot_SetJointVisibilityByName(&item->sprite, "item2_hahen_joint", JOBJ_HIDDEN, 1);
        } else {
            SpriteSlot_SetJointVisibilityByName(&item->sprite, "item_m_block_joint", JOBJ_HIDDEN, 0);
            SpriteSlot_SetJointVisibilityByName(&item->sprite, "item_hahen_joint", JOBJ_HIDDEN, 1);
        }
        item->hitPriority = 4;
        item->hitState = 0;
        item->state = ITEM_STATE_ACTIVE;
        item->step = ITEM_STEP_SETUP;
        /* fall through */
    case ITEM_STATE_ACTIVE:
        GabyouItem_TickActive(item, context);
        break;
    case ITEM_STATE_REACT:
        switch ((signed char)item->mode) {
        case 0:
            ShellPile_Spawn(item, context);
            SoundMgr_PlaySE_Positional(0xC9, item->position, 0);
            Retire(item);
            break;
        case 3:
            TetherToKart(item, context);
            break;
        case 4:
            ShellPile_Spawn(item, context);
            SoundMgr_PlaySE_Positional(0xC9, item->position, 0);
            Retire(item);
            break;
        case 9:
            TickExpiry(item, context, (signed char)item->mode);
            break;
        case 5:
            TickExpiry(item, context, (signed char)item->mode);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    if (context->u00.matrixEnabled != 0) {
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(item->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(item->rotation.z, matrix, matrix);
        Matrix4_PreMultiplyRotX(item->rotation.x, matrix, matrix);
        Matrix4_PreMultiplyRotY(item->rotation.y, matrix, matrix);
        Vec matrixPosition = item->position;
        Mtx44_Translate(matrix, matrix, &matrixPosition);
        DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, matrix);
    }
    if (context->timers[0] != 0) --context->timers[0];
    if (context->timers[1] != 0) --context->timers[1];
    if (context->timers[2] != 0) --context->timers[2];
    if (context->timers[3] != 0) --context->timers[3];
}
}

