/*
 * Sci2Card forced-failure and option/cleaning commands, 0x80077840..0x80077A54.
 */

#include "game/types/Sci2Card.h"

extern unsigned char Sci2Card_BuildPacket(Sci2Card *card, unsigned char *outBuf,
                                          int *outLen, unsigned char frameType,
                                          unsigned char subCmd, unsigned char *data,
                                          int dataLen);
extern void *memset(void *dst, int val, unsigned int n);

#pragma exceptions on
unsigned char Sci2Card_ForceFailState(Sci2Card *card)
{
    if (card->m_state != 0) {
        return 0;
    }
    card->m_state = 1;
    card->m_status[0] = 0;
    card->m_status[1] = 0;
    card->m_status[2] = 0;
    memset(card->m_rxBuf, 0, 0x102);
    card->m_rxLen = 0;
    card->m_retry = 8;
    card->m_state = 3;
    return 1;
}

unsigned char Sci2Card_SendCmdOptions(Sci2Card *card, unsigned char a, unsigned char b)
{
    unsigned char data[3];

    if (card->m_state != 0) {
        return 0;
    }
    data[0] = (a == 1) ? '0' : '2';
    if (b == 1) {
        data[1] = '0';
    } else {
        data[1] = '1';
    }
    data[2] = '0';
    if (Sci2Card_BuildPacket(card, card->m_txBuf, &card->m_txLen, 2, 0x33, data, 3) == 1) {
        card->m_state = 1;
        card->m_status[0] = 0;
        card->m_status[1] = 0;
        card->m_status[2] = 0;
        memset(card->m_rxBuf, 0, 0x102);
        card->m_rxLen = 0;
        card->m_retry = 8;
        return 1;
    }
    return 0;
}

unsigned char Sci2Card_SendCmdCleaning(Sci2Card *card)
{
    if (card->m_state != 0) {
        return 0;
    }
    if (Sci2Card_BuildPacket(card, card->m_txBuf, &card->m_txLen, 2, 0xB0, 0, 0) == 1) {
        card->m_state = 1;
        card->m_status[0] = 0;
        card->m_status[1] = 0;
        card->m_status[2] = 0;
        memset(card->m_rxBuf, 0, 0x102);
        card->m_rxLen = 0;
        card->m_retry = 8;
        return 1;
    }
    return 0;
}
