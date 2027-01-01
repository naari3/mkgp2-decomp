/* How the computer karts drive: clEnemyRunInterface and its two steering
 * variants, clEnemyRunType1 and clEnemyRunType2.
 *
 * Built with -inline deferred, so the functions stand here in reverse address
 * order. */
#include "game/clEnemyRunInterface.h"
#include "game/clLineManager.h"
#include "game/MathLib.h"
#include "game/types/clEnemyThink.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/LUT_Trig.h"
#include "game/Debug.h"
#include "game/types/KartVisual.h"
#include "game/KartItem.h"
#include "game/types/clCarObject.h"
#include "game/types/KartTuningEntry.h"
#include "game/types/KartDriver.h"
#include "game/Mtx4x4_TransposeTo4x3.h"
#include "game/types/math_fns.h"
#include "sysdolphin/baselib/mtx.h"
#include "game/clGameMain.h"
#include "game/types/AISystem.h"
#include "game/types/clObjCollChecker.h"
#include "game/types/Vec.h"
#include "game/types/AIPairRecord.h"
#include "game/types/PathEntry.h"
#include "game/PathCursor.h"
#include <stddef.h>

#include "game/clGame.h"
#include "game/clEnemyParam.h"
#include "game/types/RivalPatternEntry.h"

#include "game/speed_curves.h"
#include "game/kart_bounds.h"
#include "game/types/Vec3c.h"
#include "game/types/Matrix44.h"
#include "game/Terrain.h"
#include "game/FlowScene.h"
#include "game/types/Mtx34Orthonormalize.h"
#include "game/QuadFrame.h"

#include "game/MathInline.h"
#include "game/DegToRad.h"
#include "game/ThinkBoxCreate.h"
#include "game/EnemyParamAux.h"
#include "game/PathManager.h"
#include "game/KeepWithin.h"
#include <dolphin/mtx.h>
extern "C" {

/* A call keeps these seven initialised at startup (__sinit) instead of
 * constant data, and their values in the unit's float pool. */
static float Tuned(float value) { return value; }
static void set_vector(Vec &dest, float x, float y, float z) {
    dest.x = x;
    dest.y = y;
    dest.z = z;
}
float g_enemySpeedDeltaLimit = Tuned(1000000.0f);
float g_enemyAvoidAngle = DegToRad(60.0f);
float g_enemyAvoidSteer = DegToRad(16.0f);
float g_enemySlipMaxSpeed = Tuned(1600000.0f);
float g_enemyImpactLimit = Tuned(333.33337f);
float g_enemyPushLimit = Tuned(833.3334f);
float g_enemyType2SteerGain = DegToRad(5.0f);
}

/* A computer kart's driving state, standing on the ground at kart's start
 * position and facing the course's start yaw. flag is clEnemyThink's (always 0)
 * and is only stored. */
clEnemyRunInterface::clEnemyRunInterface(KartDriver *owner,KartVisual *visual,int kart,int pathIndex,int flag) {
    path.reset(new PathFollower(owner,kart));
    this->owner = owner;
    this->visual = visual;
    kartId = kart;
    pathId = pathIndex;
    driving = 1;
    steering = 1;
    body = 0;
    collidedKart = 0;
    maximumSpeed = 0.0f;
    minimumSpeed = 0.0f;
    targetMaximumSpeed = 0.0f;
    targetMinimumSpeed = 0.0f;
    wallHit = 0;
    itemBoost = 0;
    boostTimer = 0;
    scale = 1.0f;
    slipStrength = 0.0f;
    yawBias = 0.0f;
    turnStep = 0.0f;
    avoiding = 0;
    avoidanceEnabled = 0;
    jumping = 0;
    collisionTimer = 0;
    jumpAllowed = 1;
    collision.Set(0.0f,0.0f,0.0f);
    push.Set(0.0f,0.0f,0.0f);
    unused12C.Set(0.0f,0.0f,0.0f);
    jumpLift.Set(0.0f,0.0f,0.0f);
    jumpFall.Set(0.0f,0.0f,0.0f);
    if (flag < 0 || flag >= 10)
        unusedFlag = 0;
    else
        unusedFlag = flag;
    GetStartPosition(kartId,&position.x,&position.y,&position.z);
    Vec ground = {0.0f, 0.0f, 0.0f};
    ground.x = position.x;
    ground.y = position.y;
    ground.z = position.z;
    float height;
    if (Terrain_GetGroundHeightWithPenetration(&ground, &height, 0, 0, 3.0f)) position.y = height;
    previous.x = position.x;
    previous.y = position.y;
    previous.z = position.z;
    angularVelocity = 0.0f;
    speed = 0.0f;
    matrixYaw = MTXDegToRad(GetCourseStartYaw());
    yaw = matrixYaw;
    roll = 0.0f;
    world.Identity();
    world.RotateY(matrixYaw);
    cooldown = 400;
    lateralWander = 0.0f;
    lateralPosition = 0.0f;
    wanderTimer = 0;
    avoidanceMode = RIVAL_NONE;
    avoidanceTimer = 0;
    startDashSpeed = 0.0f;
    startDashFrames = 0;
    avoidanceOffset = 0.0f;
    selectedPath = -1;
    previousSelectedPath = -1;
    fallingVelocity = 0.0f;
    airborne = 0;
    currentPath = -1;
    previousPath = -1;
    pathBlend = 0.0f;
    targetPosition.z = 0.0f;
    targetPosition.y = 0.0f;
    targetPosition.x = 0.0f;
    velocity.z = 0.0f;
    velocity.y = 0.0f;
    velocity.x = 0.0f;
    warped = 0;
}

clEnemyRunInterface::~clEnemyRunInterface() {
    visual = 0;
    owner = 0;
}

/* A computer kart's frame of movement after the start: drive along the path
 * (or fly on while airborne), apply the knock-back, resolve walls and karts,
 * stand on the ground, and move the speed range toward its target by at most
 * the tuning's accelRate. */
void clEnemyRunInterface::UpdateMovement() {
    if (!path.get()) return;
    if (!IsRaceStarted()) return;
    velocity.x = position.x - previous.x;
    velocity.y = position.y - previous.y;
    velocity.z = position.z - previous.z;
    previous.x = position.x;
    previous.y = position.y;
    previous.z = position.z;
    if (!airborne) {
        GroundedMovement();
        ApplyMovementForce();
    } else {
        TravelForward();
    }
    ApplyCollisionForce();
    world.Identity();
    WallCollisionCheck();
    if (KartCollisionCheck() == 1) WallCollisionCheck();
    AlignToGround(&position, &world, matrixYaw);
    Matrix44 scale;
    scale.Identity();
    scale.v[0] = this->scale;
    scale.v[5] = this->scale;
    scale.v[10] = this->scale;
    scale *= world;
    world = scale;
    float targetMin;
    float targetMax = targetMaximumSpeed;
    targetMin = targetMinimumSpeed;
    int round = g_roundIndex;
    int cup = g_cupId;
    KartTuningEntry *tuning = GetEnemyParam()->GetKartTuningEntry(cup, round, kartId);
    float step = 10.0f * (1000.0f * tuning->accelRate);
    float minDelta = targetMin - minimumSpeed;
    if (step < minDelta)
        minimumSpeed += step;
    else if (minDelta < -step)
        minimumSpeed -= step;
    else
        minimumSpeed = targetMin;
    targetMinimumSpeed = targetMin;
    float maxDelta = targetMax - maximumSpeed;
    if (step < maxDelta)
        maximumSpeed += step;
    else if (maxDelta < -step)
        maximumSpeed -= step;
    else
        maximumSpeed = targetMax;
    targetMaximumSpeed = targetMax;
    path->Update();
}

/* Grounded AI movement. */

static void groundedAngle(float &a) {
    while (MTXDegToRad(180.0f) <= a) a -= MTXDegToRad(360.0f);
    while (a < -MTXDegToRad(180.0f)) a += MTXDegToRad(360.0f);
}

/* The same for a value built in place. */
static float groundedAngleOf(float a) { groundedAngle(a); return a; }
static float groundedTargetSpeed(float angle, float maximum, float minimum) {
    float range = (maximum - minimum) / 45.0f;
    return range * (45.0f - angle) + minimum;
}

/* The singleton accessor keeps its null fallback in the target. */
void clEnemyRunInterface::GroundedMovement() {
    if (cooldown>0) --cooldown;
    if (!driving) return;

    if (wanderTimer>0) --wanderTimer;
    else {
        int rank = owner->rank;
        float random = PseudoRandom_Next();
        float magnitude = LateralOffset_GetMagnitude(rank);
        lateralWander = magnitude * random;
        wanderTimer = PseudoRandom_NextIndex() % 120 + 160;
    }
    if (avoidanceTimer>0) --avoidanceTimer;
    switch (avoidanceMode) {
    case RIVAL_SHIFT_TOWARD: case RIVAL_SHIFT_AWAY: case RIVAL_PATH_TOWARD: case RIVAL_PATH_AWAY:
        if (avoidanceTimer <= 0) {
            if (selectedPath != -1) path->RequestPath(previousSelectedPath);
            avoidanceOffset = 0.0f;
            selectedPath = -1;
            previousSelectedPath = -1;
            avoidanceMode = RIVAL_NONE;
        }
        break;
    case RIVAL_NONE: default:
        if (avoidanceTimer <= 0) {
            int rank;
            AIPairRecord *pair = &g_aiPairRecords[kartId];
            float magnitude = 1.0f;
            if (pair->nearestKart >= 0) {
                rank = owner->rank;
                float distance = sqrtf(pair->nearestDistanceSq);
                int driver = RaceSlot_GetDriverId(pair->nearestKart);
                int pattern = RivalAvoidance_CalcPattern(rank, driver, distance);
                if (pattern >= 0) {
                    avoidanceMode = RivalPattern_GetAvoidMode(pattern);
                    avoidanceTimer = RivalPattern_GetAvoidTimer(pattern);
                    magnitude = RivalPattern_GetMagnitude(pattern);
                }
            }
            switch (avoidanceMode) {
            case RIVAL_SHIFT_TOWARD: case RIVAL_SHIFT_AWAY: {
                Vec position;
                Vec3_Set(&position,this->position.x,this->position.y,this->position.z);
                Vec other;
                Mtx44_GetTranslation_RowMajor(&other,pair->nearestDriver->GetKartRootMtx());
                Vec3_Subtract_DestFirst(&other,&other,&position);
                Vec2_RotateY(&other,&other,-matrixYaw);
                if (avoidanceMode == RIVAL_SHIFT_TOWARD) {
                    if (0.0f < other.x)
                        avoidanceOffset = magnitude;
                    else
                        avoidanceOffset = -magnitude;
                } else {
                    if (0.0f < other.x)
                        avoidanceOffset = -magnitude;
                    else
                        avoidanceOffset = magnitude;
                }
                break;
            }
            case RIVAL_PATH_TOWARD: case RIVAL_PATH_AWAY: {
                Vec other;
                Mtx44_GetTranslation_RowMajor(&other,pair->nearestDriver->GetKartRootMtx());
                float leftDistance = 0.0f;
                int left = -1, right = -1;
                float rightDistance = leftDistance;
                PathFollower *follower = path.get();
                clLineManager *course = teSingleton<clLineManager>::GetInstance();
                Waypoint *path = course->GetPath(follower->GetPath());
                int count = teSingleton<clLineManager>::GetInstance()->ResolveByKey(path);
                int index = this->path->GetWaypointIndex() % count;
                Vec start = {0.0f, 0.0f, 0.0f};
                set_vector(start, path[index].x, path[index].y, path[index].z);
                index = (index + 1) % count;
                Vec end = {0.0f, 0.0f, 0.0f};
                set_vector(end, path[index].x, path[index].y, path[index].z);
                Vec direction = {0.0f, 0.0f, 0.0f};
                set_vector(direction, end.x-start.x, end.y-start.y, end.z-start.z);
                float startZ = start.z;
                float directionZ = direction.z;
                for (int i = 0; i < 5; i++) {
                    Waypoint *candidate = teSingleton<clLineManager>::GetInstance()->GetPath(i);
                    if (candidate && i != this->path->GetPath()) {
                        int waypointCount = teSingleton<clLineManager>::GetInstance()->ResolveByKey(candidate);
                        int waypointIndex = this->path->GetWaypointIndex() % waypointCount;
                        Vec point = {0.0f, 0.0f, 0.0f};
                        /* Target reads +0x10 for this z, across the record boundary. */
                        Waypoint *record = candidate + waypointIndex;
                        point.x = record->x;
                        point.y = record->y;
                        point.z = *(const float *)&record[1].flag;
                        float distance = Vec3_Distance(&other, &point);
                        Vec delta = {0.0f, 0.0f, 0.0f};
                        set_vector(delta, point.x-start.x, point.y-start.y, point.z-startZ);
                        if (direction.x*delta.z-directionZ*delta.x>0.0f) {
                            if (left < 0) {
                                left = i;
                                leftDistance = distance;
                            }
                            if (leftDistance > distance) {
                                leftDistance = distance;
                                left = i;
                            }
                        } else {
                            if (right < 0) {
                                right = i;
                                rightDistance = distance;
                            }
                            if (rightDistance > distance) {
                                right = i;
                                rightDistance = distance;
                            }
                        }
                    }
                }
                float pathSide = direction.x * (other.z - startZ) - directionZ * (other.x - start.x);
                previousSelectedPath = selectedPath;
                if (pathSide>0.0f) {
                    if (avoidanceMode == RIVAL_PATH_TOWARD)
                        selectedPath = left;
                    else
                        selectedPath = right;
                } else {
                    if (avoidanceMode == RIVAL_PATH_TOWARD)
                        selectedPath = right;
                    else
                        selectedPath = left;
                }
                if (selectedPath != -1) {
                    this->path->RequestPath(selectedPath);
                    lateralWander = 0.0f;
                    wanderTimer = avoidanceTimer;
                }
                break;
            }
            case RIVAL_NONE:
            default: avoidanceTimer = 30; break;
            }
        }
        break;
    }

    PathCursor *path = this->path->GetCursor();
    Waypoint *ahead = path->GetWaypointPtr(path->AdvanceIndex(2));
    float yaw = this->yaw;
    float bend = atan2f(ahead->x - position.x, ahead->z - position.z) - yaw;
    groundedAngle(bend);
    float angle = fabsf(MTXRadToDeg(bend));
    if (45.0f <= angle) angle = 45.0f;
    float target = groundedTargetSpeed(angle, maximumSpeed, minimumSpeed);
    float delta = target - speed;
    if (g_enemySpeedDeltaLimit <= delta)
        delta = g_enemySpeedDeltaLimit;
    else if (delta <= -g_enemySpeedDeltaLimit)
        delta = -g_enemySpeedDeltaLimit;
    delta /= 38.0f;
    speed += delta;
    if (maximumSpeed <= speed)
        speed = maximumSpeed;
    else if (speed <= minimumSpeed)
        speed = minimumSpeed;

    int selected = this->path->GetPath();
    if (selectedPath != -1) selected = selectedPath;
    if (currentPath != selected) {
        float zero = 0.0f;
        previousPath = currentPath;
        currentPath = selected;
        pathBlend = zero;
    }
    float fullBlend = 1.0f;
    pathBlend += 1.0f / 120.0f;
    KeepAtMost(pathBlend, fullBlend);

    Vec current = {0.0f, 0.0f, 0.0f};
    int currentPath = this->currentPath;
    if (currentPath == -1) {
        PathFollower *follower = this->path.get();
        Waypoint *p = follower->GetWaypointAhead(follower->GetWaypointIndex());
        Vec3_Set(&current,p->x,p->y,p->z);
    } else {
        Waypoint *p = teSingleton<clLineManager>::GetInstance()->GetPath(currentPath);
        int count = teSingleton<clLineManager>::GetInstance()->ResolveByKey(p);
        int index = this->path->GetWaypointIndex() % count;
        Vec3_Set(&current,p[index].x,p[index].y,p[index].z);
        int previousPath = this->previousPath;
        if (previousPath != -1 && pathBlend != 1.0f) {
            p = teSingleton<clLineManager>::GetInstance()->GetPath(previousPath);
            count = teSingleton<clLineManager>::GetInstance()->ResolveByKey(p);
            index = this->path->GetWaypointIndex() % count;
            Vec previous = {0.0f, 0.0f, 0.0f};
            previous.x = p[index].x;
            previous.y = p[index].y;
            previous.z = p[index].z;
            Vec3_Lerp(&current,current,previous,pathBlend);
        }
    }
    Vec next = {0.0f, 0.0f, 0.0f};
    currentPath = this->currentPath;
    if (currentPath == -1) {
        PathFollower *follower = this->path.get();
        Waypoint *p = follower->GetWaypointAhead(follower->GetWaypointIndex() + 1);
        Vec3_Set(&next,p->x,p->y,p->z);
    } else {
        Waypoint *p = teSingleton<clLineManager>::GetInstance()->GetPath(currentPath);
        int count = teSingleton<clLineManager>::GetInstance()->ResolveByKey(p);
        int index = (this->path->GetWaypointIndex() + 1) % count;
        Vec3_Set(&next,p[index].x,p[index].y,p[index].z);
        int previousPath = this->previousPath;
        if (previousPath != -1 && pathBlend != 1.0f) {
            p = teSingleton<clLineManager>::GetInstance()->GetPath(previousPath);
            count = teSingleton<clLineManager>::GetInstance()->ResolveByKey(p);
            index = this->path->GetWaypointIndex() % count;
            Vec previous = {0.0f, 0.0f, 0.0f};
            previous.x = p[index].x;
            previous.y = p[index].y;
            previous.z = p[index].z;
            Vec3_Lerp(&next,next,previous,pathBlend);
        }
    }
    float pathYaw = Vec3_HorizontalYawTo(&current, &next);
    Vec localPosition;
    Vec3_Set(&localPosition,position.x,position.y,position.z);
    Vec3_Subtract_DestFirst(&localPosition,&localPosition,&current);
    Vec2_RotateY(&localPosition,&localPosition,-pathYaw);
    Vec offset;
    if (avoidanceOffset == 0.0f) {
        if (0.0f < localPosition.x)
            Vec3_Set(&offset, lateralWander, 0.0f, 0.0f);
        else Vec3_Set(&offset,-lateralWander,0.0f,0.0f);
    } else
        Vec3_Set(&offset, avoidanceOffset, 0.0f, 0.0f);
    float difference = offset.x - lateralPosition;
    if (lateralWander < fabsf(difference)) {
        if (difference > 0.0f)
            offset.x -= lateralWander;
        else
            offset.x += lateralWander;
    }
    int pathId = this->path.get() ? this->path->GetPath() : -1;
    if (pathId == 1 && offset.x > 0.0f) offset.x = 0.0f;
    pathId = this->path.get() ? this->path->GetPath() : -1;
    if (pathId == 5 && offset.x < 0.0f) offset.x = 0.0f;
    Vec2_RotateY(&offset,&offset,pathYaw);
    Vec3_Add_DestFirst(&current,&current,&offset);
    Vec toward = {0.0f, 0.0f, 0.0f};
    set_vector(toward, current.x-position.x, current.y-position.y, current.z-position.z);
    float forward = toward.z;
    float heading = groundedAngleOf(atan2f(toward.x, forward) - this->yaw);
    float squared = toward.x * toward.x;
    float distance = sqrtf(forward * forward + squared);
    float side = toward.x * LUTTrig_CosRad(heading);
    side = forward * LUTTrig_SinRad(heading) - side;
    Vec3_Copy(&targetPosition,&current);
    int advanced = 0;
    if (distance < 120.0f || (side <= 0.0f && distance < 40.0f)) {
        this->path->AdvanceWaypoint();
        advanced = 1;
    } else {
        PathFollower *follower = this->path.get();
        Waypoint *p = follower->GetWaypointAhead(follower->GetWaypointIndex() - 1);
        Vec previous = {0.0f, 0.0f, 0.0f};
        previous.x = p->x;
        previous.y = p->y;
        previous.z = p->z;
        follower = this->path.get();
        p = follower->GetWaypointAhead(follower->GetWaypointIndex());
        Vec point = {0.0f, 0.0f, 0.0f};
        point.x = p->x;
        point.y = p->y;
        point.z = p->z;
        float angle = -Vec3_HorizontalYawTo(&previous, &point);
        Vec passed;
        passed.x = position.x - current.x;
        passed.y = position.y - current.y;
        passed.z = position.z - current.z;
        Vec2_RotateY(&passed,&passed,angle);
        if (0.0f < passed.z) {
            this->path->AdvanceWaypoint();
            advanced = 1;
        }
    }
    float steering = heading;
    if (avoidanceEnabled) {
        AIPairRecord *pair = g_aiPairRecords + kartId;
        if (pair->paceState != AI_PACE_HOLD_BACK) steering = heading + CalcRivalAvoidance();
    }
    if (cooldown <= 0) steering += CalcSteering(steering);
    steering += yawBias;
    float normalized = steering;
    groundedAngle(normalized);
    float converted = speed / 60.0f / 60.0f / 60.0f;
    float speedFactor = 0.07f * converted;
    KeepAtMost(speedFactor, 1.0f);
    float distanceFactor = 100.0f / distance;
    KeepAtMost(distanceFactor, 1.0f);
    float turn = 0.1f * (speedFactor * (normalized * distanceFactor));
    if (turnStep) {
        float oldTurn = angularVelocity;
        float retainedTurn = MTXDegToRad(oldTurn);
        turn -= retainedTurn;
        turn /= turnStep;
        float fraction = turn;
        while (1.0f <= fraction) fraction -= 1.0f;
        while (fraction <= -1.0f) fraction += 1.0f;
        turn -= fraction;
        if (0.5f <= fraction)
            turn += 1.0f;
        else if (fraction <= -0.5f)
            turn -= 1.0f;
        /* Read again: with one read the product above is reused here, and
         * the target multiplies a second time. */
        oldTurn = angularVelocity;
        retainedTurn = MTXDegToRad(oldTurn);
        turn *= turnStep;
        turn += retainedTurn;
    }
    angularVelocity = MTXRadToDeg(turn);
    if (this->steering) this->yaw += turn;
    if (advanced) {
        float zero = 0.0f;
        slipStrength = fabsf(MTXRadToDeg(normalized));
        slipStrength -= 3.4f;
        KeepAtLeast(slipStrength, zero);
        slipStrength *= 0.8f;
    }
    float speed = this->speed;
    if (g_enemySlipMaxSpeed <= speed) speed = g_enemySlipMaxSpeed;
    float scale = 0.01f * EnemyParam_GetSlipScalePercent();
    scale = 6.0f * scale;
    float slip = slipStrength * (speed / (g_enemySlipMaxSpeed / scale));
    if (angularVelocity < 0.0f) slip = -slip;
    float step = 0.8f;
    if (avoiding) step = 1.4f;
    if (yawBias != 0.0f) step = 1.4f;
    if (collisionTimer > 0) step = 1.4f;
    if (slip < roll) roll -= step;
    if (roll < slip) roll += step;
    KeepAtMost(roll, 30.0f);
    KeepAtLeast(roll, -30.0f);
    float slipYaw = MTXDegToRad(roll);
    matrixYaw = this->yaw + slipYaw;
    TravelForward();
}

#undef Vec3_Lerp

/* The kart that CalcRivalAvoidance steers around, filled by FindRival. */
struct RivalAvoidanceCandidate {
    int id;
    float distance, angle;
    Vec position;
    RivalAvoidanceCandidate() {
        id = -1;
        distance = 1200000000.0f;
        position.x = 20000.0f;
        position.y = 20000.0f;
        position.z = 20000.0f;
        angle = 0.0f;
    }
    ~RivalAvoidanceCandidate() {}
};

inline float Waypoint::SegmentYaw(const Waypoint *next) const {
    float angle = atan2f(next->x - x, next->z - z);
    return angle;
}

static float reduceRivalAngle(float angle, float bound, float turn) {
    while (bound <= angle) angle -= turn;
    return angle;
}

static float raiseRivalAngle(float angle, float bound, float turn) {
    while (angle < bound) angle += turn;
    return angle;
}

static float normalizeRivalAngle(float angle) {
    angle = reduceRivalAngle(angle, MTXDegToRad(180.0f), MTXDegToRad(360.0f));
    return raiseRivalAngle(angle,MTXDegToRad(-180.0f),MTXDegToRad(360.0f));
}

/* The nearest kart, if it is within g_enemyAvoidAngle of this kart's heading. */
inline unsigned char clEnemyRunInterface::FindRival(RivalAvoidanceCandidate &candidate) {
    AIPairRecord *tracking = &g_aiPairRecords[kartId];
    if (tracking->nearestKart < 0) return 0;
    PathEntry *rival = g_pathSystem->GetEntry(tracking->nearestKart);
    if (rival->node < 0)
        return 0;
    else {
        PathEntry *entry = g_pathSystem->GetEntry(pathId);
        float yaw = this->yaw;
        float angle = normalizeRivalAngle(atan2f(*rival->px - *entry->px, *rival->pz - *entry->pz) - yaw);
        if (-g_enemyAvoidAngle < angle && angle < g_enemyAvoidAngle) {
            candidate.distance = tracking->nearestDistanceSq;
            set_vector(candidate.position, *rival->px, *rival->py, *rival->pz);
            candidate.id = tracking->nearestKart;
            candidate.angle = angle;
            return 1;
        } else
            return 0;
    }
    return 0;
}
struct RivalProbeOffset {
    float x, z;
    RivalProbeOffset(float distance, float sine, float cosine)
        : x(distance * sine), z(distance * cosine) {}
};

/* The steering that takes a computer kart round the kart in front (squared
 * distance 192 to 270000), stronger the closer it is. A kart well off to one
 * side is passed on the other; for one straight ahead, walls are probed 1000 to
 * both sides of the path at that kart. Note: both probes write the same
 * distance (the second's replaces the first's only when it hits too), and
 * that squared distance is compared with 1000, which it never comes under:
 * the sign only says whether either probe hit a wall (original_bugs.md). */
float clEnemyRunInterface::CalcRivalAvoidance() {
    PathEntry *entry = g_pathSystem->GetEntry(pathId);
    if (!entry || entry->node < 0) return 0.0f;
    avoiding = 0;
    RivalAvoidanceCandidate candidate;
    unsigned char found = FindRival(candidate);
    if (!found) return 0.0f;
    if (270000.0f < candidate.distance || candidate.distance < 192.0f) return 0.0f;
    avoiding = 1;
    float minDistance = 192.0f;
    float distanceRange = 269808.0f;
    float gain = (distanceRange - (candidate.distance - minDistance)) / distanceRange;
    gain += 0.02f;
    float amount = g_enemyAvoidSteer * gain;
    static float angleHi = 0.7f*g_enemyAvoidAngle;
    static float angleLo = -angleHi;
    if (candidate.angle > angleHi) return -amount;
    if (angleLo > candidate.angle) return amount;
    PathCursor *path = this->path->GetCursor();
    /* Through the const pointer the address is formed here; taken from
     * `candidate` directly it is formed once at the top of the function. */
    RivalAvoidanceCandidate *const rival = &candidate;
    Vec *rayStart = &rival->position;
    int nearest = path->FindNearest(0, candidate.position.x, candidate.position.y, candidate.position.z, 600.0f);
    float yaw;
    if (nearest >= 0) {
        Waypoint *from = path->GetWaypointPtr(nearest);
        Waypoint *to = path->GetWaypointPtr((nearest + 1) % path->GetTotalCount());
        if (to->flag < 0) to = path->GetWaypointPtr(0);
        yaw = from->SegmentYaw(to);
    } else
        yaw = GetCourseStartYaw();
    yaw = MTXDegToRad(90.0f) + yaw;
    float s = LUTTrig_SinRad(yaw);
    float c = LUTTrig_CosRad(yaw);
    float distance = 1000.0f;
    RivalProbeOffset offset(distance,s,c);
    Vec3c endpoint;
    endpoint.Set(candidate.position.x + offset.x, candidate.position.y, candidate.position.z + offset.z);
    Vec3c hit;
    Vec3c normal;
    if (Terrain_RaycastWall(rayStart, &endpoint, &hit, &normal)) {
        Vec from = {0.0f, 0.0f, 0.0f};
        Vec to = {0.0f, 0.0f, 0.0f};
        set_vector(from, candidate.position.x, candidate.position.y, candidate.position.z);
        set_vector(to, hit.x, hit.y, hit.z);
        distance = PSVECSquareDistance(&from, &to);
    }
    endpoint.Set(candidate.position.x-offset.x,candidate.position.y,candidate.position.z-offset.z);
    if (Terrain_RaycastWall(rayStart, &endpoint, &hit, &normal)) {
        Vec from = {0.0f, 0.0f, 0.0f};
        Vec to = {0.0f, 0.0f, 0.0f};
        set_vector(from, candidate.position.x, candidate.position.y, candidate.position.z);
        set_vector(to, hit.x, hit.y, hit.z);
        distance = PSVECSquareDistance(&from, &to);
    }
    if (distance > 1000.0f) return amount;
    return -amount;
}

/* ApplyMovementForce: the transit block computes the scale before delta and
 * reads previous.x for the position through a float pointer: that keeps the
 * IR optimiser from CSE-ing previous.x into a frontend @temp (numbered before
 * every backend temp), so the backend load is numbered after the 0.0125f
 * constant and coloured first (docs/mwcc_internals.md, "Vreg numbering").
 * The extra weak Vec destructor is unowned. */

template <class V> static inline float MovementLength(const V &v)
{
    return sqrtf((v.x * v.x + v.y * v.y) + v.z * v.z);
}

static float MovementInverseLength(const Vec3c &v)
{
    return 1.0f / MovementLength(v);
}

static inline void PushAlong(Vec &position, Vec3c &delta, float &speed) {
    float scale = speed * MovementInverseLength(delta);
    delta.Scale(scale);
    position.x = delta.x + position.x;
    position.y = delta.y + position.y;
    position.z = delta.z + position.z;
}

static inline void SubtractFrom(Vec3c &delta, Vec &previous) {
    delta.x -= previous.x;
    delta.y -= previous.y;
    delta.z -= previous.z;
}

/* The start dash (startDashSpeed added along the motion for startDashFrames,
 * then fading by 0.8 a frame) and the item boost: 120 frames of motion scaled
 * up by 2.5 at first, falling to 1. */
void clEnemyRunInterface::ApplyMovementForce() {
    if (startDashFrames > 0) {
        Vec3c delta(position.x, position.y, position.z);
        SubtractFrom(delta, previous);
        if (delta.Length()) {
            PushAlong(position, delta, startDashSpeed);
            --startDashFrames;
            visual->SetDashFx(1);
            return;
        }
    } else if (0.0f < startDashSpeed) {
        Vec3c delta(position.x, position.y, position.z);
        SubtractFrom(delta, previous);
        if (delta.Length()) {
            PushAlong(position, delta, startDashSpeed);
            startDashSpeed *= 0.8f;
            if (startDashSpeed < 0.1f) startDashSpeed = 0.0f;
        }
    }
    if (boostTimer > 0) {
        Vec3c &last = previous;
        float s = 0.0125f * (float)boostTimer + 1.0f;
        Vec3c delta(position.x, position.y, position.z);
        SubtractFrom(delta, previous);
        delta.Scale(s);
        position.x = delta.x + last.x;
        position.y = delta.y + last.y;
        position.z = delta.z + last.z;
        --boostTimer;
        if (boostTimer <= 0) {
            itemBoost = 0;
            boostTimer = 0;
        }
    } else if (itemBoost != 0) {
        boostTimer = 120;
    }
    if (itemBoost == 2) visual->SetDashFx(1);
    else visual->SetDashFx(0);
}

/* Moves the kart by the push, damped to 0.6 and, while collisionTimer runs, eased in. */
inline void clEnemyRunInterface::ApplyPush(Vec *const push) {
    set_vector(*push, this->push.x, this->push.y, this->push.z);

    if (jumping == 0) {
        int timer;
        float scale;
        float dx;
        float dy;
        float dz;
        /* Original damping is one ULP below 0.6f. */
        scale = 0.59999996f;
        dx = push->x * scale;
        dy = push->y * scale;
        dz = push->z * scale;
        set_vector(*push, dx, dy, dz);

        timer = collisionTimer;
        if (timer > 0) {
            scale = (float)(20 - timer) / 20.0f;
            push->x = dx * scale;
            push->y = dy * scale;
            push->z = dz * scale;
        }
    }

    position.Sub(*push);
}

/* The knock-back: wall and kart hits (collision, capped and decaying by 0.92
 * a frame) and a push that grows with how far the heading is turned from the
 * motion (capped, decaying by 0.88). */
void clEnemyRunInterface::ApplyCollisionForce() {
    Vec3c offset;
    float scale;

    float len = collision.Length();
    float limit = g_enemyImpactLimit;
    if (limit < len) {
        scale = limit / len;
        collision.Scale(scale);
    }

    if (driving != 0) {
        position.Sub(collision);
    }

    scale = 0.92f;
    collision.Scale(scale);

    float dx = position.x - previous.x;
    float dy = position.y - previous.y;
    float dz = position.z - previous.z;
    double magnitude = __fabs(yaw - matrixYaw);
    float angleDelta = (float)magnitude;
    offset.Set(dx, dy, dz);

    if (0.0f < angleDelta) {
        Vec callVec;
        float turn = 1.1f + angleDelta;
        float gain = 0.009f;
        turn *= turn;
        set_vector(callVec, dx, dy, dz);
        PSVECScale(&callVec, &callVec, turn * gain);
        this->push.Add(callVec);
    }

    len = this->push.Length();
    limit = g_enemyPushLimit;
    if (limit < len) {
        scale = limit / len;
        this->push.Scale(scale);
    }

    if (driving != 0) {
        Vec push;
        ApplyPush(&push);
    }

    scale = 0.88f;
    this->push.Scale(scale);
}

/* Puts the kart on the ground: the four corners, turned by yaw, are dropped
 * onto the terrain (a deeper probe when the first misses, 0 when both do),
 * and the orientation is rebuilt from them. A jumping kart keeps its own
 * lift and fall until it comes down to the ground, then is grounded with a
 * 20-frame collision pause; otherwise the kart falls by 0.12 a frame and
 * lands on the ground, or is marked airborne while above it. */
void clEnemyRunInterface::AlignToGround(Vec *position, Matrix44 *orientation, float yaw) {
    airborne = 0;
    unsigned char wasAirborne = jumping;
    float airborneHeight = position->y;
    if (wasAirborne) {
        jumpFall.y -= 24.5f / 60.0f;
        airborneHeight += jumpLift.y + jumpFall.y;
    }
    if (collisionTimer > 0) --collisionTimer;
    else collisionTimer = 0;

    Matrix44 original;
    original.Set(*orientation);
    original.RotateY(yaw);
    original.SetTranslation(position->x, position->y, position->z);
    float penetration = 10.0f * scale;
    float fallbackPenetration = 100.0f * scale;
    for (int corner = 0; corner < 4; ++corner) {
        float height = 0.0f;
        const Vec *src = &sKartCorners[corner];
        float y = src->y;
        Vec3c scaled(src->x, y, src->z);
        scaled.Scale(scale);
        original.TransformPoint(&corners[corner], scaled);
        Vec query = {0.0f, 0.0f, 0.0f};
        query = corners[corner];
        if (Terrain_GetGroundHeightWithPenetration(&query, &height, 0, 0, penetration)) {
            corners[corner].y = height;
        } else if (Terrain_GetGroundHeightWithPenetration(&query, &height, 0, 0, fallbackPenetration)) {
            corners[corner].y = height;
        } else {
            corners[corner].y = 0.0f;
        }
    }
    Vec packed[4];
    float frame[9];
    float groundHeight;
    for (int i = 0; i < 4; ++i) {
        int order = i ^ 1;
        packed[i] = corners[order];
    }
    QuadFrame_FromPackedCorners(&packed[0].x, frame, &groundHeight);
    for (int j = 0; j < 3; j++) {
        orientation->m[0][j] = frame[j];
    }
    for (int k = 0; k < 3; k++) {
        orientation->m[1][k] = frame[k + 3];
    }
    for (int n = 0; n < 3; n++) {
        orientation->m[2][n] = frame[n + 6];
    }
    Mtx34_Orthonormalize(orientation->m);
    if (wasAirborne) {
        if (airborneHeight <= groundHeight) {
            jumping = 0;
            jumpLift.x = 0.0f; jumpLift.y = 0.0f; jumpLift.z = 0.0f; jumpFall.x = 0.0f; jumpFall.y = 0.0f; jumpFall.z = 0.0f;
            collisionTimer = 20;
            position->y = groundHeight;
        } else {
            position->y = airborneHeight;
        }
        fallingVelocity = 0.0f;
    } else {
        float clearance = 0.1f;
        fallingVelocity += -0.12f;
        position->y += fallingVelocity;
        if (position->y - clearance < groundHeight) {
            fallingVelocity = (groundHeight - previous.y) - clearance;
            KeepAtMost(fallingVelocity, 0.0f);
            position->y = groundHeight;
        } else {
            airborne = 1;
        }
    }
}

/* `v` is const itself, not only what it points at: the compiler then keeps the
 * loads in the order written here. */
static void SetScaledWallVector(Vec3c &out, const Vec *const v, float scale) {
    out.Set(v->x, v->y, v->z);
    out.Scale(scale);
}

static Vec3c *WallEndpoint(Vec3c &value) {
    Vec3c *result = &value;
    return result;
}

/* Stops the kart at a wall it crossed, then pushes each of its four corners
 * out of walls; the first corner that hits also adds a knock-back along the
 * wall's normal (front corners half, rear 0.3 of the overlap, at most 2.9). */
void clEnemyRunInterface::WallCollisionCheck() {
    Vec hitPosition;
    Vec hitNormal;
    wallHit = 0;
    if (Terrain_RaycastWall(&previous, &position, &hitPosition, &hitNormal)) {
        position.x = hitPosition.x;
        position.y = hitPosition.y;
        position.z = hitPosition.z;
    }
    Matrix44 original;
    original.Set(world);
    original.RotateY(matrixYaw);
    original.SetTranslation(position.x, position.y, position.z);
    Vec3c endpoint;
    Vec3c *ep = WallEndpoint(endpoint);
    unsigned char applied = 0;
    for (int corner = 0; corner < 4; ++corner) {
        Vec3c scaled;
        const Vec &offset = sKartCorners[corner];
        SetScaledWallVector(scaled, &offset, scale);
        Vec3c correction;
        Vec3c normal;
        original.TransformPoint(&endpoint, scaled);
        if (Terrain_RaycastWall(&position, ep, &correction, &normal)) {
            correction.Sub(endpoint);
            correction.y = 0.0f;
            position.Add(correction);
            original.SetTranslation(position.x, position.y, position.z);
            if (!applied) {
                float length = correction.Length();
                float force = length;
                if (2.9f < length) force = 2.9f;
                if (corner < 2) force *= 0.5f;
                else force *= 0.3f;
                Vec3c push;
                SetScaledWallVector(push, &normal, force);
                collision.Add(push);
                applied = 1;
            }
            wallHit = 1;
        }
    }
}

static void WrapHitDegrees(float &yaw)
{
    while (yaw >= 360.0f) yaw -= 360.0f;
    while (yaw < 0.0f) yaw += 360.0f;
}

/* yaw relative to heading, in degrees, wrapped. */
static float RelativeHitYaw(float yaw, float heading)
{
    yaw -= heading;
    groundedAngle(yaw);
    yaw = MTXRadToDeg(yaw);
    WrapHitDegrees(yaw);
    return yaw;
}

/* Scales this frame's movement (position - previous) by scale and moves
 * position to match. */
static void ApplyHitMovement(Vec3c &movement, Vec3c &position, const Vec3c &previous, float scale)
{
    movement = position;
    movement.Sub(previous);
    movement.Scale(scale);
    position.x = previous.x + movement.x;
    position.y = previous.y + movement.y;
    position.z = previous.z + movement.z;
}

/* The item effects of one kart, asked by mask. The class is assumed: built by
 * value from the local `effects`, it keeps that a variable of its own, where
 * three plain ItemEffectBus::HasFlag calls swap r5 and r6 (18 lines). */
struct ItemEffectFlags {
    const ItemEffectBus *bus;
    ItemEffectFlags(const ItemEffectBus *b) : bus(b) {}
    bool Has(unsigned long long mask) const { return bus->HasFlag(mask); }
};

/* 1 when the kart touches another computer kart (from the collision checker)
 * or a player kart (an 8 x 15 x 10 box); then a hit effect, a knock-back and,
 * for a deep hit, the side, front or rear reaction. A kart with the heavy
 * mushroom is not moved; with REIKONKA on either kart there is no hit.
 * Note: ApplyHitMovement with scale 1 leaves the position as it is. */
bool clEnemyRunInterface::KartCollisionCheck() {
    collidedKart = 0;
    unsigned char hit = 0;
    CollisionObject *collision = body;
    Vec3c direction;
    float centerX, centerY, centerZ;
    float penetration = 0.0f;
    if (collision && collision->hit) {
        hit = 1;
        collidedKart = g_enemyThinks[collision->other->ownerId]->GetDriver();
        CollisionObject *other = collision->other;
        direction.Set(collision->normal.x, collision->normal.y, collision->normal.z);
        centerX = other->pos.x;
        centerY = other->pos.y;
        centerZ = other->pos.z;
        penetration = collision->depth;
    }
    if (!hit && g_objCollChecker) {
        for (int slot = 0; slot < 4; ++slot) {
            clCarObject *car = GetPlayerCarBySlot(slot);
            if (car) {
                float *matrix = car->GetTransformMatrix();
                float rotationMatrix[3][4];
                float rotation[4];
                Mtx4x4_TransposeTo4x3(matrix, rotationMatrix[0]);
                HSD_MtxGetRotation(rotationMatrix, rotation);
                Vec angles = {0.0f, 0.0f, 0.0f};
                angles.x = MTXDegToRad(rotation[0]);
                angles.y = MTXDegToRad(rotation[1]);
                angles.z = MTXDegToRad(rotation[2]);
                Vec position = {0.0f, 0.0f, 0.0f};
                position.x = matrix[12];
                position.y = matrix[13];
                position.z = matrix[14];
                CollisionObject shape(COLL_NONE, 0); /* SetBox makes it a box */
                shape.SetBox(&position, &angles, 8.0f, 15.0f, 10.0f);
                if (0.0f < g_objCollChecker->CalcPenetration(&shape, body)) {
                    hit = 1;
                    Vec previous;
                    set_vector(previous, this->previous.x, this->previous.y, this->previous.z);
                    Vec otherPosition;
                    Vec delta;
                    set_vector(otherPosition, matrix[12], matrix[13], matrix[14]);
                    collidedKart = car->GetDriver();
                    centerX = matrix[12];
                    centerZ = matrix[14];
                    PSVECSubtract(&previous, &otherPosition, &delta);
                    PSVECNormalize(&delta, &delta);
                    direction.Set(delta.x, delta.y, delta.z);
                    penetration = sKartBounds.x * scale + sKartBounds.x - PSVECDistance(&otherPosition, &previous);
                    car->Collide(g_enemyThinks[kartId]->GetDriver());
                    break;
                }
            }
        }
    }
    if (!hit) return 0;
    KartDriver *render = owner;
    ItemEffectBus *effects = render->itemBus;
    KartVisual *reaction = visual;
    if (ItemEffectFlags(effects).Has(ITEMFX_HEAVY_KINOKO)) return 1;
    if (ItemEffectFlags(collidedKart->itemBus).Has(ITEMFX_REIKONKA)
        || ItemEffectFlags(effects).Has(ITEMFX_REIKONKA)) return 0;
    Vec3c movement;
    reaction->SpawnHitEffect(previous.x, previous.y, previous.z, centerX, centerY, centerZ, 1.0f);
    if (!wallHit) {
        direction.Scale(-1.6f);
        this->collision.Add(direction);
    }
    ApplyHitMovement(movement, position, previous, 1.0f);
    if (penetration >= 3.0f) {
        float yaw = RelativeHitYaw(atan2f(previous.x - centerX, previous.z - centerZ), matrixYaw);
        if (yaw > 180.0f && yaw < 360.0f) render->ReactHitR();
        else if (yaw > 0.0f && yaw < 180.0f) render->ReactHitL();
        else render->ReactRear();
    }
    return 1;
}

/* Starts a hop (upward speed 2.5, the jump animation) unless the kart is off
 * the ground, already hopping (jumping) or was just hit. */
void clEnemyRunInterface::StartJump() {
    if (jumpAllowed) {
        unsigned char busy = 0;
        if (jumping || collisionTimer > 0) {
            busy = 1;
        }
        if (!busy) {
            jumping = 1;
            owner->SetAnimJump();
            jumpLift.y = 2.5f;
            jumpFall.Set(0.0f, 0.0f, 0.0f);
        }
    }
}

float clEnemyRunInterface::CalcSteering(float) {
    return 0.0f;
}

/* clEnemyRunInterface::RenewLine: renew the enemy-run path line from the current position and
 * dump it. Its format strings close the TU's .rodata, after the tables at the
 * top of the file and the local vector initialisers. */

void clEnemyRunInterface::RenewLine() {
    PathFollower *path = this->path.get();
    path->SetWaypointIndex(path->FindNearestWaypoint(position.x, position.y, position.z, 100000.0f) + 2);
    DebugPrintf("*************************************\n");
    DebugPrintf("renewal line %d\n", this->path->GetWaypointIndex());
    DebugPrintf("%f %f %f\n", position.x, position.y, position.z);
    path = this->path.get();
    Waypoint *point = path->GetWaypointAhead(path->GetWaypointIndex());
    DebugPrintf("%d %f %f %f\n", this->path->GetWaypointIndex(), point->x, point->y, point->z);
}

/* The step along the heading, shared by the grounded movement and the
 * airborne branch of clEnemyRunInterface::UpdateMovement. A plain static: the
 * deferred inliner expands it into both, but it is compiled here, between
 * clEnemyRunInterface::RenewLine and PickStartDash, which is where the target's
 * float pool has its 1.0f, 0.5 and 3.0. */
void clEnemyRunInterface::TravelForward() {
    float speed = this->speed / 60.0f / 60.0f / 60.0f;
    KeepAtLeast(speed, 1.0f);
    float length = sqrtf(speed * speed + velocity.y * velocity.y);
    float delta = length - speed;
    if (0.0f < speed) {
        speed -= delta;
        KeepAtLeast(speed, 0.0f);
    }
    position.x += speed * LUTTrig_SinRad(yaw);
    position.z += speed * LUTTrig_CosRad(yaw);
}

/* Picks the kart's start dash, if any: its frames and its speed (the
 * table's value divided by 60 three times). */
void clEnemyRunInterface::PickStartDash() {
    int id = EnemyStartDash_Pick(kartId);
    if (id != -1) {
        startDashFrames = EnemyStartDash_GetFrames(id);
        float value = EnemyStartDash_GetSpeed(id);
        startDashSpeed = ((value / 60.0f) / 60.0f) / 60.0f;
    }
}

/* clEnemyThink::Update clears driving while the hit posture holds the kart
 * and steering while it slips. */
void clEnemyRunInterface::SetDriving(unsigned char value) {
    driving = value;
}

void clEnemyRunInterface::SetSteering(unsigned char value) {
    steering = value;
}

inline float KartTuningEntry::AccelRate() {
    return 1000.0f * accelRate;
}

/* clEnemyRunInterface::AccelInterpolate: step minimumSpeed and maximumSpeed
 * toward the requested minSpeed/maxSpeed by at most ten times the kart's
 * tuned accel rate per call, and store the requests as the targets. */

void clEnemyRunInterface::AccelInterpolate(float minSpeed, float maxSpeed) {
    int round = g_roundIndex;
    int cup = g_cupId;
    float step = 10.0f * GetEnemyParam()->GetKartTuningEntry(cup, round, kartId)->AccelRate();
    float d = minSpeed - minimumSpeed;
    if (step < d) minimumSpeed += step;
    else if (d < -step) minimumSpeed -= step;
    else minimumSpeed = minSpeed;
    targetMinimumSpeed = minSpeed;
    {
        float d = maxSpeed - maximumSpeed;
        if (step < d) maximumSpeed += step;
        else if (d < -step) maximumSpeed -= step;
        else maximumSpeed = maxSpeed;
    }
    targetMaximumSpeed = maxSpeed;
}

extern "C" {
void clEnemyRunInterface::SetSpeedImmediate(float minSpeed, float maxSpeed) {
    minimumSpeed = minSpeed;
    targetMinimumSpeed = minSpeed;
    maximumSpeed = maxSpeed;
    targetMaximumSpeed = maxSpeed;
}

void clEnemyRunInterface::SetYawBias(float v) { yawBias = v; }
void clEnemyRunInterface::SetTurnStep(float v) { turnStep = v; }
void clEnemyRunInterface::SetJumpAllowed(unsigned char v) { jumpAllowed = v; }
void clEnemyRunInterface::SetPosition(float *pos) {
    position.x = pos[0];
    position.y = pos[1];
    position.z = pos[2];
}

void clEnemyRunInterface::AddYaw(float v) {
    yaw += v;
    matrixYaw += v;
}

void clEnemyRunInterface::SetYaw(float v) { yaw = v; }
void clEnemyRunInterface::SetMatrixYaw(float v) { matrixYaw = v; }
void clEnemyRunInterface::SetBody(CollisionObject *obj) { body = obj; }
void clEnemyRunInterface::SetAvoidance(unsigned char v) { avoidanceEnabled = v; }
void clEnemyRunInterface::SetItemBoost(unsigned char flag) {
    if (flag) {
        itemBoost = 2;
    } else {
        itemBoost = 0;
    }
}

void clEnemyRunInterface::SetScale(float v) { scale = v; }
void clEnemyRunInterface::AddPush(const float *v) {
    collision.x += v[0];
    collision.y += v[1];
    collision.z += v[2];
}

void clEnemyRunInterface::SetWarped(unsigned char v) { warped = v; }
int clEnemyRunInterface::IsColliding() {
    int result = 0;
    if (jumping != 0 || collisionTimer > 0) {
        result = 1;
    }
    return result;
}

CollisionObject *clEnemyRunInterface::GetBody() { return body; }
KartDriver *clEnemyRunInterface::GetCollidedKart() { return collidedKart; }
Vec3c *clEnemyRunInterface::GetPositionPtr() { return &position; }
float clEnemyRunInterface::GetHeading() { return matrixYaw; }
float clEnemyRunInterface::GetYaw() { return yaw; }
float clEnemyRunInterface::GetYawF() { return yaw; }
float clEnemyRunInterface::GetMatrixYaw() { return matrixYaw; }
Matrix44 *clEnemyRunInterface::GetOrientMatrixPtr() { return &world; }
float clEnemyRunInterface::GetAngularVelocity() { return angularVelocity; }
float clEnemyRunInterface::GetSpeed() { return speed; }
}

int clEnemyRunInterface::GetPath() {
    PathFollower *follower = path.get();
    if (follower != 0) {
        return follower->GetPath();
    }
    return -1;
}

int EnemyRun_GetWaypointIndex(const clEnemyRunInterface *self) {
    return self->GetWaypointIndex();
}

int clEnemyRunInterface::GetWaypointIndex() const {
    if (path.get() != 0) {
        return path->GetWaypointIndex();
    }
    return -1;
}

clEnemyRunType1::clEnemyRunType1(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int flag)
    : clEnemyRunInterface(owner, visual, kart, pathIndex, flag) {}

float clEnemyRunType1::CalcSteering(float scale) {
    int round = g_roundIndex;
    int cup = g_cupId;

    float steering = GetEnemyParam()->GetKartTuningEntry(cup, round, kartId)->steerGain;
    KeepAtMost(steering, 100.0f);
    KeepAtLeast(steering, 0.0f);
    steering *= 0.01f;
    float result = (0.7f - 0.1f) * steering + 0.1f;
    result *= scale;
    if (avoiding) {
        result *= 0.15f;
    }
    return result;
}

clEnemyRunType2::clEnemyRunType2(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int flag)
    : clEnemyRunInterface(owner, visual, kart, pathIndex, flag) {}

float clEnemyRunType2::CalcSteering(float input) {
    int round = g_roundIndex;
    int cup = g_cupId;

    float gain = GetEnemyParam()->GetKartTuningEntry(cup, round, kartId)->steerGain;
    KeepAtMost(gain, 100.0f);
    KeepAtLeast(gain, 0.0f);
    gain *= 0.01f;
    float result = g_enemyType2SteerGain * gain;
    result -= 0.25f * input;
    if (avoiding) {
        result *= 0.15f;
    }
    return result;
}

clEnemyRunType2::~clEnemyRunType2() {}
