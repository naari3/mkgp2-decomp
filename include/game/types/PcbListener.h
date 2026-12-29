#ifndef GAME_TYPES_PCBLISTENER_H
#define GAME_TYPES_PCBLISTENER_H

/* The listening socket of the cabinet link (PcbListener.cpp). C++ only. */
#include "game/types/PcbConnState.h"
#include "triforce/acsocket.h"

/* The link runs on one of the ports 5000 to 5008: listener and connection
 * step through them when one does not work. */
enum {
    PCB_PORT_BASE = 5000,
    PCB_PORT_LAST = 8  /* the highest portCycle */
};

struct PcbListener {
    /* 0x00 */ int socket;
    /* 0x04 */ int state;  /* PcbConnState: OPEN .. ACCEPT, ACTIVE once a peer is accepted */
    /* 0x08 */ int pending;
    /* 0x0C */ int acceptedSocket;
    /* 0x10 */ int addressSize;  /* acAccept's in/out length */
    /* 0x14 */ int retries;
    /* 0x18 */ int portCycle;  /* PCB_PORT_BASE + portCycle */
    /* 0x1C */ int timeout;
    /* 0x20 */ AcSockAddrIn address;   /* ours, PCB_PORT_BASE + portCycle */
    /* 0x30 */ AcSockAddrIn accepted;  /* the peer acAccept returned */

    PcbListener();
    ~PcbListener();

    const char *GetStateName();
    int TakeAcceptedSocket();
    int Rearm();
    unsigned char PollAccept();
    unsigned char PollListen();
    unsigned char PollBind();
    unsigned char CloseSocket();
    unsigned char PollOpen();
    unsigned char Poll(unsigned char pause);
};

#endif /* GAME_TYPES_PCBLISTENER_H */
