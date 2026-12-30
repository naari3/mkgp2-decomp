#ifndef GAME_TYPES_SCI2PORT_H
#define GAME_TYPES_SCI2PORT_H
#include "game/types/bitfields.h"
#include "game/Debug.h"

/* The UART functions (triforce/amuart.c) as clTriforceSci2Device and Sci2Card's inlines
 * call them: triforce/amuart.h takes long and long * (these pass an int *) and
 * does not declare AmUart_Open1. */
extern "C" int AmUart_SetMaxSend(int ch, unsigned short max);
extern "C" int AmUart_Close1(void);
extern "C" int AmUart_PutByte(int ch, unsigned char c);
extern "C" int AmUart_GetRxCount(int ch, int *count);
extern "C" unsigned char AmUart_GetByte(int ch);
extern "C" int AmUart_Open1(unsigned char *rxBuf, unsigned short rxSize, unsigned char *txBuf,
                unsigned short txSize, void *port);

/* The game's own name (its open() log line). */
class clTriforceSci2Device {
public:
    enum { PARITY_NONE, PARITY_EVEN, PARITY_ODD };

    /* The settings arrive as constants, so the compiler folds the setters'
     * switches; the divisor's conversion to int stays (lfd + fctiwz). That
     * the settings are arguments with a setter each is a guess: the
     * constructor's size estimate has to be above 411 for AllocAndOpenSci2
     * to stay a call under automatic inlining. */
    inline clTriforceSci2Device(int baud, int dataBits, int parity, int stopBits)
    {
        memset(this, 0, 6);
        SetParity(parity);
        SetStopBits(stopBits);
        SetDataBits(dataBits);
        SetCts(false);
        SetSpeed(baud);
        SetSendSize(0x400);
        SetRecvSize(0x400);
        DebugPrintf("USE RS232C PORT#2\n");
        DebugPrintf("  DATA BITS: %d\n", m_dataBits + 5);
        DebugPrintf("  PARITY: %s\n", !m_parityOn ? "NONE" : (!m_parityOdd ? "EVEN" : "ODD"));
        DebugPrintf("  STOP BITS: %d\n", (m_stop2 == 0) ? 1 : 2);
        DebugPrintf("  CTS: %s\n", !m_cts ? "Enable" : "Disable");
        DebugPrintf("  SPEED: %d\n", baud);
        DebugPrintf("  SEND: %d\n", m_txSize);
        DebugPrintf("  RECV: %d\n", m_rxSize);
        m_open = 0;
    }

    inline void SetParity(int parity)
    {
        switch (parity) {
        case PARITY_NONE:
            m_parityOdd = 0;
            m_parityOn = 0;
            break;
        case PARITY_EVEN:
            m_parityOdd = 0;
            m_parityOn = 1;
            break;
        case PARITY_ODD:
            m_parityOdd = 1;
            m_parityOn = 1;
            break;
        }
    }
    inline void SetStopBits(int bits)
    {
        switch (bits) {
        case 1:
            m_stop2 = 0;
            break;
        case 2:
            m_stop2 = 1;
            break;
        }
    }
    inline void SetDataBits(int bits)
    {
        switch (bits) {
        case 5:
            m_dataBits = 0;
            break;
        case 6:
            m_dataBits = 1;
            break;
        case 7:
            m_dataBits = 2;
            break;
        case 8:
            m_dataBits = 3;
            break;
        }
    }
    inline void SetCts(bool on)
    {
        if (on) {
            m_cts = 0;
        } else {
            m_cts = 1;
        }
    }
    inline void SetSendSize(int size)
    {
        m_txSize = size;
        m_txBuf = new unsigned char[m_txSize];
        memset(m_txBuf, 0, m_txSize);
    }
    inline void SetRecvSize(int size)
    {
        m_rxSize = size;
        m_rxBuf = new unsigned char[m_rxSize];
        memset(m_rxBuf, 0, m_rxSize);
    }
    /* UART clock / (16 * baud rate) */
    inline void SetSpeed(int baud)
    {
        double div = 16423200.0 / (16 * baud);
        m_baudDivLow = div;
        m_baudDivHigh = div / 256.0;
    }
    inline void Open()
    {
        if (m_open != 1) {
            if (AmUart_Open1(m_rxBuf, m_rxSize, m_txBuf, m_txSize, this) == 1) {
                DebugPrintf("clTriforceSci2Device::open::acSciPortInit2 error\n");
            } else {
                if (AmUart_SetMaxSend(1, 0x52) != 0) {
                    DebugPrintf("warning send size\n");
                }
                m_open = 1;
                DebugPrintf("sci2 open\n");
            }
        }
    }

    inline void Close()
    {
        if (m_open != 0) {
            if (AmUart_Close1() != 1) {
                m_open = 0;
                DebugPrintf("sci2 close\n");
            }
        }
    }

    inline ~clTriforceSci2Device()
    {
        if (m_open == 1) {
            Close();
            m_open = 0;
        }
        delete[] m_txBuf;
        m_txBuf = 0;
        delete[] m_rxBuf;
        m_rxBuf = 0;
    }

    unsigned char m_b0; /* m_b0, m_b3: nothing reads or writes them */
    BITFIELDS5(unsigned char m_pad1:3, unsigned char m_parityOdd:1, unsigned char m_parityOn:1, unsigned char m_stop2:1, unsigned char m_dataBits:2)
    BITFIELDS2(unsigned char m_cts:1, unsigned char m_pad2:7)
    unsigned char m_b3;
    /* the baud divisor, low and high byte (BaseReq_UartConfig1's
     * fifth and sixth arguments) */
    unsigned char m_baudDivLow;
    unsigned char m_baudDivHigh;
    unsigned char m_open;
    unsigned char m_pad07;
    unsigned char *m_txBuf;
    int m_txSize;
    unsigned char *m_rxBuf;
    int m_rxSize;
};

#endif /* GAME_TYPES_SCI2PORT_H */
