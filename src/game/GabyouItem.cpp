/* ASM-derived partial ABI views; Ghidra types were unavailable.
 * Only GabyouItem_ReturnToHandTick, .text [800FA3D8,800FA6DC).
 * TransformVec3 takes its third vector by value (caller-owned copy).
 * Text and automatic EH/index match exactly. Keep the selected radius in
 * the scale expression so it remains a temporary across the magnitude call.
 */
#include "game/voice/RaceVoice.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/clGame.h"
struct GabyouReturnMatrix { float m[16]; };
struct GabyouReturnTable { float value[11]; };
struct GabyouReturnContext {
    unsigned char pad00[4]; unsigned int timer;
    unsigned char pad08[0x2C]; Vec localPosition;
    unsigned char pad40[0x5C]; void *kart;
};
extern "C" {
void Mtx_TransposeToMtx44(GabyouReturnMatrix *, const void *);
void Mtx44_GetTranslation_ColMajor(Vec *, const GabyouReturnMatrix *);
float Vec3_ToYaw(const Vec *);
float Vec3_HorizontalYawTo(const Vec *, const Vec *);
double FAbs_FloatAsDouble(float);
void Vec3_Subtract_DestFirst(Vec *, const Vec *, const Vec *);
void Mtx44_Inverse_GaussJordan(GabyouReturnMatrix *, const GabyouReturnMatrix *);
#ifdef __MWERKS__
void Mtx44_TransformVec3(Vec *, const GabyouReturnMatrix *, Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, const GabyouReturnMatrix *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *a0, const GabyouReturnMatrix *a1, Vec a2) { Mtx44_TransformVec3(a0, a1, &a2); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
float Vec3_Magnitude_Wrapper(const Vec *);
void Vec3_Scale(float, Vec *, const Vec *);
void GetSpawnPosition(Vec *, float, float, float);
int KartCharacterParam_GetIdentityIndex(void *);
float KartFxParam_GetConst1p5(void *);
void Item_DecayVelocityScalar(void *, float);
float AngleStepTowards_Shortest(float, float, float);
float Vec3_PitchTo(const Vec *, const Vec *);
float BuildOrientationFromYaw(float);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
extern const GabyouReturnTable g_gabyouReturnRadius = { { 3.5f, 4.0f, 2.5f, 3.0f, 3.5f, 3.0f, 3.0f, 3.0f, 4.0f, 4.0f, 2.0f } };

/* Complete ASM-derived flight/lock-on state machine. Ghidra unavailable.
 * Views are local to this TU and describe only observed fields.
 * Vec value arguments use the native C++ ABI and compiler-owned copies.
 * Text and compiler-owned EH match the target exactly. */
struct FlightContext {
    unsigned char pad00[4]; unsigned int timer,effectTimer,trackTimer;
    unsigned char pad10[4]; float ground;
    unsigned char pad18[0x44]; void *sprite;
    unsigned char pad60[0x1C]; unsigned int homing;
    unsigned char pad80[0x18]; void *kart,*target; signed char command;
};
struct FlightEffect {
    unsigned char pad00[0x10]; int enabled; unsigned char pad14[0x78];
    Vec position; unsigned char pad98[0xC]; Vec velocity;
    unsigned char padB0[0x1C]; int id;
    unsigned char padD0[0x4C]; void *target;
};
extern "C" {
#ifdef __MWERKS__
void Item_BendVelocityByGroundProbe(Vec *,Vec,float,float,float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(Vec *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(Vec *a0, Vec a1, float a2, float a3, float a4) { Item_BendVelocityByGroundProbe(a0, &a1, a2, a3, a4); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
#ifdef __MWERKS__
void KartDriver_TransformWorldToLocalY0(Vec *,Vec,void *);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_TransformWorldToLocalY0(Vec *, Vec *, void *);
static inline void KartDriver_TransformWorldToLocalY0_ByValue(Vec *a0, Vec a1, void *a2) { KartDriver_TransformWorldToLocalY0(a0, &a1, a2); }
#define KartDriver_TransformWorldToLocalY0 KartDriver_TransformWorldToLocalY0_ByValue
#endif
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *,int);
void *ItemObject_AllocGabyou();
void Item_RenderFlyingFromKart(ItemObject *,void *,int,float,float,float);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
void SpriteSlot_Container_Free(void *);
void Item_InitLaunchFromKart(float, float, ItemObject *, int);
void ItemTracker_AcquireLock(ItemObject *);
void ItemTracker_SetTrackPhase(ItemObject *,int);
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(Vec,float *,int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
void Item_AccelClampVelocity(ItemObject *,float,float);
void Item_HomingScanAndSteer(ItemObject *,float *,int);
void Item_DecayVelocityScalar(void *, float);
int ItemCollision_Check(ItemObject *);
short ItemAlias_HitRemapLookup(int);
void *ItemTracker_GetTargetKart(ItemObject *);
void ItemHit_Dispatch(ItemObject *,int,int,int);
void ItemTracker_ReleaseLock(ItemObject *);
void SoundMgr_PlaySE_Positional(int,Vec,int);
void Effect_HitFlash_Update(void *);
FlightEffect *DrawEffect_SpawnDirect(void (*)(void *));
void Vec3_Copy(Vec *,const Vec *);
float Rand_RangeFloat(float,float);
void GetSpawnPosition(Vec *,float,float,float);
void Vec2_RotateX(Vec *,const Vec *,float);
void Vec2_RotateY(Vec *,const Vec *,float);
void Mtx44_GetTranslation_RowMajor(Vec *,void *);
float Vec3_DistanceSqrt(const Vec *,const Vec *);
#ifdef __MWERKS__
void Item_ComputeYawRelativeApproach(Vec *,void *,Vec,Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(Vec *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(Vec *a0, void *a1, Vec a2, Vec a3) { Item_ComputeYawRelativeApproach(a0, a1, &a2, &a3); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
float Vec3_ToYaw(const Vec *);
void Vec3_Add_DestFirst(Vec *,const Vec *,const Vec *);
int Item_CheckWallCollision(ItemObject *,Vec *,void *);
float BuildOrientationFromYaw(float);
int Item_AdvanceProjectileSimple(float, float, ItemObject *, float *);
float Vec3_ToPitch(const Vec *);
float AngleStepTowards_Shortest(float,float,float);
double sin(double);
int Item_AdvanceFallingDrop(ItemObject *, float, int *, float *);
float Vec3_Magnitude_Wrapper(const Vec *);
#ifdef __MWERKS__
void DrawEffect_ItemHitOriented_Spawn(Vec,Vec,int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec a0, Vec a1, int a2) { DrawEffect_ItemHitOriented_Spawn(&a0, &a1, a2); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
#ifdef __MWERKS__
float Item_ProbeForwardGroundPitch(Vec,float,float,float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec a0, float a1, float a2, float a3) { return Item_ProbeForwardGroundPitch(&a0, a1, a2, a3); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
float AngleStepForward_OrSnap(float,float,float);
void Vec3_Scale(float, Vec *, const Vec *);
}

static void InitializeParticle(FlightEffect *effect, ItemObject *item, FlightContext *context, int kind, float angle)
{
    Vec velocity;
    effect->enabled=1;
    Vec3_Copy(&effect->position,&item->position);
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
    Vec3_Copy(&effect->velocity,&velocity);
    effect->target=context->target;
    if(kind==1) effect->id=(int)item->hitBy;
}
/* Tick state dispatch. Local views contain only the observed object fields. */
struct GabyouTickContext {
    unsigned char pad00[4];
    unsigned int timer, timer8, timerC, timer10;
    float tetherAngle, tetherStep;
    unsigned char pad1C[0x18];
    Vec anchorOffset;
};
extern "C" {
void SpriteSlot_InitNonLoop(void *, int);
void GetSpawnPosition(Vec *, float, float, float);
void Vec3_Subtract_DestFirst(Vec *, const Vec *, const Vec *);
void Vec3_Add_DestFirst(Vec *, const Vec *, const Vec *);
int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
void Item_DecayVelocityScalar(void *, float);
float AngleStepTowards_Shortest(float, float, float);
void ItemObject_DecrementCategoryBudget(ItemObject *);
#ifdef __MWERKS__
void SpriteSlot_SetTransform(void *, Vec, Vec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *a0, Vec a1, Vec a2, float a3) { SpriteSlot_SetTransform(a0, &a1, &a2, a3); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void MarkFinished(ItemObject *item) {
    item->sprite.animated = 0;
    item->state = 3;
    item->step = 0;
}
static inline bool TickDecayLifetime(ItemObject *item, float decay) {
    float minimum = 0.0f;
    item->sprite.alpha -= decay;
    if (item->sprite.alpha < minimum) return true;
    return false;
}
static void GabyouItem_SpinDown(ItemObject *item, GabyouTickContext *context)
{
    switch (item->step) {
    case 0:
        context->timer = 10;
        context->tetherStep = 0.34906578f;
        item->sprite.castShadow = 0;
        ++item->step;
        break;
    case 1: break;
    }
    if (context->timer == 0) {
        if (TickDecayLifetime(item, 0.05f)) {
            MarkFinished(item);
            return;
        }
    }
    context->tetherStep *= 0.8f;
    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, 1.570796f, 0.17453289f);
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, context->tetherAngle, context->tetherStep);
    Item_DecayVelocityScalar(item, 2.0f);
}

static void GabyouItem_OrbitBack(ItemObject *item, GabyouTickContext *context)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&context->anchorOffset, &item->position, &item->hitBy->position);
        context->timer = 30;
        ++item->step;
        break;
    case 1: break;
    }
    Item_DecayVelocityScalar(item, 2.0f);
    if (Item_OrbitAnchorKart(item, &context->anchorOffset, context->timer, 0.26179934f, 0.26179934f))
        MarkFinished(item);
}

static void GabyouItem_TetherToKart(ItemObject *item, GabyouTickContext *context)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        context->tetherAngle = 0.0f;
        context->tetherStep = item->scale;
        ++item->step;
        break;
    case 1: break;
    }
    if (Item_AdvanceTetherToJoint13(context->tetherStep, 0.087266445f, 0.087266445f, item, &context->tetherAngle))
        MarkFinished(item);
}

void GabyouItem_ReturnToHandTick(ItemObject *item, GabyouReturnContext *context)
{
    GabyouReturnMatrix world;
    GabyouReturnMatrix inverse;
    GabyouReturnTable radius;
    Vec hand;
    float yaw;
    Mtx_TransposeToMtx44(&world, KartDriver_GetJointByIdx(context->kart, 15));
    Mtx44_GetTranslation_ColMajor(&hand, &world);
    switch (item->step) {
    case 0: {
        yaw = Vec3_ToYaw(&item->velocity);
        float limit = 1.570796f;
        for (;;) {
            if (FAbs_FloatAsDouble(Vec3_HorizontalYawTo(&item->position, &hand) - yaw) < limit)
                break;
            Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
        }
        Mtx44_Inverse_GaussJordan(&inverse, &world);
        Mtx44_TransformVec3(&context->localPosition, &inverse, item->position);
        if (context->localPosition.y < 0.0f)
            context->localPosition.y = 0.0f;
        float reciprocal = 1.0f / Vec3_Magnitude_Wrapper(&context->localPosition);
        Vec3_Scale(5.0f * reciprocal, &context->localPosition, &context->localPosition);
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        context->timer = 30;
        item->sprite.castShadow = 0;
        ++item->step;
        break;
    }
    case 1: break;
    }
    radius = g_gabyouReturnRadius;
    Vec3_Scale((1.0f / Vec3_Magnitude_Wrapper(&context->localPosition)) *
        radius.value[KartCharacterParam_GetIdentityIndex(context->kart)], &context->localPosition, &context->localPosition);
    if (context->timer == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(item, KartFxParam_GetConst1p5(context->kart));
    Mtx44_TransformVec3(&item->position, &world, context->localPosition);
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y,
        Vec3_HorizontalYawTo(&item->position, &hand), 0.17453289f);
    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x,
        BuildOrientationFromYaw(1.570796f + Vec3_PitchTo(&item->position, &hand)), 0.17453289f);
    if (FinalLapCoinJump_CheckActiveForObject(context->kart)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
}
}

/* Fall recovery state. Layouts describe only fields observed in this function. */
struct GabyouFallContext {
    unsigned char pad00[4];
    unsigned int timer;
    unsigned char pad08[0xC];
    float groundHeight;
    unsigned char pad18[0x1C];
    Vec kartOffset;
    Vec velocity;
    unsigned char pad4C[0x50];
    void *kart;
};
extern "C" {
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(Vec, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
void Mtx44_GetTranslation_RowMajor(Vec *, void *);
void Vec3_Subtract_DestFirst(Vec *, const Vec *, const Vec *);
void Vec3_Copy(Vec *, const Vec *);
void GetSpawnPosition(Vec *, float, float, float);
void Vec3_Add_DestFirst(Vec *, const Vec *, const Vec *);
float BuildOrientationFromYaw(float);
void Item_DecayVelocityScalar(void *, float);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);

static inline bool DecayLifetime(ItemObject *item, float decay)
{
    float minimum = 0.0f;
    item->sprite.alpha -= decay;
    if (item->sprite.alpha < minimum)
        return true;
    return false;
}

void GabyouItem_FallRecoveryTick(ItemObject *item, GabyouFallContext *context)
{
    Vec initialKartPosition;
    Vec currentKartPosition;
    float height;
    switch (item->step) {
    case 0: {
        ItemObject_GetGroundTypeAt(item->position, &context->groundHeight, 0);
        if ((int)item->mode != 5)
            context->timer = 10;
        else
            context->timer = 0;
        if ((int)item->mode == 8)
            item->velocity.y = 0.0f;
        if (context->kart) {
            Mtx44_GetTranslation_RowMajor(&initialKartPosition, KartDriver_GetKartRootMtx(context->kart));
            Vec3_Subtract_DestFirst(&context->kartOffset, &item->position, &initialKartPosition);
            Vec3_Copy(&context->velocity, &item->velocity);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        }
        ++item->step;
        break;
    }
    case 1:
        break;
    }
    if (context->timer == 0) {
        if (DecayLifetime(item, 0.05f)) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            return;
        }
    }
    if (!context->kart) {
        if ((int)item->mode != 8)
            item->velocity.y += (-0.1f);
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0) != 0) {
            item->position.y += height - context->groundHeight;
            context->groundHeight = height;
        }
    } else {
        context->velocity.y += (-0.1f);
        Vec3_Add_DestFirst(&context->kartOffset, &context->kartOffset, &context->velocity);
        Mtx44_GetTranslation_RowMajor(&currentKartPosition, KartDriver_GetKartRootMtx(context->kart));
        Vec3_Add_DestFirst(&item->position, &currentKartPosition, &context->kartOffset);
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
    if (FinalLapCoinJump_CheckActiveForObject(context->kart))
        item->sprite.animated = 0;
    else
        item->sprite.animated = 1;
}
}

#define SET_REASON(n) do { item->state=2; item->step=0; item->mode=(n); } while(0)
#define PARTICLES(kind,angle) for(i=0;i<8;++i) { FlightEffect *effect=DrawEffect_SpawnDirect(Effect_HitFlash_Update); if(effect) InitializeParticle(effect,item,context,kind,angle); }
extern "C" void GabyouItem_FlightAndLockOnTick(ItemObject *item,FlightContext *context)
{
    Vec hand,wall;
    int alive,hitGround,i;
    float height,angle;
    switch(item->step) {
    case 0:
        if(item->variant) {
            Item_BendVelocityByGroundProbe(&item->velocity,item->position,item->rotation.y,10.0f,0.0f);
            KartDriver_TransformWorldToLocalY0(&item->position,item->position,context->kart);
            item->scale=2.0f; item->sprite.alpha=1.0f;
            item->sprite.animated=1; item->step=2; item->subStep=0; return;
        }
        ++item->step; item->subStep=0;
    case 1:
        switch(item->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite,1);
            context->sprite=ItemObject_AllocGabyou(); item->sprite.animated=1; item->sprite.alpha=0.0f;
            ++item->subStep;
        case 1:
            Item_RenderFlyingFromKart(item,context->sprite,1,0.0f,0.0f,0.9f);
            if(FinalLapCoinJump_CheckActiveForObject(context->kart)) item->sprite.animated=0; else item->sprite.animated=1;
            switch(context->command) {
            case 1:
                item->sprite.animated=1; context->command=0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite,0);
                SpriteSlot_Container_Free(context->sprite); context->sprite=0;
                Item_InitLaunchFromKart(10.0f, 0.0f, item, 0);
                ++item->step; item->subStep=0; break;
            case 2:
                context->command=0; SpriteSlot_Container_Free(context->sprite); context->sprite=0;
                item->sprite.animated=0; item->state=3; item->step=0; break;
            }
        }
        return;
    case 2:
        switch(item->subStep) {
        case 3:
        case 4:
            break;
        case 0:
            ItemTracker_AcquireLock(item); ItemTracker_SetTrackPhase(item,1);
            item->hitState=1; item->sprite.castShadow=1;
            ItemObject_GetGroundTypeAt(item->position,&context->ground,0);
            context->ground=item->position.y-context->ground;
            context->timer=30; context->effectTimer=0; context->trackTimer=0; ++item->subStep;
        case 1:
            Item_AccelClampVelocity(item,g_ccClass==0?6.0f:6.0f,g_ccClass==0?1.0f:2.0f);
            RaceVoice_OnItemMove(&item->position);
            Item_HomingScanAndSteer(item,&item->rotation.y,1);
            if(context->timer==0) ++item->subStep;
            break;
        case 2:
            item->velocity.y+=(-0.05f);
            Item_HomingScanAndSteer(item,&item->rotation.y,1); break;
        }
        Item_DecayVelocityScalar(item,2.0f);
        switch(ItemCollision_Check(item)) {
        case 1: {
            RaceVoice_OnItemHitKart((KartDriver *)context->kart,(KartDriver *)(ItemTracker_GetTargetKart(item)),(short)ItemAlias_HitRemapLookup(item->kind),0);
            ItemHit_Dispatch(item,0,0,0); context->target=ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item); item->hitState=0;
            SoundMgr_PlaySE_Positional(0x84,item->position,0);
            PARTICLES(0,0.0f)
            Mtx44_GetTranslation_RowMajor(&hand,KartDriver_GetJointByIdx(context->target,15));
            if(Vec3_DistanceSqrt(&item->position,&hand)<20.0f) {SET_REASON(0); return;}
            item->velocity.y=2.0f; item->velocity.x*=0.2f; item->velocity.z*=0.2f;
            SET_REASON(1); return;
        }
        case 2:
            RaceVoice_OnItemBlocked((KartDriver *)context->kart,(KartDriver *)(ItemTracker_GetTargetKart(item)));
            context->target=ItemTracker_GetTargetKart(item); ItemTracker_ReleaseLock(item); item->hitState=0;
            SoundMgr_PlaySE_Positional(0x84,item->position,0);
            item->velocity.y=2.0f; item->velocity.x*=0.2f; item->velocity.z*=0.2f;
            SET_REASON(1); return;
        case 3:
            RaceVoice_OnItemResult3((KartDriver *)context->kart,(KartDriver *)(ItemTracker_GetTargetKart(item))); context->homing=0;
            Item_ComputeYawRelativeApproach(&item->velocity,ItemTracker_GetTargetKart(item),item->position,item->velocity);
            item->rotation.y=Vec3_ToYaw(&item->velocity); ItemTracker_SetTrackPhase(item,0); context->trackTimer=5; break;
        case 4:
            RaceVoice_OnItemResult4((KartDriver *)context->kart,(KartDriver *)(ItemTracker_GetTargetKart(item)));
            context->target=ItemTracker_GetTargetKart(item); ItemTracker_ReleaseLock(item); item->hitState=0;
            SET_REASON(3); return;
        case 5: ItemTracker_SetTrackPhase(item,1); break;
        }
        if(context->trackTimer==0) ItemTracker_SetTrackPhase(item,1);
        if(item->hitState==2) {
            ItemTracker_ReleaseLock(item);
            i=0;
            item->hitState=0;
            if(item->hitSource==1) {
                SoundMgr_PlaySE_Positional(0x84,item->position,0);
                PARTICLES(0,0.0f)
                Vec3_Add_DestFirst(&item->velocity,&item->velocity,&item->hitImpulse);
                item->velocity.y=2.0f; item->velocity.x*=0.1f; item->velocity.z*=0.1f;
                SET_REASON(4); return;
            }
            for(;i<8;++i) { FlightEffect *effect=DrawEffect_SpawnDirect(Effect_HitFlash_Update); if(effect) InitializeParticle(effect,item,context,1,0.0f); }
            SET_REASON(6); return;
        }
        if(Item_CheckWallCollision(item,&wall,0)) {
            GetSpawnPosition(&item->velocity,0.0f,0.0f,0.0f);
            if(item->subStep==1 || item->subStep==2) {
                ItemTracker_ReleaseLock(item); item->hitState=0; context->ground=Vec3_ToYaw(&wall);
                SoundMgr_PlaySE_Positional(0x84,item->position,0);
                angle=context->ground;
                PARTICLES(2,angle)
                SET_REASON(7); return;
            }
        }
        if(item->subStep==1) {
            alive=Item_AdvanceProjectileSimple(15.0f, 15.0f, item, &context->ground);
            item->rotation.x=AngleStepTowards_Shortest(item->rotation.x,1.570796f+Vec3_ToPitch(&item->velocity),0.17453289f);
        } else {
            if(item->subStep!=4) angle=5.0f*(float)sin(item->rotation.x);
            else angle=0.0f;
            alive=Item_AdvanceFallingDrop(item, angle, &hitGround, &height);
            if(alive) switch(item->subStep) {
            case 2:
                item->rotation.x=AngleStepTowards_Shortest(item->rotation.x,1.570796f+Vec3_ToPitch(&item->velocity),0.17453289f);
                if(hitGround) {
                    SoundMgr_PlaySE_Positional(0x84,item->position,0); context->ground=Vec3_Magnitude_Wrapper(&item->velocity);
                    GetSpawnPosition(&item->velocity,0.0f,0.0f,0.5f*context->ground);
                    Vec2_RotateY(&item->velocity,&item->velocity,item->rotation.y); ++item->subStep; return;
                }
                break;
            case 3: {
                float groundPitch;
                item->position.y=angle*item->scale+height;
                if(context->effectTimer==0) {
                    DrawEffect_ItemHitOriented_Spawn(item->position,item->velocity,2); context->effectTimer=3;
                }
                groundPitch=BuildOrientationFromYaw(3.141592f+Item_ProbeForwardGroundPitch(item->position,item->rotation.y,5.0f,item->position.y-height));
                item->rotation.x=AngleStepForward_OrSnap(item->rotation.x,groundPitch,0.17453289f);
                if(item->rotation.x==groundPitch) {
                    PARTICLES(3,0.0f)
                    GetSpawnPosition(&item->velocity,0.0f,0.0f,0.6f*context->ground);
                    Vec2_RotateY(&item->velocity,&item->velocity,item->rotation.y); ++item->subStep; return;
                }
                break;
            }
            case 4:
                item->position.y=height;
                if(context->effectTimer==0) {
                    DrawEffect_ItemHitOriented_Spawn(item->position,item->velocity,2); context->effectTimer=3;
                }
                item->rotation.x=BuildOrientationFromYaw(3.141592f+Item_ProbeForwardGroundPitch(item->position,item->rotation.y,5.0f,0.0f));
                Vec3_Scale(0.85f, &item->velocity, &item->velocity); item->velocity.y=0.0f;
                if(Vec3_Magnitude_Wrapper(&item->velocity)<0.3f) {
                    ItemTracker_ReleaseLock(item); item->hitState=0;
                    GetSpawnPosition(&item->velocity,0.0f,0.0f,0.0f); SET_REASON(8); return;
                }
                break;
            }
        }
        if(!alive) {ItemTracker_ReleaseLock(item); item->hitState=0; SET_REASON(9);}
        break;
    }
}

void GabyouItem_Tick(ItemObject *item) {
    GabyouTickContext *context = (GabyouTickContext *)item->work;
    switch (item->state) {
    case 0:
        SpriteSlot_InitNonLoop(&item->sprite, 0x51);
        item->hitPriority = 2;
        item->hitState = 0;
        item->state = 1;
        item->step = 0;
    case 1:
        GabyouItem_FlightAndLockOnTick(item, (FlightContext *)context);
        break;
    case 2:
        switch (item->mode) {
        case 0: GabyouItem_ReturnToHandTick(item, (GabyouReturnContext *)context); break;
        case 1: GabyouItem_FallRecoveryTick(item, (GabyouFallContext *)context); break;
        case 3:
            GabyouItem_TetherToKart(item, context);
            break;
        case 4: GabyouItem_FallRecoveryTick(item, (GabyouFallContext *)context); break;
        case 6:
            GabyouItem_OrbitBack(item, context);
            break;
        case 7:
            GabyouItem_SpinDown(item, context);
            break;
        case 8: GabyouItem_FallRecoveryTick(item, (GabyouFallContext *)context); break;
        case 9: GabyouItem_FallRecoveryTick(item, (GabyouFallContext *)context); break;
        default: break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    SpriteSlot_SetTransform(&item->sprite, item->position, item->rotation, item->scale);
    if (context->timer != 0) --context->timer;
    if (context->timer8 != 0) --context->timer8;
    if (context->timerC != 0) --context->timerC;
    if (context->timer10 != 0) --context->timer10;
}
}
