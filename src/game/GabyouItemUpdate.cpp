#include "game/types/Vec3.h"

/* ---- GabyouItemActive.cpp ---- */
/* Active held/flight/ground state, 0x800F2D60..0x800F33DC.
 * Reconstructed from the complete target and actual callee disassembly.
 * Ghidra was unavailable. Views are local and describe observed fields only.
 */
struct GabyouActiveView {
    unsigned char pad00[8];
    int alias;
    unsigned char pad0C[8];
    unsigned char sprite[0x14];
    unsigned char active;
    unsigned char pad29[3];
    float lifetime;
    unsigned char pad30[0xC];
    unsigned char collisionEnabled;
    unsigned char pad3D[0x4F];
    unsigned char renderMode, renderFlags;
    unsigned char pad8E[2];
    Vec3 collisionImpulse;
    unsigned char pad9C[4];
    Vec3 position, rotation, velocity;
    float scale;
    unsigned char state;
    signed char phase, flightPhase;
    unsigned char recoveryKind;
};
struct GabyouActiveContext {
    unsigned char launched;
    unsigned char pad01[3];
    unsigned int timer, pauseTimer;
    unsigned char pad0C[0x70];
    unsigned int approachCounter;
    unsigned char pad80[0x18];
    void *ownerKart;
    void *hitKart;
    signed char request;
};
extern "C" {
extern const float lbl_806D6088, lbl_806D608C, lbl_806D6094, lbl_806D6098;
extern const float lbl_806D609C, lbl_806D60A0, lbl_806D60A4, lbl_806D60A8, lbl_806D60AC;
extern const char lbl_8032F994[], GabyouItem_TickActive_rodata_8032F9AC[];
void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, GabyouActiveView *, int);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
void Item_InitLaunchFromKart(float, float, GabyouActiveView *, const Vec3 *);
void ItemTracker_AcquireLock(GabyouActiveView *);
void ItemTracker_SetTrackPhase(GabyouActiveView *, int);
void ItemTracker_ReleaseLock(GabyouActiveView *);
void *ItemTracker_GetTargetKart(GabyouActiveView *);
int ItemHitRegistry_AddEntry(GabyouActiveView *);
unsigned char ItemHitRegistry_RemoveEntry(GabyouActiveView *, unsigned int, int *);
void Item_HomingScanAndSteer(GabyouActiveView *, float *, int);
int JointByName_GetWorldPosition(Vec3 *, void *, const char *);
void Item_DecayVelocityScalar(void *, float);
int ItemCollision_Check(GabyouActiveView *);
short ItemAlias_HitRemapLookup(int);
void RaceVoice_OnItemHitKart(void *, void *, int, int);
void RaceVoice_OnItemBlocked(void *, void *);
void RaceVoice_OnItemResult3(void *, void *);
void RaceVoice_OnItemResult4(void *, void *);
#ifdef __MWERKS__
void Item_ComputeYawRelativeApproach(Vec3 *, void *, Vec3, Vec3);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(Vec3 *, void *, Vec3 *, Vec3 *);
static inline void Item_ComputeYawRelativeApproach_ByValue(Vec3 *a0, void *a1, Vec3 a2, Vec3 a3) { Item_ComputeYawRelativeApproach(a0, a1, &a2, &a3); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
float Vec3_ToYaw(const Vec3 *);
void ItemHit_Dispatch(GabyouActiveView *, void *, int, int);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
int Item_CheckWallCollision(GabyouActiveView *, Vec3 *, Vec3 *);
#ifdef __MWERKS__
void Item_BounceOffWall(float, float, GabyouActiveView *, Vec3, unsigned int, signed char);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, GabyouActiveView *, Vec3 *, unsigned int, signed char);
static inline void Item_BounceOffWall_ByValue(float a4, float a5, GabyouActiveView *a0, Vec3 a1, unsigned int a2, signed char a3) { Item_BounceOffWall(a4, a5, a0, &a1, a2, a3); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
int Item_AdvanceFallingDrop(GabyouActiveView *, float, int *, float *);
#ifdef __MWERKS__
void DrawEffect_ItemHitBurst_Spawn(Vec3, Vec3, signed char);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitBurst_Spawn(Vec3 *, Vec3 *, signed char);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec3 a0, Vec3 a1, signed char a2) { DrawEffect_ItemHitBurst_Spawn(&a0, &a1, a2); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
void SoundMgr_PlaySE_Positional(unsigned int, Vec3, int);
void GetSpawnPosition(Vec3 *, float, float, float);
#ifdef __MWERKS__
float Item_ProbeForwardGroundPitch(Vec3, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec3 *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec3 a0, float a1, float a2, float a3) { return Item_ProbeForwardGroundPitch(&a0, a1, a2, a3); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
float Item_ProbeLateralGroundPitch(Vec3, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec3 *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec3 a0, float a1, float a2, float a3) { return Item_ProbeLateralGroundPitch(&a0, a1, a2, a3); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
float AngleStepTowards_Shortest(float, float, float);
void ItemObject_DecrementCategoryBudget(void *);
void SpriteSlot_Container_Free(void *);

void GabyouItem_TickActive(GabyouActiveView *item, GabyouActiveContext *context)
{
    Vec3 jointPosition;
    Vec3 wallNormal;
    int landed;
    float groundHeight;
    int collision;
    float groundPitch;
    float lateralPitch;
    switch (item->phase) {
    case 0:
        ++item->phase;
        item->flightPhase = 0;
        /* Initialization continues through the holding state. */
    case 1:
        switch (item->flightPhase) {
        case 0:
            context->launched = 0;
            item->active = 1;
            item->lifetime = 0.0f;
            ++item->flightPhase;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6088, lbl_806D609C, lbl_806D60A0, item, 1);
            if (FinalLapCoinJump_CheckActiveForObject(context->ownerKart))
                item->active = 0;
            else
                item->active = 1;
            switch (context->request) {
            case 1:
                item->active = 1;
                context->request = 0;
                context->launched = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, item, 0);
                ++item->phase;
                item->flightPhase = 0;
                break;
            case 2:
                context->request = 0;
                item->active = 0;
                item->state = 3;
                item->phase = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (item->flightPhase) {
        case 0:
            ItemTracker_AcquireLock(item);
            ItemTracker_SetTrackPhase(item, 1);
            item->renderFlags = 1;
            item->collisionEnabled = 1;
            context->timer = 900;
            context->pauseTimer = 0;
            ++item->flightPhase;
            ItemHitRegistry_AddEntry(item);
        case 1:
            Item_HomingScanAndSteer(item, &item->rotation.y, 1);
            break;
        case 2:
            break;
        default:
            break;
        }
        if (item->alias == 0x43)
            JointByName_GetWorldPosition(&jointPosition, item->sprite, lbl_8032F994);
        else
            JointByName_GetWorldPosition(&jointPosition, item->sprite, GabyouItem_TickActive_rodata_8032F9AC);
        item->velocity.y += lbl_806D6098;
        Item_DecayVelocityScalar(item, 3.0f);
        collision = ItemCollision_Check(item);
        switch (collision) {
        case 1: {
            RaceVoice_OnItemHitKart(context->ownerKart, ItemTracker_GetTargetKart(item),
                (short)ItemAlias_HitRemapLookup(item->alias), 0);
        }
        case 2:
            if (collision == 2)
                RaceVoice_OnItemBlocked(context->ownerKart, ItemTracker_GetTargetKart(item));
        case 3:
            if (collision == 3)
                RaceVoice_OnItemResult3(context->ownerKart, ItemTracker_GetTargetKart(item));
            if ((int)(unsigned char)item->flightPhase == 1 && collision == 3) {
                context->approachCounter = 0;
                Item_ComputeYawRelativeApproach(&item->velocity,
                    ItemTracker_GetTargetKart(item), item->position, item->velocity);
                item->rotation.y = Vec3_ToYaw(&item->velocity);
                ItemTracker_SetTrackPhase(item, 0);
                context->pauseTimer = 5;
                break;
            } else {
                if (collision == 1)
                    ItemHit_Dispatch(item, 0, 0, 0);
                context->hitKart = ItemTracker_GetTargetKart(item);
                ItemTracker_ReleaseLock(item);
                item->renderFlags = 0;
                item->state = 2;
                item->phase = 0;
                item->recoveryKind = 0;
                return;
            }
        case 4:
            RaceVoice_OnItemResult4(context->ownerKart, ItemTracker_GetTargetKart(item));
            context->hitKart = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->renderFlags = 0;
            item->state = 2;
            item->phase = 0;
            item->recoveryKind = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (context->pauseTimer == 0)
            ItemTracker_SetTrackPhase(item, 1);
        if ((int)item->renderFlags == 2) {
            ItemTracker_ReleaseLock(item);
            item->renderFlags = 0;
            Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->collisionImpulse);
            item->velocity.y = 2.0f;
            item->velocity.x *= 0.2f;
            item->velocity.z *= 0.2f;
            item->state = 2;
            item->phase = 0;
            item->recoveryKind = 4;
            return;
        }
        if (Item_CheckWallCollision(item, &wallNormal, 0))
            Item_BounceOffWall(lbl_806D60A8, lbl_806D6088, item, wallNormal, 0xAA, 3);
        if (Item_AdvanceFallingDrop(item, lbl_806D6088, &landed, &groundHeight)) {
            if (landed) {
                if ((int)(unsigned char)item->flightPhase == 1) {
                    DrawEffect_ItemHitBurst_Spawn(item->position, item->velocity, 3);
                    SoundMgr_PlaySE_Positional(0xAA, item->position, 0);
                    item->flightPhase = 2;
                }
                GetSpawnPosition(&item->velocity, lbl_806D6088, lbl_806D6088, lbl_806D6088);
                groundPitch = Item_ProbeForwardGroundPitch(item->position, item->rotation.y, lbl_806D60AC, lbl_806D6088);
                item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, groundPitch, lbl_806D608C);
                lateralPitch = Item_ProbeLateralGroundPitch(item->position, item->rotation.y, 5.0f, lbl_806D6088);
                item->rotation.z = AngleStepTowards_Shortest(item->rotation.z, lateralPitch, lbl_806D608C);
            }
        } else {
            ItemTracker_ReleaseLock(item);
            item->renderFlags = 0;
            item->state = 2;
            item->phase = 0;
            item->recoveryKind = 9;
            return;
        }
        if (ItemHitRegistry_RemoveEntry(item, context->timer, 0)) {
            ItemTracker_ReleaseLock(item);
            item->renderFlags = 0;
            ItemObject_DecrementCategoryBudget(item);
            SpriteSlot_Container_Free(item);
        }
        break;
    }
}
}

/* ---- GabyouItemUpdate.cpp ---- */
/* --- owned .rodata 0x8032F598..0x8032F994 (tools/own_data.py) --- */
extern "C" const unsigned int GabyouItem_Update_rodata_8032F598[255] = { 0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB };
/* Observed Gabyou item fields; no unobserved layout is asserted. */
struct GabyouUpdateContext {
    unsigned char matrixEnabled;
    unsigned char pad01[3];
    unsigned int timer04, timer08, timer0C, timer10;
    float tetherTime, tetherScale;
    unsigned char pad1C[0x74];
    unsigned char flag90;
};
struct GabyouUpdateItem {
    unsigned char pad00[8];
    int type;
    unsigned char pad0C[8];
    unsigned char sprite[0x14];
    unsigned char active;
    unsigned char pad29[3];
    float lifetime;
    unsigned char pad30[0xC];
    unsigned char flag3C;
    unsigned char pad3D[0xB];
    float matrix[12];
    unsigned char pad78[0x14];
    unsigned char category, categoryPhase;
    unsigned char pad8E[0x12];
    Vec3 position;
    float rotationX, rotationY, rotationZ;
    Vec3 velocity;
    float scale;
    signed char state, phase;
    unsigned char padCA;
    unsigned char kind;
    unsigned char padCC[0x20];
    GabyouUpdateContext context;
};
extern "C" {
extern const float lbl_806D6088, lbl_806D608C, lbl_806D6090;
extern const float lbl_806D6094, lbl_806D6098;
void SpriteSlot_InitNonLoop(void *, int);
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
void SpriteSlot_SetJointVisibilityByName(void *, const char *, int, int);
void ShellPile_Spawn(GabyouUpdateItem *, GabyouUpdateContext *);
void GetSpawnPosition(Vec3 *, float, float, float);
int Item_AdvanceTetherToJoint13(float, float, float, GabyouUpdateItem *, float *);
float BuildOrientationFromYaw(float);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Matrix4_Identity(float *);
void Mtx44_Scale_Uniform(float, float *, const float *);
void Matrix4_PreMultiplyRotZ(float, float *, const float *);
void Matrix4_PreMultiplyRotX(float, float *, const float *);
void Matrix4_PreMultiplyRotY(float, float *, const float *);
void Mtx44_Translate(float *, const float *, const Vec3 *);
void DbgScene_CopyMatrix3x4Transpose(float *, const float *);

static inline void Retire(GabyouUpdateItem *item)
{
    item->active = 0;
    item->state = 3;
    item->phase = 0;
}
static inline bool DecayLifetime(GabyouUpdateItem *item, float decay)
{
    float minimum = 0.0f;
    item->lifetime -= decay;
    if (item->lifetime < minimum)
        return true;
    return false;
}
static inline void ApplyGravityAndTurn(GabyouUpdateItem *item, float turn)
{
    item->velocity.y += -0.1f;
    item->rotationX = BuildOrientationFromYaw(turn + item->rotationX);
}
static inline void TickExpiry(GabyouUpdateItem *item, GabyouUpdateContext *context, int kind)
{
    switch (item->phase) {
    case 0:
        if (kind != 5)
            context->timer04 = 10;
        else
            context->timer04 = 0;
        ++item->phase;
        break;
    case 1:
        break;
    }
    if (context->timer04 == 0) {
        if (DecayLifetime(item, lbl_806D6090)) {
            Retire(item);
            return;
        }
    }
    Item_DecayVelocityScalar(item, lbl_806D6094);
    if ((int)item->kind == 9) {
        ApplyGravityAndTurn(item, 0.087266445f);
    }
}

void GabyouItem_Update(GabyouUpdateItem *item)
{
    GabyouUpdateContext *context = &item->context;
    const char *names = (const char *)GabyouItem_Update_rodata_8032F598;
    float matrix[16];
    switch (item->state) {
    case 0:
        context->flag90 = 1;
        if (item->type == 0x43)
            SpriteSlot_InitNonLoop(item->sprite, 0x47);
        else
            SpriteSlot_InitNonLoop(item->sprite, 0x48);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(item->sprite, 1);
        context->matrixEnabled = 1;
        if (item->type == 0x43) {
            SpriteSlot_SetJointVisibilityByName(item->sprite, names + 0x428, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(item->sprite, names + 0x43C, 0x10, 1);
        } else {
            SpriteSlot_SetJointVisibilityByName(item->sprite, names + 0x450, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(item->sprite, names + 0x464, 0x10, 1);
        }
        item->category = 4;
        item->categoryPhase = 0;
        item->state = 1;
        item->phase = 0;
        /* fall through */
    case 1:
        GabyouItem_TickActive((GabyouActiveView *)item, (GabyouActiveContext *)context);
        break;
    case 2:
        switch ((signed char)item->kind) {
        case 0:
            ShellPile_Spawn(item, context);
            SoundMgr_PlaySE_Positional(0xC9, item->position, 0);
            Retire(item);
            break;
        case 3:
            switch (item->phase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D6088, lbl_806D6088, lbl_806D6088);
                item->flag3C = 0;
                context->tetherTime = 0.0f;
                context->tetherScale = item->scale;
                ++item->phase;
                break;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(context->tetherScale, lbl_806D608C, lbl_806D608C, item, &context->tetherTime) != 0)
                Retire(item);
            break;
        case 4:
            ShellPile_Spawn(item, context);
            SoundMgr_PlaySE_Positional(0xC9, item->position, 0);
            Retire(item);
            break;
        case 9:
            TickExpiry(item, context, (signed char)item->kind);
            break;
        case 5:
            TickExpiry(item, context, (signed char)item->kind);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    if (context->matrixEnabled != 0) {
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(item->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(item->rotationZ, matrix, matrix);
        Matrix4_PreMultiplyRotX(item->rotationX, matrix, matrix);
        Matrix4_PreMultiplyRotY(item->rotationY, matrix, matrix);
        Vec3 matrixPosition = item->position;
        Mtx44_Translate(matrix, matrix, &matrixPosition);
        DbgScene_CopyMatrix3x4Transpose(item->matrix, matrix);
    }
    if (context->timer04 != 0) --context->timer04;
    if (context->timer08 != 0) --context->timer08;
    if (context->timer0C != 0) --context->timer0C;
    if (context->timer10 != 0) --context->timer10;
}
}

