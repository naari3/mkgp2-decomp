#ifndef GAME_TCPCONN_H
#define GAME_TCPCONN_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void FreeMediaBuffers();
void TCPConn_InitBuffers();
const char *PcbConnStateIdToName(int state);
void Timer_Decrement();

unsigned int GlobalTimer_IsRunning();
int TCPConn_LogError(int result, unsigned int socket, const char *context);
int TCPConn_FreeTxBuffer(void *buffer);
void *TCPConn_AllocTxBuffer(int *out_size);
int TCPConn_GetChannelDest(int channel, int index);

}

#include "triforce/acsocket.h"

/* A TCP connection of the cabinet link (PcbConn.cpp). 0x60 bytes:
 * PCBComm_Init allocates one per peer and direction. */
/* TCPConn::mode: the connecting side only sends (PollSend and the
 * send queue), the listening side, made from an accepted socket, only
 * receives (PollRecv, ConsumeRxMessage). */
enum TCPConnMode {
    TCPCONN_SEND = 0,
    TCPCONN_RECV = 1
};

struct TCPConn {
    /* 0x00 */ int socket;
    /* 0x04 */ int retry;        /* failed closesocket calls */
    /* 0x08 */ int mode;         /* TCPConnMode */
    /* 0x0C */ int state;        /* PcbConnState */
    /* 0x10 */ int countdown;
    /* 0x14 */ int channel;      /* peer PCB id */
    /* 0x18 */ int connectPhase;
    /* 0x1C */ int unused1C;     /* set to 1 when a link comes up, never read */
    /* 0x20 */ int recvRetries;  /* the retry count TCPConnRecv uses */
    /* 0x24 */ int readPosition;       /* receive ring */
    /* 0x28 */ int recvWritePosition;
    /* 0x2C */ int sendWritePosition;  /* send queue */
    /* 0x30 */ int headerPosition;     /* the message being built */
    /* 0x34 */ int portCycle;    /* port 5000 + portCycle, counted down from 8 */
    /* 0x38 */ int closeCount;   /* 16 closes give up */
    /* 0x3C */ unsigned char cycleEnabled;
    /* 0x3D */ unsigned char headerActive;
    /* 0x3E */ unsigned char active;
    /* 0x3F */ unsigned char pad_3F;
    /* 0x40 */ unsigned char *buffer;
    /* 0x44 */ int bufferSize;
    /* 0x48 */ void *ioBuffer;  /* the socket library's receive / send buffer */
    /* 0x4C */ unsigned char sendPending;
    /* 0x4D */ unsigned char recvPending;
    /* 0x4E */ unsigned char pad_4E[2];
    /* 0x50 */ AcSockAddrIn address;  /* the peer's, port 5000 + portCycle */

    TCPConn();
    ~TCPConn();
    const char *GetStateName();
    int PollRecvComplete();
    int PollRecv();
    int TryReceiveAck();
    int PollSend();
    unsigned char ConsumeRxMessage();
    unsigned short PeekRxMessage(unsigned short *out_msgType, unsigned char **out_payload);
    int EnqueueMessage(unsigned short type, unsigned short length, const void *source);
    int RecycleIfOver();
    int Reset();
    unsigned char Poll(unsigned char tick);
    void Close();
    void Init(int channel, int socket, int mode);

private:
    unsigned char PollConnect(); /* the steps of Poll */
    unsigned char PollClose();
    unsigned char PollOpen();
    void ResetTransfer();
    unsigned short *PeekHeader();

public:
    int GetPortCycle() const { return portCycle; }
    int GetCloseCount() const { return closeCount; }
};

#endif /* GAME_TCPCONN_H */
