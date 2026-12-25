#ifndef GAME_TYPES_SCI2PORT_H
#define GAME_TYPES_SCI2PORT_H
#include "game/types/bitfields.h"

class Sci2Port {
public:
    inline Sci2Port()
    {
        memset(this, 0, 6);
        m_parityOdd = 0;
        m_parityOn = 0;
        m_stop2 = 0;
        m_dataBits = 3;
        m_cts = 1;
        m_baudDivLow = kSci2BaudDivisor;
        m_baudDivHigh = kSci2BaudDivisorHigh;
        m_txSize = 0x400;
        m_txBuf = (unsigned char *)AllocArray(m_txSize);
        memset(m_txBuf, 0, m_txSize);
        m_rxSize = 0x400;
        m_rxBuf = (unsigned char *)AllocArray(m_rxSize);
        memset(m_rxBuf, 0, m_rxSize);
        DebugPrintf("USE RS232C PORT#2\n");
        DebugPrintf("  DATA BITS: %d\n", m_dataBits + 5);
        DebugPrintf("  PARITY: %s\n", !m_parityOn ? "NONE" : (!m_parityOdd ? "EVEN" : "ODD"));
        DebugPrintf("  STOP BITS: %d\n", (m_stop2 == 0) ? 1 : 2);
        DebugPrintf("  CTS: %s\n", !m_cts ? "Enable" : "Disable");
        DebugPrintf("  SPEED: %d\n", 9600);
        DebugPrintf("  SEND: %d\n", m_txSize);
        DebugPrintf("  RECV: %d\n", m_rxSize);
        m_open = 0;
    }

    inline void Open()
    {
        if (m_open != 1) {
            if (AmUart_Open1(m_rxBuf, m_rxSize, m_txBuf, m_txSize, this) == 1) {
                DebugPrintf("clTriforceSci2Device::open::acSciPortInit2 error\n");
            } else {
                if (AmUart_SetMaxRead(1, 0x52) != 0) {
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

    inline ~Sci2Port()
    {
        if (m_open == 1) {
            Close();
            m_open = 0;
        }
        MemoryManager_Free(m_txBuf);
        m_txBuf = 0;
        MemoryManager_Free(m_rxBuf);
        m_rxBuf = 0;
    }

    unsigned char m_b0;
    BITFIELDS5(unsigned char m_pad1:3, unsigned char m_parityOdd:1, unsigned char m_parityOn:1, unsigned char m_stop2:1, unsigned char m_dataBits:2)
    BITFIELDS2(unsigned char m_cts:1, unsigned char m_pad2:7)
    unsigned char m_b3;
    /* the 9600 baud divisor, low and high byte (BaseReq_UartConfig1's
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
