#ifndef GAME_TCPLISTENPOLL_H
#define GAME_TCPLISTENPOLL_H
/* The cabinet link's listening socket as the C functions of PcbListener.c
 * see it; the C++ part there spells the same layout as class PcbListener. */
typedef struct TCPListenState {
    /* 0x00 */ int socket;
    /* 0x04 */ int state;  /* 2: idle, 5: listening, 6: accepted, 9: failed */
    /* 0x08 */ int pending;
    /* 0x0C */ int acceptedSocket;
    /* 0x10 */ int addressSize;  /* acAccept's in/out length */
    /* 0x14 */ int retries;
    /* 0x18 */ int portCycle;  /* port 5000 + portCycle */
    /* 0x1C */ int timeout;
    /* 0x20 */ unsigned char addressLength;  /* our socket address */
    /* 0x21 */ unsigned char addressFamily;
    /* 0x22 */ unsigned short port;
    /* 0x24 */ unsigned int address;
    /* 0x28 */ unsigned char addressTail[8];
    /* 0x30 */ unsigned char acceptedLength;  /* the peer acAccept returned */
    /* 0x31 */ unsigned char acceptedFamily;
    /* 0x32 */ unsigned short acceptedPort;
    /* 0x34 */ unsigned int acceptedAddress;
    /* 0x38 */ unsigned char acceptedTail[8];
} TCPListenState;
extern int acClosesocket(int);
extern int acSocket(int, int, int);
extern int acSetTimeOuts(int, int, int, int);
extern int acBind(int, void *, int);
extern int acListen(int, int);
extern int acAccept(int, void *, int *);
extern int acPollResponse(int);
extern int acReadResponse(int);
extern int TCPConn_LogError(int, int, const char *);
extern void *memset(void *, int, unsigned long);
extern const char lbl_806D3240[6], lbl_806D3248[7], lbl_806D3238[5];
extern const char lbl_806D3230[7], lbl_806D3228[7];
#endif
