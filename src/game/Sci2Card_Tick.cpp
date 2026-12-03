/* Sci2Card link state machine, 0x80076BBC..0x8007723C.
 * Sends the pending frame and ENQ, waits for the card reader, then
 * receives and verifies its reply.
 */

extern "C" {
extern const char lbl_803114D0[];
void *FUN_8003b120(unsigned int size);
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

}

#define lbl_803114E4 (lbl_803114D0 + 0x14)
#define lbl_803114F8 (lbl_803114D0 + 0x28)
#define lbl_80311508 (lbl_803114D0 + 0x38)
#define lbl_8031151C (lbl_803114D0 + 0x4C)
#define lbl_80311528 (lbl_803114D0 + 0x58)
#define lbl_80311538 (lbl_803114D0 + 0x68)
#define lbl_80311544 (lbl_803114D0 + 0x74)
#define lbl_80311550 (lbl_803114D0 + 0x80)
#define lbl_80311584 (lbl_803114D0 + 0xB4)
#define lbl_80311598 (lbl_803114D0 + 0xC8)
#define lbl_803115A4 (lbl_803114D0 + 0xD4)
#define lbl_803115B0 (lbl_803114D0 + 0xE0)
#define lbl_803115C0 (lbl_803114D0 + 0xF0)
#define lbl_803115D8 (lbl_803114D0 + 0x108)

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

    inline int SendByte(unsigned char c, const char *pool)
    {
        if (m_port->m_open == 0) {
            DebugPrintf(pool + 0xE0);
            return 2;
        }
        switch (AmUart_PutByte(1, c)) {
        case 0:
            return 0;
        case 2:
            DebugPrintf(pool + 0xF0);
            return 1;
        case 1:
        default:
            DebugPrintf(pool + 0x108);
            return 4;
        }
    }

    inline void ResolveTxBuffer(unsigned char *&data, int &len)
    {
        if (data == 0) {
            data = m_txBuf;
            len = m_txLen;
        }
    }

    inline void SendRaw(int &n, unsigned char *&p, const char *pool)
    {
        while (n > 0) {
            if (SendByte(*p, pool) == 0) {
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

    inline int RecvByte(unsigned char *c, int &count)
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

    inline int Receive(int &i, int &count, int &loopCount)
    {
        unsigned char c;
        unsigned char *rx;
        int r;
        unsigned char *q;
        int sum;
        int len;

        if (Available(&count) == 0 && count > 0) {
            while (RecvByte(&c, loopCount) == 0) {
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
    const char *pool = lbl_803114D0;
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
            card->SendRaw(size, p, pool);
        }
        card->SetState(2);
        break;
    case 2:
        if (card->RecvByte(&c, counts.ack) == 0) {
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
        card->SendRaw(len, p, pool);
        card->SetState(4);
        break;
    case 4:
        r = card->Receive(i, counts.available, command.available);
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
#pragma pop
#ifdef __MWERKS__
#endif
