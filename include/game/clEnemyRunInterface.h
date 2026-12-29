#ifndef GAME_CLENEMYRUNINTERFACE_H
#define GAME_CLENEMYRUNINTERFACE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec3c.h"
#include "game/types/Matrix44.h"
#include "game/types/PathFollower.h"
#include "game/types/Vec.h"
#include "game/types/CollisionObject.h"

/* The driving part of a computer kart (clEnemyRunInterface.cpp): position,
 * speed and steering along the path its PathFollower picks. clEnemyThink
 * owns one, of either steering variant. C++ only. */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

struct KartDriver;
struct KartVisual;
struct Matrix44;

struct RivalAvoidanceCandidate;
class clEnemyRunInterface {
public:
    clEnemyRunInterface(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int character);
    virtual ~clEnemyRunInterface();
    virtual float CalcSteering(float input);

    std::auto_ptr<PathFollower> path;
    KartDriver *owner;
    KartVisual *visual;
    int kartId,pathId,characterId;
    Vec corners[4];             /* 0x1C: ground probe points (clEnemyRunInterface::AlignToGround) */
    Vec3c position,previous;
    unsigned char active;
    char reserved65[3];
    float speed,minimumSpeed,targetMinimumSpeed,maximumSpeed,targetMaximumSpeed,yaw,roll,matrixYaw;
    unsigned char enabled;
    char reserved89[3];
    float angularVelocity,yawBias,turnStep,slipStrength;
    unsigned char avoidanceEnabled,avoiding;
    char reserved9E[2];
    int cooldown;
    unsigned char grounded,spinning; /* spinning: set by clEnemyRunInterface::StartSpin */
    char reservedA6[2];
    Vec3c vectorA8,vectorB4;
    int collisionTimer;
    int itemBoost;  /* 2: SetItemBoost(1) asked for a boost: boostTimer starts at 120 */
    int boostTimer; /* frames left; movement is scaled by 1 + 0.0125 * boostTimer */
    Vec3c push,collision;
    Matrix44 world;
    CollisionObject *collidedObject; /* 0x124: the kart collision shape that hit this kart */
    KartDriver *collidedKart;    /* 0x128: driver of the kart hit this frame */
    Vec3c vector12C;
    unsigned char wallHit;       /* 0x138 */
    char reserved139[3];
    float scale,lateralPosition,lateralWander;
    int wanderTimer,avoidanceMode,avoidanceTimer;
    float startDashSpeed;
    int startDashFrames;
    float avoidanceOffset;
    int selectedPath,previousSelectedPath;
    float fallingVelocity;
    unsigned char airborne;
    char reserved16D[3];
    Vec targetPosition,velocity;
    unsigned char warped;
    char reserved189[3];
    int currentPath,previousPath;
    float pathBlend;

    void StartSpin();
    void SetAccel(unsigned char value);
    void SetBrake(unsigned char value);
    void AccelInterpolate(float minSpeed, float maxSpeed);
    void SetSpeedImmediate(float minSpeed, float maxSpeed);
    void SetYawBias(float v);
    void SetTurnStep(float v);
    void SetGrounded(unsigned char v);
    void SetPosition(float *pos);
    void AddYaw(float v);
    void SetYaw(float v);
    void SetMatrixYaw(float v);
    void SetCollidedObject(CollisionObject *obj);
    void SetAvoidance(unsigned char v);
    void SetItemBoost(unsigned char flag);
    void SetScale(float v);
    void AddPush(const float *v);
    void SetWarped(unsigned char v);
    int IsColliding();
    CollisionObject *GetCollidedObject();
    KartDriver *GetCollidedKart();
    float GetHeading();
    float GetYaw();
    float GetYawF();
    float GetMatrixYaw();
    float GetAngularVelocity();
    float GetSpeed();
    int GetPath();
    int GetWaypointIndex() const;
    void PickStartDash();
    void UpdateSmoothing();
    void GroundedMovement();
    float CalcRivalAvoidance();
    void ApplyMovementForce();
    void ApplyCollisionForce();
    void AlignToGround(Vec *position, Matrix44 *orientation, float yaw);
    void WallCollisionCheck();
    bool KartCollisionCheck();
    void RenewLine();
    Vec3c *GetPositionPtr();
    Matrix44 *GetOrientMatrixPtr();
    unsigned char FindRival(RivalAvoidanceCandidate &candidate);
    void ApplyPush(Vec *const push);

    void TravelForward();
};

class clEnemyRunType1 : public clEnemyRunInterface {
public:
    clEnemyRunType1(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int character);
    virtual ~clEnemyRunType1() {}
    virtual float CalcSteering(float input);
};

class clEnemyRunType2 : public clEnemyRunInterface {
public:
    clEnemyRunType2(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int character);
    virtual ~clEnemyRunType2();
    virtual float CalcSteering(float input);
};

extern "C" {

struct clEnemyRunInterface;
int EnemyRun_GetWaypointIndex(const struct clEnemyRunInterface *self);

}

#endif /* GAME_CLENEMYRUNINTERFACE_H */
