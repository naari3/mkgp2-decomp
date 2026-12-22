/*
 * Sci2Card command senders and response-status predicates,
 * 0x80077AFC..0x80077E24.
 */

#include "game/types/Sci2Card.h"

extern unsigned int Sci2Card_BuildPacket(Sci2Card *card, unsigned char *outBuf,
                                         int *outLen, unsigned char frameType,
                                         unsigned char subCmd, unsigned char *data,
                                         int dataLen);
extern void *memset(void *dst, int val, unsigned int n);

#pragma exceptions on
unsigned char Sci2Card_SendCmdSpace(Sci2Card *card)
{
    if (card->m_state != 0) {
        return 0;
    }
    if ((Sci2Card_BuildPacket(card, card->m_txBuf, &card->m_txLen, 2, 0x20, 0, 0) & 0xFF) == 1) {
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

unsigned char Sci2Card_SendCmdRetry(Sci2Card *card, unsigned char flag)
{
    unsigned char data;

    if (card->m_state != 0) {
        return 0;
    }
    data = '0';
    if (flag == 1) {
        data = '1';
    }
    if ((Sci2Card_BuildPacket(card, card->m_txBuf, &card->m_txLen, 2, 0x10, &data, 1) & 0xFF) == 1) {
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

unsigned char Sci2Card_GetResponseStatus(Sci2Card *card, unsigned char *status1,
                                         unsigned char *status2, unsigned char *status3)
{
    if (status1 == 0) {
        return 0;
    }
    *status1 = card->m_status[0];
    *status2 = card->m_status[1];
    *status3 = card->m_status[2];
    return 1;
}

unsigned char Sci2Card_IsStatus3Zero(Sci2Card *card)
{
    return card->m_status[2] == '0';
}

unsigned char Sci2Card_IsStatus1Zero(Sci2Card *card)
{
    return card->m_status[0] == '0';
}

unsigned char Sci2Card_IsStatus1OneTwoThree(Sci2Card *card)
{
    if (card->m_status[0] == '1' || card->m_status[0] == '2' || card->m_status[0] == '3') {
        return 1;
    }
    return 0;
}

unsigned char Sci2Card_IsStatus3Five(Sci2Card *card)
{
    return card->m_status[2] == '5';
}

unsigned char Sci2Card_IsStatus2A(Sci2Card *card)
{
    return card->m_status[1] == 'A';
}

unsigned char Sci2Card_IsStatus2Five(Sci2Card *card)
{
    return card->m_status[1] == '5';
}

unsigned char Sci2Card_IsStatus2Three(Sci2Card *card)
{
    return card->m_status[1] == '3';
}

unsigned char Sci2Card_IsStatus2One(Sci2Card *card)
{
    return card->m_status[1] == '1';
}

unsigned char Sci2Card_IsStatus2Two(Sci2Card *card)
{
    return card->m_status[1] == '2';
}

unsigned char Sci2Card_IsRetryExhausted(Sci2Card *card)
{
    return card->m_retry < 0;
}

unsigned char Sci2Card_IsStatusOk02(Sci2Card *card)
{
    if (card->m_status[1] == '0' && card->m_status[2] == '2') {
        return 1;
    }
    return 0;
}

unsigned char Sci2Card_IsStatusOkNonTerm(Sci2Card *card)
{
    if (card->m_retry < 0) {
        return 0;
    }
    if (card->m_status[1] == '0' && card->m_status[2] != '2' && card->m_status[2] != '5') {
        return 1;
    }
    return 0;
}

void Sci2Card_ResetRetryCount(Sci2Card *card)
{
    card->m_retry = 8;
}

unsigned char Sci2Card_IsIdleOrExhausted(Sci2Card *card)
{
    if (card->m_retry < 0) {
        return 1;
    }
    if (card->m_state != 5 && card->m_state != 0) {
        return 0;
    }
    return 1;
}
