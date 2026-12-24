/* clEnemyRunInterface and its two steering variants, clEnemyRunType1 and
 * clEnemyRunType2: the enemy-run TU 0x801EC404..0x801F0CBC, merged from 27
 * units (docs/notes/rtti_classes.md, "clEnemyRun").
 *
 * The class data (base lists, virtual tables, RTTI records and type names)
 * is the compiler's. Built with -inline deferred, so the definitions are
 * written in reverse address order (last function first). The free
 * functions that work on the enemy-run state through raw offsets keep the
 * views of their old units; each old unit sits in its own namespace so that
 * the views and helpers keep their names. The rodata block 0x803BD920
 * (tables addressed off the pooled section base) is still defined by hand in
 * the PhysicsState_RenewLine part.
 *
 * The seven floats at 0x806D1930 are this TU's globals; their dynamic
 * initialisation is the TU's __sinit (0x801F0C80). */
#include "game/ItemEffectBusPrivate.h"
#include "game/LUT_Trig.h"
#include "game/Debug.h"
#include "game/TornadoEffect.h"
#include "game/KartItem.h"
#include "game/types/clCarObject.h"
#include "game/types/KartTuningEntry.h"
#include "game/types/KartDriver.h"
#include "game/PhysicsCollisionPrivate.h"
#include "game/PhysicsGroundPrivate.h"
#include "game/types/Vec.h"
#include "game/RivalAvoidanceUnlockPrivate.h"
#include <stddef.h>
#include "game/GroundedMovementPrivate.h"
#include "game/singleton.h"
#include "game/SmoothingPrivate.h"

#include "game/EnemyRunInitPrivate.h"
#include "game/types/clEnemyRunInterface.h"
#include "game/clGame.h"

/* The TU's .rodata (0x803BD920..0x803BDED4), in the order the compiler
 * emits it: these four tables (no code reads the first two, and only the
 * first 9.6 of the third), then the zero initialisers of the local vectors in
 * function order, then the format strings. The functions that touch three
 * or more of them address them off one section base. */
extern "C" {
const float clEnemyRunInterface_rodata_803BD920[3] = {1.0f, 0.7f, 0.9f};
const float clEnemyRunInterface_rodata_803BD92C[18][7][2] = {
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
};
const float clEnemyRunInterface_rodata_803BDD1C[3] = {9.6f, 9.6f, 12.0f};
const PhysicsPlainVec g_enemyRunGroundCorners[4] = {
    {7.2000003f, 0.0f, 9.6f}, {-7.2000003f, 0.0f, 9.6f}, {7.2000003f, 0.0f, -9.6f}, {-7.2000003f, 0.0f, -9.6f},
};
}

/* The collision header exposes the shared zero 0x806DA42C as mutable. The
 * movement and spin-out code read it through a const declaration (one load
 * reused for several stores). */
namespace constView {
#ifdef __MWERKS__
extern "C" const float lbl_806DA42C;
#else
static const float &lbl_806DA42C = ::lbl_806DA42C;
#endif
}

/* The free functions of this TU that call each other, with their real
 * parameter types, and the path helpers that two parts read through
 * different views. */
extern "C" {
void KartPhysics_GroundedMovement(class clEnemyRunInterface *);
void KartPhysics_ApplyMovementForce(class clEnemyRunInterface *);
float AI_CalcRivalAvoidance(class clEnemyRunInterface *);
void KartPhysics_ApplyCollisionForce(class clEnemyRunInterface *);
void PhysicsState_WallCollisionCheck(class clEnemyRunInterface *);
int PhysicsState_KartCollisionCheck(class clEnemyRunInterface *);
void KartPhysics_AlignToGround(class clEnemyRunInterface *, Vec3 *, PhysicsGroundMatrix *, float);
void *Path_GetWaypointPtr(void *, int);
}

extern "C" {
#include "game/clEnemyParam.h"
}

extern "C" {
extern const float lbl_806DA530, lbl_806DA534, lbl_806DA538, lbl_806DA53C, lbl_806DA540, lbl_806DA544, lbl_806DA548;
float g_enemySpeedDeltaLimit = lbl_806DA530;
float g_enemyAvoidAngle = lbl_806DA534;
float g_enemyAvoidSteer = lbl_806DA538;
float g_enemySlipMaxSpeed = lbl_806DA53C;
float g_enemyImpactLimit = lbl_806DA540;
float g_enemyPushLimit = lbl_806DA544;
float g_enemyType2SteerGain = lbl_806DA548;
}

/* 0x801F0BD4 */



/* 0x801F0644 */
clEnemyRunInterface::clEnemyRunInterface(KartDriver *owner,TornadoEffect *tornado,int kart,int pathIndex,int character) {
    path.reset(new PathFollower(owner,kart));
    this->owner=owner;
    this->tornado=tornado;
    kartId=kart;
    pathId=pathIndex;
    active=1;
    enabled=1;
    collidedObject=0;
    collidedKart=0;
    maximumSpeed=0.0f;
    minimumSpeed=0.0f;
    targetMaximumSpeed=0.0f;
    targetMinimumSpeed=0.0f;
    wallHit=0;
    itemHitMode=0;
    transitTimer=0;
    scale=1.0f;
    slipStrength=0.0f;
    yawBias=0.0f;
    turnStep=0.0f;
    avoiding=0;
    avoidanceEnabled=0;
    spinning=0;
    collisionTimer=0;
    grounded=1;
    collision.set(0.0f,0.0f,0.0f);
    push.set(0.0f,0.0f,0.0f);
    vector12C.set(0.0f,0.0f,0.0f);
    vectorA8.set(0.0f,0.0f,0.0f);
    vectorB4.set(0.0f,0.0f,0.0f);
    if(character<0 || character>=10) characterId=0;
    else characterId=character;
    GetStartPosition(kartId,&position.x,&position.y,&position.z);
    PhysicsPlainVec ground = {0.0f, 0.0f, 0.0f};
    ground.x=position.x;
    ground.y=position.y;
    ground.z=position.z;
    float height;
    if(Terrain_GetGroundHeightWithPenetration(&ground,&height,0,0,lbl_806DA480)) position.y=height;
    previous.x=position.x;
    previous.y=position.y;
    previous.z=position.z;
    angularVelocity=0.0f;
    speed=0.0f;
    matrixYaw=lbl_806DA470*GetCourseStartYaw();
    yaw=matrixYaw;
    roll=0.0f;
    world.identity();
    float angle=matrixYaw;
    EnemyRunMatrix rotation;
    rotation.identity();
    float c=(float)cos(angle);
    float s=(float)sin(angle);
    rotation.m[0]=c;
    rotation.m[8]=s;
    rotation.m[10]=c;
    rotation.m[2]=-s;
    rotation*=world;
    world=rotation;
    cooldown=400;
    lateralWander=0.0f;
    lateralPosition=0.0f;
    wanderTimer=0;
    avoidanceMode=-1;
    avoidanceTimer=0;
    runChanceRate=0.0f;
    runChanceFrames=0;
    avoidanceOffset=0.0f;
    selectedPath=-1;
    previousSelectedPath=-1;
    fallingVelocity=0.0f;
    airborne=0;
    currentPath=-1;
    previousPath=-1;
    pathBlend=0.0f;
    targetPosition.z=0.0f;
    targetPosition.y=0.0f;
    targetPosition.x=0.0f;
    velocity.z=0.0f;
    velocity.y=0.0f;
    velocity.x=0.0f;
    warped=0;

}

/* 0x801F05A8 */
clEnemyRunInterface::~clEnemyRunInterface() {
    tornado = 0;
    owner = 0;
}

/* 0x801EFFA4..0x801F05A8 (was KartPhysics_UpdateSmoothing.cpp) */
/* Native reconstruction. */

extern "C" {
extern float lbl_806DA448, lbl_806DA44C;
extern int g_roundIndex, g_cupId;
}
/* The world matrix reset: zero and one are loaded once and stored. */
static inline void smoothingReset(EnemyRunMatrix &matrix) {
    float zero=lbl_806DA42C;
    float one=lbl_806DA450;
    for (int i=0;i<16;i++) matrix.m[i]=zero;
    matrix.m[0]=matrix.m[5]=matrix.m[10]=matrix.m[15]=one;
}
static inline void smoothingIdentity(EnemyRunMatrix &matrix) {
    for(int i=0;i<16;i++) matrix.m[i]=0.0f;
    matrix.m[0]=matrix.m[5]=matrix.m[10]=matrix.m[15]=1.0f;
}
static inline void smoothingMultiply(EnemyRunMatrix &a, const EnemyRunMatrix &b) {
    EnemyRunMatrix out;
    float *result=out.m;
    int n=0;
    for(int i=0;i<4;i++) {
        for(int j=0;j<4;j++) {
            float sum;
            float left0, right0, left1, right1, left2, right2, left3, right3;
            left0=a.m[i*4]; right0=b.m[j]; sum=left0*right0;
            left1=a.m[i*4+1]; right1=b.m[4+j]; sum+=left1*right1;
            left2=a.m[i*4+2]; right2=b.m[8+j]; sum+=left2*right2;
            left3=a.m[i*4+3]; right3=b.m[12+j]; sum+=left3*right3;
            result[n+j]=sum;
        }
        n+=4;
    }
    for(int k=0;k<16;k++) a.m[k]=out.m[k];
}
static inline float smoothingSqrt(float v) {
    if(v>lbl_806DA42C) {
        double e=__frsqrte(v);
        e=0.5*e*(3.0-v*(e*e));
        e=0.5*e*(3.0-v*(e*e));
        e=0.5*e*(3.0-v*(e*e));
        volatile float result=v*e;
        return result;
    }
    return v;
}
extern "C" void KartPhysics_UpdateSmoothing(clEnemyRunInterface *self) {
    if(!self->path.get()) return;
    if(!IsRaceStarted()) return;
    self->velocity.x=self->position.x-self->previous.x;
    self->velocity.y=self->position.y-self->previous.y;
    self->velocity.z=self->position.z-self->previous.z;
    self->previous.x=self->position.x;
    self->previous.y=self->position.y;
    self->previous.z=self->position.z;
    if(!self->airborne) {
        KartPhysics_GroundedMovement(self);
        KartPhysics_ApplyMovementForce(self);
    } else {
        float divided=self->speed/lbl_806DA44C;
        divided/=lbl_806DA44C;
        float speed=divided/lbl_806DA44C;
        if(speed<1.0f) speed=1.0f;
        float length=smoothingSqrt(speed*speed+self->velocity.y*self->velocity.y);
        float delta=length-speed;
        if(lbl_806DA42C<speed) {
            speed-=delta;
            if(speed<lbl_806DA42C) speed=lbl_806DA42C;
        }
        self->position.x+=speed*LUT_Cosine(self->yaw);
        self->position.z+=speed*LUT_Sine(self->yaw);
    }
    KartPhysics_ApplyCollisionForce(self);
    smoothingReset(self->world);
    PhysicsState_WallCollisionCheck(self);
    if((unsigned char)PhysicsState_KartCollisionCheck(self)==1) PhysicsState_WallCollisionCheck(self);
    KartPhysics_AlignToGround(self,(Vec3 *)&self->position,(PhysicsGroundMatrix *)&self->world,self->matrixYaw);
    EnemyRunMatrix scale;
    smoothingIdentity(scale);
    scale.m[0]=self->scale;
    scale.m[5]=self->scale;
    scale.m[10]=self->scale;
    smoothingMultiply(scale,self->world);
    self->world=scale;
    float targetMin;
    float targetMax=self->targetMaximumSpeed;
    targetMin=self->targetMinimumSpeed;
    int round=g_roundIndex;
    int cup=g_cupId;
    KartTuningEntry *tuning=GetKartTuningEntry(GetEnemyParam(),cup,round,self->kartId);
    float step=lbl_806DA444*(lbl_806DA448*tuning->accelRate);
    float minDelta=targetMin-self->minimumSpeed;
    if(step<minDelta) self->minimumSpeed+=step;
    else if(minDelta < -step) self->minimumSpeed-=step;
    else self->minimumSpeed=targetMin;
    self->targetMinimumSpeed=targetMin;
    float maxDelta=targetMax-self->maximumSpeed;
    if(step<maxDelta) self->maximumSpeed+=step;
    else if(maxDelta < -step) self->maximumSpeed-=step;
    else self->maximumSpeed=targetMax;
    self->targetMaximumSpeed=targetMax;
    self->path->Update();
}



/* 0x801EED14..0x801EFFA4 (was KartPhysics_GroundedMovement.cpp) */
/* Grounded AI movement, reconstructed from 0x801EED14..0x801EFFA4. */

extern "C" {
extern AIPairRecord g_aiPairRecords[8];
extern void *g_courseData;
extern const float lbl_806DA4FC;
extern float g_enemySpeedDeltaLimit, g_enemySlipMaxSpeed;
float PseudoRandom_Next();
float LateralOffset_GetMagnitude(int kart);
int PseudoRandom_NextIndex();
int RivalAvoidance_CalcPattern(int kart, int rank, float distance);
int RivalPattern_GetAvoidMode(int);
int RivalPattern_GetAvoidTimer(int);
float RivalPattern_GetMagnitude(int);
void GetSpawnPosition(PhysicsPlainVec *, float,float,float);
void Mtx44_GetTranslation_RowMajor(PhysicsPlainVec *, const void *);
void Vec3_Subtract_DestFirst(PhysicsPlainVec *, const PhysicsPlainVec *, const PhysicsPlainVec *);
void Vec3_Add_DestFirst(PhysicsPlainVec *, const PhysicsPlainVec *, const PhysicsPlainVec *);
void Vec2_RotateY(PhysicsPlainVec *, const PhysicsPlainVec *, float);
GroundedWaypoint *CourseData_GetPath(void *, int);
int CourseData_ResolveByKey(void *, const void *);
int PathIndex_AdvanceCircular(void *, int);
float Vec3_DistanceSqrt(const PhysicsPlainVec *, const PhysicsPlainVec *);
#ifdef __MWERKS__
void Vec3_Lerp(PhysicsPlainVec *, PhysicsPlainVec, PhysicsPlainVec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(PhysicsPlainVec *, PhysicsPlainVec *, PhysicsPlainVec *, float);
static inline void Vec3_Lerp_ByValue(PhysicsPlainVec *out, PhysicsPlainVec a, PhysicsPlainVec b, float t) { Vec3_Lerp(out, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
float Vec3_HorizontalYawTo(const PhysicsPlainVec *, const PhysicsPlainVec *);
void Vec3_Copy(PhysicsPlainVec *, const PhysicsPlainVec *);
float EnemyParam_GetSlipScalePercent();
}

#define lbl_806DA42C constView::lbl_806DA42C

static inline void groundedSqrt(float &v) {
    if (v > 0.0f) {
        double e=__frsqrte(v);
        e=0.5*e*(3.0-v*(e*e));
        e=0.5*e*(3.0-v*(e*e));
        e=0.5*e*(3.0-v*(e*e));
        volatile float result=v*e;
        v=result;
    }
}
static inline void groundedAngle(float &a) {
    while (3.1415927f <= a) a-=6.2831855f;
    while (a < -3.1415927f) a+=6.2831855f;
}
static inline float groundedTargetSpeed(float angle, float maximum, float minimum) {
    return (maximum-minimum)/lbl_806DA4FC*(lbl_806DA4FC-angle)+minimum;
}
/* The singleton accessor keeps its null fallback in the target. */
static inline void *courseData() {
    return SINGLETON_INSTANCE(g_courseData);
}

#ifdef __MWERKS__
// fakematch (register allocation): share the waypoint stride separately from
// the component addresses. Natural code: read path[index].x, .y and .z.
// What the trace shows (12-24): the image wants the product index * 16 in a
// register numbered below the three words that initialise `start`, and the
// pointer path + product in a temporary numbered above them; then the pointer
// is coloured first (r10), the words after it (r9, r10, r11) and the product
// last (r12). Every plain form numbers them the other way round (9 lines:
// product r10, second word r12): a reference or pointer to path[index], in
// this inline or at the call. Taking the pointer before `start` is declared
// gives the product r12 but the pointer r11 (10 lines). path[index].x three
// times through an inline parameter shares product + 4 and reads with lfsx.
static inline float groundedWaypointComponent(const float *first, unsigned int byteOffset) {
    unsigned long address = reinterpret_cast<unsigned long>(first) + byteOffset;
    return *reinterpret_cast<const float *>(address);
}
#endif

static inline void groundedSetWaypoint(PhysicsPlainVec &start, const GroundedWaypoint *path, int index) {
#ifdef __MWERKS__
    unsigned int byteOffset = static_cast<unsigned int>(index) * sizeof(GroundedWaypoint);
    start.set(groundedWaypointComponent(&path->x, byteOffset),
              groundedWaypointComponent(&path->y, byteOffset),
              groundedWaypointComponent(&path->z, byteOffset));
#else
    const GroundedWaypoint &point = path[index];
    start.set(point.x, point.y, point.z);
#endif
}

static inline float groundedTravelSqrt(float v) {
    if (v > 0.0f) {
        double e=__frsqrte(v);
        e=0.5*e*(3.0-v*(e*e));
        e=0.5*e*(3.0-v*(e*e));
        e=0.5*e*(3.0-v*(e*e));
        volatile float result=v*e;
        return result;
    }
    return v;
}
static inline void groundedTravel(clEnemyRunInterface *self) {
    float speed=self->speed/60.0f/60.0f/60.0f;
    if (speed<1.0f) speed=1.0f;
    float length=groundedTravelSqrt(speed*speed+self->velocity.y*self->velocity.y);
    float delta=length-speed;
    if (0.0f<speed) {
        speed-=delta;
        if (speed<0.0f) speed=0.0f;
    }
    self->position.x+=speed*LUT_Cosine(self->yaw);
    self->position.z+=speed*LUT_Sine(self->yaw);
}

/* fakematch (pragma): common subexpression elimination is off for this one
 * function. natural: no pragma.
 * Measured 12-24: without it the function is three instructions short and
 * differs in three places, all of them values the target computes twice:
 * the candidate point's y is loaded before its z (the two reads of the
 * record), the speed limit constant is loaded again inside
 * groundedTargetSpeed, and `0.017453292f * oldTurn` is multiplied out a
 * second time after the two wrap loops. The rest of the function is the
 * same either way. */
#pragma push
#pragma opt_common_subs off
extern "C" void KartPhysics_GroundedMovement(clEnemyRunInterface *self) {
    /* fakematch: keeping these steering and distance locals in the outer scope
     * gives them distinct registers across the optional rival adjustment. */
    float heading, distance;
    float oldTurn, savedStep;
    if (self->cooldown>0) --self->cooldown;
    if (!self->active) return;

    if (self->wanderTimer>0) --self->wanderTimer;
    else {
        int lateral=self->owner->rank;
        float random=PseudoRandom_Next();
        float magnitude = LateralOffset_GetMagnitude(lateral);
        self->lateralWander = magnitude * random;
        self->wanderTimer=PseudoRandom_NextIndex()%120+160;
    }
    if (self->avoidanceTimer>0) --self->avoidanceTimer;
    switch (self->avoidanceMode) {
    case 0: case 1: case 2: case 3:
        if (self->avoidanceTimer<=0) {
            if (self->selectedPath!=-1) self->path->RequestPath(self->previousSelectedPath);
            self->avoidanceOffset=0.0f;
            self->selectedPath=-1;
            self->previousSelectedPath=-1;
            self->avoidanceMode=-1;
        }
        break;
    case -1: default:
        if (self->avoidanceTimer<=0) {
            int lateral;
            AIPairRecord *pair=&g_aiPairRecords[self->kartId];
            float magnitude=1.0f;
            if (pair->nearestKart>=0) {
                float distance=pair->distanceSquared;
                lateral=self->owner->rank;
                groundedSqrt(distance);
                int driver=RaceSlot_GetDriverId(pair->nearestKart);
                int pattern=RivalAvoidance_CalcPattern(lateral,driver,distance);
                if (pattern>=0) {
                    self->avoidanceMode=RivalPattern_GetAvoidMode(pattern);
                    self->avoidanceTimer=RivalPattern_GetAvoidTimer(pattern);
                    magnitude=RivalPattern_GetMagnitude(pattern);
                }
            }
            switch (self->avoidanceMode) {
            case 0: case 1: {
                PhysicsPlainVec position;
                GetSpawnPosition(&position,self->position.x,self->position.y,self->position.z);
                PhysicsPlainVec other;
                Mtx44_GetTranslation_RowMajor(&other,KartDriver_GetKartRootMtx(pair->nearestDriver));
                Vec3_Subtract_DestFirst(&other,&other,&position);
                Vec2_RotateY(&other,&other,-self->matrixYaw);
                if (self->avoidanceMode==0) {
                    if (0.0f<other.x) self->avoidanceOffset=magnitude;
                    else self->avoidanceOffset=-magnitude;
                } else {
                    if (0.0f<other.x) self->avoidanceOffset=-magnitude;
                    else self->avoidanceOffset=magnitude;
                }
                break;
            }
            case 2: case 3: {
                PhysicsPlainVec other;
                Mtx44_GetTranslation_RowMajor(&other,KartDriver_GetKartRootMtx(pair->nearestDriver));
                float leftDistance=0.0f;
                int left=-1, right=-1;
                float rightDistance=leftDistance;
                PathFollower *follower=self->path.get();
                void *course=courseData();
                GroundedWaypoint *path=CourseData_GetPath(course,follower->GetPath());
                int count=CourseData_ResolveByKey(courseData(),path);
                int index=self->path->GetWaypointIndex()%count;
                PhysicsPlainVec start = {0.0f, 0.0f, 0.0f};
                groundedSetWaypoint(start, path, index);
                index=(index+1)%count;
                PhysicsPlainVec end = {0.0f, 0.0f, 0.0f};
                end.set(path[index].x,path[index].y,path[index].z);
                PhysicsPlainVec direction = {0.0f, 0.0f, 0.0f};
                direction.set(end.x-start.x,end.y-start.y,end.z-start.z);
                float startZ = start.z;
                float directionZ = direction.z;
                for (int i=0;i<5;i++) {
                    GroundedWaypoint *candidate=CourseData_GetPath(courseData(),i);
                    if (candidate && i!=self->path->GetPath()) {
                        int n=CourseData_ResolveByKey(courseData(),candidate);
                        int j=self->path->GetWaypointIndex()%n;
                        PhysicsPlainVec point = {0.0f, 0.0f, 0.0f};
                        /* Target reads +0x10 for this z, across the record boundary. */
                        GroundedWaypoint *record=candidate+j;
                        point.x=record->x;
                        point.y=record->y;
                        point.z=record[1].metadata;
                        float distance=Vec3_DistanceSqrt(&other,&point);
                        PhysicsPlainVec delta = {0.0f, 0.0f, 0.0f};
                        delta.set(point.x-start.x,point.y-start.y,point.z-startZ);
                        if (direction.x*delta.z-directionZ*delta.x>0.0f) {
                            if (left<0) { left=i; leftDistance=distance; }
                            if (leftDistance>distance) { leftDistance=distance; left=i; }
                        } else {
                            if (right<0) { right=i; rightDistance=distance; }
                            if (rightDistance>distance) { right=i; rightDistance=distance; }
                        }
                    }
                }
                float pathSide=direction.x*(other.z-startZ)-directionZ*(other.x-start.x);
                self->previousSelectedPath=self->selectedPath;
                if (pathSide>0.0f) {
                    if (self->avoidanceMode==2) self->selectedPath=left;
                    else self->selectedPath=right;
                } else {
                    if (self->avoidanceMode==2) self->selectedPath=right;
                    else self->selectedPath=left;
                }
                if (self->selectedPath!=-1) {
                    self->path->RequestPath(self->selectedPath);
                    self->lateralWander=0.0f;
                    self->wanderTimer=self->avoidanceTimer;
                }
                break;
            }
            case -1: default: self->avoidanceTimer=30; break;
            }
        }
        break;
    }

    void *path=self->path->GetCursor();
    GroundedWaypoint *ahead=(GroundedWaypoint *)Path_GetWaypointPtr(path,PathIndex_AdvanceCircular(path,2));
    float yaw=self->yaw;
    float bend=(float)atan2(ahead->x-self->position.x,ahead->z-self->position.z)-yaw;
    groundedAngle(bend);
    float angle=(float)__fabs(57.29578f*bend);
    if (lbl_806DA4FC<=angle) angle=lbl_806DA4FC;
    float target=groundedTargetSpeed(angle,self->maximumSpeed,self->minimumSpeed);
    float delta=target-self->speed;
    float limit=g_enemySpeedDeltaLimit;
    if (limit<=delta) delta=limit;
    else if (delta<=-limit) delta=-limit;
    delta /= 38.0f;
    self->speed += delta;
    if (self->maximumSpeed<=self->speed) self->speed=self->maximumSpeed;
    else if (self->speed<=self->minimumSpeed) self->speed=self->minimumSpeed;

    int selected=self->path->GetPath();
    if (self->selectedPath!=-1) selected=self->selectedPath;
    if (self->currentPath!=selected) {
        float zero=0.0f;
        self->previousPath=self->currentPath;
        self->currentPath=selected;
        self->pathBlend=zero;
    }
    float fullBlend=1.0f;
    self->pathBlend+=0.008333334f;
    if (fullBlend<self->pathBlend) self->pathBlend=fullBlend;

    PhysicsPlainVec current = {0.0f, 0.0f, 0.0f};
    int currentPath=self->currentPath;
    if (currentPath==-1) {
        PathFollower *follower=self->path.get();
        GroundedWaypoint *p=(GroundedWaypoint *)follower->GetWaypointAhead(follower->GetWaypointIndex());
        GetSpawnPosition(&current,p->x,p->y,p->z);
    } else {
        GroundedWaypoint *p=CourseData_GetPath(courseData(),currentPath);
        int count=CourseData_ResolveByKey(courseData(),p);
        int index=self->path->GetWaypointIndex()%count;
        GetSpawnPosition(&current,p[index].x,p[index].y,p[index].z);
        int previousPath=self->previousPath;
        if (previousPath!=-1 && 1.0f!=self->pathBlend) {
            p=CourseData_GetPath(courseData(),previousPath);
            count=CourseData_ResolveByKey(courseData(),p);
            index=self->path->GetWaypointIndex()%count;
            PhysicsPlainVec previous = {0.0f, 0.0f, 0.0f};
            previous.x=p[index].x;
            previous.y=p[index].y;
            previous.z=p[index].z;
            Vec3_Lerp(&current,current,previous,self->pathBlend);
        }
    }
    PhysicsPlainVec next = {0.0f, 0.0f, 0.0f};
    currentPath=self->currentPath;
    if (currentPath==-1) {
        PathFollower *follower=self->path.get();
        GroundedWaypoint *p=(GroundedWaypoint *)follower->GetWaypointAhead(follower->GetWaypointIndex()+1);
        GetSpawnPosition(&next,p->x,p->y,p->z);
    } else {
        GroundedWaypoint *p=CourseData_GetPath(courseData(),currentPath);
        int count=CourseData_ResolveByKey(courseData(),p);
        int index=(self->path->GetWaypointIndex()+1)%count;
        GetSpawnPosition(&next,p[index].x,p[index].y,p[index].z);
        int previousPath=self->previousPath;
        if (previousPath!=-1 && 1.0f!=self->pathBlend) {
            p=CourseData_GetPath(courseData(),previousPath);
            count=CourseData_ResolveByKey(courseData(),p);
            index=self->path->GetWaypointIndex()%count;
            PhysicsPlainVec previous = {0.0f, 0.0f, 0.0f};
            previous.x=p[index].x;
            previous.y=p[index].y;
            previous.z=p[index].z;
            Vec3_Lerp(&next,next,previous,self->pathBlend);
        }
    }
    float pathYaw=Vec3_HorizontalYawTo(&current,&next);
    PhysicsPlainVec localPosition;
    GetSpawnPosition(&localPosition,self->position.x,self->position.y,self->position.z);
    Vec3_Subtract_DestFirst(&localPosition,&localPosition,&current);
    Vec2_RotateY(&localPosition,&localPosition,-pathYaw);
    PhysicsPlainVec offset;
    if (0.0f==self->avoidanceOffset) {
        if (0.0f<localPosition.x) GetSpawnPosition(&offset,self->lateralWander,0.0f,0.0f);
        else GetSpawnPosition(&offset,-self->lateralWander,0.0f,0.0f);
    } else GetSpawnPosition(&offset,self->avoidanceOffset,0.0f,0.0f);
    float wander = self->lateralWander;
    float difference=offset.x-self->lateralPosition;
    if (wander<(float)__fabs(difference)) {
        if (difference>0.0f) offset.x-=wander;
        else offset.x+=wander;
    }
    int pathId=self->path.get() ? self->path->GetPath() : -1;
    if (pathId==1 && offset.x>0.0f) offset.x=0.0f;
    pathId=self->path.get() ? self->path->GetPath() : -1;
    if (pathId==5 && offset.x<0.0f) offset.x=0.0f;
    Vec2_RotateY(&offset,&offset,pathYaw);
    Vec3_Add_DestFirst(&current,&current,&offset);
    PhysicsPlainVec toward = {0.0f, 0.0f, 0.0f};
    toward.set(current.x-self->position.x,current.y-self->position.y,current.z-self->position.z);
    float forward=toward.z;
    heading=(float)atan2(toward.x,forward)-self->yaw;
    groundedAngle(heading);
    float squared = toward.x * toward.x;
    distance = forward * forward + squared;
    groundedSqrt(distance);
    float side=toward.x*LUT_Sine(heading);
    side=forward*LUT_Cosine(heading)-side;
    Vec3_Copy(&self->targetPosition,&current);
    int advanced=0;
    if (distance<120.0f || (side<=0.0f && distance<40.0f)) {
        self->path->AdvanceWaypoint();
        advanced=1;
    } else {
        PathFollower *follower=self->path.get();
        GroundedWaypoint *p=(GroundedWaypoint *)follower->GetWaypointAhead(follower->GetWaypointIndex()-1);
        PhysicsPlainVec previous = {0.0f, 0.0f, 0.0f};
        previous.x=p->x;
        previous.y=p->y;
        previous.z=p->z;
        follower=self->path.get();
        p=(GroundedWaypoint *)follower->GetWaypointAhead(follower->GetWaypointIndex());
        PhysicsPlainVec point = {0.0f, 0.0f, 0.0f};
        point.x=p->x;
        point.y=p->y;
        point.z=p->z;
        float angle=-Vec3_HorizontalYawTo(&previous,&point);
        PhysicsPlainVec passed;
        passed.x=self->position.x-current.x;
        passed.y=self->position.y-current.y;
        passed.z=self->position.z-current.z;
        Vec2_RotateY(&passed,&passed,angle);
        if (0.0f<passed.z) { self->path->AdvanceWaypoint(); advanced=1; }
    }
    float steering=heading;
    if (self->avoidanceEnabled) {
        AIPairRecord *pair=g_aiPairRecords+self->kartId;
        if (pair->avoidState!=2) steering=heading+AI_CalcRivalAvoidance(self);
    }
    if (self->cooldown<=0) steering+=self->CalcSteering(steering);
    steering+=self->yawBias;
    float normalized=steering;
    groundedAngle(normalized);
    float converted=self->speed/60.0f/60.0f/60.0f;
    float speedFactor=0.07f*converted;
    if (1.0f<speedFactor) speedFactor=1.0f;
    float distanceFactor=100.0f/distance;
    if (1.0f<distanceFactor) distanceFactor=1.0f;
    float turn=0.1f*(speedFactor*(normalized*distanceFactor));
    savedStep = self->turnStep;
    if (savedStep != lbl_806DA42C) {
        oldTurn = self->angularVelocity;

        float retainedTurn=0.017453292f*oldTurn;
        turn -= retainedTurn;
        turn /= savedStep;
        float fraction=turn;
        while (1.0f<=fraction) fraction-=1.0f;
        while (fraction<=-1.0f) fraction+=1.0f;
        turn-=fraction;
        if (0.5f<=fraction) turn+=1.0f;
        else if (fraction<=-0.5f) turn-=1.0f;
        retainedTurn=0.017453292f*oldTurn;
        turn *= savedStep;
        turn+=retainedTurn;
    }
    self->angularVelocity=57.29578f*turn;
    if (self->enabled) self->yaw+=turn;
    if (advanced) {
        float zero=0.0f;
        self->slipStrength=(float)__fabs(57.29578f*normalized);
        self->slipStrength-=3.4f;
        if (self->slipStrength<zero) self->slipStrength=zero;
        self->slipStrength*=0.8f;
    }
    float speed=self->speed;
    if (g_enemySlipMaxSpeed<=speed) speed=g_enemySlipMaxSpeed;
    float scale=0.01f*EnemyParam_GetSlipScalePercent();
    scale=6.0f*scale;
    float slip=self->slipStrength*(speed/(g_enemySlipMaxSpeed/scale));
    if (self->angularVelocity<0.0f) slip=-slip;
    float step=0.8f;
    if (self->avoiding) step=1.4f;
    if (0.0f!=self->yawBias) step=1.4f;
    if (self->collisionTimer>0) step=1.4f;
    if (slip<self->roll) self->roll-=step;
    if (self->roll<slip) self->roll+=step;
    if (30.0f<self->roll) self->roll=30.0f;
    if (self->roll<-30.0f) self->roll=-30.0f;
    float slipYaw=0.017453292f*self->roll;
    self->matrixYaw=self->yaw+slipYaw;
    groundedTravel(self);
}
#pragma pop


#undef Vec3_Lerp
#undef lbl_806DA42C


/* 0x801EE7F0..0x801EECD8 (was AI_CalcRivalAvoidance.cpp) */
extern "C" {
extern struct PathManager *g_pathSystem;
extern AIPairRecord g_aiPairRecords[8];
extern const float lbl_806DA4E0,lbl_806DA4E8,lbl_806DA4EC,lbl_806DA4F0;
extern float lbl_806DA4F4,lbl_806DA4F8,lbl_806DA448;
extern float g_enemyAvoidAngle,g_enemyAvoidSteer;
PathEntry *PathManager_GetEntrySubStruct(void *, int);
int Waypoint_FindNearest(void *, int, float,float,float,float);
int Path_GetTotalCount(void *);
float PSVECSquareDistance(const void *,const void *);
}
static inline float rivalSegmentYaw(const RivalWaypoint *a, const RivalWaypoint *b) {
    float angle=(float)atan2(b->x-a->x,b->z-a->z);
    return angle;
}
static inline float reduceRivalAngle(float angle, float bound, float turn) {
    while(bound<=angle) angle-=turn;
    return angle;
}
static inline float raiseRivalAngle(float angle, float bound, float turn) {
    while(angle<bound) angle+=turn;
    return angle;
}
static inline float normalizeRivalAngle(float angle) {
    angle=reduceRivalAngle(angle,3.1415927f,6.2831855f);
    return raiseRivalAngle(angle,-3.1415927f,6.2831855f);
}
static inline unsigned char findRival(clEnemyRunInterface *self,RivalAvoidanceCandidate &candidate) {
    AIPairRecord *tracking=&g_aiPairRecords[self->kartId];
    if(tracking->nearestKart<0) return 0;
    {
        PathEntry *rival=PathManager_GetEntrySubStruct(g_pathSystem,tracking->nearestKart);
        if(rival->node<0) return 0;
        else {
            PathEntry *entry=PathManager_GetEntrySubStruct(g_pathSystem,self->pathId);
            float yaw=self->yaw;
            float angle=normalizeRivalAngle((float)atan2(*rival->px-*entry->px,*rival->pz-*entry->pz)-yaw);
            if(-g_enemyAvoidAngle<angle && angle<g_enemyAvoidAngle) {
                candidate.distance=tracking->distanceSquared;
                candidate.position.set(*rival->px,*rival->py,*rival->pz);
                candidate.id=tracking->nearestKart;
                candidate.angle=angle;
                return 1;
            } else return 0;
        }
    }
    return 0;
}
struct RivalProbeOffset {
    float x, z;
    RivalProbeOffset(float distance, float cosine, float sine)
        : x(distance * cosine), z(distance * sine) {}
};
extern "C" float AI_CalcRivalAvoidance(clEnemyRunInterface *self) {
    PathEntry *entry=PathManager_GetEntrySubStruct(g_pathSystem,self->pathId);
    if(!entry || entry->node<0) return 0.0f;
    self->avoiding=0;
    RivalAvoidanceCandidate candidate;
    unsigned char found=findRival(self,candidate);
    if(!found) return 0.0f;
    if(2.7e+05f<candidate.distance || candidate.distance<192.0f) return 0.0f;
    self->avoiding=1;
    float minDistance = 192.0f;
    float distanceRange = 269808.0f;
    float gain = (distanceRange - (candidate.distance - minDistance)) / distanceRange;
    gain += 0.02f;
    float amount = g_enemyAvoidSteer * gain;
    static float angleHi = 0.7f*g_enemyAvoidAngle;
    static float angleLo = -angleHi;
    if(candidate.angle>angleHi) return -amount;
    if(angleLo>candidate.angle) return amount;
    void *path=self->path->GetCursor();
    /* fakematch: the ray origin is materialized after the path lookup.
     * natural: pass &candidate.position to both raycasts.
     * Tried 12-24, all 146 lines: `&candidate.position` in both calls, a
     * pointer local (plain or const) here or after the waypoint lookup, a
     * reference, a `Position()` accessor on the candidate, and findRival
     * storing the three members instead of calling set(). In every one
     * the compiler forms the address once at the top (`addi r30, r1,
     * 0x68` beside the candidate's constructor) and keeps it in r30 for
     * the whole function, so `self` moves to r29; the target forms it
     * here, in the register `self` has left. */
    PhysicsPlainVec *rayStart = reinterpret_cast<PhysicsPlainVec *>(
        reinterpret_cast<char *>(&candidate) + offsetof(RivalAvoidanceCandidate, position));
    int nearest = Waypoint_FindNearest(path, 0, candidate.position.x, candidate.position.y,
                                      candidate.position.z, 600.0f);
    float yaw;
    if(nearest>=0) {
        RivalWaypoint *a=(RivalWaypoint *)Path_GetWaypointPtr(path,nearest);
        RivalWaypoint *b=(RivalWaypoint *)Path_GetWaypointPtr(path,(nearest+1)%Path_GetTotalCount(path));
        if(b->valid<0) b=(RivalWaypoint *)Path_GetWaypointPtr(path,0);
        yaw=rivalSegmentYaw(a,b);
    } else yaw=GetCourseStartYaw();
    yaw=1.5707964f+yaw;
    float c=LUT_Cosine(yaw);
    float s=LUT_Sine(yaw);
    float distance=1e+03f;
    RivalProbeOffset offset(distance,c,s);
    PhysicsCollisionVec endpoint;
    endpoint.set(candidate.position.x+offset.x,candidate.position.y,candidate.position.z+offset.z);
    PhysicsCollisionVec hit;
    PhysicsCollisionVec normal;
    if(Terrain_RaycastWall(rayStart,&endpoint,&hit,&normal)) {
        PhysicsPlainVec from = {0.0f, 0.0f, 0.0f};
        PhysicsPlainVec to = {0.0f, 0.0f, 0.0f};
        from.set(candidate.position.x,candidate.position.y,candidate.position.z);
        to.set(hit.x,hit.y,hit.z);
        distance=PSVECSquareDistance(&from,&to);
    }
    endpoint.set(candidate.position.x-offset.x,candidate.position.y,candidate.position.z-offset.z);
    if(Terrain_RaycastWall(rayStart,&endpoint,&hit,&normal)) {
        PhysicsPlainVec from = {0.0f, 0.0f, 0.0f};
        PhysicsPlainVec to = {0.0f, 0.0f, 0.0f};
        from.set(candidate.position.x,candidate.position.y,candidate.position.z);
        to.set(hit.x,hit.y,hit.z);
        distance=PSVECSquareDistance(&from,&to);
    }
    if(distance>1e+03f) return amount;
    return -amount;
}




/* 0x801EE36C..0x801EE7F0 (was fn_801EE36C.cpp) */
/* KartPhysics_ApplyMovementForce matches. The transit block computes the scale before delta and
 * reads previous.x for the position through a float pointer: that keeps the
 * IR optimiser from CSE-ing previous.x into a frontend @temp (numbered before
 * every backend temp), so the backend load is numbered after the 0.0125f
 * constant and coloured first (docs/mwcc_internals.md, "Vreg numbering").
 * The extra weak Vec destructor is unowned. */

extern "C" {
}

template <class V> static inline float MovementLength(const V &v)
{
    float squared = (v.x * v.x + v.y * v.y) + v.z * v.z;
    if (squared > 0.0f) {
        double estimate = __frsqrte(squared);
        estimate = 0.5 * estimate * (3.0 - squared * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - squared * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - squared * (estimate * estimate));
        volatile float rounded = squared * estimate;
        return rounded;
    }
    return squared;
}

static inline float MovementInverseLength(const Vec3c &v)
{
    return 1.0f / MovementLength(v);
}

static inline void ScaleTransit(Vec3c &v, float scale)
{
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

extern "C" void KartPhysics_ApplyMovementForce(clEnemyRunInterface *self)
{
    if (self->runChanceFrames > 0) {
        Vec3c delta(self->position.x, self->position.y, self->position.z);
        delta.x -= self->previous.x;
        delta.y -= self->previous.y;
        delta.z -= self->previous.z;
        float length = MovementLength(delta);
        if (length) {
            float scale = self->runChanceRate * MovementInverseLength(delta);
            delta.x *= scale;
            delta.y *= scale;
            delta.z *= scale;
            self->position.x = delta.x + self->position.x;
            self->position.y = delta.y + self->position.y;
            self->position.z = delta.z + self->position.z;
            --self->runChanceFrames;
            KartBody_SetWarpTransitFlag(self->tornado, 1);
            return;
        }
    } else if (0.0f < self->runChanceRate) {
        Vec3c delta(self->position.x, self->position.y, self->position.z);
        delta.x -= self->previous.x;
        delta.y -= self->previous.y;
        delta.z -= self->previous.z;
        float length = MovementLength(delta);
        if (length) {
            float scale = self->runChanceRate * MovementInverseLength(delta);
            delta.x *= scale;
            delta.y *= scale;
            delta.z *= scale;
            self->position.x = delta.x + self->position.x;
            self->position.y = delta.y + self->position.y;
            self->position.z = delta.z + self->position.z;
            self->runChanceRate *= 0.8f;
            if (self->runChanceRate < 0.1f) self->runChanceRate = 0.0f;
        }
    }
    if (self->transitTimer > 0) {
        float s = 0.0125f * (float)self->transitTimer + 1.0f;
        Vec3c delta(self->position.x, self->position.y, self->position.z);
        delta.x -= self->previous.x;
        delta.y -= self->previous.y;
        delta.z -= self->previous.z;
        ScaleTransit(delta, s);
        self->position.x = delta.x + ((float*)&self->previous)[0];
        self->position.y = delta.y + self->previous.y;
        self->position.z = delta.z + self->previous.z;
        --self->transitTimer;
        if (self->transitTimer <= 0) {
            self->itemHitMode = 0;
            self->transitTimer = 0;
        }
    } else if (self->itemHitMode != 0) {
        self->transitTimer = 120;
    }
    if (self->itemHitMode == 2) KartBody_SetWarpTransitFlag(self->tornado, 1);
    else KartBody_SetWarpTransitFlag(self->tornado, 0);
}



/* 0x801EDFEC..0x801EE36C (was KartPhysics_ApplyCollisionForce.cpp) */

static inline void set_vector(Vec &dest, float x, float y, float z) {
    dest.x = x;
    dest.y = y;
    dest.z = z;
}

extern "C" {
void PSVECScale(const Vec *src, Vec *dst, float scale);
extern float g_enemyImpactLimit;
extern float g_enemyPushLimit;
}

static inline float vector_length(const PhysicsCollisionVec &v) {
    float value = (v.x * v.x + v.y * v.y) + v.z * v.z;
    volatile float result;

    if (value > 0.0f) {
        double estimate = __frsqrte(value);
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        result = value * estimate;
        return result;
    }

    return value;
}

static inline void subtract_vector(PhysicsCollisionVec &dest, const Vec &src) {
    dest.x -= src.x;
    dest.y -= src.y;
    dest.z -= src.z;
}

static inline void set_scaled(Vec &dest, float ax, float ay, float az, float factor) {
    dest.x = ax * factor;
    dest.y = ay * factor;
    dest.z = az * factor;
}

static inline void apply_push(clEnemyRunInterface *self, Vec &push) {
    float dx;
    float dy;
    float dz;
    float scale;
    int timer;
    /* fakematch: the copy goes through a pointer local, which keeps its
     * stores (regalloc_patterns 131; this used to be a volatile read), but
     * the components are still read z, y, x and stored y, x, z by hand (x, y,
     * z order fails). natural: Vec push = self->push. */
    Vec *snapshot = &push;
    float rawZ = self->push.z;
    float rawY = self->push.y;
    float rawX = self->push.x;
    snapshot->y = rawY;
    snapshot->x = rawX;
    snapshot->z = rawZ;

    if (self->spinning == 0) {
        /* Original damping is one ULP below 0.6f. */
        scale = 0.59999996f;
        dx = rawX * scale;
        dy = rawY * scale;
        dz = rawZ * scale;
        set_vector(push, dx, dy, dz);

        timer = self->collisionTimer;
        if (timer > 0) {
            scale = (float)(20 - timer) / 20.0f;
            set_scaled(push, dx, dy, dz, scale);
        }
    }

    subtract_vector(self->position, push);
}

extern "C" void KartPhysics_ApplyCollisionForce(clEnemyRunInterface *self) {
    float gain;
    float turn;
    float dx;
    PhysicsCollisionVec offset;
    Vec callVec;
    Vec push;
    float len;
    float limit;
    float scale;
    float dy;
    float angleDelta;
    float dz;

    len = vector_length(self->collision);
    limit = g_enemyImpactLimit;
    if (limit < len) {
        scale = limit / len;
        self->collision.x *= scale;
        self->collision.y *= scale;
        self->collision.z *= scale;
    }

    if (self->active != 0) {
        self->position.x -= self->collision.x;
        self->position.y -= self->collision.y;
        self->position.z -= self->collision.z;
    }

    scale = 0.92f;
    self->collision.x *= scale;
    self->collision.y *= scale;
    self->collision.z *= scale;

    dx = self->position.x - self->previous.x;
    dy = self->position.y - self->previous.y;
    dz = self->position.z - self->previous.z;
    double magnitude = __fabs(self->yaw - self->matrixYaw);
    angleDelta = (float)magnitude;
    offset.set(dx, dy, dz);

    if (0.0f < angleDelta) {
        turn = 1.1f + angleDelta;
        gain = 0.009f;
        turn *= turn;
        set_vector(callVec, dx, dy, dz);
        PSVECScale(&callVec, &callVec, turn * gain);
        self->push.x += callVec.x;
        self->push.y += callVec.y;
        self->push.z += callVec.z;
    }

    len = vector_length(self->push);
    limit = g_enemyPushLimit;
    if (limit < len) {
        scale = limit / len;
        self->push.x *= scale;
        self->push.y *= scale;
        self->push.z *= scale;
    }

    if (self->active != 0) {
        apply_push(self, push);
    }

    scale = 0.88f;
    self->push.x *= scale;
    self->push.y *= scale;
    self->push.z *= scale;
}




/* 0x801ED798..0x801EDFEC (was fn_801ED798.cpp) */
/* Native candidate: 99.90619% text. Matrix multiplication and clearance
 * handling match; corner scaling retains eight FP register differences.
 * This TU stays NonMatching. */

static inline void CopyGroundMatrix(PhysicsGroundMatrix &to, const PhysicsGroundMatrix &from)
{
    for (int i = 0; i < 16; ++i) ((float *)to.m)[i] = ((const float *)from.m)[i];
}

static inline void SetGroundTranslation(PhysicsGroundMatrix &matrix, float x, float y, float z)
{
    matrix.m[3][0] = x;
    matrix.m[3][1] = y;
    matrix.m[3][2] = z;
}

static inline void AccumulateGroundProduct(float &value, float right, float left)
{
    value += left * right;
}

static inline void MultiplyGroundMatrix(PhysicsGroundMatrix &rotation,
                                        const PhysicsGroundMatrix &original)
{
    PhysicsGroundMatrix product;
    float *output = (float *)product.m;
    int col;
    int index;
    int row;
    float value;
    index = 0;
    for (row = 0; row < 4; ++row) {
        for (col = 0; col < 4; ++col) {
            value = rotation.m[row][0] * original.m[0][col];
            AccumulateGroundProduct(value, original.m[1][col], rotation.m[row][1]);
            AccumulateGroundProduct(value, original.m[2][col], rotation.m[row][2]);
            AccumulateGroundProduct(value, original.m[3][col], rotation.m[row][3]);
            output[index + col] = value;
        }
        index += 4;
    }
    CopyGroundMatrix(rotation, product);
}

static inline void ApplyYaw(PhysicsGroundMatrix &original, float yaw)
{
    PhysicsGroundMatrix rotation;
    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col) rotation.m[row][col] = 0.0f;
    rotation.m[0][0] = rotation.m[1][1] = rotation.m[2][2] = rotation.m[3][3] = 1.0f;
    float cosine = (float)cos(yaw);
    float sine = (float)sin(yaw);
    rotation.m[0][0] = cosine;
    rotation.m[2][0] = sine;
    rotation.m[2][2] = cosine;
    rotation.m[0][2] = -sine;
    MultiplyGroundMatrix(rotation, original);
    original = rotation;
}

static inline void ScaleGroundCorner(Vec3c &corner, float scale)
{
    corner.x *= scale;
    corner.y *= scale;
    corner.z *= scale;
}

extern "C" void KartPhysics_AlignToGround(clEnemyRunInterface *self, Vec3 *position,
                           PhysicsGroundMatrix *orientation, float yaw)
{
    self->airborne = 0;
    unsigned char wasAirborne = self->spinning;
    float airborneHeight = position->y;
    if (wasAirborne) {
        self->vectorB4.y -= lbl_806DA4A8;
        airborneHeight += self->vectorA8.y + self->vectorB4.y;
    }
    if (self->collisionTimer > 0) --self->collisionTimer;
    else self->collisionTimer = 0;

    PhysicsGroundMatrix original;
    CopyGroundMatrix(original, *orientation);
    ApplyYaw(original, yaw);
    SetGroundTranslation(original, position->x, position->y, position->z);
    float penetration = lbl_806DA444 * self->scale;
    float fallbackPenetration = lbl_806DA428 * self->scale;
    for (int corner = 0; corner < 4; ++corner) {
        float height = 0.0f;
        const PhysicsPlainVec *src = &g_enemyRunGroundCorners[corner];
        float y = src->y;
        Vec3c scaled(src->x, y, src->z);
        ScaleGroundCorner(scaled, self->scale);
        self->corners[corner].x = original.m[3][0] + (original.m[0][0] * scaled.x + scaled.y * original.m[1][0] + scaled.z * original.m[2][0]);
        self->corners[corner].y = original.m[3][1] + (original.m[0][1] * scaled.x + scaled.y * original.m[1][1] + scaled.z * original.m[2][1]);
        self->corners[corner].z = original.m[3][2] + (scaled.x * original.m[0][2] + scaled.y * original.m[1][2] + scaled.z * original.m[2][2]);
        Vec3 query = {0.0f, 0.0f, 0.0f};
        query.x = self->corners[corner].x;
        query.y = self->corners[corner].y;
        query.z = self->corners[corner].z;
        if (Terrain_GetGroundHeightWithPenetration(&query, &height, 0, 0, penetration)) {
            self->corners[corner].y = height;
        } else if (Terrain_GetGroundHeightWithPenetration(&query, &height, 0, 0, fallbackPenetration)) {
            self->corners[corner].y = height;
        } else {
            self->corners[corner].y = 0.0f;
        }
    }
    float packed[12];
    float frame[9];
    float groundHeight;
    for (int i = 0; i < 4; ++i) {
        int order = i ^ 1;
        packed[i * 3] = self->corners[order].x;
        packed[i * 3 + 1] = self->corners[order].y;
        packed[i * 3 + 2] = self->corners[order].z;
    }
    QuadFrame_FromPackedCorners(packed, frame, &groundHeight);
    orientation->m[0][0] = frame[0];
    orientation->m[0][1] = frame[1];
    orientation->m[0][2] = frame[2];
    orientation->m[1][0] = frame[3];
    orientation->m[1][1] = frame[4];
    orientation->m[1][2] = frame[5];
    orientation->m[2][0] = frame[6];
    orientation->m[2][1] = frame[7];
    orientation->m[2][2] = frame[8];
    Mtx34_Orthonormalize(orientation);
    if (wasAirborne) {
        if (airborneHeight <= groundHeight) {
            self->spinning = 0;
            self->vectorA8.x = 0.0f; self->vectorA8.y = 0.0f; self->vectorA8.z = 0.0f; self->vectorB4.x = 0.0f; self->vectorB4.y = 0.0f; self->vectorB4.z = 0.0f;
            self->collisionTimer = 20;
            position->y = groundHeight;
        } else {
            position->y = airborneHeight;
        }
        self->fallingVelocity = 0.0f;
    } else {
        float clearance = 0.1f;
        self->fallingVelocity += lbl_806DA4AC;
        position->y += self->fallingVelocity;
        if (position->y - clearance < groundHeight) {
            self->fallingVelocity = (groundHeight - self->previous.y) - clearance;
            if (0.0f < self->fallingVelocity) self->fallingVelocity = 0.0f;
            position->y = groundHeight;
        } else {
            self->airborne = 1;
        }
    }
}



/* 0x801ED0E8..0x801ED798 (was PhysicsState_WallCollisionCheck.cpp) */

static inline void SetScaledWallVector(PhysicsCollisionVec &out, float x, float y, float z, float scale) {
    /* fakematch (component copies): keep the original values live across the
     * unscaled stores so GC/2.6 gives both copies the target FPR order.
     * natural: copy the vector, then scale its components in place.
     * Tried 12-24: `v.set(x, y, z)` followed by an in-place scale (as a
     * helper, as operator*=, or `o = v * s` component by component) gives
     * the corner offset (first use) as in the target; only the push vector
     * (second use) differs, 11 lines: the target loads and multiplies the
     * normal in the order x, z, y, the natural form in x, y, z. Building the
     * vector with its copy constructor moves the first use too; an
     * operator* returning a new vector is 6 instructions longer. */
    out.set(x, y, z);
    out.set(x * scale, y * scale, z * scale);
}

static inline PhysicsCollisionVec *WallEndpoint(PhysicsCollisionVec &value) {
    PhysicsCollisionVec *result = &value;
    return result;
}

static inline float WallRowProduct(const float *row, const float *column) {
    float value = row[0] * column[0];
    value += row[1] * column[4];
    value += row[2] * column[8];
    value += row[3] * column[12];
    return value;
}

/* Indexed rows let identity initialization and multiplication share a base. */
struct WallCollisionMatrix {
    float m[4][4];
    WallCollisionMatrix() {}
    void setTranslation(float x, float y, float z) {
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }
    WallCollisionMatrix(const WallCollisionMatrix &other) {
        for (int i = 0; i < 16; ++i) ((float *)m)[i] = ((const float *)other.m)[i];
    }
    void identity() {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j) m[i][j] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = lbl_806DA450;
    }
    WallCollisionMatrix &operator*=(const WallCollisionMatrix &b) {
        WallCollisionMatrix result;
        const float *column;
        float *output = result.m[0];
        const float *right = b.m[0];
        int n = 0;
        for (int i = 0; i < 4; i++) {
            column = right;
            for (int j = 0; j < 4; j++, column++) {
                float value = WallRowProduct(m[i], column);
                output[n + j] = value;
            }
            n += 4;
        }
        for (int i = 0; i < 16; i++) ((float *)m)[i] = ((float *)result.m)[i];
        return *this;
    }
    WallCollisionMatrix(float yaw) {
        identity();
        float cosine = (float)cos(yaw);
        float sine = (float)sin(yaw);
        m[0][0] = cosine;
        m[2][0] = sine;
        m[2][2] = cosine;
        m[0][2] = -sine;
    }
    void applyYaw(float yaw) {
        WallCollisionMatrix rotation(yaw);
        rotation *= *this;
        *this = rotation;
    }
};

static inline void CollisionLength(float &squared)
{
    if (squared > 0.0f) {
        double estimate = __frsqrte(squared);
        estimate = lbl_806DA458 * estimate * (lbl_806DA460 - squared * (estimate * estimate));
        estimate = lbl_806DA458 * estimate * (lbl_806DA460 - squared * (estimate * estimate));
        estimate = lbl_806DA458 * estimate * (lbl_806DA460 - squared * (estimate * estimate));
        volatile float rounded = squared * estimate;
        squared = rounded;
    }
}

extern "C" void PhysicsState_WallCollisionCheck(clEnemyRunInterface *self)
{
    float hitPosition[3];
    float hitNormal[3];
    self->wallHit = 0;
    if (Terrain_RaycastWall(&self->previous, &self->position, hitPosition, hitNormal)) {
        self->position.x = hitPosition[0];
        self->position.y = hitPosition[1];
        self->position.z = hitPosition[2];
    }
    WallCollisionMatrix original(*(WallCollisionMatrix *)&self->world);
    original.applyYaw(self->matrixYaw);
    original.setTranslation(self->position.x, self->position.y, self->position.z);
    PhysicsCollisionVec endpoint;
    PhysicsCollisionVec *ep = WallEndpoint(endpoint);
    unsigned char applied = 0;
    for (int corner = 0; corner < 4; ++corner) {
        PhysicsCollisionVec scaled;
        const PhysicsPlainVec &offset = g_enemyRunGroundCorners[corner];
        SetScaledWallVector(scaled, offset.x, offset.y, offset.z, self->scale);
        PhysicsCollisionVec correction;
        PhysicsCollisionVec normal;
        endpoint.x = original.m[3][0] + (original.m[0][0] * scaled.x + scaled.y * original.m[1][0] + scaled.z * original.m[2][0]);
        endpoint.y = original.m[3][1] + (original.m[0][1] * scaled.x + scaled.y * original.m[1][1] + scaled.z * original.m[2][1]);
        endpoint.z = original.m[3][2] + (scaled.x * original.m[0][2] + scaled.y * original.m[1][2] + scaled.z * original.m[2][2]);
        if (Terrain_RaycastWall(&self->position, ep, &correction, &normal)) {
            correction.x -= endpoint.x;
            correction.y -= endpoint.y;
            correction.z -= endpoint.z;
            correction.y = 0.0f;
            self->position.x += correction.x;
            self->position.y += correction.y;
            self->position.z += correction.z;
            original.setTranslation(self->position.x, self->position.y, self->position.z);
            if (!applied) {
                float xx = correction.x * correction.x;
                float yy = correction.y * correction.y;
                float zz = correction.z * correction.z;
                float length = zz + (xx + yy);
                CollisionLength(length);
                float force = length;
                if (lbl_806DA49C < length) force = lbl_806DA49C;
                if (corner < 2) force *= lbl_806DA4A0;
                else force *= lbl_806DA4A4;
                PhysicsCollisionVec push;
                SetScaledWallVector(push, normal.x, normal.y, normal.z, force);
                self->collision.x += push.x;
                self->collision.y += push.y;
                self->collision.z += push.z;
                applied = 1;
            }
            self->wallHit = 1;
        }
    }
}



/* 0x801ECB88..0x801ED0E8 (was PhysicsState_KartCollisionCheck.cpp) */

static inline void WrapHitRadians(float &yaw)
{
    while (3.1415927f <= yaw) yaw -= 6.2831855f;
    while (yaw < -3.1415927f) yaw += 6.2831855f;
}

static inline void WrapHitDegrees(float &yaw)
{
    while (yaw >= 360.0f) yaw -= 360.0f;
    while (yaw < 0.0f) yaw += 360.0f;
}

static inline float RelativeHitYaw(float yaw, float heading)
{
    yaw -= heading;
    WrapHitRadians(yaw);
    yaw = 57.29578f * yaw;
    WrapHitDegrees(yaw);
    return yaw;
}

static inline void ApplyHitMovement(PhysicsCollisionVec &movement, PhysicsCollisionVec &position, const PhysicsCollisionVec &previous, float scale)
{
    movement.x = position.x;
    movement.y = position.y;
    movement.z = position.z;
    movement.x -= previous.x;
    movement.y -= previous.y;
    movement.z -= previous.z;
    movement.x *= scale;
    movement.y *= scale;
    movement.z *= scale;
    position.x = previous.x + movement.x;
    position.y = previous.y + movement.y;
    position.z = previous.z + movement.z;
}

static inline unsigned char HasCollisionFlag(unsigned long long flags, unsigned long long mask)
{
    if ((flags & mask) == 0) return 0;
    return 1;
}

extern "C" int PhysicsState_KartCollisionCheck(clEnemyRunInterface *self)
{
    self->collidedKart = 0;
    unsigned char hit = 0;
    PhysicsCollisionHit *collision = (PhysicsCollisionHit *)self->collidedObject;
    PhysicsCollisionVec direction;
    float centerX, centerY, centerZ;
    float penetration = 0.0f;
    if (collision && collision->hit) {
        hit = 1;
        self->collidedKart = KartController_GetRenderObj(Read_U32[collision->other->kartIndex]);
        PhysicsCollisionBody *other = collision->other;
        direction.set(collision->direction.x, collision->direction.y, collision->direction.z);
        centerX = other->center.x;
        centerY = other->center.y;
        centerZ = other->center.z;
        penetration = collision->penetration;
    }
    if (!hit && g_objCollChecker) {
        for (int slot = 0; slot < 4; ++slot) {
            PhysicsCollisionCar *car = GetPlayerCarBySlot(slot);
            if (car) {
                float *matrix = ((clCarObject *)car)->GetTransformMatrix();
                float rotationMatrix[12];
                float rotation[4];
                Mtx4x4_TransposeTo4x3(matrix, rotationMatrix);
                HSD_MtxGetRotation(rotationMatrix, rotation);
                Vec angles = {0.0f, 0.0f, 0.0f};
                angles.x = lbl_806DA470 * rotation[0];
                angles.y = lbl_806DA470 * rotation[1];
                angles.z = lbl_806DA470 * rotation[2];
                Vec position = {0.0f, 0.0f, 0.0f};
                position.x = matrix[12];
                position.y = matrix[13];
                position.z = matrix[14];
                CollisionObject shape(-1, 0);
                shape.SetBox(&position, &angles, lbl_806DA474, lbl_806DA478, lbl_806DA444);
                if (0.0f < CollisionTest_CalcPenetration(g_objCollChecker, &shape, self->collidedObject)) {
                    hit = 1;
                    PhysicsPlainVec previous;
                    previous.set(self->previous.x, self->previous.y, self->previous.z);
                    PhysicsPlainVec otherPosition;
                    PhysicsPlainVec delta;
                    otherPosition.set(matrix[12], matrix[13], matrix[14]);
                    self->collidedKart = ((clCarObject *)car)->GetDriver();
                    centerX = matrix[12];
                    centerZ = matrix[14];
                    Vec3_Subtract(&previous, &otherPosition, &delta);
                    Vec3_Normalize(&delta, &delta);
                    direction.set(delta.x, delta.y, delta.z);
                    penetration = clEnemyRunInterface_rodata_803BDD1C[0] * self->scale + clEnemyRunInterface_rodata_803BDD1C[0] - Vec3_Distance(&otherPosition, &previous);
                    car->OnKartHit(KartController_GetRenderObj(Read_U32[self->kartId]));
                    break;
                }
            }
        }
    }
    if (!hit) return 0;
    KartDriver *render = self->owner;
    ItemEffectBus *effects = render->itemBus;
    TornadoEffect *reaction = self->tornado;
    unsigned long long flags = effects->mask;
    /* fakematch (branch layout): switching on the byte preserves the mask
     * result in r5 across the join in GC/1.3.2.
     * natural: if (HasCollisionFlag(flags, 0x10000000ULL)) return 1; */
    switch (HasCollisionFlag(flags, 0x10000000ULL)) {
    case 0:
        break;
    default:
        return 1;
    }
    ItemEffectBus *otherEffects = ((KartDriver *)self->collidedKart)->itemBus;
    if ((otherEffects->mask & 0x80ULL) != 0 || (flags & 0x80ULL) != 0) return 0;
    PhysicsCollisionVec movement;
    TornadoEffect_SpawnHitEffect(reaction, self->previous.x, self->previous.y, self->previous.z, centerX, centerY, centerZ, 1.0f);
    if (!self->wallHit) {
        direction.x *= lbl_806DA47C;
        direction.y *= lbl_806DA47C;
        direction.z *= lbl_806DA47C;
        self->collision.x += direction.x;
        self->collision.y += direction.y;
        self->collision.z += direction.z;
    }
    {
        ApplyHitMovement(movement, self->position, self->previous, 1.0f);
        if (penetration >= 3.0f) {
            float yaw = RelativeHitYaw((float)atan2(self->previous.x - centerX, self->previous.z - centerZ), self->matrixYaw);
            if (yaw > 180.0f && yaw < 360.0f) KartReaction_Front(render);
            else if (yaw > 0.0f && yaw < 180.0f) KartReaction_Side(render);
            else KartReaction_Rear(render);
        }
    }
    return 1;
}



/* 0x801ECB04..0x801ECB88 (was fn_801ECB04.c) */
extern "C" {
extern const float lbl_806DA46C;


void clEnemyRunInterface::StartSpin() {
    unsigned char busy;

    if (this->grounded) {
        busy = 0;
        if (this->spinning || this->collisionTimer > 0) {
            busy = 1;
        }
        if (!busy) {
            this->spinning = 1;
            SetAnimSpin(this->owner);
            this->vectorA8.y = lbl_806DA46C;
            this->vectorB4.x = constView::lbl_806DA42C;
            this->vectorB4.y = constView::lbl_806DA42C;
            this->vectorB4.z = constView::lbl_806DA42C;
        }
    }
}


}

/* 0x801ECAFC */
float clEnemyRunInterface::CalcSteering(float) {
    return lbl_806DA42C;
}
/* 0x801ECA14..0x801ECAFC (was fn_801ECA14.c) */
extern "C" {
/* PhysicsState_RenewLine: renew the enemy-run path line from the current position and
 * dump it. Its format strings close the TU's .rodata, after the tables at the
 * top of the file and the local vector initialisers. */
extern const float lbl_806DA468;

void PhysicsState_RenewLine(clEnemyRunInterface *self) {
    PathFollower *path = self->path.get();
    Waypoint *point;
    path->SetWaypointIndex(path->FindNearestWaypoint(self->position.x, self->position.y, self->position.z, lbl_806DA468) + 2);
    DebugPrintf("*************************************\n");
    DebugPrintf("renewal line %d\n", self->path->GetWaypointIndex());
    DebugPrintf("%f %f %f\n", self->position.x, self->position.y, self->position.z);
    path = self->path.get();
    point = path->GetWaypointAhead(path->GetWaypointIndex());
    DebugPrintf("%d %f %f %f\n", self->path->GetWaypointIndex(), point->x, point->y, point->z);
}


}

/* 0x801EC9AC..0x801ECA14 (was fn_801EC9AC.c) */
extern "C" {
extern int EnemyRunChance_Pick(int);
extern int EnemyRunChance_GetFrames(int);
extern float EnemyRunChance_GetRate(int);
extern float lbl_806DA44C;
void clEnemyRunInterface::PickRunChance() {
    float value;
    int id = EnemyRunChance_Pick(this->kartId);
    if (id != -1) {
        this->runChanceFrames = EnemyRunChance_GetFrames(id);
        value = EnemyRunChance_GetRate(id);
        this->runChanceRate = ((value / lbl_806DA44C) / lbl_806DA44C) / lbl_806DA44C;
    }
}


}

/* 0x801EC99C..0x801EC9AC (was PhysicsState.c) */
extern "C" {
/*
 * PhysicsState byte-field setters.
 *
 * dtk reversed-extab group auto_03_801EC99C_text (eg_sz=2):
 *   clEnemyRunInterface::SetBrake @ 0x801EC99C: stb r4, 0x88(r3); blr
 *   clEnemyRunInterface::SetAccel @ 0x801EC9A4: stb r4, 0x64(r3); blr
 */
void clEnemyRunInterface::SetAccel(unsigned char value) {
    this->active = value;
}
void clEnemyRunInterface::SetBrake(unsigned char value) {
    this->enabled = value;
}
}

/* 0x801EC894..0x801EC99C (was clEnemyRunInterface::AccelInterpolate.c) */
extern "C" {
/* clEnemyRunInterface::AccelInterpolate: step the current accel values at +0x6C/+0x74
 * toward the requested a/b by the kart's tuned accel rate. */
extern int g_roundIndex;
extern int g_cupId;
extern float lbl_806DA448;

static inline float AccelRate(KartTuningEntry *entry) {
    return lbl_806DA448 * entry->accelRate;
}

void clEnemyRunInterface::AccelInterpolate(float a, float b) {
    int round = g_roundIndex;
    int cup = g_cupId;
    float step = lbl_806DA444 * AccelRate(GetKartTuningEntry(GetEnemyParam(), cup, round, this->kartId));
    float d = a - this->minimumSpeed;
    if (step < d) this->minimumSpeed += step;
    else if (d < -step) this->minimumSpeed -= step;
    else this->minimumSpeed = a;
    this->targetMinimumSpeed = a;
    {
        float d = b - this->maximumSpeed;
        if (step < d) this->maximumSpeed += step;
        else if (d < -step) this->maximumSpeed -= step;
        else this->maximumSpeed = b;
    }
    this->targetMaximumSpeed = b;
}


}

/* 0x801EC734..0x801EC894 (was clEnemyRunInterface::GetSpeed.c) */
extern "C" {

void clEnemyRunInterface::SetSpeedImmediate(float a, float b) {
    this->minimumSpeed = a;
    this->targetMinimumSpeed = a;
    this->maximumSpeed = b;
    this->targetMaximumSpeed = b;
}
void clEnemyRunInterface::SetYawBias(float v) { this->yawBias = v; }
void clEnemyRunInterface::SetTurnStep(float v) { this->turnStep = v; }
void clEnemyRunInterface::SetGrounded(unsigned char v) { this->grounded = v; }
void clEnemyRunInterface::SetPosition(float *pos) {
    PhysicsCollisionVec *p = &this->position;
    p->x = pos[0];
    p->y = pos[1];
    p->z = pos[2];
}
void clEnemyRunInterface::AddYaw(float v) {
    this->yaw += v;
    this->matrixYaw += v;
}
void clEnemyRunInterface::SetYaw(float v) { this->yaw = v; }
void clEnemyRunInterface::SetMatrixYaw(float v) { this->matrixYaw = v; }
void clEnemyRunInterface::SetCollidedObject(void *obj) { this->collidedObject = obj; }
void clEnemyRunInterface::SetAvoidance(unsigned char v) { this->avoidanceEnabled = v; }
void clEnemyRunInterface::SetItemHitMode(unsigned char flag) {
    if (flag) {
        this->itemHitMode = 2;
    } else {
        this->itemHitMode = 0;
    }
}
void clEnemyRunInterface::SetScale(float v) { this->scale = v; }
void clEnemyRunInterface::AddPush(const float *v) {
    PhysicsCollisionVec *p = &this->collision;
    p->x = p->x + v[0];
    p->y = p->y + v[1];
    p->z = p->z + v[2];
}
void clEnemyRunInterface::SetWarped(unsigned char v) { this->warped = v; }
int clEnemyRunInterface::IsColliding() {
    int result = 0;
    if (this->spinning != 0 || this->collisionTimer > 0) {
        result = 1;
    }
    return result;
}
int clEnemyRunInterface::GetCollidedObject() { return (int)this->collidedObject; }
int clEnemyRunInterface::GetCollisionKartIdx() { return (int)this->collidedKart; }
void *PhysicsState_GetPositionPtr(clEnemyRunInterface *self) { return &self->position; }
float clEnemyRunInterface::GetHeading() { return this->matrixYaw; }
float clEnemyRunInterface::GetYaw() { return this->yaw; }
float clEnemyRunInterface::GetYawF() { return this->yaw; }
float clEnemyRunInterface::GetMatrixYaw() { return this->matrixYaw; }
void *PhysicsState_GetOrientMatrixPtr(clEnemyRunInterface *self) { return &self->world; }
float clEnemyRunInterface::GetAngularVelocity() { return this->angularVelocity; }
float clEnemyRunInterface::GetSpeed() { return this->speed; }
}

/* 0x801EC700..0x801EC734 (was fn_801EC700.c) */
extern "C" {

int clEnemyRunInterface::GetPath() {
    PathFollower *follower = this->path.get();
    if (follower != 0) {
        return follower->GetPath();
    }
    return -1;
}


}

/* 0x801EC6CC..0x801EC700 (was fn_801EC6CC.c) */
extern "C" {

int EnemyRun_GetWaypointIndex(const clEnemyRunInterface *self) {
    if (self->path.get() != 0) {
        return self->path->GetWaypointIndex();
    }
    return -1;
}


}

/* 0x801EC698..0x801EC6CC (was fn_801EC698.c) */
extern "C" {

int clEnemyRunInterface::GetWaypointIndex() const {
    if (this->path.get() != 0) {
        return this->path->GetWaypointIndex();
    }
    return -1;
}


}


/* 0x801EC65C */
clEnemyRunType1::clEnemyRunType1(KartDriver *owner, TornadoEffect *tornado, int kart, int pathIndex, int character)
    : clEnemyRunInterface(owner, tornado, kart, pathIndex, character) {}

/* 0x801EC5A4 */
float clEnemyRunType1::CalcSteering(float scale) {
    int round = g_roundIndex;
    int cup = g_cupId;
    float steering;
    float result;

    steering = GetKartTuningEntry(GetEnemyParam(), cup, round, kartId)->steerGain;
    if (100.0f < steering) {
        steering = 100.0f;
    }
    if (steering < 0.0f) {
        steering = 0.0f;
    }
    steering *= 0.01f;
    result = 0.59999996f * steering + 0.1f;
    result *= scale;
    if (avoiding) {
        result *= 0.15f;
    }
    return result;
}

/* 0x801EC568 */
clEnemyRunType2::clEnemyRunType2(KartDriver *owner, TornadoEffect *tornado, int kart, int pathIndex, int character)
    : clEnemyRunInterface(owner, tornado, kart, pathIndex, character) {}

/* 0x801EC4B0 */
float clEnemyRunType2::CalcSteering(float input) {
    int round = g_roundIndex;
    int cup = g_cupId;
    float gain;
    float result;

    gain = GetKartTuningEntry(GetEnemyParam(), cup, round, kartId)->steerGain;
    if (100.0f < gain) {
        gain = 100.0f;
    }
    if (gain < 0.0f) {
        gain = 0.0f;
    }
    gain *= 0.01f;
    result = g_enemyType2SteerGain * gain;
    result -= 0.25f * input;
    if (avoiding) {
        result *= 0.15f;
    }
    return result;
}

/* 0x801EC404 */
clEnemyRunType2::~clEnemyRunType2() {}
