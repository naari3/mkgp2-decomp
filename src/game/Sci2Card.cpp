/*
 * Sci2Card: Triforce SCI2 (RS232C port #2) card reader link,
 * 0x8007660C..0x80077E24: the constructor, the packet builder, the
 * singleton, Tick (the link state machine; a unit of its own before), then
 * the command senders and the reply tests. The senders and tests were six
 * C units after this one (Sci2Card_SendCmds, card_send_track_data,
 * Sci2Card_GetResponsePayload, Sci2Card_ForceFail, card_eject,
 * Sci2Card_Status) that took the record as their first argument and wrote
 * the inline StartCommand out by hand. Their method names are guesses from
 * the C names, which tools/extab_user_renames.json gives back to the
 * symbols. The file is built -use_lmw_stmw on (SendCmdRegister and
 * SendTrackData save five or more registers with stmw; the other functions
 * save four or fewer and get single stores either way).
 */

extern "C" {
/* MemoryManager_Alloc.h takes an unsigned long size; with it Sci2Port's inline
 * constructor no longer matches, so this unit keeps the unsigned int view. */
void *AllocArray(unsigned int size);
void MemoryManager_Free(void *ptr);
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void *memset(void *dst, int val, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
unsigned int strlen(const char *s);
#include "game/Debug.h"
#include "game/CardTrack.h"
/* The UART functions (triforce/amuart.c) as Sci2Port and Sci2Card's inlines
 * call them: triforce/amuart.h takes long and long * (types/Sci2Card.h passes
 * an int *) and does not declare AmUart_Open1. */
int AmUart_SetMaxRead(int ch, int arg);
int AmUart_Close1(void);
int AmUart_PutByte(int ch, unsigned char c);
int AmUart_GetRxCount(int ch, int *count);
unsigned char AmUart_GetByte(int ch);
int AmUart_Open1(unsigned char *rxBuf, unsigned short rxSize, unsigned char *txBuf,
                unsigned short txSize, void *port);

/* Two named doubles that Sci2Port's inline constructor converts to bytes at
 * run time (lfd + fctiwz): the UART divisor for 9600 baud, 16423200 /
 * (16 * 9600) = 106.921875, and the same over 256 for its high byte. They are declared here without a value so that
 * the constructor cannot fold them; the definitions follow the singleton
 * pointer, which is their place in this file's .sdata2. */
extern const double kSci2BaudDivisor;
extern const double kSci2BaudDivisorHigh;

}

#include "game/types/Sci2Card.h"

/* The singleton pointer opens this file's .sdata2: it is const (written
 * through a cast, see s_card below). */
extern "C" Sci2Card *const g_sci2CardInstance = 0;
const double kSci2BaudDivisor = 106.921875;
const double kSci2BaudDivisorHigh = 0.41766357421875;

void Sci2Card::AllocAndOpenSci2()
{
    Sci2Port *port;
    m_port = new Sci2Port;
    port = m_port;
    port->Open();
}

Sci2Card::Sci2Card()
{
    AllocAndOpenSci2();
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
    m_state = SCI2CARD_IDLE;
    m_sendDelay = 0;
    m_replyTimeout = 0;
}

/*
 * Frame: type, length, sub-command, three zero bytes, payload, ETX (3),
 * then an XOR checksum over the length byte through the ETX.
 */
unsigned char Sci2Card::BuildPacket(unsigned char *buf, int *outLen, unsigned char frameType,
                                    unsigned char subCmd, unsigned char *data, int dataLen)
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
    *p = SCI2_ETX;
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
extern "C" Sci2Card *const g_sci2CardInstance;
#define s_card (*(Sci2Card **)&g_sci2CardInstance)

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
void Sci2Card::Tick()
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

    const int state = m_state;
    if (state == SCI2CARD_IDLE || state == SCI2CARD_HALTED) {
        return;
    }
    if (m_retry < 0) {
        return;
    }
    switch (state) {
    case SCI2CARD_SEND:
        if (m_sendDelay-- > 0) {
            return;
        }
        ClearRx();
        {
            unsigned char *p = 0;
            int size = 0;
            ResolveTxBuffer(p, size);
            SendRawRef(size, p);
        }
        SetState(SCI2CARD_WAIT_ACK);
        break;
    case SCI2CARD_WAIT_ACK:
        if (RecvByteCount(&c, counts.ack) == 0) {
            if (c == SCI2_ACK) {
                SetState(SCI2CARD_SEND_ENQ);
            } else {
                SetState(SCI2CARD_SEND);
                m_retry--;
            }
        } else {
            if (m_replyTimeout-- > 0) {
                return;
            }
            Retry(SCI2CARD_SEND);
        }
        break;
    case SCI2CARD_SEND_ENQ:
        if (m_sendDelay-- > 0) {
            return;
        }
        ClearRx();
        command.enq = SCI2_ENQ;
        data = &command.enq;
        len = 1;
        ResolveTxBuffer(data, len);
        p = data;
        SendRawRef(len, p);
        SetState(SCI2CARD_RECV);
        break;
    case SCI2CARD_RECV:
        r = ReceiveRef(i, counts.available, command.available);
        if (r == 2) {
            if (!(m_status[1] == 0x30 && m_status[2] == 0x33)) {
                SetState(SCI2CARD_IDLE);
            }
        } else if (r == 1) {
            if (m_replyTimeout-- > 0) {
                return;
            }
            Retry(SCI2CARD_SEND_ENQ);
        } else if (r == 3) {
            ClearRx();
            Retry(SCI2CARD_SEND_ENQ);
        } else if (r == 0) {
            if (m_replyTimeout-- > 0) {
                return;
            }
            Retry(SCI2CARD_SEND_ENQ);
        }
        break;
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

/* The command senders. Each builds its frame into m_txBuf and queues it for
 * Tick (StartCommand); they refuse while a command is still running. */
unsigned char Sci2Card::SendCmdPing()
{
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_PING, 0, 0) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::SendCmdPrint(int len, const void *text)
{
    unsigned char *buf;

    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    if (len < 1 || len > 150) {
        return 0;
    }
    buf = (unsigned char *)AllocArray(0x49);
    memset(buf, 0, 0x49);
    buf[0] = len;
    memcpy(buf + 1, text, 0x48);
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_PRINT, buf, 0x49) == 1) {
        StartCommand();
        MemoryManager_Free(buf);
        return 1;
    }
    MemoryManager_Free(buf);
    return 0;
}

unsigned char Sci2Card::SendCmdReset()
{
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_RESET, 0, 0) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::SendCmdLedSet(int last, int first)
{
    unsigned char data[2];

    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    if (first < 1 || first > 23) {
        return 0;
    }
    if (last < 1 || last > 23) {
        return 0;
    }
    if (first > last) {
        return 0;
    }
    data[0] = first;
    data[1] = last;
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_LED, data, 2) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::SendCmdRegister(const char *name, unsigned char kind, unsigned char flagA,
                                        unsigned char flagB)
{
    int len;
    unsigned char *buf;
    unsigned char ok;

    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    len = strlen(name) + 3;
    if (len > 0xF6) {
        return 0;
    }
    buf = (unsigned char *)AllocArray(len + 1);
    memset(buf, 0, len + 1);
    if (flagA == 1) {
        buf[0] = '0';
    } else {
        buf[0] = '1';
    }
    if (flagB == 1) {
        buf[1] = '0';
    } else {
        buf[1] = '1';
    }
    buf[2] = kind;
    memcpy(buf + 3, name, strlen(name));
    ok = BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_REGISTER, buf, len);
    MemoryManager_Free(buf);
    if (ok == 1) {
        StartCommand();
    }
    return ok;
}

/* A magnetic-track write (0x53): a 0x48-byte "00"/"01"-prefixed track
 * image. */
int Sci2Card::SendTrackData(const void *data, int len, unsigned char track)
{
    unsigned char *pkt;

    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    if (len <= 0 || len > CARD_TRACK_BYTES) {
        return 0;
    }
    if (data == 0) {
        return 0;
    }
    pkt = (unsigned char *)AllocArray(0x48);
    memset(pkt, 0, 0x48);
    pkt[0] = '0';
    if (track == 1) {
        pkt[1] = '0';
    } else {
        pkt[1] = '1';
    }
    pkt[2] = '0';
    memcpy(pkt + 3, data, len);
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_TRACK_WRITE, pkt, 0x48) == 1) {
        StartCommand();
        MemoryManager_Free(pkt);
        return 1;
    }
    MemoryManager_Free(pkt);
    return 0;
}

void Sci2Card::GetResponsePayload(void *payload)
{
    memcpy(payload, m_rxBuf + 6, CARD_TRACK_BYTES);
}

/* Fail the link on purpose: queue nothing and park in state 3, as if the
 * frame were sent and the reader had to be asked again. */
unsigned char Sci2Card::ForceFailState()
{
    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    StartCommand();
    m_state = SCI2CARD_SEND_ENQ;
    return 1;
}

unsigned char Sci2Card::SendCmdOptions(unsigned char read, unsigned char option)
{
    unsigned char data[3];

    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    data[0] = (read == 1) ? '0' : '2';
    if (option == 1) {
        data[1] = '0';
    } else {
        data[1] = '1';
    }
    data[2] = '0';
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_OPTIONS, data, 3) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::SendCmdCleaning()
{
    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_CLEANING, 0, 0) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned int Sci2Card::Eject()
{
    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_EJECT, 0, 0) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::SendCmdSpace()
{
    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_SPACE, 0, 0) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::SendCmdRetry(unsigned char flag)
{
    unsigned char data;

    if (m_state != SCI2CARD_IDLE) {
        return 0;
    }
    data = '0';
    if (flag == 1) {
        data = '1';
    }
    if (BuildPacket(m_txBuf, &m_txLen, SCI2_STX, SCI2CMD_RETRY, &data, 1) == 1) {
        StartCommand();
        return 1;
    }
    return 0;
}

unsigned char Sci2Card::GetResponseStatus(unsigned char *status1, unsigned char *status2,
                                          unsigned char *status3)
{
    if (status1 == 0) {
        return 0;
    }
    *status1 = m_status[0];
    *status2 = m_status[1];
    *status3 = m_status[2];
    return 1;
}

/* The reply's three status bytes are ASCII digits and letters. The tests
 * compare them with integer values (written as hex here): with character
 * literals C++ compares signed (`cmpwi`) where the target has `cmplwi`. */
/* status 3 '0': the command finished ('3' is busy: Tick asks again) */
unsigned char Sci2Card::IsCommandDone()
{
    return m_status[2] == 0x30;
}

/* status 1 '0': no card in the reader */
unsigned char Sci2Card::IsNoCard()
{
    return m_status[0] == 0x30;
}

/* status 1 '1'..'3': a card is in the reader */
unsigned char Sci2Card::IsCardInside()
{
    if (m_status[0] == 0x31 || m_status[0] == 0x32 || m_status[0] == 0x33) {
        return 1;
    }
    return 0;
}

/* status 3 '5': error 2, CARD R/W CARD EMPTY */
unsigned char Sci2Card::IsCardEmpty()
{
    return m_status[2] == 0x35;
}

/* status 2 'A': error 106, E55 CARD R/W SYSTEM ERROR */
unsigned char Sci2Card::IsSystemError()
{
    return m_status[1] == 0x41;
}

/* status 2 '5': error 105, E54 CARD R/W PRINTER ERROR */
unsigned char Sci2Card::IsPrinterError()
{
    return m_status[1] == 0x35;
}

/* status 2 '3': error 104, E53 CARD R/W CARD JAM ERROR */
unsigned char Sci2Card::IsCardJam()
{
    return m_status[1] == 0x33;
}

/* status 2 '1': error 103, THIS CARD CAN NOT BE USED */
unsigned char Sci2Card::IsCardUnusable()
{
    return m_status[1] == 0x31;
}

/* status 2 '2': error 102, E52 CARD R/W DATA WRITE ERROR */
unsigned char Sci2Card::IsWriteError()
{
    return m_status[1] == 0x32;
}

unsigned char Sci2Card::IsRetryExhausted()
{
    return m_retry < 0;
}

/* status 2 '0', status 3 '2': the command needs a card and there is none (CARDRW_NO_CARD) */
unsigned char Sci2Card::IsReplyNoCard()
{
    if (m_status[1] == 0x30 && m_status[2] == 0x32) {
        return 1;
    }
    return 0;
}

/* status 2 '0' (no error) and status 3 neither '2' (no card) nor '5' (card empty) */
unsigned char Sci2Card::IsReplyOk()
{
    if (m_retry < 0) {
        return 0;
    }
    if (m_status[1] == 0x30 && m_status[2] != 0x32 && m_status[2] != 0x35) {
        return 1;
    }
    return 0;
}

void Sci2Card::ResetRetryCount()
{
    m_retry = 8;
}

unsigned char Sci2Card::IsIdleOrExhausted()
{
    if (m_retry < 0) {
        return 1;
    }
    if (m_state != SCI2CARD_HALTED && m_state != SCI2CARD_IDLE) {
        return 0;
    }
    return 1;
}
