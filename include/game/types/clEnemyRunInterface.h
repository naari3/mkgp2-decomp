#ifndef GAME_TYPES_CLENEMYRUNINTERFACE_H
#define GAME_TYPES_CLENEMYRUNINTERFACE_H

/* The driving part of a computer kart (clEnemyRunInterface.cpp): position,
 * speed and steering along the path its PathFollower picks. clEnemyThink
 * owns one, of either steering variant. C++ only. */
#include "game/types/PhysicsVec.h"
#include "game/types/EnemyRunMatrix.h"
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
#include "game/types/PathFollower.h"
#include "game/types/Vec3.h"

struct KartDriver;
struct TornadoEffect;

class clEnemyRunInterface {
public:
    clEnemyRunInterface(KartDriver *owner, TornadoEffect *tornado, int kart, int pathIndex, int character);
    virtual ~clEnemyRunInterface();
    virtual float CalcSteering(float input);

    std::auto_ptr<PathFollower> path;
    KartDriver *owner;
    TornadoEffect *tornado;
    int kartId,pathId,characterId;
    Vec3 corners[4];             /* 0x1C: ground probe points (KartPhysics_AlignToGround) */
    PhysicsCollisionVec position,previous;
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
    PhysicsCollisionVec vectorA8,vectorB4;
    int collisionTimer,itemHitMode,transitTimer;
    PhysicsCollisionVec push,collision;
    EnemyRunMatrix world;
    void *collidedObject;        /* 0x124: set by clEnemyRunInterface::SetCollidedObject */
    void *collidedKart;          /* 0x128: render object of the kart hit this frame */
    PhysicsCollisionVec vector12C;
    unsigned char wallHit;       /* 0x138 */
    char reserved139[3];
    float scale,lateralPosition,lateralWander;
    int wanderTimer,avoidanceMode,avoidanceTimer;
    float runChanceRate;
    int runChanceFrames;
    float avoidanceOffset;
    int selectedPath,previousSelectedPath;
    float fallingVelocity;
    unsigned char airborne;
    char reserved16D[3];
    PhysicsPlainVec targetPosition,velocity;
    unsigned char warped;
    char reserved189[3];
    int currentPath,previousPath;
    float pathBlend;

    void StartSpin();
    void SetAccel(unsigned char value);
    void SetBrake(unsigned char value);
    void AccelInterpolate(float a, float b);
    void SetSpeedImmediate(float a, float b);
    void SetYawBias(float v);
    void SetTurnStep(float v);
    void SetGrounded(unsigned char v);
    void SetPosition(float *pos);
    void AddYaw(float v);
    void SetYaw(float v);
    void SetMatrixYaw(float v);
    void SetCollidedObject(void *obj);
    void SetAvoidance(unsigned char v);
    void SetItemHitMode(unsigned char flag);
    void SetScale(float v);
    void AddPush(const float *v);
    void SetWarped(unsigned char v);
    int IsColliding();
    int GetCollidedObject();
    int GetCollisionKartIdx();
    float GetHeading();
    float GetYaw();
    float GetYawF();
    float GetMatrixYaw();
    float GetAngularVelocity();
    float GetSpeed();
    int GetPath();
    int GetWaypointIndex() const;
    void PickRunChance();
};

class clEnemyRunType1 : public clEnemyRunInterface {
public:
    clEnemyRunType1(KartDriver *owner, TornadoEffect *tornado, int kart, int pathIndex, int character);
    virtual ~clEnemyRunType1() {}
    virtual float CalcSteering(float input);
};

class clEnemyRunType2 : public clEnemyRunInterface {
public:
    clEnemyRunType2(KartDriver *owner, TornadoEffect *tornado, int kart, int pathIndex, int character);
    virtual ~clEnemyRunType2();
    virtual float CalcSteering(float input);
};

#endif /* GAME_TYPES_CLENEMYRUNINTERFACE_H */
