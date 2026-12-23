#include "game/MemoryManager_Alloc.h"
/* Send a magnetic-track write command (0x53) to the card reader: a
 * 0x48-byte "00"/"01"-prefixed track image. Returns 1 when the command was
 * queued. */
#include "game/types/Sci2Card.h"

extern void *memset(void *dst, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern unsigned char Sci2Card_BuildPacket(Sci2Card *self, unsigned char *outBuf, int *outLen, int frameType,
                                          int subCmd, unsigned char *data, int dataLen);

int card_send_track_data(Sci2Card *self, const void *data, int len, unsigned char track)
{
    unsigned char *pkt;

    if (self->m_state != 0) {
        return 0;
    }
    if (len <= 0 || len > 0x45) {
        return 0;
    }
    if (data == 0) {
        return 0;
    }
    pkt = AllocArray(0x48);
    memset(pkt, 0, 0x48);
    pkt[0] = '0';
    if (track == 1) {
        pkt[1] = '0';
    } else {
        pkt[1] = '1';
    }
    pkt[2] = '0';
    memcpy(pkt + 3, data, len);
    if (Sci2Card_BuildPacket(self, self->m_txBuf, &self->m_txLen, 2, 0x53, pkt, 0x48) == 1) {
        self->m_state = 1;
        self->m_status[0] = 0;
        self->m_status[1] = 0;
        self->m_status[2] = 0;
        memset(self->m_rxBuf, 0, 0x102);
        self->m_rxLen = 0;
        self->m_retry = 8;
        MemoryManager_Free(pkt);
        return 1;
    }
    MemoryManager_Free(pkt);
    return 0;
}
