#ifndef GAME_TYPES_CLCAROBJECT_H
#define GAME_TYPES_CLCAROBJECT_H

/* A race kart (car.cpp). The scenes create it with `new clCarObject`
 * (the constructor keeps its name CarObject_Init through the scenes' rename
 * keys) and hold it as clCarObject * (g_carObjects, GetPlayerCarObject).
 * The DK, DN and MR challenge scenes do the same; clCGamePC and
 * clCGameWC build it through BLPlayerCar / RCPlayerCar helpers derived
 * from the view below (their targets read g_characterId before
 * GetDisplayBufferIndex, as a helper's parameter does) and keep it as
 * clCarObject * after one cast.
 *
 * types/CarObject.h is the same object with the same member names and
 * offsets, for C code and for those two construction helpers: C cannot
 * see a class with bases and owning pointers, and a helper derived from
 * this polymorphic class would emit a vtable in its own unit. Keep the two
 * in step. */
#include "game/types/clItemBoxResponder.h"
#include "game/types/clHitReaction.h"
#include "game/types/Vec3c.h"
#include "game/AIOwn.h"

struct KartAudioChannel;
struct KartMovement;
struct KartDriver;
struct InputCmd;
struct TornadoEffect;
struct clPlayCamera;
struct KartEffectFadeTransit;
struct ItemStateBlock;
struct EffectSteering;
struct SpeedInitOwner;
struct ItemEffectTable;
struct ItemSecondaryLane;
struct clWarpAutoRun;
struct CollisionObject;
struct ItemObject;
struct ObstacleHitEvent;

class clCarObject : public clItemBoxResponder, clHitReaction {
public:
    int kartSlot;                         /* 0x10 */
    int character;                    /* 0x14 */
    int ccClass;                          /* 0x18 */
    int kartType;                          /* 0x1c */
    unsigned char isPlayer;           /* 0x20 */
    unsigned char keepWheelState;               /* 0x21 */
    AIOwn<KartAudioChannel> audio;               /* 0x24 */
    AIOwn<KartMovement> movement;            /* 0x28 */
    AIOwn<KartDriver> driver;              /* 0x2c */
    AIOwn<InputCmd> input;               /* 0x30 */
    AIOwn<TornadoEffect> tornado;             /* 0x34 */
    AIOwn<clPlayCamera> camera;              /* 0x38 */
    AIOwn<KartEffectFadeTransit> fade;                /* 0x3c */
    AIOwn<ItemStateBlock> stateBlock;             /* 0x40 */
    AIOwn<EffectSteering> steering;            /* 0x44 */
    AIOwn<SpeedInitOwner> speed;            /* 0x48: ef_speed.cpp */
    AIOwn<ItemEffectTable> effectTable;            /* 0x4c */
    AIOwn<ItemSecondaryLane> secondary;            /* 0x50 */
    AIOwn<clWarpAutoRun> autoRun;             /* 0x54 */
    CollisionObject *probe58;                  /* 0x58 */
    CollisionObject *probe5c;                  /* 0x5c */
    float worldMatrix[12];                   /* 0x60 */
    Vec3c position;                     /* 0x90 */
    float steerInput, accelInput, brakeInput;                /* 0x9c */
    unsigned char raceStarted;                  /* 0xa8 */
    float progressSnap;                          /* 0xac */
    unsigned char hopping, drifting;             /* 0xb0 */
    float driftTime, airTime, airTimeLimit;                /* 0xb4 */
    int wallHitCooldown, kartHitCooldown, coinCount;          /* 0xc0 */
    float coinBonusSmoothed;                          /* 0xcc */
    int itemHitCooldown;                            /* 0xd0 */
    unsigned char physicsOn, rocketStart;             /* 0xd4 */
    int startFrames;                            /* 0xd8 */
    unsigned char boosting;                  /* 0xdc */
    int boostBlend;                            /* 0xe0 */
    float rumbleSign, shownSteering;                     /* 0xe4 */
    int unkEC, prevRank;                       /* 0xec (unkEC: 0 in the constructor; nothing reads it) */
    unsigned char inWarpZone;                  /* 0xf4 */
    int rumbleCooldown;                            /* 0xf8 */
    unsigned char fellOff, coinSePending, coinBonusEnabled, coinJumpEnabled;   /* 0xfc */
    int unk100;                           /* 0x100: 0 in the constructor; nothing reads it */
    struct ItemSelect *itemSelect;            /* 0x104: the kart's ItemSelect */
    bool autoDrive;
    unsigned char resultSePlayed;     /* 0x108 */
    float engineVolume, postFxU, postFxV;             /* 0x10c */
    unsigned char autoRunMode(int pathId) const;  /* car.cpp */
    float GetCurrentSpeed() const;
    float *GetTransformMatrix();
    KartMovement *GetMovement();
    TornadoEffect *GetTornado();
    KartDriver *GetDriver();
    unsigned char IsInWarpZone();
    unsigned char IsAirborne();
    unsigned char IsJumping();
    void ResetWheel();
    void SetWheelPosition(float speed);
    void SetWheelVibration(float value);
    void SetWheelDamper(float value);
    void SetWheelForce(float value);
    int GetBoostLevel() const;
    float GetSpeedRatio();
    void SetGripScale(float v);
    void SetSpeedScale(float v);
    void SetVelocity(Vec *v);
    void SetTireColorY(float y);
    unsigned char TryHop(unsigned char spin);
    void SetMaxFallSpeed(float v);
    void SetYaw(float v);
    void SetPosition(void *pos);
    void SetMatrix(float *mtx) const;
    void SetRotation(float *m) const;
    unsigned char UseItem(int item, float distance);
    void ApplyImpact(int mode, float x, float y, float z);
    void Tick();
    void PerFrameStep(unsigned int buttons);
    void MainUpdate(unsigned int buttons);
    void FrameUpdate(unsigned int buttons);
    void SetReverse(int v);
    void PlayCoinResultSE(int result);
    void PlayCoinSE();
    void PlayCoinMissSE();
    void PlaySE09();
    int CancelEffects();
    unsigned char ApplyBoost(int id, float amount);
    void OnFallOff();
    void UpdateCamera(struct clCamera *lineCam, struct clCamera *worldObj); /* worldObj: a second camera that gets the kart root matrix view; every caller passes 0 */
    void ApplyInputAI(unsigned char active, float steer, float shownSteer, float accel, float brake);
    void ApplyInput(float steer, float accel, float brake, unsigned char active);
    void Render(int);
    void UpdateCoinBonus();
    void ProcessWarp();
    void ShakeWheel();
    void StartDrift();
    void EndDrift();
    int HandleObstacleHit(ObstacleHitEvent *evt);
    void GetVelocity(Vec *out);
    clCarObject(int slot, int character, float x, float y, float z, int a18, int a1c, unsigned char isPlayer, int pathId, unsigned char camArg, unsigned char keepWheelState);
    /* ApplyIncomingItem is the key function (first declared, defined here
     * as a member, so the vtable, the RTTI and the `this -= 12` thunks are
     * generated in this unit). The declaration order also gives the order of
     * the overriders appended to the primary table. PlayHitSE is a member
     * too. */
    virtual unsigned char ApplyIncomingItem(ItemObject *item, int id);
    virtual void PlayHitSE(KartDriver *victim, int channel);
    virtual int Respond(float *x, float *y, float *z);
    virtual ~clCarObject();
    virtual unsigned char Collide(KartDriver *other);
    virtual int CancelItem();
    virtual unsigned char GrantItem(int count, unsigned char force);
};

#endif /* GAME_TYPES_CLCAROBJECT_H */
