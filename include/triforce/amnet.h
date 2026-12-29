#ifndef TRIFORCE_AMNET_H
#define TRIFORCE_AMNET_H

/* Functions of src/triforce/amnet.c that other units call, as it defines them. */

#include <dolphin/types.h>
#include "triforce/net_packet.h"

struct NetBlob;

#ifdef __cplusplus
extern "C" {
#endif

s32 Net_SendChannel(u8 ch);
s32 Net_SetupDevice(u8 id, struct NetBlob* blob);
s32 Net_HandleIrq(u8 kind);
s32 Net_Init(u32 param);
s32 Net_FindDevice(s32 mask, u8* out);
s32 Net_WaitIrq(u8* out);
BOOL NetChan_HasReply(u8 id);
s32 NetChan_SetDevice(u8 id, u8 dev);
NetPacket* NetChan_GetTx(u8 id);
NetPacket* NetChan_GetRx(u8 id);
s32 NetChan_Free(u8 id);
u8 NetChan_Alloc(void);
s32 NetChan_Send(u8 id);
u32 Net_GetTimeout(void);
s32 Net_SetSharedBlock(u32 idx, void* block);
s32 (*Net_SetSendHook(s32 (*hook)(u8 ch)))(u8 ch);
void* Net_SetIrqHook(void* hook);
s32 Net_SetBase(s32 idx, u32 base);
u32 Net_GetCoinSlotCount(void);
s32 Net_ResetDevice(u8 id);
u8 Net_AddDevice(u8 id);
u8 Net_DetectMediaBoard(void);
s32 Net_Shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
