#ifndef GAME_CLENEMYRUNINTERFACE_H
#define GAME_CLENEMYRUNINTERFACE_H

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
    clEnemyRunInterface(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int flag);
    virtual ~clEnemyRunInterface();
    virtual float CalcSteering(float input);

    std::auto_ptr<PathFollower> path;
    KartDriver *owner;
    KartVisual *visual;
    int kartId,pathId;
    int unusedFlag; /* clEnemyThink's flag, 0 from every caller; never read */
    Vec corners[4];             /* 0x1C: ground probe points (clEnemyRunInterface::AlignToGround) */
    Vec3c position,previous;
    unsigned char driving;  /* 0 while a hit posture holds the kart: no movement or pushes */
    /* speed and its range are in units an hour: TravelForward moves speed / 60^3 a frame */
    float speed,minimumSpeed,targetMinimumSpeed,maximumSpeed,targetMaximumSpeed,yaw,roll,matrixYaw;
    unsigned char steering; /* 0 while slipping: the turn is not applied to the yaw */
    float angularVelocity,yawBias,turnStep,slipStrength;
    unsigned char avoidanceEnabled,avoiding;
    int cooldown;
    unsigned char jumpAllowed; /* StartJump starts a jump only when set (normal posture) */
    unsigned char jumping;    /* set by clEnemyRunInterface::StartJump */
    Vec3c jumpLift,jumpFall; /* StartJump hop: upward speed, and the fall that gravity adds each frame */
    int collisionTimer;
    int itemBoost;  /* 2: SetItemBoost(1) asked for a boost: boostTimer starts at 120 */
    int boostTimer; /* frames left; each frame's movement is scaled by 1 + 0.0125 * boostTimer (2.5 at first) */
    Vec3c push,collision;
    Matrix44 world;
    CollisionObject *body;       /* 0x124: this kart's own collision shape (clEnemyThink::body); its other is the kart that hit */
    KartDriver *collidedKart;    /* 0x128: driver of the kart hit this frame */
    Vec3c unused12C; /* cleared by the constructor, never read */
    unsigned char wallHit;       /* 0x138 */
    float scale,lateralPosition,lateralWander;
    int wanderTimer,avoidanceMode,avoidanceTimer;
    float startDashSpeed;
    int startDashFrames;
    float avoidanceOffset;
    int selectedPath,previousSelectedPath;
    float fallingVelocity;
    unsigned char airborne;
    Vec targetPosition,velocity;
    unsigned char warped; /* set for the frame of a warp; never read */
    int currentPath,previousPath;
    float pathBlend;

    void StartJump();
    void SetDriving(unsigned char value);
    void SetSteering(unsigned char value);
    void AccelInterpolate(float minSpeed, float maxSpeed);
    void SetSpeedImmediate(float minSpeed, float maxSpeed);
    void SetYawBias(float v);
    void SetTurnStep(float v);
    void SetJumpAllowed(unsigned char v);
    void SetPosition(float *pos);
    void AddYaw(float v);
    void SetYaw(float v);
    void SetMatrixYaw(float v);
    void SetBody(CollisionObject *obj);
    void SetAvoidance(unsigned char v);
    void SetItemBoost(unsigned char flag);
    void SetScale(float v);
    void AddPush(const float *v);
    void SetWarped(unsigned char v);
    int IsColliding();
    CollisionObject *GetBody();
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
    void UpdateMovement();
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
    clEnemyRunType1(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int flag);
    virtual ~clEnemyRunType1() {}
    virtual float CalcSteering(float input);
};

class clEnemyRunType2 : public clEnemyRunInterface {
public:
    clEnemyRunType2(KartDriver *owner, KartVisual *visual, int kart, int pathIndex, int flag);
    virtual ~clEnemyRunType2();
    virtual float CalcSteering(float input);
};

struct clEnemyRunInterface;
int EnemyRun_GetWaypointIndex(const struct clEnemyRunInterface *self);

#endif /* GAME_CLENEMYRUNINTERFACE_H */
