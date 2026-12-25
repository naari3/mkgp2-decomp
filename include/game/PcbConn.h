#ifndef GAME_PCBCONN_H
#define GAME_PCBCONN_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TCPConn;

#ifdef __cplusplus
extern "C" {
#endif

struct TCPConn *PcbConn_Close(struct TCPConn *, short);
const char *PcbConn_GetStateName(struct TCPConn *self);
int PcbConn_RecycleIfOver(struct TCPConn *conn);
int PcbConn_TryReceiveAck(struct TCPConn *conn);
void TCPConn_Close(struct TCPConn* self);
unsigned char TCPConn_ConsumeRxMessage(struct TCPConn *conn);
int TCPConn_EnqueueMessage(struct TCPConn *self, unsigned short type, unsigned short length, const void *data);
void TCPConn_Init(struct TCPConn* self, int channel, int socket, int mode);
unsigned short TCPConn_PeekRxMessage(struct TCPConn *conn, unsigned short *out_msgType, unsigned char **out_payload);
unsigned char TCPConn_Poll(struct TCPConn* self, unsigned char tick);
int TCPConn_PollRecv(struct TCPConn *self);
int TCPConn_PollRecvComplete(struct TCPConn *self);
int TCPConn_PollSend(struct TCPConn *self);
int TCPConn_Reset(struct TCPConn *conn);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PCBCONN_H */
