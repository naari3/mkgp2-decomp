#ifndef TRIFORCE_AMCOIN_PRIVATE_H
#define TRIFORCE_AMCOIN_PRIVATE_H
#include <dolphin.h>

#include "triforce/coin_config.h"

typedef struct CoinChute {
    /* 0x00 */ u16 count[4];
    /* 0x08 */ u32 timer;
    /* 0x0C */ u32 prev;
    /* 0x10 */ u32 hold[4];
} CoinChute;

typedef struct CoinEvent {
    u32 type;
    u32 chute;
    u32 index;
    u32 value;
} CoinEvent;

/* What StatusQueue holds; nothing in this game reads the queue back. */
#define AMCOIN_STATUS_COINS 1  /* coins went in, no new credit */
#define AMCOIN_STATUS_CREDIT 2 /* a credit was added */

/* CoinState::dirty, the parts AmCoin_TakeDirty reports. */
#define AMCOIN_PART_CONFIG 0
#define AMCOIN_PART_SLOTS 1
#define AMCOIN_PART_STATS 2

typedef struct StatusQueue {
    u32 head;
    u32 tail;
    u32 buf[16];
} StatusQueue;

typedef struct EventQueue {
    u32 head;
    u32 tail;
    CoinEvent buf[16];
} EventQueue;

typedef struct CoinTableEntry {
    u32 freePlay;
    u32 mul0;
    u32 mul1;
    u32 bonusDiv;
    u32 perCredit;
} CoinTableEntry;

typedef struct CoinState {
    /* 0x000 */ CoinConfig cfg;
    /* 0x020 */ CoinSlot slot[4];
    /* 0x060 */ CoinStats stats;
    /* 0x0A0 */ u32 dirty[3]; /* changed since the last save, by AMCOIN_PART_* (AmCoin_TakeDirty) */
    /* 0x0AC */ u32 numChutes;
    /* 0x0B0 */ u32 chuteMode[3];
    /* 0x0BC */ CoinChute chute[3];
    /* 0x11C */ StatusQueue status;
    /* 0x164 */ EventQueue event;
    /* 0x26C */ OSSemaphore sem;
} CoinState;



extern char StrBuf[0x10];
extern CoinEvent Event;
extern CoinState Coin;
extern const CoinConfig DefaultConfig;
extern const CoinTableEntry CoinTable[11];

char* AmCoin_GetCreditString(u32 slot);
/* Coin.chuteMode: the high nibble says how a chute's coin inputs map to
 * credit slots (AmCoin_ChuteToSlot), the low nibble is the slot number. */
#define AMCOIN_CHUTE_ONE_SLOT 0x10   /* every input to the slot */
#define AMCOIN_CHUTE_PER_INPUT 0x20  /* input i to slot + i */

BOOL AmCoin_PushEvent(u32 type, u32 chute, u32 index, u32 value);
CoinEvent* AmCoin_PopEvent(void);
BOOL AmCoin_StartGame(u32 slot, u32 game);
u32 AmCoin_CanStart(u32 slot, u32 game);
u32 AmCoin_AddService(u32 slot, u32 n);
s32 AmCoin_InsertCoins(u32 slot, u32 coins);
u32 AmCoin_ChuteToSlot(u32 chute, u32 index);
s32 AmCoin_UpdateChute(u32 chute, s32 n, u16* counters, u32 buttons);
s32 AmCoin_GetStats(CoinStats* stats);
s32 AmCoin_GetSlots(CoinSlot* slots);
s32 AmCoin_GetConfig(CoinConfig* cfg);
u32 AmCoin_TakeDirty(u32 i);
s32 AmCoin_SetChuteModes(u32 mode1, u32 mode2);
s32 AmCoin_SetCreditMax(u8 max);
s32 AmCoin_Clear(void);
BOOL AmCoin_ValidateSlots(CoinSlot* slots, CoinConfig* cfg);
BOOL AmCoin_ValidateConfig(CoinConfig* cfg);
s32 AmCoin_Init(CoinConfig* cfg, CoinSlot* slots, CoinStats* stats);
s32 AmCoin_ApplyConfigBytes(CoinConfig* dst, u8* src);

#endif
