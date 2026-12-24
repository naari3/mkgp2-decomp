#ifndef GAME_TYPES_SCI2CARD_H
#define GAME_TYPES_SCI2CARD_H

/* Sci2Card: the card reader link on SCI2 (game/Sci2Card.cpp). C units see
 * the fields only; the inline methods are C++ and, like types/Sci2Port.h,
 * use the AmUart/DebugPrintf declarations and strings that Sci2Card.cpp
 * provides before including this header. */
#ifdef __cplusplus
#include "game/types/Sci2Port.h"
#else
struct Sci2Port;
#endif

typedef struct Sci2Card {
#ifdef __cplusplus
    Sci2Card();
    void AllocAndOpenSci2();

    inline void ClearRx()
    {
        m_status[0] = 0;
        m_status[1] = 0;
        m_status[2] = 0;
        memset(m_rxBuf, 0, 0x102);
        m_rxLen = 0;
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
     * members above give it everywhere except in case 3 and the receive
     * loop.
     * Why the references work (12-24, `tools/mwtrace.py game/Sci2Card
     * Sci2Card_Tick --only COALESCE`): in case 3 the target keeps the copy
     * `p = data` (`mr r30, r3` after the null test), and the coalescer
     * leaves a copy alone only when both sides are locals of the function
     * being compiled ("named"); the parameters and locals of an expanded
     * inline are temporaries and are merged. So in the original these
     * values were Tick's own locals. Case 3 also matches with the send
     * written out in Tick (`if (data == 0) { data = m_txBuf; len =
     * m_txLen; } p = data; while (len > 0) ...`) in place of
     * ResolveTxBuffer and SendRawRef, which reads like a macro expansion
     * (a null test on the address of a local). Not changed: SendBuffer(0, 0)
     * in case 1 costs 7 lines and RecvByte(&c) in case 2 moves the stack
     * slots (11 lines). */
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
