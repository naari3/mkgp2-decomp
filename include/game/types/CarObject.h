#ifndef GAME_TYPES_CAROBJECT_H
#define GAME_TYPES_CAROBJECT_H

#include "game/types/Vec.h"

/* A race kart, as C code and the BLPlayerCar / RCPlayerCar helpers see
 * clCarObject (types/clCarObject.h): the same member names and offsets,
 * without the bases and owning pointers. clCarObject's constructor
 * (0x8004E618, car.cpp) builds it; the helpers' calls reach it through
 * their units' keys in tools/extab_user_renames.json. Names ending in an
 * offset are not understood yet. */
struct KartDriver;
struct KartMovement;
struct TornadoEffect;
struct KartAudioChannel;
struct InputCmd;
struct clPlayCamera;
struct KartEffectFadeTransit;
struct EffectSteering;
struct SpeedInitOwner;
struct clWarpAutoRun;
struct CollisionObject;
struct ItemStateBlock;
struct ItemEffectTable;
struct ItemSecondaryLane;
typedef struct CarObject CarObject;
struct CarObject {
    /* 0x000 */ char pad_000[0x10];
    /* 0x010 */ int kartSlot;  /* start slot; 4 is the extra kart */
    /* 0x014 */ int character;
    /* 0x018 */ int ccClass;  /* 0..2 = 50/100/150cc */
    /* 0x01C */ int kartType;  /* 0 normal or gold, 1 original, 2 original enhanced (GetKartParamBlock) */
    /* 0x020 */ unsigned char isPlayer;  /* a human kart: drives the steering feedback (StrPcb) */
    /* 0x021 */ unsigned char keepWheelState;  /* constructor flag: leave the steering wheel feedback alone on create and destroy */
    /* 0x022 */ char pad_022[0x2];
    /* 0x024 */ struct KartAudioChannel *audio;
    /* 0x028 */ struct KartMovement *movement;  /* kart physics */
    /* 0x02C */ struct KartDriver *driver;  /* GetDriver__11clCarObjectFv */
    /* 0x030 */ struct InputCmd *input;
    /* 0x034 */ struct TornadoEffect *tornado;  /* wheel, tire and tornado visuals */
    /* 0x038 */ struct clPlayCamera *camera;
    /* 0x03C */ struct KartEffectFadeTransit *fade;
    /* 0x040 */ struct ItemStateBlock *stateBlock;
    /* 0x044 */ struct EffectSteering *steering;
    /* 0x048 */ struct SpeedInitOwner *speed;
    /* 0x04C */ struct ItemEffectTable *effectTable;
    /* 0x050 */ struct ItemSecondaryLane *secondary;
    /* 0x054 */ struct clWarpAutoRun *autoRun;
    /* 0x058 */ struct CollisionObject *probe58;
    /* 0x05C */ struct CollisionObject *probe5c;
    /* 0x060 */ float worldMatrix[12];  /* KartMovement::orientation transposed to 4x3 */
    /* 0x090 */ Vec position;  /* copied from the orientation's translation row */
    /* 0x09C */ float steerInput;  /* ApplyInput__11clCarObjectFfffUc: steering, accelerator, brake, passed to KartMovement::PhysicsStep */
    /* 0x0A0 */ float accelInput;
    /* 0x0A4 */ float brakeInput;
    /* 0x0A8 */ unsigned char raceStarted;  /* the start signal has gone; the rocket start is judged when it turns on */
    /* 0x0A9 */ char pad_0A9[0x3];
    /* 0x0AC */ float progressSnap;
    /* 0x0B0 */ unsigned char hopping;  /* a hop (InputCmd jump) is in the air; landing with it set starts a drift */
    /* 0x0B1 */ unsigned char drifting;  /* a drift is running; ends at a wall or when the kart lines up with its velocity */
    /* 0x0B2 */ char pad_0B2[0x2];
    /* 0x0B4 */ float driftTime;  /* seconds of the current drift (5 s or more counts in the title stats) */
    /* 0x0B8 */ float airTime;  /* seconds airborne */
    /* 0x0BC */ float airTimeLimit;  /* past it the fall speed cap rises from 35 to 80 */
    /* 0x0C0 */ int wallHitCooldown;  /* frames until a wall hit plays its sound again */
    /* 0x0C4 */ int kartHitCooldown;  /* frames until a kart bump counts again in the rank log */
    /* 0x0C8 */ int coinCount;
    /* 0x0CC */ float coinBonusSmoothed;  /* the coin speed bonus, eased toward its target */
    /* 0x0D0 */ int itemHitCooldown;  /* frames after an item hit in which no other item hits */
    /* 0x0D4 */ unsigned char physicsOn;  /* clCarObject::FrameUpdate runs the physics step only while set (1 after construction) */
    /* 0x0D5 */ unsigned char rocketStart;  /* accelerated in the window before the start: boost at the signal */
    /* 0x0D6 */ char pad_0D6[0x2];
    /* 0x0D8 */ int startFrames;  /* frames since the start lakitu dropped, before the signal */
    /* 0x0DC */ unsigned char boosting;  /* a speed boost (ApplyBoost__11clCarObjectFif) runs */
    /* 0x0DD */ char pad_0DD[0x3];
    /* 0x0E0 */ int boostBlend;  /* KartMovement_UpdateBoostVisualBlend state (game mode 2) */
    /* 0x0E4 */ float rumbleSign;  /* +-1: the wheel shake direction on rough ground, flipped each time */
    /* 0x0E8 */ float shownSteering;  /* steering the driver model shows */
    /* 0x0EC */ int unkEC;    /* 0 in the constructor; nothing reads it */
    /* 0x0F0 */ int prevRank;  /* rank last frame: dropping a place sets item bus bit 31 */
    /* 0x0F4 */ unsigned char inWarpZone;
    /* 0x0F5 */ char pad_0F5[0x3];
    /* 0x0F8 */ int rumbleCooldown;  /* frames until the next wheel shake */
    /* 0x0FC */ unsigned char fellOff;  /* OnFallOff__11clCarObjectFv */
    /* 0x0FD */ unsigned char coinSePending;  /* PlayCoinResultSE__11clCarObjectFi clears it */
    /* 0x0FE */ unsigned char coinBonusEnabled;  /* the coin bonus is passed to the movement */
    /* 0x0FF */ unsigned char coinJumpEnabled;  /* the final-lap coin jump flasher (CarObject_ToggleCoinJump) */
    /* 0x100 */ int unk100;   /* 0 in the constructor; nothing reads it */
    /* 0x104 */ struct ItemSelect *itemSelect;  /* the kart's ItemSelect (VS mode links them after creation) */
    /* 0x108 */ unsigned char autoDrive;  /* the extra kart of the attract demo drives itself (no path, slot 4, game mode 1) */
    /* 0x109 */ unsigned char resultSePlayed;  /* PlayCoinResultSE__11clCarObjectFi sets it */
    /* 0x10A */ char pad_10A[0x2];
    /* 0x10C */ float engineVolume;  /* engine sound level; a boost raises it, it settles back to 0.78 */
    /* 0x110 */ float postFxU;
    /* 0x114 */ float postFxV;
#ifdef __cplusplus
    CarObject(int disp, int chara, float x, float z, float yaw, int cc, int a,
              unsigned char isPlayer, int pathId, unsigned char camArg, unsigned char flag);
#endif
};

#endif /* GAME_TYPES_CAROBJECT_H */
