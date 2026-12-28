/* TCPConn: one TCP connection of the cabinet link (types/PcbLinkSlot.h). */

#include "game/types/PcbLinkSlot.h"
#include "triforce/acsocket.h"
#include "game/Backup.h"
extern "C" {
#include "game/TCPConn.h"
#include "game/types/PcbListener.h"
#include "game/types/mem_fns.h"
}

typedef struct RecvTimeout { unsigned int seconds, micros; } RecvTimeout;

/* The header in front of each queued message. */

typedef struct TCPMessageHeader {
    unsigned short type;
    unsigned short size;
} TCPMessageHeader;

/* ---- send ---- */

TCPConn::TCPConn() {
    active = 0;
    state = PCBCONN_DISABLED;
}

TCPConn::~TCPConn()
{
    Close();
}

/* Sets up a connection to cabinet `channel` once: an accepted socket
 * (socket >= 0, ACTIVE) or none yet (OPEN, to connect to port 5000 + 8 at
 * the cabinet's address); mode is TCPCONN_SEND or receive. */
void TCPConn::Init(int channel, int socket, int mode)
{
    if (active == 1) {
        return;
    }
    if (socket < 0) {
        state = PCBCONN_OPEN;
    } else {
        state = PCBCONN_ACTIVE;
        acSetTimeOuts(socket, 80000, 80000, 80000);
    }
    buffer = (unsigned char *)TCPConn_AllocTxBuffer(&bufferSize);
    this->socket = socket;
    retry = 0;
    this->channel = channel;
    connectPhase = 0;
    this->mode = mode;
    ioBuffer = (void *)TCPConn_GetChannelDest(channel, mode);
    sendPending = 0;
    recvPending = 0;
    portCycle = 8;
    closeCount = 0;
    cycleEnabled = 1;
    active = 1;
    ResetTransfer();
    memset(&address, 0, sizeof(address));
    address.family = AC_AF_INET;
    address.port = 5000 + portCycle;
    address.addr = PcbIdToIp_GetCached(this->channel);
}

/* Closes the socket (a failed close is tried again on the next calls, 4
 * tries in all), moves to the next lower port (5008 down to 5000, then
 * round again) and waits 5 polls before connecting again; the 16th close
 * gives up (PCBCONN_OVER). */
inline void TCPConn::CloseSocket()
{
    int result;
    if (active != 0) {
        if (socket >= 0) {
            result = acClosesocket(socket);
            if (result < 0) {
                TCPConn_LogError(result, socket, "close");
                ++retry;
                if (retry < 4) {
                    return;
                }
            }
            if (cycleEnabled != 0) {
                if (--portCycle < 0) {
                    portCycle = 8;
                }
                address.port = 5000 + portCycle;
            }
            cycleEnabled = 1;
            socket = -1;
            retry = 0;
            countdown = 5;
            state = PCBCONN_WAIT;
            if (++closeCount >= 16) {
                state = PCBCONN_OVER;
            }
        }
    }
}

void TCPConn::Close()
{
    if (active != 0) {
        CloseSocket();
        TCPConn_FreeTxBuffer(buffer);
        buffer = 0;
        active = 0;
    }
}

/* Runs the connection's states as far as they go this frame (close, wait
 * 5 ticks, open, connect); 1 while it is connected. */
unsigned char TCPConn::Poll(unsigned char tick)
{
    if (active == 0) return 0;
    switch (state) {
    case PCBCONN_ACTIVE: return 1;
    case PCBCONN_CUTTING: return 0;
    case PCBCONN_OVER: return 0;
    case PCBCONN_CLOSE:
        if (PollClose() == 1) state = PCBCONN_WAIT;
        else return 0;
    case PCBCONN_WAIT:
        if (tick == 1 && --countdown <= 0) state = PCBCONN_OPEN;
        else return 0;
    case PCBCONN_OPEN:
        if (PollOpen() == 1) state = PCBCONN_CONNECT;
        else return 0;
    case PCBCONN_CONNECT:
        if (PollConnect() == 1) return 1;
        break;
    default: break;
    }
    return 0;
}

/* Marks a TCP connection as resetting and seeds the retry/timeout counter
 * based on whether the global game timer has expired.
 *
 * PCBCONN_OVER stays as it is, any other state goes to PCBCONN_CLOSE.
 * closeCount: 0xF while the
 * timer still runs, 0 once it has expired .
 *
 * Returns 1 on successful reset, 0 when the connection is already terminal.
 */
int TCPConn::Reset() {
    int ret;
    unsigned char timerRunning;

    if (state == PCBCONN_OVER) {
        ret = 0;
    } else {
        state = PCBCONN_CLOSE;
        timerRunning = (unsigned char)GlobalTimer_IsRunning();
        if (timerRunning) {
            closeCount = 0;
        } else {
            closeCount = 0xF;
        }
        ret = 1;
    }
    return ret;
}

int TCPConn::RecycleIfOver()
{
    if (state != PCBCONN_OVER) {
        return 0;
    }

    state = PCBCONN_OPEN;
    closeCount = 0;
    return 1;
}

/* Appends a message (a 4-byte header: type, size with the header, then
 * length bytes) to the send buffer. 0 on a receive connection or when the
 * buffer has no room. */
int TCPConn::EnqueueMessage(unsigned short type, unsigned short length, const void* source)
{
    unsigned short total;
    TCPMessageHeader* header;

    if (mode != TCPCONN_SEND) {
        return 0;
    }
    if (length != 0 && source == 0) {
        return 0;
    }
    total = length + sizeof(TCPMessageHeader);
    if (total >= bufferSize - sendWritePosition) {
        return 0;
    }
    header = (TCPMessageHeader*)(buffer + sendWritePosition);
    header->type = type;
    header->size = total;
    if (length != 0) {
        memcpy(header + 1, source, length);
    }
    headerPosition = sendWritePosition;
    sendWritePosition += total;
    headerActive = 1;
    return 1;
}

/* The message at the read position once all of it (its length is the
 * second halfword) has arrived and its type is not 0; else 0. */
inline unsigned short *TCPConn::PeekHeader()
{
    unsigned short avail = recvWritePosition - readPosition;
    unsigned short *msgPtr = (unsigned short *)(buffer + readPosition);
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

/* The message at the head of the receive buffer, left in place: its type
 * and payload, and the payload's length; 0 when not receiving or nothing is
 * there. */
unsigned short TCPConn::PeekRxMessage(unsigned short *out_msgType, unsigned char **out_payload) {
    unsigned short *msgPtr;

    if (mode != TCPCONN_RECV) {
        return 0;
    }
    msgPtr = PeekHeader();
    if (msgPtr == (unsigned short *)0) {
        return 0;
    }
    if (out_msgType) {
        *out_msgType = *msgPtr;
    }
    if (out_payload) {
        *out_payload = (unsigned char *)(msgPtr + 2);  /* past the type and length halfwords */
    }
    return msgPtr[1] - 4;
}

/* TCPConn rx-message peek/consume helpers.
 *
 * role 1 = incoming connection.
 *
 * Each message in the rx buffer is laid out as:
 *   u16 msg_type
 *   u16 msg_size  (includes the 4-byte header)
 *   u8  payload[msg_size - 4]
 */
unsigned char TCPConn::ConsumeRxMessage() {
    unsigned int avail;
    unsigned short *msgPtr;

    if (mode != TCPCONN_RECV) {
        return 0;
    }
    avail = (recvWritePosition - readPosition) & 0xffff;
    msgPtr = (unsigned short *)(buffer + readPosition);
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
    readPosition += msgPtr[1];
    return 1;
}

static inline unsigned int TCPConn_SelectMask(unsigned int bit)
{
    return ((bit << 24) & 0xFF000000U) | ((bit << 8) & 0x00FF0000U)
         | ((bit >> 8) & 0x0000FF00U) | ((bit >> 24) & 0x000000FFU);
}

/* FD_SET: marks a socket in a select set. */
static inline void TCPConn_FdSet(unsigned int *set, int socket)
{
    unsigned int index = (unsigned int)socket >> 5;
    unsigned int mask = TCPConn_SelectMask(1U << (socket & 31));
    set[index] |= mask;
}

/* select() on one socket with a zero timeout; the receive and send paths
 * share it (one zero initialiser in .sbss2). */
static inline unsigned char TCPConn_SelectReady(int socket, int write)
{
    unsigned int set[8];
    RecvTimeout timeout = {0, 0};
    int result;
    unsigned char ready = 0;
    if (socket < 0) return ready;
    memset(set, 0, sizeof(set));
    TCPConn_FdSet(set, socket);
    result = write ? acSelect(socket + 1, 0, set, 0, &timeout) : acSelect(socket + 1, set, 0, 0, &timeout);
    if (result < 0) {
        TCPConn_LogError(result, socket, "select");
        ready = 0;
    } else if ((set[(unsigned int)socket >> 5] & TCPConn_SelectMask(1U << (socket & 31))) == 0) {
        ready = 0;
    } else {
        ready = 1;
    }
    return ready;
}

static inline unsigned char TCPConn_Writable(int socket) { return TCPConn_SelectReady(socket, 1); }

/* Sends the buffered messages when the socket is writable and the last
 * send is done; a frame with no message sends an empty one (type 0xFFFF).
 * 1 when a send was started. */
int TCPConn::PollSend()
{
    unsigned short *header;
    if (mode != TCPCONN_SEND) return 0;
    if (socket < 0) return 0;
    if (buffer == 0) return 0;
    if (sendPending == 1) return 0;
    if (state != PCBCONN_ACTIVE) return 0;
    if (headerActive == 0 && mode == TCPCONN_SEND &&
        bufferSize - sendWritePosition > 4) {
        header = (unsigned short *)(buffer + sendWritePosition);
        header[0] = 0xFFFF;
        header[1] = 4;
        headerPosition = sendWritePosition;
        sendWritePosition += 4;
        headerActive = 1;
    }
    headerActive = 0;
    if (TCPConn_Writable(socket) == 0) return 0;
    AcSock_WriteTxBuf(buffer, (unsigned int)ioBuffer, sendWritePosition);
    acSend(socket, (unsigned int)ioBuffer, sendWritePosition, 0);
    sendWritePosition = 0;
    headerPosition = 0;
    sendPending = 1;
    return 1;
}

/* ---- TCPConnPoll: steps ---- */

/* Wait for and consume a pending TCP acknowledgement, 0x80086CCC..0x80086D6C. */
int TCPConn::TryReceiveAck()
{
    int tries;
    int result;

    if (sendPending == 0) {
        return 0;
    }
    tries = 0;
    while (acPollResponse(socket) != 1) {
        if (++tries > 0x800) {
            return 0;
        }
    }
    result = acReadResponse(socket);
    if (result < 0) {
        TCPConn_LogError(result, socket, "send");
        return 0;
    }
    sendPending = 0;
    return 1;
}

/* Back to an empty receive and send state, for a new connection. */
void TCPConn::ResetTransfer() {
    unused1C = 1;
    recvRetries = -1;
    readPosition = 0;
    recvWritePosition = 0;
    sendWritePosition = 0;
    headerPosition = 0;
    headerActive = 0;
}

/* The three steps of Poll. Their error strings lie in .sdata2 in the
 * reverse of this order (connect, close, open; after "select", before "send"),
 * because the functions are generated last to first. They are ordinary
 * functions: the compiler numbers a string when it compiles the function
 * that holds it. -inline auto puts every one into Poll and
 * the linker drops the unused copies. */
unsigned char TCPConn::PollOpen()
{
    if (socket >= 0) return 1;
    if ((socket = acSocket(2, 1, 0)) < 0) {
        TCPConn_LogError(socket, 0, "open");
        return 0;
    }
    acSetTimeOuts(socket, 6000, 6000, 6000);
    connectPhase = 0;
    retry = 0;
    ResetTransfer();
    return 1;
}

/* CloseSocket, with a result: 1 once closed (or with no socket), 0 while a
 * failed close is retried, after the 16th close or when not set up. */
unsigned char TCPConn::PollClose()
{
    int result;
    if (active == 0) return 0;
    if (socket < 0) return 1;
    result = acClosesocket(socket);
    if (result < 0) {
        TCPConn_LogError(result, socket, "close");
        ++retry;
        if (retry < 4) return 0;
    }
    if (cycleEnabled != 0) {
        if (--portCycle < 0) portCycle = 8;
        address.port = 5000 + portCycle;
    }
    cycleEnabled = 1;
    socket = -1;
    retry = 0;
    countdown = 5;
    state = PCBCONN_WAIT;
    if (++closeCount >= 16) {
        state = PCBCONN_OVER;
        return 0;
    }
    return 1;
}

/* Connects the socket a poll at a time: 1 once the connection is up
 * (ACTIVE, staying on this port), 0 while it waits or after a failure
 * (CLOSE). */
unsigned char TCPConn::PollConnect()
{
    int result;
    if (socket < 0) return 0;
    if (state == PCBCONN_ACTIVE) return 1;
    if (connectPhase == 0) {
        acConnect(socket, &address, sizeof(address));
        ++connectPhase;
    }
    if (connectPhase == 1) {
        if (acPollResponse(socket) == 1) {
            result = acReadResponse(socket);
            if (result < 0) {
                TCPConn_LogError(result, socket, "connect");
                state = PCBCONN_CLOSE;
                return 0;
            }
            acSetTimeOuts(socket, 80000, 80000, 80000);
            state = PCBCONN_ACTIVE;
            cycleEnabled = 0;
            ResetTransfer();
            return 1;
        }
    }
    return 0;
}

/* ---- receive ---- */

static inline unsigned char TCPConn_Readable(int socket) { return TCPConn_SelectReady(socket, 0); }

/* Moves the unread bytes to the front of the buffer and starts a receive
 * into the rest when the socket has data (180 frames without any cut the
 * connection). */
int TCPConn::PollRecv()
{
    int result;
    if (mode != TCPCONN_RECV) return 0;
    if (socket < 0) return 0;
    if (buffer == 0) return 0;
    if (state != PCBCONN_ACTIVE) return 0;
    if (recvPending == 1) return 0;
    memcpy(buffer, buffer + readPosition,
           recvWritePosition - readPosition);
    recvWritePosition -= readPosition;
    readPosition = 0;
    if (TCPConn_Readable(socket) == 0) {
        if (++recvRetries >= 180) state = PCBCONN_CUTTING;
        return 0;
    }
    result = acRecv(socket, (unsigned int)ioBuffer,
                    bufferSize - recvWritePosition, 0);
    recvPending = 1;
    return result;
}

/* Waits for the receive started by PollRecv and appends what came to the
 * buffer (ended by an empty header). The other side closing (0 bytes) or
 * 180 failures in a row cut the connection. The byte count, or 0 when no
 * receive was pending. */
int TCPConn::PollRecvComplete()
{
    int received;
    unsigned short *header;
    if (recvPending == 0) return 0;
    while (acPollResponse(socket) != 1) {}
    received = acReadResponse(socket);
    if (received > 0) {
        AcSock_ReadRxBuf((unsigned int)ioBuffer, buffer + recvWritePosition, received);
    }
    if (received == 0) {
        state = PCBCONN_CUTTING;
    } else if (received < 0) {
        if (++recvRetries >= 180) state = PCBCONN_CUTTING;
    } else {
        recvWritePosition += received;
        recvRetries = -1;
    }
    header = (unsigned short *)(buffer + recvWritePosition);
    header[0] = 0;
    header[1] = 0;
    recvPending = 0;
    return received;
}

const char *TCPConn::GetStateName()
{
    return PcbConnStateIdToName(state);
}
