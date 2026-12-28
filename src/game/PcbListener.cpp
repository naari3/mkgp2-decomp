/* PcbListener: the listening socket of the cabinet link (former units
 * joined by tools/join_units.py; the block comments name them). */

#include "game/types/PcbListener.h"
#include "triforce/acsocket.h"
extern "C" {

#include "game/TCPConn.h"

const char *PcbListener_GetStateName(TCPListenState *self) {
    return PcbConnStateIdToName(self->state);
}

/* ---- accept ---- */

int PcbListener_TakeAcceptedSocket(TCPListenState *self) {
    if (self->state != PCBCONN_ACTIVE) {
        return -1;
    }
    return self->acceptedSocket;
}

int PcbListener_Rearm(TCPListenState *self) {
    if (self->socket < 0) {
        return 0;
    }
    if (self->state == PCBCONN_ACTIVE) {
        self->pending = 0;
        self->state = PCBCONN_ACCEPT;
    } else if (self->state == PCBCONN_WAIT) {
        self->pending = 0;
        self->state = PCBCONN_OPEN;
    }
    return 1;
}

/* The five steps of the poll, in the order of their error strings in .sdata2
 * (accept, listen, bind, close, open). They are ordinary functions: the
 * compiler numbers a string when it compiles the function that holds it, so
 * `inline` helpers would number them in the order the switch below reaches
 * them (close first). -inline auto puts every one into TCPListen_Poll and the
 * linker drops the unused copies. */
static unsigned char acceptListener(TCPListenState *self) {
    if (self->socket < 0) {
        return 0;
    }
    if (self->state == PCBCONN_ACTIVE) {
        return 1;
    }
    if (self->pending == 0) {
        memset(&self->acceptedLength, 0, 16);
        acAccept(self->socket, &self->acceptedLength, (unsigned int *)&self->addressSize);
        ++self->pending;
    }
    if (self->pending == 1) {
        if (acPollResponse(self->socket) == 1) {
            self->acceptedSocket = acReadResponse(self->socket);
            if (self->acceptedSocket < 0) {
                TCPConn_LogError(self->acceptedSocket, self->socket, "accept");
                self->pending = 0;
                if (++self->retries > self->timeout) {
                    self->state = PCBCONN_CLOSE;
                }
                return 0;
            }
            self->state = PCBCONN_ACTIVE;
            ++self->pending;
            return 1;
        }
    }
    return 0;
}
static unsigned char listenListener(TCPListenState *self) {
    int result;
    if (self->socket < 0) {
        return 0;
    }
    result = acListen(self->socket, 5);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "listen");
        self->state = PCBCONN_CLOSE;
        return 0;
    }
    self->retries = 0;
    return 1;
}
static unsigned char bindListener(TCPListenState *self) {
    int result;
    if (self->socket < 0) {
        return 0;
    }
    result = acBind(self->socket, &self->addressLength, 16);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "bind");
        self->state = PCBCONN_CLOSE;
        return 0;
    }
    return 1;
}
static unsigned char closeListener(TCPListenState *self) {
    int result;
    if (self->socket < 0) {
        return 1;
    }
    result = acClosesocket(self->socket);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "close");
        ++self->retries;
        if (self->retries < 8) {
            return 0;
        }
    }
    if (++self->portCycle > 8) {
        self->portCycle = 0;
    }
    self->port = 5000 + self->portCycle;
    self->socket = -1;
    self->state = PCBCONN_OPEN;
    self->pending = 0;
    return 1;
}
static unsigned char openListener(TCPListenState *self) {
    int result;
    if (self->socket >= 0) {
        return 1;
    }
    result = acSocket(2, 1, 0);
    self->socket = result;
    if (result < 0) {
        TCPConn_LogError(self->socket, 0, "open");
        return 0;
    }
    acSetTimeOuts(self->socket, 10000, 10000, 10000);
    self->pending = 0;
    self->timeout = 6000;
    self->retries = 0;
    return 1;
}
unsigned char TCPListen_Poll(TCPListenState *self, unsigned char pause) {
    if (pause == 1) {
        return 0;
    }
    switch (self->state) {
    case PCBCONN_WAIT:
        return 0;
    case PCBCONN_ACTIVE:
        return 1;
    case PCBCONN_CUTTING:
        return 0;
    case PCBCONN_CONNECT_WAIT:
        if (closeListener(self) == 1) {
            self->state = PCBCONN_WAIT;
        } else {
            return 0;
        }
    case PCBCONN_CLOSE:
        if (closeListener(self) == 1) {
            self->state = PCBCONN_OPEN;
        } else {
            return 0;
        }
    case PCBCONN_OPEN:
        if (openListener(self) == 1) {
            self->state = PCBCONN_BIND;
        } else {
            return 0;
        }
    case PCBCONN_BIND:
        if (bindListener(self) == 1) {
            self->state = PCBCONN_LISTEN;
        } else {
            return 0;
        }
    case PCBCONN_LISTEN:
        if (listenListener(self) == 1) {
            self->state = PCBCONN_ACCEPT;
        } else {
            return 0;
        }
    case PCBCONN_ACCEPT:
        if (acceptListener(self) == 1) {
            return 1;
        }
    }
    return 0;
}

#include "game/types/BackupData.h"
} /* extern "C" */
extern "C" {
#include "game/Backup.h"
}

inline void PcbListener::closeSocket() {
    if (socket >= 0) {
        int result = acClosesocket(socket);
        if (result < 0) {
            TCPConn_LogError(result, socket, "close");
            ++retries;
            if (retries < 8) {
                return;
            }
        }
        if (++portCycle > 8) {
            portCycle = 0;
        }
        port = 5000 + portCycle;
        socket = -1;
        state = PCBCONN_OPEN;
        pending = 0;
    }
}

PcbListener::~PcbListener() {
    if (state == PCBCONN_ACCEPT) {
        g_backupData.listenSocket = socket;
        Backup_PublishShadowCopy_Inline();
    }
    closeSocket();
}

PcbListener::PcbListener() {
    socket = -1;
    retries = 0;
    state = PCBCONN_OPEN;
    pending = 0;
    timeout = 6000;
    acceptedSocket = -1;
    portCycle = 0;
    addressSize = 16;
    memset(&addressLength, 0, 16);
    addressFamily = 2;
    port = 5000 + portCycle;
    address = 0;
    if (g_backupData.listenSocket != -1) {
        socket = g_backupData.listenSocket;
        state = PCBCONN_ACCEPT;
        pending = 0;
        timeout = 0;
        g_backupData.listenSocket = -1;
        Backup_PublishShadowCopy_Inline();
    }
}
