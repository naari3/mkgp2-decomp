/* Grounded AI movement, reconstructed from 0x801EED14..0x801EFFA4. */
#include "game/GroundedMovementPrivate.h"
#include "game/singleton.h"

extern "C" {
extern AIPairRecord lbl_806793D8[8];
extern void *g_courseData;
extern const float lbl_806DA4FC;
extern float lbl_806D1930, lbl_806D193C;
float PseudoRandom_Next();
float LateralOffset_GetMagnitude(void *);
int fn_801EB708();
void fn_801DB994(void *, int);
int RaceSlot_GetDriverId(int);
int RivalAvoidance_CalcPattern(void *, int, float);
int fn_801DDADC(int);
int fn_801DDAB4(int);
float fn_801DDA8C(int);
void GetSpawnPosition(PhysicsPlainVec *, float,float,float);
void *KartDriver_GetKartRootMtx(void *);
void Mtx44_GetTranslation_RowMajor(PhysicsPlainVec *, const void *);
void Vec3_Subtract_DestFirst(PhysicsPlainVec *, const PhysicsPlainVec *, const PhysicsPlainVec *);
void Vec3_Add_DestFirst(PhysicsPlainVec *, const PhysicsPlainVec *, const PhysicsPlainVec *);
void Vec2_RotateY(PhysicsPlainVec *, const PhysicsPlainVec *, float);
GroundedWaypoint *CourseData_GetPath(void *, int);
int CourseData_ResolveByKey(void *, const void *);
int fn_801DBA58(void *);
int fn_801DBA34(void *);
GroundedWaypoint *fn_801DB9C4(void *, int);
void *fn_801DBA2C(void *);
int PathIndex_AdvanceCircular(void *, int);
GroundedWaypoint *Path_GetWaypointPtr(void *, int);
float fn_800D3184(const PhysicsPlainVec *, const PhysicsPlainVec *);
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
float LUT_Sine(float);
float LUT_Cosine(float);
void fn_801DBA84(void *);
float AI_CalcRivalAvoidance(void *);
float fn_801DE7B0();
}

/* The collision header exposes this shared zero as mutable. The original
 * movement code reads it through a const declaration. */
namespace groundedReadOnly {
#ifdef __MWERKS__
extern "C" const float lbl_806DA42C;
#else
static const float &lbl_806DA42C = ::lbl_806DA42C;
#endif
}
#define lbl_806DA42C groundedReadOnly::lbl_806DA42C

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
static inline void groundedTravel(GroundedMovementState *self) {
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

#pragma use_lmw_stmw on
#pragma push
#pragma opt_common_subs off
extern "C" void KartPhysics_GroundedMovement(GroundedMovementState *self) {
    /* fakematch: keeping these steering and distance locals in the outer scope
     * gives them distinct registers across the optional rival adjustment. */
    float heading, distance;
    float oldTurn, savedStep;
    const char *constants=lbl_803BD920;
    if (self->steeringLock>0) --self->steeringLock;
    if (!self->enabled) return;

    if (self->wanderTimer>0) --self->wanderTimer;
    else {
        void *lateral=self->controller->lateralOffset;
        float random=PseudoRandom_Next();
        float magnitude = LateralOffset_GetMagnitude(lateral);
        self->lateralWander = magnitude * random;
        self->wanderTimer=fn_801EB708()%120+160;
    }
    if (self->avoidanceTimer>0) --self->avoidanceTimer;
    switch (self->avoidanceMode) {
    case 0: case 1: case 2: case 3:
        if (self->avoidanceTimer<=0) {
            if (self->selectedPath!=-1) fn_801DB994(self->follower,self->previousSelectedPath);
            self->avoidanceOffset=0.0f;
            self->selectedPath=-1;
            self->previousSelectedPath=-1;
            self->avoidanceMode=-1;
        }
        break;
    case -1: default:
        if (self->avoidanceTimer<=0) {
            void *lateral;
            AIPairRecord *pair=&lbl_806793D8[self->kartId];
            float magnitude=1.0f;
            if (pair->nearestKart>=0) {
                float distance=pair->distanceSquared;
                lateral=self->controller->lateralOffset;
                groundedSqrt(distance);
                int driver=RaceSlot_GetDriverId(pair->nearestKart);
                int pattern=RivalAvoidance_CalcPattern(lateral,driver,distance);
                if (pattern>=0) {
                    self->avoidanceMode=fn_801DDADC(pattern);
                    self->avoidanceTimer=fn_801DDAB4(pattern);
                    magnitude=fn_801DDA8C(pattern);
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
                void *follower=self->follower;
                void *course=courseData();
                GroundedWaypoint *path=CourseData_GetPath(course,fn_801DBA58(follower));
                int count=CourseData_ResolveByKey(courseData(),path);
                int index=fn_801DBA34(self->follower)%count;
                PhysicsPlainVec start=*(const PhysicsPlainVec *)(constants+0x444);
                groundedSetWaypoint(start, path, index);
                index=(index+1)%count;
                PhysicsPlainVec end=*(const PhysicsPlainVec *)(constants+0x450);
                end.set(path[index].x,path[index].y,path[index].z);
                PhysicsPlainVec direction=*(const PhysicsPlainVec *)(constants+0x45c);
                direction.set(end.x-start.x,end.y-start.y,end.z-start.z);
                float startZ = start.z;
                float directionZ = direction.z;
                for (int i=0;i<5;i++) {
                    GroundedWaypoint *candidate=CourseData_GetPath(courseData(),i);
                    if (candidate && i!=fn_801DBA58(self->follower)) {
                        int n=CourseData_ResolveByKey(courseData(),candidate);
                        int j=fn_801DBA34(self->follower)%n;
                        PhysicsPlainVec point=*(const PhysicsPlainVec *)(constants+0x468);
                        /* Target reads +0x10 for this z, across the record boundary. */
                        GroundedWaypoint *record=candidate+j;
                        point.x=record->x;
                        point.y=record->y;
                        point.z=record[1].metadata;
                        float distance=fn_800D3184(&other,&point);
                        PhysicsPlainVec delta=*(const PhysicsPlainVec *)(constants+0x474);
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
                    fn_801DB994(self->follower,self->selectedPath);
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

    void *path=fn_801DBA2C(self->follower);
    GroundedWaypoint *ahead=Path_GetWaypointPtr(path,PathIndex_AdvanceCircular(path,2));
    float yaw=self->yaw;
    float bend=(float)atan2(ahead->x-self->position.x,ahead->z-self->position.z)-yaw;
    groundedAngle(bend);
    float angle=(float)__fabs(57.29578f*bend);
    if (lbl_806DA4FC<=angle) angle=lbl_806DA4FC;
    float target=groundedTargetSpeed(angle,self->maximumSpeed,self->minimumSpeed);
    float delta=target-self->speed;
    float limit=lbl_806D1930;
    if (limit<=delta) delta=limit;
    else if (delta<=-limit) delta=-limit;
    delta /= 38.0f;
    self->speed += delta;
    if (self->maximumSpeed<=self->speed) self->speed=self->maximumSpeed;
    else if (self->speed<=self->minimumSpeed) self->speed=self->minimumSpeed;

    int selected=fn_801DBA58(self->follower);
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

    PhysicsPlainVec current=*(const PhysicsPlainVec *)(constants+0x480);
    int currentPath=self->currentPath;
    if (currentPath==-1) {
        void *follower=self->follower;
        GroundedWaypoint *p=fn_801DB9C4(follower,fn_801DBA34(follower));
        GetSpawnPosition(&current,p->x,p->y,p->z);
    } else {
        GroundedWaypoint *p=CourseData_GetPath(courseData(),currentPath);
        int count=CourseData_ResolveByKey(courseData(),p);
        int index=fn_801DBA34(self->follower)%count;
        GetSpawnPosition(&current,p[index].x,p[index].y,p[index].z);
        int previousPath=self->previousPath;
        if (previousPath!=-1 && 1.0f!=self->pathBlend) {
            p=CourseData_GetPath(courseData(),previousPath);
            count=CourseData_ResolveByKey(courseData(),p);
            index=fn_801DBA34(self->follower)%count;
            PhysicsPlainVec previous=*(const PhysicsPlainVec *)(constants+0x48c);
            previous.x=p[index].x;
            previous.y=p[index].y;
            previous.z=p[index].z;
            Vec3_Lerp(&current,current,previous,self->pathBlend);
        }
    }
    PhysicsPlainVec next=*(const PhysicsPlainVec *)(constants+0x498);
    currentPath=self->currentPath;
    if (currentPath==-1) {
        void *follower=self->follower;
        GroundedWaypoint *p=fn_801DB9C4(follower,fn_801DBA34(follower)+1);
        GetSpawnPosition(&next,p->x,p->y,p->z);
    } else {
        GroundedWaypoint *p=CourseData_GetPath(courseData(),currentPath);
        int count=CourseData_ResolveByKey(courseData(),p);
        int index=(fn_801DBA34(self->follower)+1)%count;
        GetSpawnPosition(&next,p[index].x,p[index].y,p[index].z);
        int previousPath=self->previousPath;
        if (previousPath!=-1 && 1.0f!=self->pathBlend) {
            p=CourseData_GetPath(courseData(),previousPath);
            count=CourseData_ResolveByKey(courseData(),p);
            index=fn_801DBA34(self->follower)%count;
            PhysicsPlainVec previous=*(const PhysicsPlainVec *)(constants+0x4a4);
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
    int pathId=self->follower ? fn_801DBA58(self->follower) : -1;
    if (pathId==1 && offset.x>0.0f) offset.x=0.0f;
    pathId=self->follower ? fn_801DBA58(self->follower) : -1;
    if (pathId==5 && offset.x<0.0f) offset.x=0.0f;
    Vec2_RotateY(&offset,&offset,pathYaw);
    Vec3_Add_DestFirst(&current,&current,&offset);
    PhysicsPlainVec toward=*(const PhysicsPlainVec *)(constants+0x4b0);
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
        fn_801DBA84(self->follower);
        advanced=1;
    } else {
        void *follower=self->follower;
        GroundedWaypoint *p=fn_801DB9C4(follower,fn_801DBA34(follower)-1);
        PhysicsPlainVec previous=*(const PhysicsPlainVec *)(constants+0x4bc);
        previous.x=p->x;
        previous.y=p->y;
        previous.z=p->z;
        follower=self->follower;
        p=fn_801DB9C4(follower,fn_801DBA34(follower));
        PhysicsPlainVec point=*(const PhysicsPlainVec *)(constants+0x4c8);
        point.x=p->x;
        point.y=p->y;
        point.z=p->z;
        float angle=-Vec3_HorizontalYawTo(&previous,&point);
        PhysicsPlainVec passed;
        passed.x=self->position.x-current.x;
        passed.y=self->position.y-current.y;
        passed.z=self->position.z-current.z;
        Vec2_RotateY(&passed,&passed,angle);
        if (0.0f<passed.z) { fn_801DBA84(self->follower); advanced=1; }
    }
    float steering=heading;
    if (self->avoidanceEnabled) {
        AIPairRecord *pair=lbl_806793D8+self->kartId;
        if (pair->field24!=2) steering=heading+AI_CalcRivalAvoidance(self);
    }
    if (self->steeringLock<=0) steering+=self->SteeringCorrection(steering);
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
        oldTurn = self->turnVelocity;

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
    self->turnVelocity=57.29578f*turn;
    if (self->steeringEnabled) self->yaw+=turn;
    if (advanced) {
        float zero=0.0f;
        self->slipStrength=(float)__fabs(57.29578f*normalized);
        self->slipStrength-=3.4f;
        if (self->slipStrength<zero) self->slipStrength=zero;
        self->slipStrength*=0.8f;
    }
    float speed=self->speed;
    if (lbl_806D193C<=speed) speed=lbl_806D193C;
    float scale=0.01f*fn_801DE7B0();
    scale=6.0f*scale;
    float slip=self->slipStrength*(speed/(lbl_806D193C/scale));
    if (self->turnVelocity<0.0f) slip=-slip;
    float step=0.8f;
    if (self->fastSlip) step=1.4f;
    if (0.0f!=self->yawBias) step=1.4f;
    if (self->collisionTimer>0) step=1.4f;
    if (slip<self->slip) self->slip-=step;
    if (self->slip<slip) self->slip+=step;
    if (30.0f<self->slip) self->slip=30.0f;
    if (self->slip<-30.0f) self->slip=-30.0f;
    float slipYaw=0.017453292f*self->slip;
    self->matrixYaw=self->yaw+slipYaw;
    groundedTravel(self);
}
#pragma pop

#pragma use_lmw_stmw reset
