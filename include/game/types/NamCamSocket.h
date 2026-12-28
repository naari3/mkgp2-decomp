#ifndef GAME_TYPES_NAMCAMSOCKET_H
#define GAME_TYPES_NAMCAMSOCKET_H

/* Connection state of the NAM camera receiver, after its 0x80000-byte
 * frame buffer (types/NamCam.h). NamCam_Init fills the sockaddr for port
 * 80 on PCB 0; NamCam_PollImage runs the HTTP GET (state/step);
 * NamCam_End and NamCam_PollEnd wait for state to settle. */
/* NamCamSocket::state: close the socket (and wait out the retry count),
 * open one, connect, send the GET, receive the image. */
enum NamCamSockState {
    NAMCAM_SOCK_CLOSE = 0,
    NAMCAM_SOCK_OPEN = 1,
    NAMCAM_SOCK_CONNECT = 2,
    NAMCAM_SOCK_SEND = 3,
    NAMCAM_SOCK_RECV = 4
};
typedef struct NamCamSocket {
    /* 0x00 */ unsigned char addrLen;  /* sockaddr passed to acConnect */
    /* 0x01 */ unsigned char family;
    /* 0x02 */ unsigned short port;
    /* 0x04 */ unsigned int addr;
    /* 0x08 */ unsigned char zero[0x8];
    /* 0x10 */ char state;  /* enum NamCamSockState */
    /* 0x11 */ char step;  /* in SEND and RECV: enum NamCamSendStep / NamCamRecvStep (NamCam.cpp) */
    /* 0x12 */ unsigned char unused12[2];  /* cleared by NamCam_Init, never read */
    /* 0x14 */ int socket;
    /* 0x18 */ unsigned char ready;
    /* 0x19 */ unsigned char pad19[3];
    /* 0x1C */ unsigned int sent;
    /* 0x20 */ unsigned int received;
    /* 0x24 */ int retry;
    /* 0x28 */ int timeout;
    /* 0x2C */ int countdown;      /* shutdown wait, frames */
    /* 0x30 */ int shutdownState;
} NamCamSocket;

#endif /* GAME_TYPES_NAMCAMSOCKET_H */
