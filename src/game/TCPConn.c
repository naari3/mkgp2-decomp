/* TCPConn rx-message peek/consume helpers.
 *
 * role 1 = incoming connection.
 *
 * Each message in the rx buffer is laid out as:
 *   u16 msg_type
 *   u16 msg_size  (includes the 4-byte header)
 *   u8  payload[msg_size - 4]
 */

typedef struct TCPConnRxView {
    int socket;
    unsigned char pad04[4];
    int role;
    unsigned char pad0C[0x18];
    int readPosition;
    int writePosition;
    unsigned char pad2C[0x14];
    unsigned char *buffer;
} TCPConnRxView;

int TCPConn_ConsumeRxMessage(TCPConnRxView *conn) {
    unsigned int avail;
    unsigned short *msgPtr;

    if (conn->role != 1) {
        return 0;
    }
    avail = (conn->writePosition - conn->readPosition) & 0xffff;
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

static inline unsigned short *TCPConn_PeekHeader(TCPConnRxView *conn)
{
    unsigned short avail = conn->writePosition - conn->readPosition;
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

unsigned short TCPConn_PeekRxMessage(TCPConnRxView *conn, unsigned short *out_msgType, void **out_payload) {
    unsigned short *msgPtr;

    if (conn->role != 1) {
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
