#ifndef GAME_TYPES_PCBLISTENER_H
#define GAME_TYPES_PCBLISTENER_H

/* PcbListener: the listening socket of the cabinet link (PcbListener.cpp).
 * The C functions of that unit see the same object as TCPListenState.
 * C++ only. */
extern "C" {
#include "game/TCPListenPoll.h"
}

struct PcbListener : TCPListenState {
    PcbListener();
    ~PcbListener();
    void closeSocket();
};

#endif /* GAME_TYPES_PCBLISTENER_H */
