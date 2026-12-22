/*
 * card_eject @ 0x80077A54 (size 0xA8).
 *
 * Issues an Sci2Card EJECT frame (opcode 2, sub-cmd 0x80) when the
 * underlying card session is idle (state == 0). On success ack from
 * Sci2Card_BuildPacket (low-byte returns 1), transitions the session
 * to state 1, clears the per-session status bytes, zeroes the 0x102-byte
 * receive buffer, and primes the next-step
 * counters (rxLen = 0, retry = 8). Returns 1 on accepted eject, 0
 * otherwise.
 *
 * Sci2Card_BuildPacket is still under its placeholder name Sci2Card_BuildPacket
 * in symbols.txt; this batch renames it to Sci2Card_BuildPacket (the
 * Ghidra-side label, signature already known: 7-arg packet builder
 * with frameType / subCmd / data / dataLen).
 */

#include "game/types/Sci2Card.h"

extern unsigned int Sci2Card_BuildPacket(Sci2Card *card, unsigned char *outBuf,
                                         int *outLen, unsigned char frameType,
                                         unsigned char subCmd, unsigned char *data,
                                         int dataLen);
extern void *memset(void *dst, int val, unsigned int n);

#pragma exceptions on
unsigned int card_eject(Sci2Card *self) {
    if (self->m_state != 0) {
        return 0;
    }
    if ((Sci2Card_BuildPacket(self, self->m_txBuf, &self->m_txLen,
                              2, 0x80, (unsigned char *)0, 0) & 0xFF) == 1) {
        self->m_state = 1;
        self->m_status[0] = 0;
        self->m_status[1] = 0;
        self->m_status[2] = 0;
        memset(self->m_rxBuf, 0, 0x102);
        self->m_rxLen = 0;
        self->m_retry = 8;
        return 1;
    }
    return 0;
}
