/* ---- TCPConn_LogError.c ---- */
extern int acGetLastError(unsigned int socket);

#pragma exceptions on
int TCPConn_LogError(int result, unsigned int socket, const char *context) {
    if (result <= 0 && result == -1) {
        return acGetLastError(socket);
    }
    return result;
}

/* ---- TCPConnLeaf.c ---- */
#pragma push
#pragma exceptions off
/* External tables remain owned by their original data units. */
extern const char lbl_803123A0[14];
extern const char* g_pcbConnStateNames[12];
extern int g_channelAddrRanges[4][2];

#include "game/types/MediaBuffer.h"
extern MediaBuffer g_mediaBuffers[6];

const char* PcbConnStateIdToName(int state)
{
    if (state < 0 || state >= 11) {
        return lbl_803123A0;
    }
    return g_pcbConnStateNames[state];
}

int TCPConn_GetChannelDest(int channel, int index)
{
    if (channel <= 0 || channel >= 5) {
        return 0;
    }
    return g_channelAddrRanges[channel - 1][index];
}

int TCPConn_FreeTxBuffer(void* buffer)
{
    int i;
    for (i = 0; i < 6; ++i) {
        if (g_mediaBuffers[i].data == buffer) {
            g_mediaBuffers[i].busy = 0;
            return 1;
        }
    }
    return 0;
}
#pragma pop

/* ---- TCPConn_AllocTxBuffer.c ---- */
/*
 * TCPConn_AllocTxBuffer: scans the 6-slot g_mediaBuffers pool for a slot
 * whose busy flag is clear and pointer is non-NULL, marks it busy, zero-
 * fills the 0xA000-byte buffer, and returns the buffer pointer. Writes
 * 0xA000 to *out_size on success, 0 on exhaustion (when out_size != NULL).
 */

#include "game/types/MediaBuffer.h"

extern MediaBuffer g_mediaBuffers[6];

extern void *memset(void *dst, int c, unsigned int n);

void *TCPConn_AllocTxBuffer(unsigned int *out_size)
{
    MediaBuffer *buf = g_mediaBuffers;
    int i;

    for (i = 0; i < 6; buf++, i++) {
        if (buf->busy == 0 && buf->data != 0) {
            g_mediaBuffers[i].busy = 1;
            if (out_size) {
                *out_size = 0xA000;
            }
            memset(g_mediaBuffers[i].data, 0, 0xA000);
            return g_mediaBuffers[i].data;
        }
    }
    if (out_size) {
        *out_size = 0;
    }
    return 0;
}
