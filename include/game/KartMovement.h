/*
 * KartMovement (kartmove/KartMovement.cpp): the movement and physics state of
 * one kart.
 *
 * Total size 0x324. Every member is listed, because the compiler-generated
 * copy constructor (clCGameDN) copies them one by one; names come from the
 * functions that read or write them, unkXXX where nothing says more yet.
 * Row 3 of the matrices is the translation.
 */

#ifndef GAME_KARTMOVEMENT_H
#define GAME_KARTMOVEMENT_H

#include "game/types/KartParamSet.h"
#include "game/types/Matrix44.h"
#include "game/kartmove/SpeedCurve.h"
#include "game/types/Vec3c.h"

struct KartAudioChannel;

/* A push added to the position each step until it has decayed (item hits);
 * scale is also the longest push (car.cpp). */
struct MovementOffset : Vec3c {
    float scale;
    float decay;
    MovementOffset(float maxPush, float decayRate) : scale(maxPush), decay(decayRate) {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct Vec;
struct KartMovement {
    /* +0x000 */ int kartSlot;
    /* +0x004 */ const KartParamSet *config;
    /* +0x008 */ SpeedCurve speedCurve;
    /* +0x02C */ float wallDamping;  /* velocity factor on a front wall hit; 1 while the VS catch-up (car_CatchUp.inc) is on */
    /* +0x030 */ unsigned char reverseSteer; /* SetReverse writes it with reverse */
    /* +0x034 */ float unused34;   /* never used */
    /* +0x038 */ float gripLimit;    /* config->gripLimit: the force limit before the kart slides */
    /* +0x03C */ float responseScale;
    /* +0x040 */ Vec3c posXYZ;
    /* +0x04C */ Vec3c prevPos;
    /* +0x058 */ Matrix44 orientation; /* row 3 is the translation */
    /* +0x098 */ Matrix44 previous;
    /* +0x0D8 */ Matrix44 cameraOrientation; /* orientation as of the last ground update (and turns); only the play camera reads it */
    /* +0x118 */ Matrix44 unused118; /* never used */
    /* +0x158 */ Vec3c heading;
    /* +0x164 */ Vec3c velocityDelta;
    /* +0x170 */ Vec3c desiredVelocity;
    /* +0x17C */ Vec3c velocity;
    /* +0x188 */ Vec3c previousVelocity;
    /* +0x194 */ Vec3c fallVelocity;
    /* +0x1A0 */ Vec3c groundNormal;
    /* +0x1AC */ MovementOffset movementOffset;
    /* +0x1C0 */ float unused1C0;  /* cleared in Init, never read */
    /* +0x1C4 */ float steerTurn;    /* the quantized steering input PhysicsStep stores */
    /* +0x1C8 */ float yaw;
    /* +0x1CC */ float yawDelta;
    /* +0x1D0 */ float prevYaw;
    /* +0x1D4 */ float unused1D4;  /* never used */
    /* +0x1D8 */ float response;  /* grip: the share of the steering's velocity change taken each frame;
                                    1 while the tyres hold, down to MinimumResponse() in a slide
                                    (a drift runs at 0.02 to 0.08; car.cpp ends it at 0.2) */
    /* +0x1DC */ float damping;
    /* +0x1E0 */ float currentSpeed;
    /* +0x1E4 */ float wheelSpin;      /* speed / config->wheelRadius (PhysicsStep) */
    /* +0x1E8 */ float driveWheelSpin; /* drive speed / config->driveWheelRadius */
    /* +0x1EC */ Vec3c unused1EC;  /* cleared in Init, never read */
    /* +0x1F8 */ Vec3c impulse;
    /* +0x204 */ Matrix44 unused204; /* set to identity in Init, never read */
    /* +0x244 */ unsigned char hit;  /* set on a collision (KartMovement.cpp), read and cleared by the hit check */
    /* +0x245 */ unsigned char frontHit;  /* a front corner hit a wall (CollisionUpdate); nothing reads it */
    /* +0x246 */ unsigned char rearHit;  /* a rear corner hit a wall; nothing reads it */
    /* +0x248 */ int hitTimer;  /* 15 frames after a front wall hit; the velocity is damped only when it is 0 */
    /* +0x24C */ float unused24C;  /* set to 1 in Init, never read */
    /* +0x250 */ float unused250;  /* cleared in Init, never read */
    /* +0x254 */ unsigned char wheelGrounded[4]; /* KartMovement::UpdateGroundContact: 0 when a wheel is past its suspension limit (off the ground) */
    /* +0x258 */ Vec3c elems[4]; /* ground contact points of the corners */
    /* +0x288 */ float wheelCompression[4]; /* suspension compression per wheel, up to g_suspParams[].limit */
    /* +0x298 */ Vec3c supportPoint;
    /* +0x2A4 */ Vec3c liftVelocity;
    /* +0x2B0 */ Vec3c supportNormal;
    /* +0x2BC */ unsigned char jumping;
    /* +0x2BD */ unsigned char airborne;
    /* +0x2BE */ unsigned char landed;
    /* +0x2C0 */ int unused2C0;    /* set to 1 in Init, never read */
    /* +0x2C4 */ unsigned int terrainL;     /* TerrainFlag word under the kart's centre (UpdateGroundContact) */
    /* +0x2C8 */ unsigned int terrainR;     /* the same probe: always equal to terrainL */
    /* +0x2CC */ float unused2CC;  /* never used */
    /* +0x2D0 */ unsigned char unused2D0; /* Init leaves it; clCarObject::EndDrift clears it; nothing reads it */
    /* +0x2D4 */ float maxFallSpeed; /* caps fallVelocity; 35 at rest, 80 for a jump (clCGameDN, car.cpp) */
    /* +0x2D8 */ float speedScale;   /* SetSpeedScale__11clCarObjectFf */
    /* +0x2DC */ unsigned char yawThresholdExceeded;
    /* +0x2E0 */ float coinBonus;
    /* +0x2E4 */ float boostSpeed;   /* added to the target speed (PhysicsStep) */
    /* +0x2E8 */ float boostAccel;   /* added to the acceleration factor */
    /* +0x2EC */ float boostGrip;    /* added to the grip limit */
    /* +0x2F0 */ float mueScale;     /* terrain slip factor: scales the lowest response (Terrain_GetSlipFactor) */
    /* +0x2F4 */ float spdScale;     /* terrain slowdown factor: scales the velocity change (Terrain_GetTractionFactor) */
    /* +0x2F8 */ float gripScale;
    /* +0x2FC */ unsigned char drifting; /* set for a drift (clCarObject::StartDrift to EndDrift): PhysicsStep adds
                                           config->driftExtraSpeed to the target speed, scales the brake by 0.9 x drag
                                           and, past yawThreshold, turns by yawDriftBasis and yawDriftGain */
    /* +0x2FD */ unsigned char spareBoost; /* never set: PhysicsStep tests it beside drifting */
    /* +0x2FE */ unsigned char atTargetSpeed;  /* nothing reads it */
    /* +0x300 */ float scale;  /* scales the collision box; 1.5 under ITEM_KYODAIKA_KINOKO (car_ItemEffectTable.inc), never reset */
    /* +0x304 */ Vec3c wallPoint;  /* where Terrain_RaycastWall hit (CollisionUpdate); car.cpp reads it for the hit sound */
    /* +0x310 */ Vec3c positionOffset;  /* a push car.cpp sets; added to the position each step until the ground update clears it */
    /* +0x31C */ unsigned char unused31C; /* never used */
    /* +0x320 */ KartAudioChannel *audioChannel;
    /* No copy constructor of its own: clCGameDN's jump-distance mode copies
     * the kart with the compiler-generated one (__ct__12KartMovementFRC12KartMovement, emitted in clCGameDN.cpp). */
    /* The constructor (car.cpp creates one per kart). */
    KartMovement(int slot, const KartParamSet *params, KartAudioChannel *audio, float x, float z, float angle);
    ~KartMovement();
    void SetReverse(int v);
    void DrawDebugOverlay();
    float CalcMaxSpeed(int);  /* the callers pass 1 */
    float CalcCurrentSpeed(int) const;
    float CalcSpeedWithCoinBonus(unsigned char bonus) const;
    unsigned int GetTerrainL() const { return terrainL; }  /* TerrainFlag words */
    unsigned int GetTerrainR() const { return terrainR; }
    void SetPosition(Vec *pos, unsigned char flag);
    float GetWheelDrop(int i);
    void SetTravelProgress(float p);
    void LeaveGround();
    unsigned char TryJump(float strength);
    void SyncPrevMatrices();
    void ClearVelocity()
    {
        velocity.Set(0.0f, 0.0f, 0.0f);
        fallVelocity.Set(0.0f, 0.0f, 0.0f);
        movementOffset.Set(0.0f, 0.0f, 0.0f);
    }
    void SetMatrix(float *m);
    void SetRotation(float *m);
    void OrientFromCorners();
    void RotateByYaw(float angle);
    void UpdateYaw();
    void PitchUpAndLift(float, float, float); /* the arguments are not used */
    void AddHorizontalImpulse(const Vec *input);
    void CollisionUpdate();
    void UpdateSuspension();
    void UpdateGroundContact();
    void ApplyYaw();
    void PhysicsStep(float steering, float throttle, float brake, unsigned char active);
    void SetLevel(int level, float minTimer);
    void AddImpactClamped(const Vec3c &v);
    void SetWarpVelocity(const Vec3c &v);
    float MinimumResponse();
    void ApplyDisplacement(Vec3c &displacement, float scale);
};

typedef char KartMovementSizeCheck[(sizeof(KartMovement) == 0x324) ? 1 : -1];

#endif /* GAME_KARTMOVEMENT_H */
