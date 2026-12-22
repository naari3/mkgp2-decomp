/* PcbConn: one TCP connection of the cabinet link (former units joined by
 * tools/join_units.py; the block comments name them). The C functions take
 * the connection as TCPConn (types/PcbLinkSlot.h); the C++ destructor's
 * class PcbConn below still spells the same layout with its own names. */

#include "game/types/PcbLinkSlot.h"

/* ---- PcbConn_GetStateName.c ---- */
extern const char *PcbConnStateIdToName(int state_id);

const char *PcbConn_GetStateName(TCPConn *self)
{
    return PcbConnStateIdToName(self->state);
}

/* ---- TCPConnRecv.c ---- */
#pragma push
#pragma use_lmw_stmw on
/* Observed receive fields only; no complete TCPConn layout is claimed. */

typedef struct RecvTimeout { unsigned int seconds, micros; } RecvTimeout;
extern unsigned int lbl_806DCF10;
extern unsigned int lbl_806DCF14;
extern int acPollResponse(int socket);
extern int acReadResponse(int socket);
extern int AcSock_ReadRxBuf(const void *source, void *destination, int length);
extern int acSelect(int count, void *readSet, void *writeSet, void *exceptSet,
                    RecvTimeout *timeout);
extern int acRecv(int socket, void *destination, int length, int flags);
extern int TCPConn_LogError(int result, int socket, const char *operation);
extern void *memcpy(void *destination, const void *source, unsigned long length);
extern void *memset(void *destination, int fill, unsigned long length);

int TCPConn_PollRecvComplete(TCPConn *self)
{
    int received;
    unsigned short *header;
    if (self->recvPending == 0) return 0;
    while (acPollResponse(self->socket) != 1) {}
    received = acReadResponse(self->socket);
    if (received > 0) {
        AcSock_ReadRxBuf(self->ioBuffer, self->buffer + self->recvWritePosition, received);
    }
    if (received == 0) {
        self->state = 0;
    } else if (received < 0) {
        if (++self->recvRetries >= 180) self->state = 0;
    } else {
        self->recvWritePosition += received;
        self->recvRetries = -1;
    }
    header = (unsigned short *)(self->buffer + self->recvWritePosition);
    header[0] = 0;
    header[1] = 0;
    self->recvPending = 0;
    return received;
}

static inline unsigned int TCPConn_SelectMask(unsigned int bit)
{
    return ((bit << 24) & 0xFF000000U) | ((bit << 8) & 0x00FF0000U)
         | ((bit >> 8) & 0x0000FF00U) | ((bit >> 24) & 0x000000FFU);
}

static inline void TCPConn_AddReadSocket(unsigned int *set, int socket)
{
    unsigned int index = (unsigned int)socket >> 5;
    unsigned int mask = TCPConn_SelectMask(1U << (socket & 31));
    set[index] |= mask;
}

static inline unsigned char TCPConn_Readable(int socket)
{
    unsigned int set[8];
    RecvTimeout timeout;
    int result;
    unsigned char ready = 0;
    timeout.seconds = lbl_806DCF10;
    timeout.micros = lbl_806DCF14;
    if (socket < 0) return ready;
    {
        memset(set, 0, sizeof(set));
        TCPConn_AddReadSocket(set, socket);
        result = acSelect(socket + 1, set, 0, 0, &timeout);
        if (result < 0) {
            TCPConn_LogError(result, socket, "select");
            ready = 0;
        } else if ((set[(unsigned int)socket >> 5] & TCPConn_SelectMask(1U << (socket & 31))) == 0) {
            ready = 0;
        } else {
            ready = 1;
        }
    }
    return ready;
}

int TCPConn_PollRecv(TCPConn *self)
{
    int result;
    if (self->mode != 1) return 0;
    if (self->socket < 0) return 0;
    if (self->buffer == 0) return 0;
    if (self->state != 6) return 0;
    if (self->recvPending == 1) return 0;
    memcpy(self->buffer, self->buffer + self->readPosition,
           self->recvWritePosition - self->readPosition);
    self->recvWritePosition -= self->readPosition;
    self->readPosition = 0;
    if (TCPConn_Readable(self->socket) == 0) {
        if (++self->recvRetries >= 180) self->state = 0;
        return 0;
    }
    result = acRecv(self->socket, self->ioBuffer,
                    self->bufferSize - self->recvWritePosition, 0);
    self->recvPending = 1;
    return result;
}
#pragma pop

/* ---- TCPConnPoll.c: steps ---- */
extern int acClosesocket(int socket);
extern int acSocket(int family, int type, int protocol);
extern int acSetTimeOuts(int socket, int send, int receive, int connect);
extern int acConnect(int socket, const void* address, int length);
extern int acPollResponse(int socket);
extern int acReadResponse(int socket);
extern int TCPConn_LogError(int result, int socket, const char* message);


/* The three steps of TCPConn_Poll, in the order of their error strings in
 * .sdata2 (connect, close, open; after "select", before "send"). They are
 * ordinary functions: the compiler numbers a string when it compiles the
 * function that holds it. -inline auto puts every one into TCPConn_Poll and
 * the linker drops the unused copies. */
static unsigned char TCPConn_PollConnect(TCPConn* self)
{
    int result;
    if (self->socket < 0) return 0;
    if (self->state == 6) return 1;
    if (self->connectPhase == 0) {
        acConnect(self->socket, &self->addressLength, 16);
        ++self->connectPhase;
    }
    if (self->connectPhase == 1) {
        if (acPollResponse(self->socket) == 1) {
            result = acReadResponse(self->socket);
            if (result < 0) {
                TCPConn_LogError(result, self->socket, "connect");
                self->state = 1;
                return 0;
            }
            acSetTimeOuts(self->socket, 80000, 80000, 80000);
            self->state = 6;
            self->cycleEnabled = 0;
            self->unused1C = 1;
            self->recvRetries = -1;
            self->readPosition = 0;
            self->recvWritePosition = 0;
            self->sendWritePosition = 0;
            self->headerPosition = 0;
            self->headerActive = 0;
            return 1;
        }
    }
    return 0;
}

static unsigned char TCPConn_PollClose(TCPConn* self)
{
    int result;
    if (self->active == 0) return 0;
    if (self->socket < 0) return 1;
    result = acClosesocket(self->socket);
    if (result < 0) {
        TCPConn_LogError(result, self->socket, "close");
        ++self->retry;
        if (self->retry < 4) return 0;
    }
    if (self->cycleEnabled != 0) {
        if (--self->portCycle < 0) self->portCycle = 8;
        self->port = 5000 + self->portCycle;
    }
    self->cycleEnabled = 1;
    self->socket = -1;
    self->retry = 0;
    self->countdown = 5;
    self->state = 9;
    if (++self->closeCount >= 16) {
        self->state = 10;
        return 0;
    }
    return 1;
}

static unsigned char TCPConn_PollOpen(TCPConn* self)
{
    if (self->socket >= 0) return 1;
    if ((self->socket = acSocket(2, 1, 0)) < 0) {
        TCPConn_LogError(self->socket, 0, "open");
        return 0;
    }
    acSetTimeOuts(self->socket, 6000, 6000, 6000);
    self->connectPhase = 0;
    self->retry = 0;
    self->unused1C = 1;
    self->recvRetries = -1;
    self->readPosition = 0;
    self->recvWritePosition = 0;
    self->sendWritePosition = 0;
    self->headerPosition = 0;
    self->headerActive = 0;
    return 1;
}


/* ---- PcbConn_TryReceiveAck.c ---- */
#pragma push
#pragma exceptions off
#pragma readonly_strings on
/* Wait for and consume a pending TCP acknowledgement, 0x80086CCC..0x80086D6C. */


extern int acPollResponse(int socket);
extern int acReadResponse(int socket);
extern int TCPConn_LogError(int result, int socket, const char *message);

#pragma exceptions on
int PcbConn_TryReceiveAck(TCPConn *conn)
{
    int tries;
    int result;

    if (conn->sendPending == 0) {
        return 0;
    }
    tries = 0;
    while (acPollResponse(conn->socket) != 1) {
        if (++tries > 0x800) {
            return 0;
        }
    }
    result = acReadResponse(conn->socket);
    if (result < 0) {
        TCPConn_LogError(result, conn->socket, "send");
        return 0;
    }
    conn->sendPending = 0;
    return 1;
}
#pragma pop

/* ---- TCPConnSend.c ---- */
#pragma push
#pragma use_lmw_stmw on
/* Only fields observed by the send path are modeled. */

extern unsigned int lbl_806DCF10;
extern unsigned int lbl_806DCF14;
extern int acSend(int socket, const void *source, int length, int flags);
extern int AcSock_WriteTxBuf(const void *source, void *destination, int length);
extern int TCPConn_LogError(int result, int socket, const char *operation);
extern void *memset(void *destination, int fill, unsigned long length);

static inline unsigned int TCPConn_SendMask(unsigned int bit)
{
    return ((bit << 24) & 0xFF000000U) | ((bit << 8) & 0x00FF0000U)
         | ((bit >> 8) & 0x0000FF00U) | ((bit >> 24) & 0x000000FFU);
}

static inline void TCPConn_AddWriteSocket(unsigned int *set, int socket)
{
    unsigned int index = (unsigned int)socket >> 5;
    unsigned int mask = TCPConn_SendMask(1U << (socket & 31));
    set[index] |= mask;
}

static inline unsigned char TCPConn_Writable(int socket)
{
    unsigned int set[8];
    RecvTimeout timeout;
    int result;
    unsigned char ready = 0;
    timeout.seconds = lbl_806DCF10;
    timeout.micros = lbl_806DCF14;
    if (socket < 0) return ready;
    memset(set, 0, sizeof(set));
    TCPConn_AddWriteSocket(set, socket);
    result = acSelect(socket + 1, 0, set, 0, &timeout);
    if (result < 0) {
        TCPConn_LogError(result, socket, "select");
        ready = 0;
    } else if ((set[(unsigned int)socket >> 5] & TCPConn_SendMask(1U << (socket & 31))) == 0) {
        ready = 0;
    } else {
        ready = 1;
    }
    return ready;
}

int TCPConn_PollSend(TCPConn *self)
{
    unsigned short *header;
    if (self->mode != 0) return 0;
    if (self->socket < 0) return 0;
    if (self->buffer == 0) return 0;
    if (self->sendPending == 1) return 0;
    if (self->state != 6) return 0;
    if (self->headerActive == 0 && self->mode == 0 &&
        self->bufferSize - self->sendWritePosition > 4) {
        header = (unsigned short *)(self->buffer + self->sendWritePosition);
        header[0] = 0xFFFF;
        header[1] = 4;
        self->headerPosition = self->sendWritePosition;
        self->sendWritePosition += 4;
        self->headerActive = 1;
    }
    self->headerActive = 0;
    if (TCPConn_Writable(self->socket) == 0) return 0;
    AcSock_WriteTxBuf(self->buffer, self->ioBuffer, self->sendWritePosition);
    acSend(self->socket, self->ioBuffer, self->sendWritePosition, 0);
    self->sendWritePosition = 0;
    self->headerPosition = 0;
    self->sendPending = 1;
    return 1;
}
#pragma pop

/* ---- TCPConn.c ---- */
#pragma push
#pragma exceptions off
/* TCPConn rx-message peek/consume helpers.
 *
 * role 1 = incoming connection.
 *
 * Each message in the rx buffer is laid out as:
 *   u16 msg_type
 *   u16 msg_size  (includes the 4-byte header)
 *   u8  payload[msg_size - 4]
 */


int TCPConn_ConsumeRxMessage(TCPConn *conn) {
    unsigned int avail;
    unsigned short *msgPtr;

    if (conn->mode != 1) {
        return 0;
    }
    avail = (conn->recvWritePosition - conn->readPosition) & 0xffff;
    msgPtr = (unsigned short *)(conn->buffer + conn->readPosition);
    if (avail < 4) {
        msgPtr = (unsigned short *)0;
    } else if (avail < msgPtr[1]) {
        msgPtr = (unsigned short *)0;
    } else if (*msgPtr == 0) {
        msgPtr = (unsigned short *)0;
    }
    if (msgPtr == (unsigned short *)0) {
        return 0;
    }
    conn->readPosition += msgPtr[1];
    return 1;
}

static inline unsigned short *TCPConn_PeekHeader(TCPConn *conn)
{
    unsigned short avail = conn->recvWritePosition - conn->readPosition;
    unsigned short *msgPtr = (unsigned short *)(conn->buffer + conn->readPosition);
    if (avail < 4) {
        return (unsigned short *)0;
    }
    if (avail < msgPtr[1]) {
        return (unsigned short *)0;
    }
    if (*msgPtr == 0) {
        return (unsigned short *)0;
    }
    return msgPtr;
}

unsigned short TCPConn_PeekRxMessage(TCPConn *conn, unsigned short *out_msgType, void **out_payload) {
    unsigned short *msgPtr;

    if (conn->mode != 1) {
        return 0;
    }
    msgPtr = TCPConn_PeekHeader(conn);
    if (msgPtr == (unsigned short *)0) {
        return 0;
    }
    if (out_msgType) {
        *out_msgType = *msgPtr;
    }
    if (out_payload) {
        *out_payload = msgPtr + 2;
    }
    return msgPtr[1] - 4;
}
#pragma pop

/* ---- TCPConnEnqueue.c ---- */
extern void* memcpy(void* destination, const void* source, unsigned long length);

/* Only fields observed by the enqueue routine. */

typedef struct TCPMessageHeader {
    unsigned short type;
    unsigned short size;
} TCPMessageHeader;

int TCPConn_EnqueueMessage(TCPConn* self, unsigned short type,
                          unsigned short length, const void* source)
{
    unsigned short total;
    TCPMessageHeader* header;

    if (self->mode != 0) {
        return 0;
    }
    if (length != 0 && source == 0) {
        return 0;
    }
    total = length + sizeof(TCPMessageHeader);
    if (total >= self->bufferSize - self->sendWritePosition) {
        return 0;
    }
    header = (TCPMessageHeader*)(self->buffer + self->sendWritePosition);
    header->type = type;
    header->size = total;
    if (length != 0) {
        memcpy(header + 1, source, length);
    }
    self->headerPosition = self->sendWritePosition;
    self->sendWritePosition += total;
    self->headerActive = 1;
    return 1;
}

/* ---- PcbConn_RecycleIfOver.c ---- */
#pragma push
#pragma exceptions off

int PcbConn_RecycleIfOver(TCPConn *conn)
{
    if (conn->state != 10) {
        return 0;
    }

    conn->state = 2;
    conn->closeCount = 0;
    return 1;
}
#pragma pop

/* ---- TCPConn_Reset.c ---- */
#pragma push
#pragma exceptions off
/* TCPConn_Reset @ 0x80087170 (size 0x68)
 *
 * Marks a TCP connection as resetting and seeds the retry/timeout counter
 * based on whether the global game timer has expired.
 *
 * state: 10 = closed/terminal, 1 = resetting. portCycle: 0xF while the
 * timer still runs, 0 once it has expired (TCPConnCloseInit's name).
 *
 * Returns 1 on successful reset, 0 when the connection is already terminal.
 */


extern unsigned int IsGlobalTimerExpired(void);

#pragma exceptions on
int TCPConn_Reset(TCPConn *conn) {
    int ret;
    unsigned char timerExpired;

    if (conn->state == 10) {
        ret = 0;
    } else {
        conn->state = 1;
        timerExpired = (unsigned char)IsGlobalTimerExpired();
        if (timerExpired) {
            conn->closeCount = 0;
        } else {
            conn->closeCount = 0xF;
        }
        ret = 1;
    }
    return ret;
}
#pragma pop

/* ---- TCPConnPoll.c ---- */
/* Only fields observed in the polling state machine are modeled here. */

unsigned char TCPConn_Poll(TCPConn* self, unsigned char tick)
{
    if (self->active == 0) return 0;
    switch (self->state) {
    case 6: return 1;
    case 0: return 0;
    case 10: return 0;
    case 1:
        if (TCPConn_PollClose(self) == 1) self->state = 9;
        else return 0;
    case 9:
        if (tick == 1 && --self->countdown <= 0) self->state = 2;
        else return 0;
    case 2:
        if (TCPConn_PollOpen(self) == 1) self->state = 7;
        else return 0;
    case 7:
        if (TCPConn_PollConnect(self) == 1) return 1;
        break;
    default: break;
    }
    return 0;
}

/* ---- TCPConnCloseInit.c ---- */
extern void* memset(void* destination, int value, unsigned long size);

/* Observed TCP connection fields, not a complete runtime class declaration. */

extern int acClosesocket(int socket);
extern int acSetTimeOuts(int socket, int send, int receive, int connect);
extern int TCPConn_LogError(int result, int socket, const char* message);
extern int TCPConn_FreeTxBuffer(void* buffer);
extern void* TCPConn_AllocTxBuffer(int* size);
extern void *TCPConn_GetChannelDest(int channel, int mode);
extern unsigned int PcbIdToIp_GetCached(int channel);

static inline void TCPConn_CloseSocket(TCPConn* self)
{
    int result;
    if (self->active != 0) {
        if (self->socket >= 0) {
            result = acClosesocket(self->socket);
            if (result < 0) {
                TCPConn_LogError(result, self->socket, "close");
                ++self->retry;
                if (self->retry < 4) {
                    return;
                }
            }
            if (self->cycleEnabled != 0) {
                if (--self->portCycle < 0) {
                    self->portCycle = 8;
                }
                self->port = 5000 + self->portCycle;
            }
            self->cycleEnabled = 1;
            self->socket = -1;
            self->retry = 0;
            self->countdown = 5;
            self->state = 9;
            if (++self->closeCount >= 16) {
                self->state = 10;
            }
        }
    }
}

void TCPConn_Close(TCPConn* self)
{
    if (self->active != 0) {
        TCPConn_CloseSocket(self);
        TCPConn_FreeTxBuffer(self->buffer);
        self->buffer = 0;
        self->active = 0;
    }
}

void TCPConn_Init(TCPConn* self, int channel, int socket, int mode)
{
    if (self->active == 1) {
        return;
    }
    if (socket < 0) {
        self->state = 2;
    } else {
        self->state = 6;
        acSetTimeOuts(socket, 80000, 80000, 80000);
    }
    self->buffer = TCPConn_AllocTxBuffer(&self->bufferSize);
    self->socket = socket;
    self->retry = 0;
    self->channel = channel;
    self->connectPhase = 0;
    self->mode = mode;
    self->ioBuffer = TCPConn_GetChannelDest(channel, mode);
    self->sendPending = 0;
    self->recvPending = 0;
    self->portCycle = 8;
    self->closeCount = 0;
    self->cycleEnabled = 1;
    self->active = 1;
    self->unused1C = 1;
    self->recvRetries = -1;
    self->readPosition = 0;
    self->recvWritePosition = 0;
    self->sendWritePosition = 0;
    self->headerPosition = 0;
    self->headerActive = 0;
    memset(&self->addressLength, 0, 16);
    self->addressFamily = 2;
    self->port = 5000 + self->portCycle;
    self->address = PcbIdToIp_GetCached(self->channel);
}

/* ---- PcbConn_Close.cpp ---- */
#pragma push
#pragma cplusplus on
/* TCP connection destructor, 0x80087760..0x80087880. */

extern "C" {
int acClosesocket(int socket);
int TCPConn_LogError(int result, int socket, const char *message);
int TCPConn_FreeTxBuffer(void *buffer);
}

class PcbConn {
public:
    ~PcbConn();

    inline void CloseSocket()
    {
        int result;

        if (m_active != 0) {
            if (m_socket >= 0) {
                result = acClosesocket(m_socket);
                if (result < 0) {
                    TCPConn_LogError(result, m_socket, "close");
                    ++m_retry;
                    if (m_retry < 4) {
                        return;
                    }
                }
                if (m_cycleEnabled != 0) {
                    if (--m_portCycle < 0) {
                        m_portCycle = 8;
                    }
                    m_port = 5000 + m_portCycle;
                }
                m_cycleEnabled = 1;
                m_socket = -1;
                m_retry = 0;
                m_countdown = 5;
                m_state = 9;
                if (++m_closeCount >= 16) {
                    m_state = 10;
                }
            }
        }
    }

    inline void Close()
    {
        if (m_active != 0) {
            CloseSocket();
            TCPConn_FreeTxBuffer(m_buffer);
            m_buffer = 0;
            m_active = 0;
        }
    }

    int m_socket;
    int m_retry;
    int m_mode;
    int m_state;
    int m_countdown;
    unsigned char pad_14[0x20];
    int m_portCycle;
    int m_closeCount;
    unsigned char m_cycleEnabled;
    unsigned char m_field3D;
    unsigned char m_active;
    unsigned char m_pad3F;
    void *m_buffer;
    unsigned char pad_44[0xE];
    unsigned short m_port;
};

PcbConn::~PcbConn()
{
    Close();
}
#pragma pop

/* ---- PcbConn_MarkDisabled.c ---- */
#pragma push
#pragma exceptions off

void PcbConn_MarkDisabled(TCPConn *conn) {
    conn->active = 0;
    conn->state = 11;
}
#pragma pop
