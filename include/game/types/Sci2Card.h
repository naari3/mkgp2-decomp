#ifndef GAME_TYPES_SCI2CARD_H
#define GAME_TYPES_SCI2CARD_H

/* Sci2Card: the card reader link on SCI2 (game/Sci2Card.cpp). C units see
 * the fields only and call the methods by their C names (Sci2Card_SendCmdPing
 * and so on, with the record as the first argument). The method names are
 * guesses; the inline methods are C++ and
 * use the UART declarations below. */
#ifdef __cplusplus
/* The UART functions (triforce/amuart.c) as Sci2Port and Sci2Card's inlines
 * call them: triforce/amuart.h takes long and long * (these pass an int *) and
 * does not declare AmUart_Open1. AllocArray takes unsigned int here:
 * MemoryManager_Alloc.h's unsigned long changes Sci2Port's inline
 * constructor. */
extern "C" {
void *AllocArray(unsigned int size);
void MemoryManager_Free(void *ptr);
void *memset(void *dst, int val, unsigned int n);
int AmUart_SetMaxRead(int ch, unsigned short max);
int AmUart_Close1(void);
int AmUart_PutByte(int ch, unsigned char c);
int AmUart_GetRxCount(int ch, int *count);
unsigned char AmUart_GetByte(int ch);
int AmUart_Open1(unsigned char *rxBuf, unsigned short rxSize, unsigned char *txBuf,
                unsigned short txSize, void *port);
}
#include "game/Debug.h"
#include "game/types/Sci2Port.h"
#else
struct Sci2Port;
#endif

/* Sci2Card::m_state, the steps of one command exchange (Sci2Card::Tick). */
enum Sci2CardState {
    SCI2CARD_IDLE = 0,      /* no command running; the senders accept one */
    SCI2CARD_SEND = 1,      /* send the queued frame */
    SCI2CARD_WAIT_ACK = 2,  /* wait for ACK (0x06); anything else resends */
    SCI2CARD_SEND_ENQ = 3,  /* ask for the reply (ENQ, 0x05) */
    SCI2CARD_RECV = 4,      /* read the reply; status "03" (busy) asks again */
    SCI2CARD_HALTED = 5     /* treated as idle; nothing sets it */
};

/* Control bytes of the reader's frames: STX len cmd 0 0 0 data... ETX sum. */
enum Sci2CardCtrl {
    SCI2_STX = 0x02,
    SCI2_ETX = 0x03,
    SCI2_ENQ = 0x05,
    SCI2_ACK = 0x06
};

/* The command byte of each sender (Sci2Card::BuildPacket's subCmd). */
enum Sci2CardCmd {
    SCI2CMD_RETRY = 0x10,       /* SendCmdRetry */
    SCI2CMD_SPACE = 0x20,       /* SendCmdSpace */
    SCI2CMD_OPTIONS = 0x33,     /* SendCmdOptions */
    SCI2CMD_PING = 0x40,        /* SendCmdPing (status) */
    SCI2CMD_TRACK_WRITE = 0x53, /* SendTrackData */
    SCI2CMD_PRINT = 0x7A,       /* SendCmdPrint */
    SCI2CMD_REGISTER = 0x7C,    /* SendCmdRegister */
    SCI2CMD_LED = 0x7D,         /* SendCmdLedSet */
    SCI2CMD_EJECT = 0x80,       /* Eject */
    SCI2CMD_RESET = 0xA0,       /* SendCmdReset */
    SCI2CMD_CLEANING = 0xB0     /* SendCmdCleaning */
};

typedef struct Sci2Card {
#ifdef __cplusplus
    Sci2Card();
    void AllocAndOpenSci2();
    unsigned char BuildPacket(unsigned char *buf, int *outLen, unsigned char frameType,
                              unsigned char subCmd, unsigned char *data, int dataLen);
    void Tick();
    unsigned char SendCmdPing();
    unsigned char SendCmdPrint(int len, const void *text);
    unsigned char SendCmdReset();
    unsigned char SendCmdLedSet(int last, int first);
    unsigned char SendCmdRegister(const char *name, unsigned char kind, unsigned char flagA,
                                  unsigned char flagB);
    int SendTrackData(const void *data, int len, unsigned char track);
    void GetResponsePayload(void *payload);
    unsigned char ForceFailState();
    unsigned char SendCmdOptions(unsigned char read, unsigned char option);
    unsigned char SendCmdCleaning();
    unsigned int Eject();
    unsigned char SendCmdSpace();
    unsigned char SendCmdRetry(unsigned char flag);
    unsigned char GetResponseStatus(unsigned char *status1, unsigned char *status2,
                                    unsigned char *status3);
    unsigned char IsCommandDone();
    unsigned char IsNoCard();
    unsigned char IsCardInside();
    unsigned char IsCardEmpty();
    unsigned char IsSystemError();
    unsigned char IsPrinterError();
    unsigned char IsCardJam();
    unsigned char IsCardUnusable();
    unsigned char IsWriteError();
    unsigned char IsRetryExhausted();
    unsigned char IsReplyNoCard();
    unsigned char IsReplyOk();
    void ResetRetryCount();
    unsigned char IsIdleOrExhausted();

    inline void ClearRx()
    {
        m_status[0] = 0;
        m_status[1] = 0;
        m_status[2] = 0;
        memset(m_rxBuf, 0, 0x102);
        m_rxLen = 0;
    }

    /* A built frame is queued: state 1 sends it, with a clean reply buffer
     * and a fresh retry count. Every command sender ends this way (the name
     * is a guess). */
    inline void StartCommand()
    {
        m_state = SCI2CARD_SEND;
        ClearRx();
        m_retry = 8;
    }

    inline void SetState(int state)
    {
        m_state = state;
        m_sendDelay = 0;
        m_replyTimeout = 120;
    }

    inline void Retry(int state)
    {
        m_state = state;
        m_retry--;
        m_sendDelay = 0;
        m_replyTimeout = 120;
    }

    inline int SendByte(unsigned char c)
    {
        if (m_port->m_open == 0) {
            DebugPrintf("no open sci\n");
            return 2;
        }
        switch (AmUart_PutByte(1, c)) {
        case 0:
            return 0;
        case 2:
            DebugPrintf("sci send error.empty\n");
            return 1;
        case 1:
        default:
            DebugPrintf("sci send other error\n");
            return 4;
        }
    }

    inline void SendBuffer(unsigned char *data, int len)
    {
        if (data == 0) {
            data = m_txBuf;
            len = m_txLen;
        }
        SendRaw(len, data);
    }

    inline void SendRaw(int n, unsigned char *p)
    {
        while (n > 0) {
            if (SendByte(*p) == 0) {
                p++;
                n--;
            }
        }
    }

    inline int Available(int *count)
    {
        if (m_port->m_open == 0) {
            return 2;
        }
        if (count == 0) {
            return 3;
        }
        if (AmUart_GetRxCount(1, count) == 0) {
            return 0;
        }
        return 4;
    }

    inline int RecvByte(unsigned char *c)
    {
        int count;
        if (AmUart_GetRxCount(1, &count) == 0) {
            if (count <= 0) {
                return 5;
            }
            *c = AmUart_GetByte(1);
            return 0;
        }
        return 1;
    }

    inline void SetStatus(unsigned char a, unsigned char b, unsigned char c)
    {
        m_status[0] = a;
        m_status[1] = b;
        m_status[2] = c;
    }

    inline int CheckFrame(unsigned char *rx, int rxLen)
    {
        int len;
        unsigned char *q;
        int sum;
        int i;

        if (rxLen < 2) {
            return 1;
        }
        len = rx[1];
        if (rxLen != len + 2) {
            return 1;
        }
        sum = len;
        q = rx + 2;
        for (i = len - 1; i > 0; i--) {
            sum ^= *q++;
        }
        if ((unsigned char)sum != rx[len + 1]) {
            return 3;
        }
        return 2;
    }

    inline int Receive()
    {
        int count;
        unsigned char c;
        unsigned char *rx;
        int r;
        unsigned char *q;
        int sum;
        int len;
        int i;

        if (Available(&count) == 0 && count > 0) {
            while (RecvByte(&c) == 0) {
                m_rxBuf[m_rxLen] = c;
                m_rxLen++;
                if (m_rxLen > 0x102) {
                    return 3;
                }
                rx = m_rxBuf;
                if (m_rxLen < 2) {
                    r = 1;
                } else {
                    len = rx[1];
                    if (m_rxLen != len + 2) {
                        r = 1;
                    } else {
                        sum = len;
                        q = rx + 2;
                        for (i = len - 1; i > 0; i--) {
                            sum ^= *q++;
                        }
                        if ((unsigned char)sum != rx[len + 1]) {
                            r = 3;
                        } else {
                            r = 2;
                        }
                    }
                }
                if (r == 3) {
                    return 3;
                }
                if (r == 2) {
                    SetStatus(rx[3], rx[4], rx[5]);
                    return 2;
                }
                if (count <= 1) {
                    return 1;
                }
            }
        }
        return 0;
    }

    /* fakematch (hand): Sci2Card_Tick's forms of SendBuffer, RecvByte and
     * Receive. The counters and pointers go through references to Tick's
     * locals, which gives the target's register choice in Tick; the natural
     * members above give it everywhere except in case 3 and the receive loop
     * (case 1 calls the natural SendBuffer since 12-25).
     * What is known (12-25; Tick needs no pragma since 12-26):
     * - `&command.available` is taken once before the receive loop, a plain
     *   int local's address or a member through a pointer variable is not.
     * - the target keeps two copies, `p = data` in case 3 and `i` of the
     *   checksum loop. The coalescer keeps a copy only between locals of the
     *   function being compiled, so both were Tick's own variables, not
     *   those of an expanded inline.
     * - in the target the byte's store waits for `m_rxLen = 0`. The compiler
     *   orders the two only when the byte's address escapes, as it does here
     *   because &command.available goes to AmUart_GetRxCount. With separate
     *   plain locals and Receive(int &i) over the natural RecvByte, 16 lines;
     *   with `data = (unsigned char *)&enq` (the cast alone, any type) 7, the
     *   null test then shares data's register.
     * - no help: volatile, char or array for the byte, dead calls taking its
     *   address, casts at any other place, the helpers as ordinary functions
     *   the inliner expands, eleven forms of the checksum loop. */
    inline void ResolveTxBuffer(unsigned char *&data, int &len)
    {
        if (data == 0) {
            data = m_txBuf;
            len = m_txLen;
        }
    }

    inline void SendRawRef(int &n, unsigned char *&p)
    {
        while (n > 0) {
            if (SendByte(*p) == 0) {
                p++;
                n--;
            }
        }
    }

    inline int RecvByteCount(unsigned char *c, int &count)
    {
        if (AmUart_GetRxCount(1, &count) == 0) {
            if (count <= 0) {
                return 5;
            }
            *c = AmUart_GetByte(1);
            return 0;
        }
        return 1;
    }

    inline int ReceiveRef(int &i, int &count, int &loopCount)
    {
        unsigned char c;
        unsigned char *rx;
        int r;
        unsigned char *q;
        int sum;
        int len;

        if (Available(&count) == 0 && count > 0) {
            while (RecvByteCount(&c, loopCount) == 0) {
                m_rxBuf[m_rxLen] = c;
                m_rxLen++;
                if (m_rxLen > 0x102) {
                    return 3;
                }
                rx = m_rxBuf;
                if (m_rxLen < 2) {
                    r = 1;
                } else {
                    len = rx[1];
                    if (m_rxLen != len + 2) {
                        r = 1;
                    } else {
                        sum = len;
                        q = rx + 2;
                        for (i = len - 1; i > 0; i--) {
                            sum ^= *q++;
                        }
                        if ((unsigned char)sum != rx[len + 1]) {
                            r = 3;
                        } else {
                            r = 2;
                        }
                    }
                }
                if (r == 3) {
                    return 3;
                }
                if (r == 2) {
                    SetStatus(rx[3], rx[4], rx[5]);
                    return 2;
                }
                if (count <= 1) {
                    return 1;
                }
            }
        }
        return 0;
    }
#endif
    int m_state;
    unsigned char m_status[4];
    unsigned char *m_txBuf;
    int m_txLen;
    unsigned char *m_rxBuf;
    int m_rxLen;
    struct Sci2Port *m_port;
    int m_retry;
    int m_sendDelay;     /* frames to wait before the next send (0 after SetState) */
    int m_replyTimeout;  /* frames left for the reply (120 after SetState) */
} Sci2Card;

#endif /* GAME_TYPES_SCI2CARD_H */
