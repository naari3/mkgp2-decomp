#ifndef GAME_TYPES_CLCAROBJECT_H
#define GAME_TYPES_CLCAROBJECT_H

/* A race kart (car.cpp). The scenes create it with `new clCarObject`
 * and hold it as clCarObject * (g_carObjects, GetPlayerCarObject).
 * The challenge scenes do the same. */
#include "game/types/KartSpeedClass.h"
#include "game/types/clItemBoxResponder.h"
#include "game/types/clHitReaction.h"
#include "game/types/Vec3c.h"
extern "C++" {
#include <memory>
}

struct KartAudioChannel;
struct KartMovement;
struct KartDriver;
struct InputCmd;
struct KartVisual;
struct clPlayCamera;
struct KartBoost;
struct ItemStateBlock;
struct clEffectSteering;
struct clEffectSpeed;
struct ItemEffectTable;
struct ItemSecondaryLane;
struct clWarpAutoRun;
struct CollisionObject;
struct ItemObject;

struct ItemEffectBus;
class clCarObject : public clItemBoxResponder, clHitReaction {
public:
    int kartSlot;                         /* 0x10 */
    int character;                    /* 0x14 */
    int ccClass;                          /* 0x18 */
    int kartType;                          /* 0x1c: enum KartType */
    unsigned char isPlayer;           /* 0x20 */
    unsigned char keepWheelState;               /* 0x21 */
    std::auto_ptr<KartAudioChannel> audio;               /* 0x24 */
    std::auto_ptr<KartMovement> movement;            /* 0x28 */
    std::auto_ptr<KartDriver> driver;              /* 0x2c */
    std::auto_ptr<InputCmd> input;               /* 0x30 */
    std::auto_ptr<KartVisual> visual;             /* 0x34 */
    std::auto_ptr<clPlayCamera> camera;              /* 0x38 */
    std::auto_ptr<KartBoost> boost;               /* 0x3c */
    std::auto_ptr<ItemStateBlock> stateBlock;             /* 0x40 */
    std::auto_ptr<clEffectSteering> steering;            /* 0x44 */
    std::auto_ptr<clEffectSpeed> speed;            /* 0x48: ef_speed.cpp */
    std::auto_ptr<ItemEffectTable> effectTable;            /* 0x4c */
    std::auto_ptr<ItemSecondaryLane> secondary;            /* 0x50 */
    std::auto_ptr<clWarpAutoRun> autoRun;             /* 0x54 */
    CollisionObject *probe58;                  /* 0x58: made and deleted with the kart; nothing else uses it */
    CollisionObject *probe5c;                  /* 0x5c: the same */
    float worldMatrix[3][4];                 /* 0x60 */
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
    int catchUpFrames;                         /* 0xe0: VS catch-up (KartMovement_UpdateBoostVisualBlend): 120 while behind the leading human, then counts down */
    float rumbleSign, shownSteering;                     /* 0xe4 */
    int unkEC, prevRank;                       /* 0xec (unkEC: 0 in the constructor; nothing reads it) */
    unsigned char inWarpZone;                  /* 0xf4 */
    int rumbleCooldown;                            /* 0xf8 */
    unsigned char goalReached, losesCoins, coinBonusEnabled, firstPersonView;   /* 0xfc */
    int unk100;                           /* 0x100: 0 in the constructor; nothing reads it */
    struct ItemSelect *itemSelect;            /* 0x104: the kart's ItemSelect */
    bool autoDrive;
    unsigned char goalVoicePlayed;     /* 0x108 */
    float engineVolume, postFxU, postFxV;             /* 0x10c */
    unsigned char autoRunMode(int pathId) const;  /* car.cpp */
    float GetCurrentSpeed() const;
    float *GetTransformMatrix();
    KartMovement *GetMovement();
    KartVisual *GetVisual();
    KartDriver *GetDriver();
    unsigned char IsInWarpZone();
    unsigned char IsAirborne();
    unsigned char IsJumping();
    void ResetWheel();
    void SetWheelPosition(float offset);
    void SetWheelVibration(float value);
    void SetWheelDamper(float value);
    void SetWheelForce(float value);
    int GetBoostLevel() const;
    float GetSpeedRatio();
    void SetGripScale(float v);
    void SetSpeedScale(float v);
    void SetVelocity(Vec *v);
    void SetSquashY(float y);
    unsigned char TryHop(unsigned char spin);
    void SetMaxFallSpeed(float v);
    void SetYaw(float v);
    void SetPosition(struct Vec *pos);
    void SetMatrix(float *mtx) const;
    void SetRotation(float *m) const;
    unsigned char UseItem(int item, float distance);
    void ApplyImpact(bool heavyResists, float x, float y, float z);
    void Tick();
    void PerFrameStep(unsigned int buttons);
    void HoldForDamage();
    void StepHitCooldowns(ItemEffectBus *bus);
    void PlayTireSound();
    void StepAirTime();
    void PlaceDriver();
    void MainUpdate(unsigned int buttons);
    void FrameUpdate(unsigned int buttons);
    void SetReverse(int v);
    void PlayGoalVoice(int rank);
    void PlayOvertakeVoice();
    void PlayBestLapVoice();
    void PlayItemDecidedVoice();
    int CancelEffects();
    unsigned char ApplyBoost(int level, float seconds);  /* KartBoost::Apply: speed class `level` for `seconds`; 0 while damaged */
    void OnGoal();
    void UpdateCamera(struct clCamera *lineCam, struct clCamera *worldObj); /* worldObj: a second camera that gets the kart root matrix view; every caller passes 0 */
    void ApplyInputAI(unsigned char active, float steer, float shownSteer, float accel, float brake);
    void ApplyInput(float steer, float accel, float brake, unsigned char active);
    void LoseHitCoin();
    void Render(int);
    void UpdateCoinBonus();
    void ProcessWarp();
    void ShakeWheel();
    void StartDrift();
    void EndDrift();
    int HandleObstacleHit(ItemObject *evt);
    void GetVelocity(Vec *out);
    clCarObject(int slot, int character, float x, float y, float z, int ccClass, int kartType, unsigned char isPlayer, int pathId, unsigned char camArg, unsigned char keepWheelState);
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

public:
    void ToggleFirstPersonView();
    void SetIsPlayer(unsigned char on);
    float GetMaxSpeedWithBonus();
    float GetEngineVolume();
    void StartItemHit(ItemEffectBus *bus);
    void ApplyWaitingItem(ItemEffectBus *bus, int result);
    float CalcMaxSpeedWithBonus();
};

#endif /* GAME_TYPES_CLCAROBJECT_H */
