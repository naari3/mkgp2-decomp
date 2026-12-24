/*
 * KartMovement struct (game/KartMovement.c family).
 *
 * Total size 0x324 (804 B). Every member is listed (the copy constructor
 * clCGameDN uses is the compiler-generated one and copies them one by one);
 * names come from the functions that read or write them, unkXXX where
 * nothing says more yet.
 *
 * Field offsets verified against KartMovement_SetPosition @ 0x8019A4A0
 * store sequence (stfs 0x40, 0x44, 0x48 -> posXYZ;
 * stfs 0x4C, 0x50, 0x54 -> prevPos; stfs 0x88, 0x8C, 0x90 ->
 * orientation row 3, the translation). Plate comment from Ghidra (see decompile output)
 * names the same offsets.
 *
 * +0x40  Vec3  posXYZ           (current position)
 * +0x4C  Vec3  prevPos          (previous position; used for
 *                                interpolation glitch suppression)
 * +0x88  orientation[3]       (orientation matrix translation)
 */

#ifndef GAME_KARTMOVEMENT_H
#define GAME_KARTMOVEMENT_H

#include "game/types/Vec3.h"

/* The movement parameter block config points at (one per kart class).
 * PhysicsStep divides the kart's speed by 0x88 and the drive speed by 0x8C
 * to get the wheel spin angles, so they are the wheel radii;
 * KartMovement_GetWheelDrop subtracts them from the wheel heights. */
typedef struct KartMoveParams {
    /* +0x000 */ unsigned char _pad00[0x88];
    /* +0x088 */ float frontWheelRadius;
    /* +0x08C */ float rearWheelRadius;
} KartMoveParams;

#ifdef __cplusplus
struct KartAudioChannel;
#include "game/types/Vec3c.h"
#endif
typedef struct KartMovement {
    /* +0x000 */ void *owner;
    /* +0x004 */ KartMoveParams *config;
    /* +0x008 */ int speedClass;
    /* +0x00C */ float progress;     /* KartMovement_SetTravelProgress */
    /* +0x010 */ float driveSpeed;
    /* +0x014 */ float throttle;
    /* +0x018 */ float brake;        /* SpeedCurve_UpdateSpeedCap */
    /* +0x01C */ float accelScale;   /* SpeedCurve_UpdateSpeedCap */
    /* +0x020 */ unsigned char capped;
    /* +0x021 */ unsigned char reverse;
    /* +0x022 */ unsigned char clamp;
    /* +0x024 */ struct SpeedTable *speedTable; /* indexed by speedClass */
    /* +0x028 */ int numSpeedCurves;
    /* +0x02C */ float wallDamping;
    /* +0x030 */ unsigned char reverseSteer; /* SetReverse writes it with reverse */
    /* +0x034 */ float unk34;
    /* +0x038 */ float gripLimit;    /* config->gripLimit: the force limit before the kart slides */
    /* +0x03C */ float responseScale;
    /* +0x040 */ Vec3 posXYZ;
    /* +0x04C */ Vec3 prevPos;
    /* +0x058 */ float orientation[4][4]; /* row 3 is the translation */
    /* +0x098 */ float previous[4][4];
    /* +0x0D8 */ float matrixD8[4][4];
    /* +0x118 */ float matrix118[4][4];
    /* +0x158 */ Vec3 heading;
    /* +0x164 */ Vec3 velocityDelta;
    /* +0x170 */ Vec3 desiredVelocity;
    /* +0x17C */ Vec3 velocity;      /* KartSpeedState.velocity (speed_private.h) */
    /* +0x188 */ Vec3 previousVelocity;
    /* +0x194 */ Vec3 fallVelocity;
    /* +0x1A0 */ Vec3 groundNormal;
    /* +0x1AC */ Vec3 movementOffset;
    /* +0x1B8 */ float movementOffsetScale;
    /* +0x1BC */ float movementOffsetDecay;
    /* +0x1C0 */ float unk1C0;
    /* +0x1C4 */ float steerTurn;    /* the quantized steering input PhysicsStep stores */
    /* +0x1C8 */ float yaw;
    /* +0x1CC */ float yawDelta;
    /* +0x1D0 */ float prevYaw;
    /* +0x1D4 */ float unk1D4;
    /* +0x1D8 */ float response;
    /* +0x1DC */ float damping;
    /* +0x1E0 */ float currentSpeed;
    /* +0x1E4 */ float wheelSpin;      /* speed / config->frontWheelRadius (PhysicsStep) */
    /* +0x1E8 */ float driveWheelSpin; /* drive speed / config->rearWheelRadius */
    /* +0x1EC */ Vec3 unk1EC;
    /* +0x1F8 */ Vec3 impulse;       /* KartForceState.impulse (speed_private.h) */
    /* +0x204 */ float matrix204[4][4];
    /* +0x244 */ unsigned char hit;  /* set on a collision (KartMovement.cpp), read and cleared by the hit check */
    /* +0x245 */ unsigned char frontHit;
    /* +0x246 */ unsigned char rearHit;
    /* +0x248 */ int hitTimer;
    /* +0x24C */ float unk24C;
    /* +0x250 */ float unk250;
    /* +0x254 */ unsigned char wheelFlags[4]; /* KartMovement_UpdateGroundContact: 0 when a wheel is past its suspension limit */
#ifdef __cplusplus
    /* +0x258 */ Vec3c elems[4]; /* the only members with a destructor; they make the copy constructor memberwise */
#else
    /* +0x258 */ unsigned char elems[4][0xC];
#endif
    /* +0x288 */ float wheelValues[4]; /* wheel heights */
    /* +0x298 */ Vec3 supportPoint;
    /* +0x2A4 */ Vec3 liftVelocity;
    /* +0x2B0 */ Vec3 supportNormal;
    /* +0x2BC */ unsigned char jumping;
    /* +0x2BD */ unsigned char airborne;
    /* +0x2BE */ unsigned char landed;
    /* +0x2C0 */ int unk2C0;
    /* +0x2C4 */ int terrainL;       /* terrain kind under the kart (KartMovement_UpdateGroundContact) */
    /* +0x2C8 */ int terrainR;
    /* +0x2CC */ float unk2CC;
    /* +0x2D0 */ unsigned char unk2D0;
    /* +0x2D4 */ float maxFallSpeed; /* caps fallVelocity; 35 at rest, 80 for a jump (clCGameDN, car.cpp) */
    /* +0x2D8 */ float speedScale;   /* SetSpeedScale__11clCarObjectFf */
    /* +0x2DC */ unsigned char yawThresholdExceeded;
    /* +0x2E0 */ float coinBonus;
    /* +0x2E4 */ float boostSpeed;   /* added to the target speed (PhysicsStep) */
    /* +0x2E8 */ float boostAccel;   /* added to the acceleration factor */
    /* +0x2EC */ float boostGrip;    /* added to the grip limit */
    /* +0x2F0 */ float mueScale;     /* mean terrain slip factor */
    /* +0x2F4 */ float spdScale;     /* mean terrain traction factor */
    /* +0x2F8 */ float gripScale;
    /* +0x2FC */ unsigned char jumpBoost; /* car.cpp sets it when landed goes to 1 with the boost armed and clears it on a hit; PhysicsStep then adds config->boostExtraSpeed */
    /* +0x2FD */ unsigned char unk2FD;
    /* +0x2FE */ unsigned char atTargetSpeed;
    /* +0x300 */ float scale;
    /* +0x304 */ Vec3 wallPoint;  /* where Terrain_RaycastWall hit (CollisionUpdate); car.cpp reads it for the hit sound */
    /* +0x310 */ Vec3 positionOffset;
    /* +0x31C */ unsigned char unk31C;
    /* +0x320 */ struct KartAudioChannel *audioChannel;
#ifdef __cplusplus
    /* No copy constructor of its own: clCGameDN's jump-distance mode copies
     * the kart with the compiler-generated one (__ct__12KartMovementFRC12KartMovement, emitted in clCGameDN.cpp). */
    /* KartMovement_Init (car.cpp creates one per kart). */
    KartMovement(int, void *, struct KartAudioChannel *, float, float, float);
    ~KartMovement();
#endif
#ifdef __cplusplus
    void SetReverse(unsigned char v);
    float CalcMaxSpeed(int);  /* the callers pass 1 */
    float CalcCurrentSpeed(int) const;
    float CalcSpeedWithCoinBonus(unsigned char bonus) const;
    void SetPosition(Vec3 *pos, unsigned char flag);
    float GetWheelDrop(int i);
    void SetTravelProgress(float p);
    unsigned char TryJump(float f);
    void SyncPrevMatrices();
    void SetMatrix(float *m);
    void SetRotation(float *m);
    void OrientFromCorners();
#endif
} KartMovement;

typedef char KartMovementSizeCheck[(sizeof(KartMovement) == 0x324) ? 1 : -1];

#endif /* GAME_KARTMOVEMENT_H */
