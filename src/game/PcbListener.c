/* PcbListener: the listening socket of the cabinet link (former units
 * joined by tools/join_units.py; the block comments name them). */

#include "game/TCPListenPoll.h"

/* ---- PcbListener_GetStateName.c ---- */
extern const char *PcbConnStateIdToName(int state_id);

const char *PcbListener_GetStateName(TCPListenState *self)
{
    return PcbConnStateIdToName(self->state);
}

/* ---- PcbListenerAccept.c ---- */
#pragma push
#pragma exceptions off

int PcbListener_TakeAcceptedSocket(TCPListenState* self)
{
    if (self->state != 6) {
        return -1;
    }
    return self->acceptedSocket;
}

int PCBCheck_StateSet(TCPListenState* self)
{
    if (self->socket < 0) {
        return 0;
    }
    if (self->state == 6) {
        self->pending = 0;
        self->state = 5;
    } else if (self->state == 9) {
        self->pending = 0;
        self->state = 2;
    }
    return 1;
}
#pragma pop

/* ---- TCPListen_Poll.c ---- */

/* The five steps of the poll, in the order of their error strings in .sdata2
 * (accept, listen, bind, close, open). They are ordinary functions: the
 * compiler numbers a string when it compiles the function that holds it, so
 * `inline` helpers would number them in the order the switch below reaches
 * them (close first). -inline auto puts every one into TCPListen_Poll and the
 * linker drops the unused copies. */
static unsigned char acceptListener(TCPListenState *self)
{
    if (self->socket < 0) return 0;
    if (self->state == 6) return 1;
    if (self->pending == 0) {
        memset(&self->acceptedLength, 0, 16);
        acAccept(self->socket, &self->acceptedLength, &self->addressSize);
        ++self->pending;
    }
    if (self->pending == 1) {
        if (acPollResponse(self->socket) == 1) {
            self->acceptedSocket = acReadResponse(self->socket);
            if (self->acceptedSocket < 0) {
                TCPConn_LogError(self->acceptedSocket, self->socket, "accept");
                self->pending = 0;
                if (++self->retries > self->timeout) self->state = 1;
                return 0;
            }
            self->state = 6;
            ++self->pending;
            return 1;
        }
    }
    return 0;
}
static unsigned char listenListener(TCPListenState *self)
{
    int result;
    if (self->socket < 0) return 0;
    result = acListen(self->socket, 5);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "listen");
        self->state = 1;
        return 0;
    }
    self->retries = 0;
    return 1;
}
static unsigned char bindListener(TCPListenState *self)
{
    int result;
    if (self->socket < 0) return 0;
    result = acBind(self->socket, &self->addressLength, 16);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "bind");
        self->state = 1;
        return 0;
    }
    return 1;
}
static unsigned char closeListener(TCPListenState *self)
{
    int result;
    if (self->socket < 0) return 1;
    result = acClosesocket(self->socket);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "close");
        ++self->retries;
        if (self->retries < 8) return 0;
    }
    if (++self->portCycle > 8) self->portCycle = 0;
    self->port = 5000 + self->portCycle;
    self->socket = -1;
    self->state = 2;
    self->pending = 0;
    return 1;
}
static unsigned char openListener(TCPListenState *self)
{
    int result;
    if (self->socket >= 0) return 1;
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
unsigned char TCPListen_Poll(TCPListenState *self, unsigned char pause)
{
    if (pause == 1) return 0;
    switch (self->state) {
    case 9: return 0;
    case 6: return 1;
    case 0: return 0;
    case 8:
        if (closeListener(self) == 1) self->state = 9;
        else return 0;
    case 1:
        if (closeListener(self) == 1) self->state = 2;
        else return 0;
    case 2:
        if (openListener(self) == 1) self->state = 3;
        else return 0;
    case 3:
        if (bindListener(self) == 1) self->state = 4;
        else return 0;
    case 4:
        if (listenListener(self) == 1) self->state = 5;
        else return 0;
    case 5:
        if (acceptListener(self) == 1) return 1;
    }
    return 0;
}

/* ---- PcbListenerLifetime.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Only the listener fields observed in the authoritative lifetime routines. */
C_REGION_END
#pragma cplusplus on
extern "C" {
struct PcbBackupView {
    unsigned char first[4];
    int socket;
    unsigned char remaining[0x22];
};
extern PcbBackupView g_backupData;
int Backup_PublishShadowCopy_Inline(void);
int acClosesocket(int socket);
int TCPConn_LogError(int result, int socket, const char* operation);
void* memset(void* destination, int byte, unsigned long size);
}

struct PcbListener {
    int socket;
    int state;
    int pending;
    int acceptedSocket;
    int addressSize;
    int retries;
    int portCycle;
    int timeout;
    unsigned char addressLength;
    unsigned char addressFamily;
    unsigned short port;
    unsigned int address;
    unsigned char addressTail[8];

    PcbListener();
    ~PcbListener();
    void closeSocket();
};

inline void PcbListener::closeSocket()
{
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
        state = 2;
        pending = 0;
    }
}

PcbListener::~PcbListener()
{
    if (state == 5) {
        g_backupData.socket = socket;
        Backup_PublishShadowCopy_Inline();
    }
    closeSocket();
}

PcbListener::PcbListener()
{
    socket = -1;
    retries = 0;
    state = 2;
    pending = 0;
    timeout = 6000;
    acceptedSocket = -1;
    portCycle = 0;
    addressSize = 16;
    memset(&addressLength, 0, 16);
    addressFamily = 2;
    port = 5000 + portCycle;
    address = 0;
    if (g_backupData.socket != -1) {
        socket = g_backupData.socket;
        state = 5;
        pending = 0;
        timeout = 0;
        g_backupData.socket = -1;
        Backup_PublishShadowCopy_Inline();
    }
}
