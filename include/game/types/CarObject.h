#ifndef GAME_TYPES_CAROBJECT_H
#define GAME_TYPES_CAROBJECT_H

/* A race kart: CarObject_Init (0x8004E618, auto_ONKARTHIT_block.c) is its
 * constructor. Names ending in an offset are not understood yet. */
struct KartDriver;
struct KartMovement;
struct TornadoEffect;
struct ItemStateBlock;
struct ItemEffectTable;
struct ItemSecondaryLane;
typedef struct CarObject CarObject;
struct CarObject {
    /* 0x000 */ char pad_000[0x10];
    /* 0x010 */ int kartSlot;  /* start slot; 4 is the extra kart */
    /* 0x014 */ char pad_014[0x8];
    /* 0x01C */ int effectStrength;
    /* 0x020 */ unsigned char isPlayer;  /* a human kart: drives the steering feedback (StrPcb) */
    /* 0x021 */ char pad_021[0x3];
    /* 0x024 */ void *soundCtrl;
    /* 0x028 */ struct KartMovement *movement;  /* kart physics */
    /* 0x02C */ struct KartDriver *driver;  /* CarObject_GetRenderObj */
    /* 0x030 */ void *inputCmd;
    /* 0x034 */ struct TornadoEffect *kartBody;  /* wheel, tire and tornado visuals */
    /* 0x038 */ void *billboard;  /* ShadowBillboard */
    /* 0x03C */ void *boostObj;  /* KartEffectFadeTransit */
    /* 0x040 */ struct ItemStateBlock *stateBlock;
    /* 0x044 */ void *effectState;
    /* 0x048 */ void *effSpeedB;
    /* 0x04C */ struct ItemEffectTable *effectTable;
    /* 0x050 */ struct ItemSecondaryLane *secondary;
    /* 0x054 */ void *warpCtx;
    /* 0x058 */ char pad_058[0x8];
    /* 0x060 */ float renderMtx[12];  /* orientation transposed to 4x3 */
    /* 0x090 */ float velSnapX;
    /* 0x094 */ float velSnapY;
    /* 0x098 */ float velSnapZ;
    /* 0x09C */ float spd0;  /* the three inputs passed to KartMovement_PhysicsStep */
    /* 0x0A0 */ float spd1;
    /* 0x0A4 */ float spd2;
    /* 0x0A8 */ unsigned char gateA8;
    /* 0x0A9 */ char pad_0A9[0x3];
    /* 0x0AC */ float progressSnap;
    /* 0x0B0 */ unsigned char boostArmedB0;
    /* 0x0B1 */ unsigned char perfectGateB1;
    /* 0x0B2 */ char pad_0B2[0x2];
    /* 0x0B4 */ float boostTimer;
    /* 0x0B8 */ float airTimerB8;
    /* 0x0BC */ float airCapBC;
    /* 0x0C0 */ int timerC0;
    /* 0x0C4 */ int timerC4;
    /* 0x0C8 */ int coinCount;
    /* 0x0CC */ float smoothBonusCC;
    /* 0x0D0 */ int aiTimerD0;
    /* 0x0D4 */ unsigned char physicsOn;  /* CarObject_FrameUpdate runs the physics step only while set (1 after construction) */
    /* 0x0D5 */ unsigned char flagD5;
    /* 0x0D6 */ char pad_0D6[0x2];
    /* 0x0D8 */ int aiTimer;
    /* 0x0DC */ unsigned char driftFlagDC;
    /* 0x0DD */ char pad_0DD[0x3];
    /* 0x0E0 */ int boostCounterE0;
    /* 0x0E4 */ float decayE4;
    /* 0x0E8 */ float inputE8;
    /* 0x0EC */ char pad_0EC[0x4];
    /* 0x0F0 */ int prevSyncF0;
    /* 0x0F4 */ unsigned char inWarpF4;
    /* 0x0F5 */ char pad_0F5[0x3];
    /* 0x0F8 */ int slowTimerF8;
    /* 0x0FC */ unsigned char fellOffFC;
    /* 0x0FD */ unsigned char coinSePending;  /* CoinEvent_PlayResultSE clears it */
    /* 0x0FE */ unsigned char coinBonusEnabledFE;
    /* 0x0FF */ unsigned char renderGateFF;
    /* 0x100 */ char pad_100[0x4];
    /* 0x104 */ void *itemSelect;  /* the kart's ItemSelect (VS mode links them after creation) */
    /* 0x108 */ unsigned char courseId108;
    /* 0x109 */ unsigned char resultSePlayed;  /* CoinEvent_PlayResultSE sets it */
    /* 0x10A */ char pad_10A[0x2];
    /* 0x10C */ float driftTimer10C;
    /* 0x110 */ float postFxU;
    /* 0x114 */ float postFxV;
#ifdef __cplusplus
    CarObject(int disp, int chara, float x, float z, float yaw, int cc, int a,
              unsigned char isPlayer, int pathId, int camArg, unsigned char flag);
#endif
};

#endif /* GAME_TYPES_CAROBJECT_H */
