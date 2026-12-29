/* PcbListener: the listening socket of the cabinet link, which takes the
 * other cabinets' connections. It starts on port 5000 and moves one port on
 * at each close, up to 5008 and around again. */

#include "game/types/PcbListener.h"
#include "triforce/acsocket.h"
#include "game/types/mem_fns.h"
#include "game/TCPConn.h"
#include "game/types/BackupData.h"
#include "game/Backup.h"

/* A listener on port 5000. One that a previous listener left open (kept in
 * g_backupData.listenSocket by the destructor) is taken over, already
 * accepting. */
PcbListener::PcbListener() {
    socket = -1;
    retries = 0;
    state = PCBCONN_OPEN;
    pending = 0;
    timeout = 6000;
    acceptedSocket = -1;
    portCycle = 0;
    addressSize = 16;
    memset(&address, 0, sizeof(address));
    address.family = AC_AF_INET;
    address.port = PCB_PORT_BASE + portCycle;
    address.addr = 0;
    if (g_backupData.listenSocket != -1) {
        socket = g_backupData.listenSocket;
        state = PCBCONN_ACCEPT;
        pending = 0;
        timeout = 0;
        g_backupData.listenSocket = -1;
        Backup_PublishShadowCopy_Inline();
    }
}

PcbListener::~PcbListener() {
    if (state == PCBCONN_ACCEPT) {
        g_backupData.listenSocket = socket;
        Backup_PublishShadowCopy_Inline();
    }
    CloseSocket();
}

/* One step of the listener (nothing while `pause`): the states fall through
 * close, open, bind, listen and accept as each step succeeds. 1 once a peer
 * is connected. */
unsigned char PcbListener::Poll(unsigned char pause) {
    if (pause == 1) {
        return 0;
    }
    switch (state) {
    case PCBCONN_WAIT:
        return 0;
    case PCBCONN_ACTIVE:
        return 1;
    case PCBCONN_CUTTING:
        return 0;
    case PCBCONN_CONNECT_WAIT:
        if (CloseSocket() == 1) {
            state = PCBCONN_WAIT;
        } else {
            return 0;
        }
    case PCBCONN_CLOSE:
        if (CloseSocket() == 1) {
            state = PCBCONN_OPEN;
        } else {
            return 0;
        }
    case PCBCONN_OPEN:
        if (PollOpen() == 1) {
            state = PCBCONN_BIND;
        } else {
            return 0;
        }
    case PCBCONN_BIND:
        if (PollBind() == 1) {
            state = PCBCONN_LISTEN;
        } else {
            return 0;
        }
    case PCBCONN_LISTEN:
        if (PollListen() == 1) {
            state = PCBCONN_ACCEPT;
        } else {
            return 0;
        }
    case PCBCONN_ACCEPT:
        if (PollAccept() == 1) {
            return 1;
        }
    }
    return 0;
}

/* The five steps of the poll. Their error strings lie in .sdata2 in the
 * reverse of this order (accept, listen, bind, close, open), because the
 * functions are generated last to first. They are not `inline`: the compiler
 * numbers a string when it compiles the function that holds it, so `inline`
 * helpers would number them in the order the switch above reaches them
 * (close first). -inline auto puts every one into PcbListener::Poll and the
 * linker drops the unused copies. */
unsigned char PcbListener::PollOpen() {
    if (socket >= 0) {
        return 1;
    }
    int result = acSocket(AC_AF_INET, AC_SOCK_STREAM, 0);
    socket = result;
    if (result < 0) {
        TCPConn_LogError(socket, 0, "open");
        return 0;
    }
    acSetTimeOuts(socket, 10000, 10000, 10000);
    pending = 0;
    timeout = 6000;
    retries = 0;
    return 1;
}

/* Close the socket (0 while a failed close is retried, up to 8 times) and
 * move on to the next port, 5000 to 5008. */
unsigned char PcbListener::CloseSocket() {
    if (socket < 0) {
        return 1;
    }
    int result = acClosesocket(socket);
    if (result < 0) {
        TCPConn_LogError(result, socket, "close");
        ++retries;
        if (retries < 8) {
            return 0;
        }
    }
    if (++portCycle > PCB_PORT_LAST) {
        portCycle = 0;
    }
    address.port = PCB_PORT_BASE + portCycle;
    socket = -1;
    state = PCBCONN_OPEN;
    pending = 0;
    return 1;
}

/* Binds the socket to our address; on failure logs it and closes. */
unsigned char PcbListener::PollBind() {
    if (socket < 0) {
        return 0;
    }
    int result = acBind(socket, &address, sizeof(address));
    if (result < 0) {
        TCPConn_LogError(result, socket, "bind");
        state = PCBCONN_CLOSE;
        return 0;
    }
    return 1;
}

/* Starts listening (backlog 5); on failure logs it and closes. */
unsigned char PcbListener::PollListen() {
    if (socket < 0) {
        return 0;
    }
    int result = acListen(socket, 5);
    if (result < 0) {
        TCPConn_LogError(result, socket, "listen");
        state = PCBCONN_CLOSE;
        return 0;
    }
    retries = 0;
    return 1;
}

/* Starts one acAccept and polls it: 1 once a peer is accepted (ACTIVE).
 * A failed accept is logged and retried; past `timeout` failures the
 * listener closes. */
unsigned char PcbListener::PollAccept() {
    if (socket < 0) {
        return 0;
    }
    if (state == PCBCONN_ACTIVE) {
        return 1;
    }
    if (pending == 0) {
        memset(&accepted, 0, sizeof(accepted));
        acAccept(socket, &accepted, (unsigned int *)&addressSize);
        ++pending;
    }
    if (pending == 1) {
        if (acPollResponse(socket) == 1) {
            acceptedSocket = acReadResponse(socket);
            if (acceptedSocket < 0) {
                TCPConn_LogError(acceptedSocket, socket, "accept");
                pending = 0;
                if (++retries > timeout) {
                    state = PCBCONN_CLOSE;
                }
                return 0;
            }
            state = PCBCONN_ACTIVE;
            ++pending;
            return 1;
        }
    }
    return 0;
}

/* Listen for the next peer: accept again after a connection, start over
 * from WAIT. */
int PcbListener::Rearm() {
    if (socket < 0) {
        return 0;
    }
    if (state == PCBCONN_ACTIVE) {
        pending = 0;
        state = PCBCONN_ACCEPT;
    } else if (state == PCBCONN_WAIT) {
        pending = 0;
        state = PCBCONN_OPEN;
    }
    return 1;
}

int PcbListener::TakeAcceptedSocket() {
    if (state != PCBCONN_ACTIVE) {
        return -1;
    }
    return acceptedSocket;
}

const char *PcbListener::GetStateName() {
    return PcbConnStateIdToName(state);
}
