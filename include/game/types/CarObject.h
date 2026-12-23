#ifndef GAME_TYPES_CAROBJECT_H
#define GAME_TYPES_CAROBJECT_H

/* A race kart: CarObject_Init (0x8004E618, auto_ONKARTHIT_block.c) is its
 * constructor. Only the members some user reads are named; the per-TU
 * views in auto_ONKARTHIT_block.c show more of it. */
struct KartDriver;
typedef struct CarObject CarObject;
struct CarObject {
    /* 0x000 */ char pad_000[0x24];
    /* 0x024 */ void *soundCtrl;
    /* 0x028 */ struct KartMovement *movement;  /* kart physics */
    /* 0x02C */ struct KartDriver *driver;  /* CarObject_GetRenderObj */
    /* 0x030 */ char pad_030[0x4];
    /* 0x034 */ void *kartBody;
    /* 0x038 */ char pad_038[0xD4 - 0x38];
    /* 0x0D4 */ unsigned char physicsOn;  /* CarObject_FrameUpdate runs the physics step only while set (1 after construction) */
    /* 0x0D5 */ char pad_0D5[0xFD - 0xD5];
    /* 0x0FD */ unsigned char coinSePending;  /* CoinEvent_PlayResultSE clears it */
    /* 0x0FE */ char pad_0FE[0x104 - 0xFE];
    /* 0x104 */ void *itemSelect;  /* the kart's ItemSelect (VS mode links them after creation) */
    /* 0x108 */ char pad_108;
    /* 0x109 */ unsigned char resultSePlayed;  /* CoinEvent_PlayResultSE sets it */
    /* 0x10A */ char pad_10A[0x118 - 0x10A];
#ifdef __cplusplus
    CarObject(int disp, int chara, float x, float z, float yaw, int cc, int a,
              unsigned char isPlayer, int pathId, int camArg, unsigned char flag);
#endif
};

#endif /* GAME_TYPES_CAROBJECT_H */
