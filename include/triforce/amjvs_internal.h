#ifndef TRIFORCE_AMJVS_INTERNAL_H
#define TRIFORCE_AMJVS_INTERNAL_H

/* Triforce JVS I/O manager: queues per-node output requests and polls inputs. */
#include <dolphin.h>
#include <string.h>

typedef struct JvsNode {
    /* 0x00 */ u8 pad0[0xAC];
    /* 0xAC */ u8* sw;          /* reply data of 0x20 switch input */
    /* 0xB0 */ u8* coin;        /* reply data of 0x21 coin input */
    /* 0xB4 */ u8* analog;      /* reply data of 0x22 analog input */
    /* 0xB8 */ u8 padB8[0xCC - 0xB8];
    /* 0xCC */ u8 players;      /* feature 0x01: players, switches per player */
    /* 0xCD */ u8 swBits;
    /* 0xCE */ u8 coinSlots;    /* feature 0x02 */
    /* 0xCF */ u8 analogCh;     /* feature 0x03: channels, bits */
    /* 0xD0 */ u8 analogBits;
    /* 0xD1 */ u8 rotary;       /* feature 0x04 */
    /* 0xD2 */ u8 keycode;      /* feature 0x05 */
    /* 0xD3 */ u8 screenPosXBits; /* feature 0x06: x bits, y bits, channels */
    /* 0xD4 */ u8 screenPosYBits;
    /* 0xD5 */ u8 screenPos;
    /* 0xD6 */ u16 miscSw;      /* feature 0x07 */
    /* 0xD8 */ u8 cardSlots;    /* feature 0x10 */
    /* 0xD9 */ u8 hopperCh;     /* feature 0x11: medal hopper */
    /* 0xDA */ u8 gpOut;        /* feature 0x12 */
    /* 0xDB */ u8 padDB[5];
} JvsNode;

typedef struct JvsFeatures {
    u8 players, swBits, coinSlots, analogCh, analogBits;
    u8 rotary, keycode, screenPosXBits, screenPosYBits, screenPos;
    u16 miscSw;
    u8 cardSlots, hopperCh;
} JvsFeatures;

typedef struct JvsEvent {
    u8 node;
    u8 cmd;
    u8 err;
    u8 pad;
} JvsEvent;

typedef struct JvsReq {
    /* 0x00 */ u8 n;
    /* 0x01 */ u8 pad1[0x80];
    /* 0x81 */ u8 cmd[0x20];
    /* 0xA1 */ u8 rlen[0x20];
    /* 0xC4 */ u32 resp[0x20];
} JvsReq;

typedef struct JvsCmd {
    /* 0x0000 */ u8 pad0[0x84];
    /* 0x0084 */ s32 cur[16];
    /* 0x00C4 */ u8 padC4[0x130C - 0xC4];
    /* 0x130C */ JvsReq req[2][16];
} JvsCmd;

typedef s32 (*JvsHandler)(u8 node, u8 cmd, u32 resp);

typedef struct JvsHandlerEntry {
    JvsHandler fn;
    u8 rlen;
} JvsHandlerEntry;

typedef struct JvsStats {
    s32 total;
    s32 count;
    s32 runs;
    s32 streak;
} JvsStats;

typedef struct JvsOutCfg {
    u8 data[0x10];
} JvsOutCfg;

typedef struct JvsMgrNode {
    /* 0x000 */ u32 flags;
    /* 0x004 */ u32 rawMask;
    /* 0x008 */ JvsStats err;
    /* 0x018 */ u8 arg[0x40];
    /* 0x058 */ void* data[0x40];
    /* 0x158 */ u32 used;
    /* 0x15C */ u8 buf[0x100];
} JvsMgrNode;

typedef struct JvsMgr {
    /* 0x0000 */ BOOL ready;
    /* 0x0004 */ u32 state;
    /* 0x0008 */ JvsMgrNode node[16];
    /* 0x25C8 */ BOOL outPending;
    /* 0x25CC */ JvsOutCfg out;
    /* 0x25DC */ BOOL resetPending;
    /* 0x25E0 */ OSSemaphore sem;
    /* 0x25EC */ JvsHandlerEntry handler[0x20];
    /* 0x26EC */ u8 pad26EC[0x1C];
} JvsMgr;

extern void JvsIo_Init(void);
extern BOOL BaseReq_SetOutputReg(u8 a, u8 b);
extern BOOL BaseReq_GetCmdVersion(void);
extern BOOL BaseReq_GetFirmVersion(void);
extern BOOL BaseReq_GetAnalog(void);
extern BOOL fn_80282C68(u8 v);
extern BOOL BaseReq_GetBoardInfo(u32 v);
extern BOOL BaseReq_GetSerial(void);
extern BOOL BaseReq_GetStatus(void);
extern void JvsTx_Send(void);
extern BOOL JvsTx_Finish(void);
extern void JvsTx_Begin(void);
extern u8 Jvs_GetEventCount(void);
extern JvsEvent Jvs_PopEvent(void);
extern BOOL BaseReq_SetDefaultOutputs(void);
extern BOOL JvsReq_Raw(u8 len, void* data, u8 rlen);
extern BOOL JvsReq_PayoutDecrease(u8 a, u16 v);
extern BOOL JvsReq_CoinIncrease(u8 a, u16 v);
extern BOOL JvsReq_CharOutput(u8 len, void* data);
extern BOOL JvsReq_AnalogOutput(u8 len, void* data);
extern BOOL JvsReq_Output3(u8 a, u8 b);
extern BOOL JvsReq_Output2(u8 a, u8 b);
extern BOOL JvsReq_Output1(u8 len, void* data);
extern BOOL JvsReq_PayoutIncrease(u8 a, u16 v);
extern BOOL JvsReq_CoinDecrease(u8 a, u16 v);
extern BOOL JvsReq_RemainingPayout(u8 a);
extern BOOL JvsReq_MiscSwitchInput(u8 a);
extern BOOL JvsReq_ScreenPosInput(u8 a);
extern BOOL JvsReq_KeycodeInput(void);
extern BOOL JvsReq_RotaryInput(u8 a);
extern BOOL JvsReq_AnalogInput(u8 a);
extern BOOL JvsReq_CoinInput(u8 a);
extern BOOL JvsReq_SwitchInput(u8 a, u8 b);
extern BOOL JvsReq_MainBoardId(const char* str);
extern BOOL JvsReq_FeatureCheck(void);
extern BOOL JvsReq_CommVersion(void);
extern BOOL JvsReq_JvsRevision(void);
extern BOOL JvsReq_CmdRevision(void);
extern BOOL JvsReq_IoIdent(void);
extern BOOL JvsReq_SetAddress(u8 a);
extern BOOL JvsReq_Reset(void);
extern BOOL JvsReq_End(void);
extern void JvsReq_Begin(u8 node);
extern void JvsCmd_Init(void* cb);
extern u8* Jvs_GetNodeCountPtr(void);
extern u8* Jvs_GetBaseStatusPtr(void);
extern u8* Jvs_GetTxResultPtr(void);
extern JvsNode* Jvs_GetNodes(void);
extern JvsCmd* Jvs_GetCmdState(void);
extern void* Jvs_GetTxState(void);
extern s32 AmUart_Update(void);
extern void AmUart_CloseAll(void);
extern void AmUart_Init(void);

extern JvsMgr amjvs_bss_806910B8;
#define Mgr amjvs_bss_806910B8

extern s16 amjvs_nm3_bss_806D1E30[4];
extern u32 amjvs_nm7_bss_806D1E38;
extern u32 amjvs_nm7_bss_806D1E3C;
#define CoinBuf amjvs_nm3_bss_806D1E30
#define InitNode amjvs_nm7_bss_806D1E38
#define InitTimer amjvs_nm7_bss_806D1E3C

s32 AmJvs_SetGpOut(s32 node, u8 n, u8* data);
s32 AmJvs_SetGpOutNoLock(s32 node, u8 n, u8* data);
s32 AmJvs_GetAnalog(s32 node, u32 ch);
s32 AmJvs_GetAnalogInfo(s32 node, u8* slots, u8* bits);
s32 AmJvs_DecCoin(s32 node, u8 idx, s16 v);
s32 AmJvs_DecCoinNoLock(s32 node, u8 idx, s16 v);
s32 AmJvs_GetCoins(s32 node, s16** out, u8* count);
s32 AmJvs_GetCoinsNoLock(s32 node, s16** out, u8* chans);
s32 AmJvs_GetCoin(s32 node, u32 ch);
s32 AmJvs_GetCoinSlotCount(s32 node, u8* chans);
s32 AmJvs_GetSwitches(s32 node, u8** sw, u8* players, u8* bits);
s32 AmJvs_GetSwitchByte(s32 node, u8 player, u8 byte);
s32 AmJvs_GetSwitchInfo(s32 node, u8* players, u8* bits);
s32 AmJvs_SetBaseOutput(JvsOutCfg* out);
u8 AmJvs_GetBaseStatus(void);
u8 AmJvs_GetNodeCount(void);
s32 AmJvs_GetErrorStats(s32 node, JvsStats* out);
void AmJvs_UpdateErrorStats(BOOL filter);
s32 AmJvs_DispatchVendorReply(u8 node, u8 idx);
s32 AmJvs_QueueNodeRequests(s32 node);
s32 AmJvs_Update(void);
s32 AmJvs_InitStep(void);
s32 AmJvs_Shutdown(void);
s32 AmJvs_Init(void);

#endif
