/*
 * Sci2Card: Triforce SCI2 (RS232C port #2) card reader link,
 * 0x8007660C..0x8007723C (Sci2Card_Tick, the link state machine, is the
 * last function; it was a unit of its own before).
 */

extern "C" {
void *AllocArray(unsigned int size);
void MemoryManager_Free(void *ptr);
void *memset(void *dst, int val, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
void DebugPrintf(const char *fmt, ...);
int AmUart_Open1(unsigned char *rxBuf, unsigned short rxSize, unsigned char *txBuf,
                unsigned short txSize, void *port);
int AmUart_SetMaxRead(int ch, int arg);
int AmUart_Close1(void);
int AmUart_PutByte(int ch, unsigned char c);
int AmUart_GetRxCount(int ch, int *count);
unsigned char AmUart_GetByte(int ch);

extern const double lbl_806D2EC0;
extern const double lbl_806D2EC8;
extern const char lbl_806D2ED0[5];
extern const char lbl_806D2ED8[5];
extern const char lbl_806D2EE0[4];
extern const char lbl_806D2EE4[7];
extern const char lbl_806D2EEC[8];

extern const char lbl_803114D0[19] = "USE RS232C PORT#2\n";
extern const char lbl_803114E4[17] = "  DATA BITS: %d\n";
extern const char lbl_803114F8[14] = "  PARITY: %s\n";
extern const char lbl_80311508[17] = "  STOP BITS: %d\n";
extern const char lbl_8031151C[11] = "  CTS: %s\n";
extern const char lbl_80311528[13] = "  SPEED: %d\n";
extern const char lbl_80311538[12] = "  SEND: %d\n";
extern const char lbl_80311544[12] = "  RECV: %d\n";
extern const char lbl_80311550[50] = "clTriforceSci2Device::open::acSciPortInit2 error\n";
extern const char lbl_80311584[19] = "warning send size\n";
extern const char lbl_80311598[11] = "sci2 open\n";
extern const char lbl_803115A4[12] = "sci2 close\n";
extern const char lbl_803115B0[13] = "no open sci\n";
extern const char lbl_803115C0[22] = "sci send error.empty\n";
extern const char lbl_803115D8[22] = "sci send other error\n";
}

#include "game/types/Sci2Port.h"

class Sci2Card {
public:
    Sci2Card();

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
        m_unk20 = 0;
        m_unk24 = 120;
    }

    inline void Retry(int state)
    {
        m_state = state;
        m_retry--;
        m_unk20 = 0;
        m_unk24 = 120;
    }

    inline int SendByte(unsigned char c)
    {
        if (m_port->m_open == 0) {
            DebugPrintf(lbl_803115B0);
            return 2;
        }
        switch (AmUart_PutByte(1, c)) {
        case 0:
            return 0;
        case 2:
            DebugPrintf(lbl_803115C0);
            return 1;
        case 1:
        default:
            DebugPrintf(lbl_803115D8);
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
     * loop. */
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

    int m_state;
    unsigned char m_status[4];
    unsigned char *m_txBuf;
    int m_txLen;
    unsigned char *m_rxBuf;
    int m_rxLen;
    Sci2Port *m_port;
    int m_retry;
    int m_unk20;
    int m_unk24;
};

extern "C" void Sci2Card_AllocAndOpenSci2(Sci2Card *card)
{
    Sci2Port *port;
    card->m_port = new Sci2Port;
    port = card->m_port;
    port->Open();
}

#pragma dont_inline on
Sci2Card::Sci2Card()
{
    Sci2Card_AllocAndOpenSci2(this);
    m_txBuf = 0;
    m_rxBuf = 0;
    m_retry = 8;
    MemoryManager_Free(m_txBuf);
    m_txBuf = (unsigned char *)AllocArray(0x102);
    memset(m_txBuf, 0, 0x102);
    MemoryManager_Free(m_rxBuf);
    m_rxBuf = (unsigned char *)AllocArray(0x102);
    memset(m_rxBuf, 0, 0x102);
    m_rxLen = 0;
    m_state = 0;
    m_unk20 = 0;
    m_unk24 = 0;
}
#pragma dont_inline reset

/*
 * Frame: type, length, sub-command, three zero bytes, payload, ETX (3),
 * then an XOR checksum over the length byte through the ETX.
 */
extern "C" unsigned char Sci2Card_BuildPacket(void *card, unsigned char *buf, int *outLen,
                                              unsigned char frameType, unsigned char subCmd,
                                              unsigned char *data, int dataLen)
{
    unsigned char *p;
    unsigned char *q;
    int sum;
    int i;

    if (data == 0 && dataLen > 0) {
        return 0;
    }
    if (data != 0 && dataLen <= 0) {
        return 0;
    }
    if (dataLen > 0xFF) {
        return 0;
    }
    buf[0] = frameType;
    buf[1] = 6;
    buf[1] += (unsigned char)dataLen;
    buf[2] = subCmd;
    buf[3] = 0;
    buf[4] = 0;
    buf[5] = 0;
    p = buf + 6;
    if (dataLen > 0) {
        memcpy(p, data, dataLen);
        p += dataLen;
    }
    *p = 3;
    q = buf + 2;
    sum = buf[1];
    for (i = dataLen + 5; i > 0; i--) {
        sum ^= *q++;
    }
    p[1] = sum;
    *outLen = dataLen + 8;
    return 1;
}

/* The singleton pointer lives in .sdata2. Declaring it const (and writing
 * through a cast) gives the load scheduling and no-reload-after-store
 * behaviour of the original code. */
extern "C" Sci2Card *const lbl_806D2EB8;
#define s_card (*(Sci2Card **)&lbl_806D2EB8)

extern "C" void Sci2Card_Shutdown(void)
{
    if (s_card != 0) {
        if (s_card != 0) {
            delete s_card->m_port;
            s_card->m_port = 0;
            MemoryManager_Free(s_card->m_txBuf);
            s_card->m_txBuf = 0;
            MemoryManager_Free(s_card->m_rxBuf);
            s_card->m_rxBuf = 0;
            operator delete(s_card);
        }
        s_card = 0;
    }
}

extern "C" Sci2Card *Sci2Card_Singleton_GetOrCreate(void)
{
    if (s_card == 0) {
        s_card = new Sci2Card();
    }
    return s_card;
}

extern "C" Sci2Card *Sci2Card_Singleton_Get(void)
{
    return s_card;
}

/* 0x80076BBC: the link state machine. Sends the pending frame and ENQ,
 * waits for the card reader, then receives and verifies its reply. */
#ifdef __MWERKS__
#pragma push
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#endif
extern "C" void Sci2Card_Tick(Sci2Card *card)
{
    unsigned char *data;
    unsigned char *p;
    int len;
    unsigned char c;
    struct {
        int available;
        int ack;
    } counts;
    struct {
        unsigned char enq;
        int available;
    } command;
    int r;
    int i;

    const int state = card->m_state;
    if (state == 0 || state == 5) {
        return;
    }
    if (card->m_retry < 0) {
        return;
    }
    switch (state) {
    case 1:
        if (card->m_unk20-- > 0) {
            return;
        }
        card->ClearRx();
        {
            unsigned char *p = 0;
            int size = 0;
            card->ResolveTxBuffer(p, size);
            card->SendRawRef(size, p);
        }
        card->SetState(2);
        break;
    case 2:
        if (card->RecvByteCount(&c, counts.ack) == 0) {
            if (c == 6) {
                card->SetState(3);
            } else {
                card->SetState(1);
                card->m_retry--;
            }
        } else {
            if (card->m_unk24-- > 0) {
                return;
            }
            card->Retry(1);
        }
        break;
    case 3:
        if (card->m_unk20-- > 0) {
            return;
        }
        card->ClearRx();
        command.enq = 5;
        data = &command.enq;
        len = 1;
        card->ResolveTxBuffer(data, len);
        p = data;
        card->SendRawRef(len, p);
        card->SetState(4);
        break;
    case 4:
        r = card->ReceiveRef(i, counts.available, command.available);
        if (r == 2) {
            if (!(card->m_status[1] == 0x30 && card->m_status[2] == 0x33)) {
                card->SetState(0);
            }
        } else if (r == 1) {
            if (card->m_unk24-- > 0) {
                return;
            }
            card->Retry(3);
        } else if (r == 3) {
            card->ClearRx();
            card->Retry(3);
        } else if (r == 0) {
            if (card->m_unk24-- > 0) {
                return;
            }
            card->Retry(3);
        }
        break;
    }
}
#ifdef __MWERKS__
#pragma pop
#endif
