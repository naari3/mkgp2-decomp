#ifndef GAME_SCI2CARD_H
#define GAME_SCI2CARD_H

/* Sci2Card: the card reader link on SCI2 (game/Sci2Card.cpp). The
 * method names are guesses. */
/* The UART functions (triforce/amuart.c) as Sci2Port and Sci2Card's inlines
 * call them: triforce/amuart.h takes long and long * (these pass an int *) and
 * does not declare AmUart_Open1. */
#include "game/types/operator_new.h"
#include "game/types/mem_fns.h"
extern "C" {
int AmUart_SetMaxSend(int ch, unsigned short max);
int AmUart_Close1(void);
int AmUart_PutByte(int ch, unsigned char c);
int AmUart_GetRxCount(int ch, int *count);
unsigned char AmUart_GetByte(int ch);
int AmUart_Open1(unsigned char *rxBuf, unsigned short rxSize, unsigned char *txBuf,
                unsigned short txSize, void *port);
}
#include "game/Debug.h"
#include "game/types/Sci2Port.h"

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
    SCI2CMD_INIT = 0x10,        /* SendCmdInit: the hardware init page sends it, and the font transfer first */
    SCI2CMD_STATUS = 0x20,      /* SendCmdStatus: asks whether a card is inside (after an eject, at boot) */
    SCI2CMD_OPTIONS = 0x33,     /* SendCmdOptions: (1, 0) reads the card, (0, 1) takes in an inserted card */
    SCI2CMD_CANCEL = 0x40,      /* SendCmdCancel: stops waiting for a card to be inserted */
    SCI2CMD_TRACK_WRITE = 0x53, /* SendTrackData */
    SCI2CMD_REGISTER_FONT = 0x7A, /* SendCmdRegisterFont: one page of the font for the card face */
    SCI2CMD_PRINT_LINE = 0x7C,  /* SendCmdPrintLine: one line printed on the card face */
    SCI2CMD_ERASE = 0x7D,       /* SendCmdErase: clears printed lines first..last (1..23) */
    SCI2CMD_EJECT = 0x80,       /* Eject */
    SCI2CMD_CLEAN = 0xA0,       /* SendCmdClean */
    SCI2CMD_DISPENSE = 0xB0     /* SendCmdDispense */
};

/* The card reader link on the Triforce SCI2 port (Sci2Card.cpp). */
typedef struct Sci2Card {
    Sci2Card();
    inline ~Sci2Card(); /* Sci2Card.cpp */
    void AllocAndOpenSci2();
    unsigned char BuildPacket(unsigned char *buf, int *outLen, unsigned char frameType,
                              unsigned char subCmd, unsigned char *data, int dataLen);
    void Tick();
    unsigned char SendCmdCancel();
    unsigned char SendCmdRegisterFont(int page, const void *glyphs);
    unsigned char SendCmdClean();
    unsigned char SendCmdErase(int last, int first);
    unsigned char SendCmdPrintLine(const char *text, unsigned char line, unsigned char last,
                                   unsigned char highlight);
    int SendTrackData(const void *data, int len, unsigned char track);
    void GetResponsePayload(void *payload);
    unsigned char AskReplyAgain();
    unsigned char SendCmdOptions(unsigned char read, unsigned char option);
    unsigned char SendCmdDispense();
    unsigned int Eject();
    unsigned char SendCmdStatus();
    unsigned char SendCmdInit(unsigned char flag);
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

    /* Sends n bytes, each repeated until the port takes it. */
    inline void SendRaw(int n, unsigned char *p)
    {
        int i;

        for (i = 0; n > 0;) {
            if (SendByte(p[i]) == 0) {
                i++;
                n--;
            }
        }
    }

    /* The pending frame when data is null. */
    inline void SendBuffer(unsigned char *data, int len)
    {
        if (data == 0) {
            data = m_txBuf;
            len = m_txLen;
        }
        SendRaw(len, data);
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

    /* A reply frame is [?, len, len - 1 bytes, xor sum of len and those
     * bytes]: 1 while it is incomplete, 2 for a whole frame with a good sum,
     * 3 for a bad sum. Receive writes the same test out. */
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

    /* Reads what the port holds into m_rxBuf: 2 once a whole good frame is
     * in (its status bytes 3-5 go to m_status), 3 for a bad sum or an
     * overflow, else 0 or 1 (1 when only one byte was waiting). */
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

    int m_state;
    unsigned char m_status[4]; /* the last reply's three status bytes */
    unsigned char *m_txBuf;
    int m_txLen;
    unsigned char *m_rxBuf;
    int m_rxLen;
    struct Sci2Port *m_port;
    int m_retry;
    int m_sendDelay;     /* frames to wait before the next send (0 after SetState) */
    int m_replyTimeout;  /* frames left for the reply (120 after SetState) */
} Sci2Card;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Sci2Card;

extern "C" {

struct Sci2Card *Sci2Card_Singleton_Get(void);
/* BootDispatcher's call leaves 0 in r3, as if the function took an int */
struct Sci2Card *Sci2Card_Singleton_GetOrCreate(int unused);
void Sci2Card_Shutdown(void);

}

#endif /* GAME_SCI2CARD_H */
