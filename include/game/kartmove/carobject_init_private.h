#ifndef GAME_KARTMOVE_CAROBJECT_INIT_PRIVATE_H
#define GAME_KARTMOVE_CAROBJECT_INIT_PRIVATE_H

#include "game/kartmove/carobject_private.h"

struct MovementSettings {
    int speedClass;
    float progress, driveSpeed, throttle, brake, accelScale; /* brake, accelScale: SpeedCurve_UpdateSpeedCap */
    unsigned char capped, reverse;
    bool clamp;
    unsigned char pad_23;
    int speedTable, numSpeedCurves;
    MovementSettings(int, int, bool);
};

struct MovementState {
    CarTrivial vector;
    float scale, decay;
    MovementState(float, float);
    ~MovementState();
};

/* These members use the shared out-of-line vector cleanup during unwinding. */
struct MovementVector : Vec3 {
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    ~MovementVector();
};

struct CarMovementInit {
    void *owner;
    const KartParamSet *config;
    MovementSettings settings;
    float wallDamping;
    unsigned char reverseSteer, pad31[7];
    float gripLimit, responseScale;
    MovementVector pos, prev;
    Matrix44 orientation, previous, matrixD8, matrix118;
    MovementVector heading, velocityDelta, desiredVelocity, velocity, previousVelocity, fallVelocity, groundNormal;
    MovementState state;
    float field1c0, steerTurn, yaw;
    float yawDelta, prevYaw, pad1d4;
    float response, damping, currentSpeed, wheelSpin, driveWheelSpin;  /* wheel angles: speed / param 0x88, drive speed / param 0x8C (PhysicsStep) */
    MovementVector v1ec, impulse;
    Matrix44 matrix204;
    unsigned char hit, frontHit, rearHit, pad247;
    int hitTimer;
    float field24c, field250;
    unsigned char flags[4];
    CarElem elems[4];
    float wheelValues[4];
    MovementVector supportPoint, liftVelocity, supportNormal;
    unsigned char jumping, airborne, landed, pad2bf;
    int field2c0, flagsL, flagsR, pad2cc, pad2d0;
    float maxFallSpeed, speedScale;
    unsigned char yawThresholdExceeded, pad2dd[3];
    float coinBonus, boostSpeed, boostAccel, boostGrip, mueScale, spdScale, gripScale;
    unsigned char field2fc, field2fd, atTargetSpeed, pad2ff;
    float scale;
    MovementVector v304, positionOffset;
    int pad31c;
    void *audioChannel;
    CarMovementInit(void *, unsigned char *, void *, float, float, float);
};

typedef char CarMovementInitSizeCheck[(sizeof(CarMovementInit) == 0x324) ? 1 : -1];


#endif
