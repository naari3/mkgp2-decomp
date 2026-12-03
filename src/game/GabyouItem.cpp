#pragma cplusplus on
/* ASM-derived partial ABI views; Ghidra types were unavailable.
 * Only GabyouItem_ReturnToHandTick, .text [800FA3D8,800FA6DC).
 * TransformVec3 takes its third vector by value (caller-owned copy).
 * Text and automatic EH/index match exactly. Keep the selected radius in
 * the scale expression so it remains a temporary across the magnitude call.
 */
#include "game/types/Vec3.h"
typedef Vec3 GabyouReturnVec;
struct GabyouReturnMatrix { float m[16]; };
struct GabyouReturnTable { float value[11]; };
struct GabyouReturnItem {
    unsigned char pad00[0x28]; unsigned char active;
    unsigned char pad29[3]; float lifetime;
    unsigned char pad30[0xC]; unsigned char flag3C;
    unsigned char pad3D[0x63]; GabyouReturnVec position;
    float pitch, yaw, roll; GabyouReturnVec velocity;
    float speed; unsigned char state; signed char phase;
};
struct GabyouReturnContext {
    unsigned char pad00[4]; unsigned int timer;
    unsigned char pad08[0x2C]; GabyouReturnVec localPosition;
    unsigned char pad40[0x5C]; void *kart;
};
extern "C" {
void *KartDriver_GetJointByIdx(void *, int);
void Mtx_TransposeToMtx44(GabyouReturnMatrix *, const void *);
void Mtx44_GetTranslation_ColMajor(GabyouReturnVec *, const GabyouReturnMatrix *);
float Vec3_ToYaw(const GabyouReturnVec *);
float Vec3_HorizontalYawTo(const GabyouReturnVec *, const GabyouReturnVec *);
double FAbs_FloatAsDouble(float);
void Vec3_Subtract_DestFirst(GabyouReturnVec *, const GabyouReturnVec *, const GabyouReturnVec *);
void Mtx44_Inverse_GaussJordan(GabyouReturnMatrix *, const GabyouReturnMatrix *);
#ifdef __MWERKS__
void Mtx44_TransformVec3(GabyouReturnVec *, const GabyouReturnMatrix *, GabyouReturnVec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(GabyouReturnVec *, const GabyouReturnMatrix *, GabyouReturnVec *);
static inline void Mtx44_TransformVec3_ByValue(GabyouReturnVec *a0, const GabyouReturnMatrix *a1, GabyouReturnVec a2) { Mtx44_TransformVec3(a0, a1, &a2); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
float Vec3_Magnitude_Wrapper(const GabyouReturnVec *);
void Vec3_Scale(float, GabyouReturnVec *, const GabyouReturnVec *);
void GetSpawnPosition(GabyouReturnVec *, float, float, float);
int KartCharacterParam_GetIdentityIndex(void *);
float KartFxParam_GetConst1p5(void *);
void Item_DecayVelocityScalar(void *, float);
float AngleStepTowards_Shortest(float, float, float);
float Vec3_PitchTo(const GabyouReturnVec *, const GabyouReturnVec *);
float BuildOrientationFromYaw(float);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
extern const GabyouReturnTable GabyouItem_ReturnToHandTick_rodata_8032FF10;
extern const float lbl_806D62C0, lbl_806D62C4, lbl_806D62F0;
extern const float lbl_806D62F8, lbl_806D62FC, lbl_806D630C;

void GabyouItem_ReturnToHandTick(GabyouReturnItem *item, GabyouReturnContext *context)
{
    GabyouReturnMatrix world;
    GabyouReturnMatrix inverse;
    GabyouReturnTable radius;
    GabyouReturnVec hand;
    float yaw;
    Mtx_TransposeToMtx44(&world, KartDriver_GetJointByIdx(context->kart, 15));
    Mtx44_GetTranslation_ColMajor(&hand, &world);
    switch (item->phase) {
    case 0: {
        yaw = Vec3_ToYaw(&item->velocity);
        for (;;) {
            if (FAbs_FloatAsDouble(Vec3_HorizontalYawTo(&item->position, &hand) - yaw) < lbl_806D62F8)
                break;
            Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
        }
        Mtx44_Inverse_GaussJordan(&inverse, &world);
        Mtx44_TransformVec3(&context->localPosition, &inverse, item->position);
        if (context->localPosition.y < 0.0f)
            context->localPosition.y = 0.0f;
        float reciprocal = lbl_806D62C4 / Vec3_Magnitude_Wrapper(&context->localPosition);
        Vec3_Scale(lbl_806D630C * reciprocal, &context->localPosition, &context->localPosition);
        GetSpawnPosition(&item->velocity, lbl_806D62C0, lbl_806D62C0, lbl_806D62C0);
        context->timer = 30;
        item->flag3C = 0;
        ++item->phase;
        break;
    }
    case 1: break;
    }
    radius = GabyouItem_ReturnToHandTick_rodata_8032FF10;
    Vec3_Scale((lbl_806D62C4 / Vec3_Magnitude_Wrapper(&context->localPosition)) *
        radius.value[KartCharacterParam_GetIdentityIndex(context->kart)], &context->localPosition, &context->localPosition);
    if (context->timer == 0) {
        item->lifetime -= lbl_806D62F0;
        if (item->lifetime < lbl_806D62C0) {
            item->active = 0;
            item->state = 3;
            item->phase = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(item, KartFxParam_GetConst1p5(context->kart));
    Mtx44_TransformVec3(&item->position, &world, context->localPosition);
    item->yaw = AngleStepTowards_Shortest(item->yaw,
        Vec3_HorizontalYawTo(&item->position, &hand), lbl_806D62FC);
    item->pitch = AngleStepTowards_Shortest(item->pitch,
        BuildOrientationFromYaw(lbl_806D62F8 + Vec3_PitchTo(&item->position, &hand)), lbl_806D62FC);
    if (FinalLapCoinJump_CheckActiveForObject(context->kart)) item->active = 0;
    else item->active = 1;
}
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* Fall recovery state. Layouts describe only fields observed in this function. */
struct GabyouItemFallView {
    unsigned char pad00[0x28];
    unsigned char active;
    unsigned char pad29[3];
    float lifetime;
    unsigned char pad30[0x70];
    Vec3 position;
    float yaw;
    unsigned char padB0[8];
    Vec3 velocity;
    unsigned char padC4[4];
    unsigned char state;
    signed char phase;
    unsigned char padCA;
    unsigned char kind;
};
struct GabyouFallContext {
    unsigned char pad00[4];
    unsigned int timer;
    unsigned char pad08[0xC];
    float groundHeight;
    unsigned char pad18[0x1C];
    Vec3 kartOffset;
    Vec3 velocity;
    unsigned char pad4C[0x50];
    void *kart;
};
extern "C" {
extern const float lbl_806D62C0, lbl_806D62F0, lbl_806D6310;
extern const float lbl_806D62FC, lbl_806D6300;
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(Vec3, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec3 *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec3 a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
void *KartDriver_GetKartRootMtx(void *);
void Mtx44_GetTranslation_RowMajor(Vec3 *, void *);
void Vec3_Subtract_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Copy(Vec3 *, const Vec3 *);
void GetSpawnPosition(Vec3 *, float, float, float);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
float BuildOrientationFromYaw(float);
void Item_DecayVelocityScalar(void *, float);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);

static inline bool DecayLifetime(GabyouItemFallView *item, float decay)
{
    float minimum = 0.0f;
    item->lifetime -= decay;
    if (item->lifetime < minimum)
        return true;
    return false;
}

void GabyouItem_FallRecoveryTick(GabyouItemFallView *item, GabyouFallContext *context)
{
    Vec3 initialKartPosition;
    Vec3 currentKartPosition;
    float height;
    switch (item->phase) {
    case 0: {
        ItemObject_GetGroundTypeAt(item->position, &context->groundHeight, 0);
        if ((int)item->kind != 5)
            context->timer = 10;
        else
            context->timer = 0;
        if ((int)item->kind == 8)
            item->velocity.y = lbl_806D62C0;
        if (context->kart) {
            Mtx44_GetTranslation_RowMajor(&initialKartPosition, KartDriver_GetKartRootMtx(context->kart));
            Vec3_Subtract_DestFirst(&context->kartOffset, &item->position, &initialKartPosition);
            Vec3_Copy(&context->velocity, &item->velocity);
            GetSpawnPosition(&item->velocity, lbl_806D62C0, lbl_806D62C0, lbl_806D62C0);
        }
        ++item->phase;
        break;
    }
    case 1:
        break;
    }
    if (context->timer == 0) {
        if (DecayLifetime(item, lbl_806D62F0)) {
            item->active = 0;
            item->state = 3;
            item->phase = 0;
            return;
        }
    }
    if (!context->kart) {
        if ((int)item->kind != 8)
            item->velocity.y += lbl_806D6310;
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0) != 0) {
            item->position.y += height - context->groundHeight;
            context->groundHeight = height;
        }
    } else {
        context->velocity.y += lbl_806D6310;
        Vec3_Add_DestFirst(&context->kartOffset, &context->kartOffset, &context->velocity);
        Mtx44_GetTranslation_RowMajor(&currentKartPosition, KartDriver_GetKartRootMtx(context->kart));
        Vec3_Add_DestFirst(&item->position, &currentKartPosition, &context->kartOffset);
    }
    switch ((signed char)item->kind) {
    case 1:
        item->yaw = BuildOrientationFromYaw(item->yaw - lbl_806D62FC);
        break;
    case 4:
        item->yaw = BuildOrientationFromYaw(item->yaw - lbl_806D62FC);
        break;
    case 9:
        item->yaw = BuildOrientationFromYaw(lbl_806D62FC + item->yaw);
        break;
    case 8:
    default:
        break;
    }
    Item_DecayVelocityScalar(item, lbl_806D6300);
    if (FinalLapCoinJump_CheckActiveForObject(context->kart))
        item->active = 0;
    else
        item->active = 1;
}
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/* Complete ASM-derived flight/lock-on state machine. Ghidra unavailable.
 * Views are local to this TU and describe only observed fields.
 * Vec3 value arguments use the native C++ ABI and compiler-owned copies.
 * Text and compiler-owned EH match the target exactly. */
typedef Vec3 FlightVec;
struct FlightItem {
    unsigned char pad00[8]; int alias; unsigned char pad0C[4]; int launched;
    unsigned char sprite[0x14]; unsigned char active; unsigned char pad29[3]; float lifetime;
    unsigned char pad30[0xC]; unsigned char flag3C; unsigned char pad3D[0x50];
    signed char lockState, lockKind; unsigned char pad8F;
    FlightVec impulse; int effectId; FlightVec position; float pitch,yaw,roll;
    FlightVec velocity; float speed; unsigned char state; signed char phase,flightPhase;
    unsigned char reason;
};
struct FlightContext {
    unsigned char pad00[4]; unsigned int timer,effectTimer,trackTimer;
    unsigned char pad10[4]; float ground;
    unsigned char pad18[0x44]; void *sprite;
    unsigned char pad60[0x1C]; unsigned int homing;
    unsigned char pad80[0x18]; void *kart,*target; signed char command;
};
struct FlightEffect {
    unsigned char pad00[0x10]; int enabled; unsigned char pad14[0x78];
    FlightVec position; unsigned char pad98[0xC]; FlightVec velocity;
    unsigned char padB0[0x1C]; int id;
    unsigned char padD0[0x4C]; void *target;
};
extern "C" {
extern const float lbl_806D62C0,lbl_806D62C4,lbl_806D62C8,lbl_806D62CC;
extern const float lbl_806D62D0,lbl_806D62D4,lbl_806D62D8,lbl_806D62DC;
extern const float lbl_806D62E0,lbl_806D62E4,lbl_806D62E8,lbl_806D62F8,lbl_806D62FC;
extern const float lbl_806D6300,lbl_806D630C,lbl_806D6314,lbl_806D6318,lbl_806D631C;
extern const float lbl_806D6320,lbl_806D6324,lbl_806D6328,lbl_806D632C;
extern const float lbl_806D6330,lbl_806D6334,lbl_806D6338,lbl_806D633C,lbl_806D6340,lbl_806D6344;
extern int g_ccClass;
#ifdef __MWERKS__
void Item_BendVelocityByGroundProbe(FlightVec *,FlightVec,float,float,float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(FlightVec *, FlightVec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(FlightVec *a0, FlightVec a1, float a2, float a3, float a4) { Item_BendVelocityByGroundProbe(a0, &a1, a2, a3, a4); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
#ifdef __MWERKS__
void KartDriver_TransformWorldToLocalY0(FlightVec *,FlightVec,void *);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_TransformWorldToLocalY0(FlightVec *, FlightVec *, void *);
static inline void KartDriver_TransformWorldToLocalY0_ByValue(FlightVec *a0, FlightVec a1, void *a2) { KartDriver_TransformWorldToLocalY0(a0, &a1, a2); }
#define KartDriver_TransformWorldToLocalY0 KartDriver_TransformWorldToLocalY0_ByValue
#endif
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *,int);
void *ItemObject_AllocGabyou();
void Item_RenderFlyingFromKart(FlightItem *,void *,int,float,float,float);
unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
void SpriteSlot_Container_Free(void *);
void Item_InitLaunchFromKart(float, float, FlightItem *, int);
void ItemTracker_AcquireLock(FlightItem *);
void ItemTracker_SetTrackPhase(FlightItem *,int);
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(FlightVec,float *,int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(FlightVec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(FlightVec a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
void Item_AccelClampVelocity(FlightItem *,float,float);
void RaceVoice_OnItemMove(FlightVec *);
void Item_HomingScanAndSteer(FlightItem *,float *,int);
void Item_DecayVelocityScalar(void *, float);
int ItemCollision_Check(FlightItem *);
short ItemAlias_HitRemapLookup(int);
void *ItemTracker_GetTargetKart(FlightItem *);
void RaceVoice_OnItemHitKart(void *,void *,int,int);
void RaceVoice_OnItemBlocked(void *,void *);
void RaceVoice_OnItemResult3(void *,void *);
void RaceVoice_OnItemResult4(void *,void *);
void ItemHit_Dispatch(FlightItem *,int,int,int);
void ItemTracker_ReleaseLock(FlightItem *);
void SoundMgr_PlaySE_Positional(int,FlightVec,int);
void Effect_HitFlash_Update(void *);
FlightEffect *DrawEffect_SpawnDirect(void (*)(void *));
void Vec3_Copy(FlightVec *,const FlightVec *);
float Rand_RangeFloat(float,float);
void GetSpawnPosition(FlightVec *,float,float,float);
void Vec2_RotateX(FlightVec *,const FlightVec *,float);
void Vec2_RotateY(FlightVec *,const FlightVec *,float);
void *KartDriver_GetJointByIdx(void *,int);
void Mtx44_GetTranslation_RowMajor(FlightVec *,void *);
float Vec3_DistanceSqrt(const FlightVec *,const FlightVec *);
#ifdef __MWERKS__
void Item_ComputeYawRelativeApproach(FlightVec *,void *,FlightVec,FlightVec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(FlightVec *, void *, FlightVec *, FlightVec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(FlightVec *a0, void *a1, FlightVec a2, FlightVec a3) { Item_ComputeYawRelativeApproach(a0, a1, &a2, &a3); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
float Vec3_ToYaw(const FlightVec *);
void Vec3_Add_DestFirst(FlightVec *,const FlightVec *,const FlightVec *);
int Item_CheckWallCollision(FlightItem *,FlightVec *,void *);
float BuildOrientationFromYaw(float);
int Item_AdvanceProjectileSimple(float, float, FlightItem *, float *);
float Vec3_ToPitch(const FlightVec *);
float AngleStepTowards_Shortest(float,float,float);
double sin(double);
int Item_AdvanceFallingDrop(FlightItem *, float, int *, float *);
float Vec3_Magnitude_Wrapper(const FlightVec *);
#ifdef __MWERKS__
void DrawEffect_ItemHitOriented_Spawn(FlightVec,FlightVec,int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(FlightVec *, FlightVec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(FlightVec a0, FlightVec a1, int a2) { DrawEffect_ItemHitOriented_Spawn(&a0, &a1, a2); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
#ifdef __MWERKS__
float Item_ProbeForwardGroundPitch(FlightVec,float,float,float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(FlightVec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(FlightVec a0, float a1, float a2, float a3) { return Item_ProbeForwardGroundPitch(&a0, a1, a2, a3); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
float AngleStepForward_OrSnap(float,float,float);
void Vec3_Scale(float, FlightVec *, const FlightVec *);
}
#define SET_REASON(n) do { item->state=2; item->phase=0; item->reason=(n); } while(0)
static inline void InitializeParticle(FlightEffect *effect, FlightItem *item, FlightContext *context, int kind, float angle)
{
    FlightVec velocity;
    effect->enabled=1;
    Vec3_Copy(&effect->position,&item->position);
    GetSpawnPosition(&velocity,0.0f,0.0f,Rand_RangeFloat(lbl_806D62C4,lbl_806D62C8));
    if(kind==0) {
        Vec2_RotateX(&velocity,&velocity,lbl_806D62CC*Rand_RangeFloat(lbl_806D62D0,lbl_806D62D4));
        Vec2_RotateY(&velocity,&velocity,lbl_806D62CC*Rand_RangeFloat(lbl_806D62D8,lbl_806D62DC));
    } else if(kind==1) {
        GetSpawnPosition(&velocity,lbl_806D62C0,lbl_806D62C0,lbl_806D62C0);
    } else if(kind==2) {
        Vec2_RotateX(&velocity,&velocity,lbl_806D62CC*Rand_RangeFloat(lbl_806D62D0,lbl_806D62D4));
        Vec2_RotateY(&velocity,&velocity,BuildOrientationFromYaw(lbl_806D62CC*Rand_RangeFloat(lbl_806D62E0,lbl_806D62E4)+angle));
    } else {
        Vec2_RotateY(&velocity,&velocity,lbl_806D62CC*Rand_RangeFloat(lbl_806D62D8,lbl_806D62DC));
        Vec2_RotateX(&velocity,&velocity,BuildOrientationFromYaw(lbl_806D62CC*Rand_RangeFloat(lbl_806D62E8,lbl_806D62E0)+item->pitch));
        Vec2_RotateY(&velocity,&velocity,item->yaw);
    }
    Vec3_Copy(&effect->velocity,&velocity);
    effect->target=context->target;
    if(kind==1) effect->id=item->effectId;
}
#define PARTICLES(kind,angle) for(i=0;i<8;++i) { FlightEffect *effect=DrawEffect_SpawnDirect(Effect_HitFlash_Update); if(effect) InitializeParticle(effect,item,context,kind,angle); }
extern "C" void GabyouItem_FlightAndLockOnTick(FlightItem *item,FlightContext *context)
{
    FlightVec hand,wall;
    int alive,hitGround,i;
    float height,angle;
    switch(item->phase) {
    case 0:
        if(item->launched) {
            Item_BendVelocityByGroundProbe(&item->velocity,item->position,item->yaw,lbl_806D6314,0.0f);
            KartDriver_TransformWorldToLocalY0(&item->position,item->position,context->kart);
            item->speed=lbl_806D6300; item->lifetime=lbl_806D62C4;
            item->active=1; item->phase=2; item->flightPhase=0; return;
        }
        ++item->phase; item->flightPhase=0;
    case 1:
        switch(item->flightPhase) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(item->sprite,1);
            context->sprite=ItemObject_AllocGabyou(); item->active=1; item->lifetime=lbl_806D62C0;
            ++item->flightPhase;
        case 1:
            Item_RenderFlyingFromKart(item,context->sprite,1,lbl_806D62C0,lbl_806D62C0,lbl_806D6318);
            if(FinalLapCoinJump_CheckActiveForObject(context->kart)) item->active=0; else item->active=1;
            switch(context->command) {
            case 1:
                item->active=1; context->command=0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(item->sprite,0);
                SpriteSlot_Container_Free(context->sprite); context->sprite=0;
                Item_InitLaunchFromKart(lbl_806D6314, lbl_806D62C0, item, 0);
                ++item->phase; item->flightPhase=0; break;
            case 2:
                context->command=0; SpriteSlot_Container_Free(context->sprite); context->sprite=0;
                item->active=0; item->state=3; item->phase=0; break;
            }
        }
        return;
    case 2:
        switch(item->flightPhase) {
        case 3:
        case 4:
            break;
        case 0:
            ItemTracker_AcquireLock(item); ItemTracker_SetTrackPhase(item,1);
            item->lockState=1; item->flag3C=1;
            ItemObject_GetGroundTypeAt(item->position,&context->ground,0);
            context->ground=item->position.y-context->ground;
            context->timer=30; context->effectTimer=0; context->trackTimer=0; ++item->flightPhase;
        case 1:
            Item_AccelClampVelocity(item,g_ccClass==0?lbl_806D631C:lbl_806D631C,g_ccClass==0?lbl_806D62C4:lbl_806D6300);
            RaceVoice_OnItemMove(&item->position);
            Item_HomingScanAndSteer(item,&item->yaw,1);
            if(context->timer==0) ++item->flightPhase;
            break;
        case 2:
            item->velocity.y+=lbl_806D6320;
            Item_HomingScanAndSteer(item,&item->yaw,1); break;
        }
        Item_DecayVelocityScalar(item,lbl_806D6300);
        switch(ItemCollision_Check(item)) {
        case 1: {
            RaceVoice_OnItemHitKart(context->kart,ItemTracker_GetTargetKart(item),(short)ItemAlias_HitRemapLookup(item->alias),0);
            ItemHit_Dispatch(item,0,0,0); context->target=ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item); item->lockState=0;
            SoundMgr_PlaySE_Positional(0x84,item->position,0);
            PARTICLES(0,0.0f)
            Mtx44_GetTranslation_RowMajor(&hand,KartDriver_GetJointByIdx(context->target,15));
            if(Vec3_DistanceSqrt(&item->position,&hand)<lbl_806D6324) {SET_REASON(0); return;}
            item->velocity.y=lbl_806D6300; item->velocity.x*=lbl_806D6328; item->velocity.z*=lbl_806D6328;
            SET_REASON(1); return;
        }
        case 2:
            RaceVoice_OnItemBlocked(context->kart,ItemTracker_GetTargetKart(item));
            context->target=ItemTracker_GetTargetKart(item); ItemTracker_ReleaseLock(item); item->lockState=0;
            SoundMgr_PlaySE_Positional(0x84,item->position,0);
            item->velocity.y=lbl_806D6300; item->velocity.x*=lbl_806D6328; item->velocity.z*=lbl_806D6328;
            SET_REASON(1); return;
        case 3:
            RaceVoice_OnItemResult3(context->kart,ItemTracker_GetTargetKart(item)); context->homing=0;
            Item_ComputeYawRelativeApproach(&item->velocity,ItemTracker_GetTargetKart(item),item->position,item->velocity);
            item->yaw=Vec3_ToYaw(&item->velocity); ItemTracker_SetTrackPhase(item,0); context->trackTimer=5; break;
        case 4:
            RaceVoice_OnItemResult4(context->kart,ItemTracker_GetTargetKart(item));
            context->target=ItemTracker_GetTargetKart(item); ItemTracker_ReleaseLock(item); item->lockState=0;
            SET_REASON(3); return;
        case 5: ItemTracker_SetTrackPhase(item,1); break;
        }
        if(context->trackTimer==0) ItemTracker_SetTrackPhase(item,1);
        if(item->lockState==2) {
            ItemTracker_ReleaseLock(item);
            i=0;
            item->lockState=0;
            if(item->lockKind==1) {
                SoundMgr_PlaySE_Positional(0x84,item->position,0);
                PARTICLES(0,0.0f)
                Vec3_Add_DestFirst(&item->velocity,&item->velocity,&item->impulse);
                item->velocity.y=lbl_806D6300; item->velocity.x*=lbl_806D632C; item->velocity.z*=lbl_806D632C;
                SET_REASON(4); return;
            }
            for(;i<8;++i) { FlightEffect *effect=DrawEffect_SpawnDirect(Effect_HitFlash_Update); if(effect) InitializeParticle(effect,item,context,1,0.0f); }
            SET_REASON(6); return;
        }
        if(Item_CheckWallCollision(item,&wall,0)) {
            GetSpawnPosition(&item->velocity,lbl_806D62C0,lbl_806D62C0,lbl_806D62C0);
            if(item->flightPhase==1 || item->flightPhase==2) {
                ItemTracker_ReleaseLock(item); item->lockState=0; context->ground=Vec3_ToYaw(&wall);
                SoundMgr_PlaySE_Positional(0x84,item->position,0);
                angle=context->ground;
                PARTICLES(2,angle)
                SET_REASON(7); return;
            }
        }
        if(item->flightPhase==1) {
            alive=Item_AdvanceProjectileSimple(lbl_806D6330, lbl_806D6330, item, &context->ground);
            item->pitch=AngleStepTowards_Shortest(item->pitch,lbl_806D62F8+Vec3_ToPitch(&item->velocity),lbl_806D62FC);
        } else {
            if(item->flightPhase!=4) angle=lbl_806D630C*(float)sin(item->pitch);
            else angle=lbl_806D62C0;
            alive=Item_AdvanceFallingDrop(item, angle, &hitGround, &height);
            if(alive) switch(item->flightPhase) {
            case 2:
                item->pitch=AngleStepTowards_Shortest(item->pitch,lbl_806D62F8+Vec3_ToPitch(&item->velocity),lbl_806D62FC);
                if(hitGround) {
                    SoundMgr_PlaySE_Positional(0x84,item->position,0); context->ground=Vec3_Magnitude_Wrapper(&item->velocity);
                    GetSpawnPosition(&item->velocity,lbl_806D62C0,lbl_806D62C0,lbl_806D6334*context->ground);
                    Vec2_RotateY(&item->velocity,&item->velocity,item->yaw); ++item->flightPhase; return;
                }
                break;
            case 3: {
                float groundPitch;
                item->position.y=angle*item->speed+height;
                if(context->effectTimer==0) {
                    DrawEffect_ItemHitOriented_Spawn(item->position,item->velocity,2); context->effectTimer=3;
                }
                groundPitch=BuildOrientationFromYaw(lbl_806D6338+Item_ProbeForwardGroundPitch(item->position,item->yaw,lbl_806D630C,item->position.y-height));
                item->pitch=AngleStepForward_OrSnap(item->pitch,groundPitch,lbl_806D62FC);
                if(item->pitch==groundPitch) {
                    PARTICLES(3,0.0f)
                    GetSpawnPosition(&item->velocity,lbl_806D62C0,lbl_806D62C0,lbl_806D633C*context->ground);
                    Vec2_RotateY(&item->velocity,&item->velocity,item->yaw); ++item->flightPhase; return;
                }
                break;
            }
            case 4:
                item->position.y=height;
                if(context->effectTimer==0) {
                    DrawEffect_ItemHitOriented_Spawn(item->position,item->velocity,2); context->effectTimer=3;
                }
                item->pitch=BuildOrientationFromYaw(lbl_806D6338+Item_ProbeForwardGroundPitch(item->position,item->yaw,lbl_806D630C,lbl_806D62C0));
                Vec3_Scale(lbl_806D6340, &item->velocity, &item->velocity); item->velocity.y=lbl_806D62C0;
                if(Vec3_Magnitude_Wrapper(&item->velocity)<lbl_806D6344) {
                    ItemTracker_ReleaseLock(item); item->lockState=0;
                    GetSpawnPosition(&item->velocity,lbl_806D62C0,lbl_806D62C0,lbl_806D62C0); SET_REASON(8); return;
                }
                break;
            }
        }
        if(!alive) {ItemTracker_ReleaseLock(item); item->lockState=0; SET_REASON(9);}
        break;
    }
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* Tick state dispatch. Local views contain only the observed object fields. */
struct GabyouTickContext {
    unsigned char pad00[4];
    unsigned int timer, timer8, timerC, timer10;
    float tetherAngle, tetherStep;
    unsigned char pad1C[0x18];
    Vec3 anchorOffset;
};
struct GabyouTickView {
    unsigned char pad00[0x14];
    unsigned char sprite[0x14];
    unsigned char active;
    unsigned char pad29[3];
    float lifetime;
    unsigned char pad30[0xC];
    unsigned char collisionEnabled;
    unsigned char pad3D[0x4F];
    unsigned char renderMode, renderFlags;
    unsigned char pad8E[0xE];
    GabyouTickView *anchor;
    Vec3 position, rotation, velocity;
    float scale;
    signed char state, phase;
    unsigned char padCA;
    signed char kind;
    unsigned char padCC[0x20];
    GabyouTickContext context;
};
extern "C" {
extern const float lbl_806D62C0, lbl_806D62EC, lbl_806D62F0, lbl_806D62F4;
extern const float lbl_806D62F8, lbl_806D62FC, lbl_806D6300, lbl_806D6304, lbl_806D6308;
void SpriteSlot_InitNonLoop(void *, int);
void GetSpawnPosition(Vec3 *, float, float, float);
void Vec3_Subtract_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
int Item_AdvanceTetherToJoint13(float, float, float, GabyouTickView *, float *);
int Item_OrbitAnchorKart(GabyouTickView *, Vec3 *, unsigned int, float, float);
void Item_DecayVelocityScalar(void *, float);
float AngleStepTowards_Shortest(float, float, float);
void ItemObject_DecrementCategoryBudget(GabyouTickView *);
#ifdef __MWERKS__
void SpriteSlot_SetTransform(void *, Vec3, Vec3, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec3 *, Vec3 *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *a0, Vec3 a1, Vec3 a2, float a3) { SpriteSlot_SetTransform(a0, &a1, &a2, a3); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void MarkFinished(GabyouTickView *item) {
    item->active = 0;
    item->state = 3;
    item->phase = 0;
}
static inline bool TickDecayLifetime(GabyouTickView *item, float decay) {
    float minimum = 0.0f;
    item->lifetime -= decay;
    if (item->lifetime < minimum) return true;
    return false;
}
void GabyouItem_Tick(GabyouTickView *item) {
    GabyouTickContext *context = &item->context;
    switch (item->state) {
    case 0:
        SpriteSlot_InitNonLoop(item->sprite, 0x51);
        item->renderMode = 2;
        item->renderFlags = 0;
        item->state = 1;
        item->phase = 0;
    case 1:
        GabyouItem_FlightAndLockOnTick((FlightItem *)item, (FlightContext *)context);
        break;
    case 2:
        switch (item->kind) {
        case 0: GabyouItem_ReturnToHandTick((GabyouReturnItem *)item, (GabyouReturnContext *)context); break;
        case 1: GabyouItem_FallRecoveryTick((GabyouItemFallView *)item, (GabyouFallContext *)context); break;
        case 3:
            switch (item->phase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D62C0, lbl_806D62C0, lbl_806D62C0);
                item->collisionEnabled = 0;
                context->tetherAngle = 0.0f;
                context->tetherStep = item->scale;
                ++item->phase;
                break;
            case 1: break;
            }
            if (Item_AdvanceTetherToJoint13(context->tetherStep, lbl_806D6308, lbl_806D6308, item, &context->tetherAngle))
                MarkFinished(item);
            break;
        case 4: GabyouItem_FallRecoveryTick((GabyouItemFallView *)item, (GabyouFallContext *)context); break;
        case 6:
            switch (item->phase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D62C0, lbl_806D62C0, lbl_806D62C0);
                item->collisionEnabled = 0;
                Vec3_Subtract_DestFirst(&context->anchorOffset, &item->position, &item->anchor->position);
                context->timer = 30;
                ++item->phase;
                break;
            case 1: break;
            }
            Item_DecayVelocityScalar(item, lbl_806D6300);
            if (Item_OrbitAnchorKart(item, &context->anchorOffset, context->timer, lbl_806D6304, lbl_806D6304))
                MarkFinished(item);
            break;
        case 7:
            switch (item->phase) {
            case 0:
                context->timer = 10;
                context->tetherStep = 0.34906578f;
                item->collisionEnabled = 0;
                ++item->phase;
                break;
            case 1: break;
            }
            if (context->timer == 0) {
                if (TickDecayLifetime(item, lbl_806D62F0)) {
                    MarkFinished(item);
                    break;
                }
            }
            context->tetherStep *= lbl_806D62F4;
            item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, 1.570796f, 0.17453289f);
            item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, context->tetherAngle, context->tetherStep);
            Item_DecayVelocityScalar(item, lbl_806D6300);
            break;
        case 8: GabyouItem_FallRecoveryTick((GabyouItemFallView *)item, (GabyouFallContext *)context); break;
        case 9: GabyouItem_FallRecoveryTick((GabyouItemFallView *)item, (GabyouFallContext *)context); break;
        default: break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    SpriteSlot_SetTransform(item->sprite, item->position, item->rotation, item->scale);
    if (context->timer != 0) --context->timer;
    if (context->timer8 != 0) --context->timer8;
    if (context->timerC != 0) --context->timerC;
    if (context->timer10 != 0) --context->timer10;
}
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

