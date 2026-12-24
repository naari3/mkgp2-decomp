/* ASM-derived partial ABI views; Ghidra types were unavailable.
 * Only GabyouItem_ReturnToHandTick, .text [800FA3D8,800FA6DC).
 * TransformVec3 takes its third vector by value (caller-owned copy).
 * Text and automatic EH/index match exactly. Keep the selected radius in
 * the scale expression so it remains a temporary across the magnitude call.
 */
#include "game/voice/RaceVoice.h"
#include "game/GameIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/Mtx_TransposeToMtx44.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/clGame.h"
struct GabyouReturnMatrix { float m[4][4]; };
struct GabyouReturnTable { float value[11]; };
extern "C" {
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
struct KartDriver;
int KartCharacterParam_GetIdentityIndex(struct KartDriver *);
float KartFxParam_GetConst1p5(void *);
void Item_DecayVelocityScalar(struct ItemObject *, float);
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *);
extern const GabyouReturnTable g_gabyouReturnRadius = { { 3.5f, 4.0f, 2.5f, 3.0f, 3.5f, 3.0f, 3.0f, 3.0f, 4.0f, 4.0f, 2.0f } };

/* Complete ASM-derived flight/lock-on state machine. Ghidra unavailable.
 * Views are local to this TU and describe only observed fields.
 * Vec value arguments use the native C++ ABI and compiler-owned copies.
 * Text and compiler-owned EH match the target exactly. */
extern "C" {
#ifdef __MWERKS__
void Item_BendVelocityByGroundProbe(Vec *,Vec,float,float,float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(Vec *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(Vec *vel, Vec pos, float yaw, float speed, float pitch) { Item_BendVelocityByGroundProbe(vel, &pos, yaw, speed, pitch); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
#ifdef __MWERKS__
void KartDriver_TransformWorldToLocalY0(Vec *,Vec,struct KartDriver *);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_TransformWorldToLocalY0(Vec *, Vec *, struct KartDriver *);
static inline void KartDriver_TransformWorldToLocalY0_ByValue(Vec *out, Vec world, struct KartDriver *kart) { KartDriver_TransformWorldToLocalY0(out, &world, kart); }
#define KartDriver_TransformWorldToLocalY0 KartDriver_TransformWorldToLocalY0_ByValue
#endif
struct SpriteSlot;
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *,int);
ItemObject *ItemObject_AllocGabyou();
void Item_RenderFlyingFromKart(ItemObject *,void *,int,float,float,float);
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *);
void Item_InitLaunchFromKart(float, float, ItemObject *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec position, float *height, int hit) { return ItemObject_GetGroundTypeAt(&position, height, hit); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
void Item_AccelClampVelocity(ItemObject *,float,float);
void Item_HomingScanAndSteer(ItemObject *,float *,int);
void Item_DecayVelocityScalar(struct ItemObject *, float);
int ItemCollision_Check(ItemObject *);
#include "game/ItemAlias.h"
void ItemHit_Dispatch(ItemObject *,int,int,int);
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#ifdef __MWERKS__
void Item_ComputeYawRelativeApproach(Vec *,struct KartDriver *,Vec,Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(Vec *, struct KartDriver *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(Vec *out, struct KartDriver *kart, Vec position, Vec direction) { Item_ComputeYawRelativeApproach(out, kart, &position, &direction); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
struct Vec;
int Item_CheckWallCollision(ItemObject *,Vec *,struct Vec *);
int Item_AdvanceProjectileSimple(float, float, ItemObject *, float *);
double sin(double);
int Item_AdvanceFallingDrop(ItemObject *, float, int *, float *);
#ifdef __MWERKS__
void DrawEffect_ItemHitOriented_Spawn(Vec,Vec,int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitOriented_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
#ifdef __MWERKS__
float Item_ProbeForwardGroundPitch(Vec,float,float,float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment) { return Item_ProbeForwardGroundPitch(&origin, yaw, distance, heightAdjustment); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
}

static void InitializeParticle(DrawEffect *effect, ItemObject *item, ItemWorkCommon *context, int kind, float angle)
{
    Vec velocity;
    effect->variant=1;
    Vec3_Copy(&effect->pos,&item->position);
    GetSpawnPosition(&velocity,0.0f,0.0f,Rand_RangeFloat(1.0f,1.5f));
    if(kind==0) {
        Vec2_RotateX(&velocity,&velocity,0.017453289f*Rand_RangeFloat((-90.0f),(-30.0f)));
        Vec2_RotateY(&velocity,&velocity,0.017453289f*Rand_RangeFloat((-180.0f),180.0f));
    } else if(kind==1) {
        GetSpawnPosition(&velocity,0.0f,0.0f,0.0f);
    } else if(kind==2) {
        Vec2_RotateX(&velocity,&velocity,0.017453289f*Rand_RangeFloat((-90.0f),(-30.0f)));
        Vec2_RotateY(&velocity,&velocity,BuildOrientationFromYaw(0.017453289f*Rand_RangeFloat(90.0f,270.0f)+angle));
    } else {
        Vec2_RotateY(&velocity,&velocity,0.017453289f*Rand_RangeFloat((-180.0f),180.0f));
        Vec2_RotateX(&velocity,&velocity,BuildOrientationFromYaw(0.017453289f*Rand_RangeFloat(30.0f,90.0f)+item->rotation.x));
        Vec2_RotateY(&velocity,&velocity,item->rotation.y);
    }
    Vec3_Copy(&effect->vel,&velocity);
    effect->driver=context->target;
    if(kind==1) effect->target=(unsigned char *)item->hitBy;
}
/* Tick state dispatch. Local views contain only the observed object fields. */
extern "C" {
void SpriteSlot_InitNonLoop(struct SpriteSlot *, int);
int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
void Item_DecayVelocityScalar(struct ItemObject *, float);
void ItemObject_DecrementCategoryBudget(ItemObject *);
#ifdef __MWERKS__
void SpriteSlot_SetTransform(struct SpriteSlot *, Vec, Vec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(struct SpriteSlot *slot, Vec position, Vec rotation, float scale) { SpriteSlot_SetTransform(slot, &position, &rotation, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void MarkFinished(ItemObject *item) {
    item->sprite.animated = 0;
    item->state = ITEM_STATE_DONE;
    item->step = ITEM_STEP_SETUP;
}
static inline bool TickDecayLifetime(ItemObject *item, float decay) {
    item->sprite.alpha -= decay;
    if (item->sprite.alpha < 0.0f) return true;
    return false;
}
static void GabyouItem_SpinDown(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        context->timers[0] = 10;
        context->u18.spin = 0.34906578f;
        item->sprite.castShadow = 0;
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (context->timers[0] == 0) {
        if (TickDecayLifetime(item, 0.05f)) {
            MarkFinished(item);
            return;
        }
    }
    context->u18.spin *= 0.8f;
    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, 1.570796f, 0.17453289f);
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, context->u14.angle, context->u18.spin);
    Item_DecayVelocityScalar(item, 2.0f);
}

static void GabyouItem_OrbitBack(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&context->anchor, &item->position, &item->hitBy->position);
        context->timers[0] = 30;
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    Item_DecayVelocityScalar(item, 2.0f);
    if (Item_OrbitAnchorKart(item, &context->anchor, context->timers[0], 0.26179934f, 0.26179934f))
        MarkFinished(item);
}

static void GabyouItem_TetherToKart(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        context->u14.angle = 0.0f;
        context->u18.tetherScale = item->scale;
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (Item_AdvanceTetherToJoint13(context->u18.tetherScale, 0.087266445f, 0.087266445f, item, &context->u14.angle))
        MarkFinished(item);
}

void GabyouItem_ReturnToHandTick(ItemObject *item, ItemWorkCommon *context)
{
    GabyouReturnMatrix world;
    GabyouReturnMatrix inverse;
    GabyouReturnTable radius;
    Vec hand;
    float yaw;
    Mtx_TransposeToMtx44(world.m, KartDriver_GetJointByIdx(context->target, 15));
    Mtx44_GetTranslation_ColMajor(&hand, world.m);
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        yaw = Vec3_ToYaw(&item->velocity);
        for (;;) {
            if (FAbs_FloatAsDouble(Vec3_HorizontalYawTo(&item->position, &hand) - yaw) < 1.570796f)
                break;
            Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
        }
        Mtx44_Inverse_GaussJordan(inverse.m, world.m);
        Mtx44_TransformVec3(&context->anchor, inverse.m, item->position);
        if (context->anchor.y < 0.0f)
            context->anchor.y = 0.0f;
        float reciprocal = 1.0f / Vec3_Magnitude_Wrapper(&context->anchor);
        Vec3_Scale(5.0f * reciprocal, &context->anchor, &context->anchor);
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        context->timers[0] = 30;
        item->sprite.castShadow = 0;
        ++item->step;
        break;
    }
    case ITEM_STEP_RUN: break;
    }
    radius = g_gabyouReturnRadius;
    Vec3_Scale((1.0f / Vec3_Magnitude_Wrapper(&context->anchor)) *
        radius.value[KartCharacterParam_GetIdentityIndex(context->target)], &context->anchor, &context->anchor);
    if (context->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            return;
        }
    }
    Item_DecayVelocityScalar(item, KartFxParam_GetConst1p5(context->target));
    Mtx44_TransformVec3(&item->position, world.m, context->anchor);
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y,
        Vec3_HorizontalYawTo(&item->position, &hand), 0.17453289f);
    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x,
        BuildOrientationFromYaw(1.570796f + Vec3_PitchTo(&item->position, &hand)), 0.17453289f);
    if (FinalLapCoinJump_CheckActiveForObject(context->target)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
}
}

/* Fall recovery state. Layouts describe only fields observed in this function. */
extern "C" {
void Item_DecayVelocityScalar(struct ItemObject *, float);
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *);

static inline bool DecayLifetime(ItemObject *item, float decay)
{
    item->sprite.alpha -= decay;
    if (item->sprite.alpha < 0.0f)
        return true;
    return false;
}

void GabyouItem_FallRecoveryTick(ItemObject *item, ItemWorkCommon *context)
{
    Vec initialKartPosition;
    Vec currentKartPosition;
    float height;
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        ItemObject_GetGroundTypeAt(item->position, &context->u14.groundY, 0);
        if ((int)item->mode != 5)
            context->timers[0] = 10;
        else
            context->timers[0] = 0;
        if ((int)item->mode == 8)
            item->velocity.y = 0.0f;
        if (context->target) {
            Mtx44_GetTranslation_RowMajor(&initialKartPosition, KartDriver_GetKartRootMtx(context->target));
            Vec3_Subtract_DestFirst(&context->anchor, &item->position, &initialKartPosition);
            Vec3_Copy(&context->vel, &item->velocity);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        }
        ++item->step;
        break;
    }
    case ITEM_STEP_RUN:
        break;
    }
    if (context->timers[0] == 0) {
        if (DecayLifetime(item, 0.05f)) {
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            return;
        }
    }
    if (!context->target) {
        if ((int)item->mode != 8)
            item->velocity.y += (-0.1f);
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0) != 0) {
            item->position.y += height - context->u14.groundY;
            context->u14.groundY = height;
        }
    } else {
        context->vel.y += (-0.1f);
        Vec3_Add_DestFirst(&context->anchor, &context->anchor, &context->vel);
        Mtx44_GetTranslation_RowMajor(&currentKartPosition, KartDriver_GetKartRootMtx(context->target));
        Vec3_Add_DestFirst(&item->position, &currentKartPosition, &context->anchor);
    }
    switch ((signed char)item->mode) {
    case 1:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case 4:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case 9:
        item->rotation.x = BuildOrientationFromYaw(0.17453289f + item->rotation.x);
        break;
    case 8:
    default:
        break;
    }
    Item_DecayVelocityScalar(item, 2.0f);
    if (FinalLapCoinJump_CheckActiveForObject(context->target))
        item->sprite.animated = 0;
    else
        item->sprite.animated = 1;
}
}

static inline void Gabyou_React(ItemObject *item, int mode)
{
    item->state = ITEM_STATE_REACT;
    item->step = ITEM_STEP_SETUP;
    item->mode = mode;
}
#define PARTICLES(kind,angle) for(i=0;i<8;++i) { DrawEffect *effect=DrawEffect_SpawnDirect(Effect_HitFlash_Update); if(effect) InitializeParticle(effect,item,context,kind,angle); }
extern "C" void GabyouItem_FlightAndLockOnTick(ItemObject *item,ItemWorkCommon *context)
{
    Vec hand,wall;
    int alive,hitGround,i;
    float height,angle;
    switch(item->step) {
    case ITEM_STEP_SETUP:
        if(item->variant) {
            Item_BendVelocityByGroundProbe(&item->velocity,item->position,item->rotation.y,10.0f,0.0f);
            KartDriver_TransformWorldToLocalY0(&item->position,item->position,context->driver);
            item->scale=2.0f;
            item->sprite.alpha=1.0f;
            item->sprite.animated=1;
            item->step=2;
            item->subStep=0;
            return;
        }
        ++item->step;
        item->subStep=0;
    case ITEM_STEP_RUN:
        switch(item->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite,1);
            context->child=ItemObject_AllocGabyou();
            item->sprite.animated=1;
            item->sprite.alpha=0.0f;
            ++item->subStep;
        case 1:
            Item_RenderFlyingFromKart(item,context->child,1,0.0f,0.0f,0.9f);
            if(FinalLapCoinJump_CheckActiveForObject(context->driver)) item->sprite.animated=0; else item->sprite.animated=1;
            switch(context->launch) {
            case 1:
                item->sprite.animated=1;
                context->launch=0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite,0);
                SpriteSlot_Container_Free(context->child);
                context->child=0;
                Item_InitLaunchFromKart(10.0f, 0.0f, item, 0);
                ++item->step;
                item->subStep=0;
                break;
            case 2:
                context->launch=0;
                SpriteSlot_Container_Free(context->child);
                context->child=0;
                item->sprite.animated=0;
                item->state=ITEM_STATE_DONE;
                item->step=ITEM_STEP_SETUP;
                break;
            }
        }
        return;
    case 2:
        switch(item->subStep) {
        case 3:
        case 4:
            break;
        case 0:
            ItemTracker_AcquireLock(item);
            ItemTracker_SetTrackPhase(item,1);
            item->hitState=1;
            item->sprite.castShadow=1;
            ItemObject_GetGroundTypeAt(item->position,&context->u14.groundY,0);
            context->u14.groundY=item->position.y-context->u14.groundY;
            context->timers[0]=30;
            context->timers[1]=0;
            context->timers[2]=0;
            ++item->subStep;
        case 1:
            Item_AccelClampVelocity(item,g_ccClass==CCCLASS_50?6.0f:6.0f,g_ccClass==CCCLASS_50?1.0f:2.0f);
            RaceVoice_OnItemMove(&item->position);
            Item_HomingScanAndSteer(item,&item->rotation.y,1);
            if(context->timers[0]==0) ++item->subStep;
            break;
        case 2:
            item->velocity.y+=(-0.05f);
            Item_HomingScanAndSteer(item,&item->rotation.y,1);
            break;
        }
        Item_DecayVelocityScalar(item,2.0f);
        switch(ItemCollision_Check(item)) {
        case 1: {
            RaceVoice_OnItemHitKart(context->driver,ItemTracker_GetTargetKart(item),(short)ItemAlias_HitRemapLookup(item->kind),0);
            ItemHit_Dispatch(item,0,0,0);
            context->target=ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState=0;
            SoundMgr_PlaySE_Positional(0x84,item->position,0);
            PARTICLES(0,0.0f)
            Mtx44_GetTranslation_RowMajor(&hand,KartDriver_GetJointByIdx(context->target,15));
            if(Vec3_DistanceSqrt(&item->position,&hand)<20.0f) {Gabyou_React(item, 0); return;}
            item->velocity.y=2.0f;
            item->velocity.x*=0.2f;
            item->velocity.z*=0.2f;
            Gabyou_React(item, 1);
            return;
        }
        case 2:
            RaceVoice_OnItemBlocked(context->driver,ItemTracker_GetTargetKart(item));
            context->target=ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState=0;
            SoundMgr_PlaySE_Positional(0x84,item->position,0);
            item->velocity.y=2.0f;
            item->velocity.x*=0.2f;
            item->velocity.z*=0.2f;
            Gabyou_React(item, 1);
            return;
        case 3:
            RaceVoice_OnItemResult3(context->driver,ItemTracker_GetTargetKart(item));
            context->homing=0;
            Item_ComputeYawRelativeApproach(&item->velocity,ItemTracker_GetTargetKart(item),item->position,item->velocity);
            item->rotation.y=Vec3_ToYaw(&item->velocity);
            ItemTracker_SetTrackPhase(item,0);
            context->timers[2]=5;
            break;
        case 4:
            RaceVoice_OnItemResult4(context->driver,ItemTracker_GetTargetKart(item));
            context->target=ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState=0;
            Gabyou_React(item, 3);
            return;
        case 5: ItemTracker_SetTrackPhase(item,1); break;
        }
        if(context->timers[2]==0) ItemTracker_SetTrackPhase(item,1);
        if(item->hitState==2) {
            ItemTracker_ReleaseLock(item);
            i=0;
            item->hitState=0;
            if(item->hitSource==1) {
                SoundMgr_PlaySE_Positional(0x84,item->position,0);
                PARTICLES(0,0.0f)
                Vec3_Add_DestFirst(&item->velocity,&item->velocity,&item->hitImpulse);
                item->velocity.y=2.0f;
                item->velocity.x*=0.1f;
                item->velocity.z*=0.1f;
                Gabyou_React(item, 4);
                return;
            }
            for(;i<8;++i) { DrawEffect *effect=DrawEffect_SpawnDirect(Effect_HitFlash_Update); if(effect) InitializeParticle(effect,item,context,1,0.0f); }
            Gabyou_React(item, 6);
            return;
        }
        if(Item_CheckWallCollision(item,&wall,0)) {
            GetSpawnPosition(&item->velocity,0.0f,0.0f,0.0f);
            if(item->subStep==1 || item->subStep==2) {
                ItemTracker_ReleaseLock(item);
                item->hitState=0;
                context->u14.groundY=Vec3_ToYaw(&wall);
                SoundMgr_PlaySE_Positional(0x84,item->position,0);
                angle=context->u14.groundY;
                PARTICLES(2,angle)
                Gabyou_React(item, 7);
                return;
            }
        }
        if(item->subStep==1) {
            alive=Item_AdvanceProjectileSimple(15.0f, 15.0f, item, &context->u14.groundY);
            item->rotation.x=AngleStepTowards_Shortest(item->rotation.x,1.570796f+Vec3_ToPitch(&item->velocity),0.17453289f);
        } else {
            if(item->subStep!=4) angle=5.0f*(float)sin(item->rotation.x);
            else angle=0.0f;
            alive=Item_AdvanceFallingDrop(item, angle, &hitGround, &height);
            if(alive) switch(item->subStep) {
            case 2:
                item->rotation.x=AngleStepTowards_Shortest(item->rotation.x,1.570796f+Vec3_ToPitch(&item->velocity),0.17453289f);
                if(hitGround) {
                    SoundMgr_PlaySE_Positional(0x84,item->position,0);
                    context->u14.groundY=Vec3_Magnitude_Wrapper(&item->velocity);
                    GetSpawnPosition(&item->velocity,0.0f,0.0f,0.5f*context->u14.groundY);
                    Vec2_RotateY(&item->velocity,&item->velocity,item->rotation.y);
                    ++item->subStep;
                    return;
                }
                break;
            case 3: {
                float groundPitch;
                item->position.y=angle*item->scale+height;
                if(context->timers[1]==0) {
                    DrawEffect_ItemHitOriented_Spawn(item->position,item->velocity,2);
                    context->timers[1]=3;
                }
                groundPitch=BuildOrientationFromYaw(3.141592f+Item_ProbeForwardGroundPitch(item->position,item->rotation.y,5.0f,item->position.y-height));
                item->rotation.x=AngleStepForward_OrSnap(item->rotation.x,groundPitch,0.17453289f);
                if(item->rotation.x==groundPitch) {
                    PARTICLES(3,0.0f)
                    GetSpawnPosition(&item->velocity,0.0f,0.0f,0.6f*context->u14.groundY);
                    Vec2_RotateY(&item->velocity,&item->velocity,item->rotation.y);
                    ++item->subStep;
                    return;
                }
                break;
            }
            case 4:
                item->position.y=height;
                if(context->timers[1]==0) {
                    DrawEffect_ItemHitOriented_Spawn(item->position,item->velocity,2);
                    context->timers[1]=3;
                }
                item->rotation.x=BuildOrientationFromYaw(3.141592f+Item_ProbeForwardGroundPitch(item->position,item->rotation.y,5.0f,0.0f));
                Vec3_Scale(0.85f, &item->velocity, &item->velocity);
                item->velocity.y=0.0f;
                if(Vec3_Magnitude_Wrapper(&item->velocity)<0.3f) {
                    ItemTracker_ReleaseLock(item);
                    item->hitState=0;
                    GetSpawnPosition(&item->velocity,0.0f,0.0f,0.0f);
                    Gabyou_React(item, 8);
                    return;
                }
                break;
            }
        }
        if(!alive) {ItemTracker_ReleaseLock(item); item->hitState=0; Gabyou_React(item, 9);}
        break;
    }
}

void GabyouItem_Tick(ItemObject *item) {
    ItemWorkCommon *context = (ItemWorkCommon *)item->work;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&item->sprite, 0x51);
        item->hitPriority = 2;
        item->hitState = 0;
        item->state = ITEM_STATE_ACTIVE;
        item->step = ITEM_STEP_SETUP;
    case ITEM_STATE_ACTIVE:
        GabyouItem_FlightAndLockOnTick(item, context);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case 0: GabyouItem_ReturnToHandTick(item, context); break;
        case 1: GabyouItem_FallRecoveryTick(item, context); break;
        case 3:
            GabyouItem_TetherToKart(item, context);
            break;
        case 4: GabyouItem_FallRecoveryTick(item, context); break;
        case 6:
            GabyouItem_OrbitBack(item, context);
            break;
        case 7:
            GabyouItem_SpinDown(item, context);
            break;
        case 8: GabyouItem_FallRecoveryTick(item, context); break;
        case 9: GabyouItem_FallRecoveryTick(item, context); break;
        default: break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    SpriteSlot_SetTransform(&item->sprite, item->position, item->rotation, item->scale);
    if (context->timers[0] != 0) --context->timers[0];
    if (context->timers[1] != 0) --context->timers[1];
    if (context->timers[2] != 0) --context->timers[2];
    if (context->timers[3] != 0) --context->timers[3];
}
}
