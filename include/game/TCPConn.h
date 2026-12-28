#ifndef GAME_TCPCONN_H
#define GAME_TCPCONN_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#ifdef __cplusplus
extern "C" {
#endif

void FreeMediaBuffers(void);
void TCPConn_InitBuffers(void);
const char *PcbConnStateIdToName(int state_id);
void Timer_Decrement(void);

unsigned int GlobalTimer_IsRunning(void);
int TCPConn_FreeTxBuffer(void *buffer);
void *TCPConn_AllocTxBuffer(int *out_size);
int TCPConn_GetChannelDest(int channel, int index);

void* TCPConn_AllocTxBuffer(int* size);
int TCPConn_GetChannelDest(int channel, int index);
#ifdef __cplusplus
}
#endif

#endif /* GAME_TCPCONN_H */
