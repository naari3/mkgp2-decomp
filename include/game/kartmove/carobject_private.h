#ifndef GAME_KARTMOVE_CAROBJECT_PRIVATE_H
#define GAME_KARTMOVE_CAROBJECT_PRIVATE_H

#include "game/KartMovement.h"
#include "game/types/KartParamSet.h"

/* A Vec3 with an out-of-line constructor and destructor. Deriving from Vec3
 * (rather than declaring x, y, z itself) keeps a copy of the kart a word copy
 * (docs/thread_tips.md, KartMovement's implicit copy). */
struct CarTrivial : Vec3 {
    CarTrivial();
    ~CarTrivial();
};

#include "game/types/Matrix44.h"

struct InitVec : Vec3 {
    InitVec() {}
    InitVec(float a, float b, float c) { x = a; y = b; z = c; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    ~InitVec() {}
};

/* The ground query local occupies one float; its empty cleanup is shared
 * with the vector destructor in the target EH table. */
struct GroundHeight {
    float value;
    GroundHeight() {}
    ~GroundHeight() {}
};

/* Where the member names come from:
 *   progress      KartMovement_SetTravelProgress writes it (KartMovement.progress)
 *   reverseSteer  KartMovement_SetReverse writes it together with `reverse`;
 *                 PhysicsStep flips the turn sign with it
 *   steerTurn     the quantized steering input PhysicsStep stores each step
 *   speedScale    KartMovement_SetSpeedScale writes it
 *   boostSpeed, boostAccel, boostGrip
 *                 added to the target speed, the acceleration factor and the
 *                 grip limit in PhysicsStep
 *   gripLimit     config->gripLimit, the force limit before the kart slides
 *   velocity, impulse
 *                 KartSpeedState.velocity and KartForceState.impulse
 *                 (speed_private.h) */
struct MovementInit {
    void *owner;
    const KartParamSet *config;
    int speedClass;
    float progress, driveSpeed, throttle, brake, accelScale; /* brake, accelScale: SpeedCurve_UpdateSpeedCap */
    unsigned char capped, reverse;
    bool clamp;
    unsigned char field23;
    int speedTable, numSpeedCurves;
    float wallDamping;
    unsigned char reverseSteer, pad31[7];
    float gripLimit, responseScale;
    InitVec pos, prev;
    Matrix44 orientation, previous, matrixD8, matrix118;
    InitVec heading, velocityDelta, desiredVelocity, velocity, previousVelocity, fallVelocity, groundNormal;
    CarTrivial movementOffset;
    float movementOffsetScale, movementOffsetDecay, field1c0, steerTurn, yaw;
    float yawDelta, prevYaw, pad1d4;
    float response, damping, currentSpeed, wheelSpin, driveWheelSpin;  /* wheel angles: speed / param 0x88, drive speed / param 0x8C (PhysicsStep) */
    InitVec v1ec, impulse;
    Matrix44 matrix204;
    unsigned char hit, frontHit, rearHit, pad247;
    int hitTimer;
    float field24c, field250;
    unsigned char flags[4];
    CarElem elems[4];
    float wheelValues[4];
    InitVec supportPoint, liftVelocity, supportNormal;
    unsigned char jumping, airborne, landed, pad2bf;
    int field2c0, flagsL, flagsR, pad2cc, pad2d0;
    float maxFallSpeed, speedScale;
    unsigned char yawThresholdExceeded, pad2dd[3];
    float coinBonus, boostSpeed, boostAccel, boostGrip, mueScale, spdScale, gripScale;
    unsigned char field2fc, field2fd, atTargetSpeed, pad2ff;
    float scale;
    InitVec v304, positionOffset;
    int pad31c;
    void *audioChannel;
    MovementInit(void *, unsigned char *, void *, float, float, float);
};

typedef char MovementInitSizeCheck[(sizeof(MovementInit) == 0x324) ? 1 : -1];

#endif
