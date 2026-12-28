/* Link buffers and timer, 0x80087894..0x80087C34: the six 0xA000-byte
 * transmit buffers, the per-cabinet address ranges and the global link
 * timer. The tables are owned by their data units. */
#include "game/TCPConn.h"
#include "game/types/BackupData.h"
#include "game/types/MediaBuffer.h"
#include "triforce/acsocket.h"
#include "game/types/mem_fns.h"
#include "game/types/operator_new.h"

/* Connection state names, for the debug display. */
const char *g_pcbConnStateNames[12] = {
    "CUTTING", "CLOSE  ", "OPEN   ", "BIND   ", "LISTEN ", "ACCEPT ",
    "ACTIVE ", "CONNECT", "C->WAIT", "WAIT   ", "OVER   ", 0
};
enum { MEDIA_BUFFERS = 6 };
MediaBuffer g_mediaBuffers[MEDIA_BUFFERS];
int g_channelAddrRanges[4][2]; /* start, end */
int g_globalTimer;

/* Defined behind their users: the compiler emits such data last and in reverse,
 * which is the order of .bss (the buffers at 0x805AC290, then the ranges). */

/* Allocate the buffers and give every cabinet but this one an address range
 * of 0xE000, 0x1C000 apart. */
void TCPConn_InitBuffers() {
    int i;
    int addr;
    int skip;
    int j;

    for (i = 0; i < MEDIA_BUFFERS; i++) {
        g_mediaBuffers[i].busy = 0;
        g_mediaBuffers[i].data = new char[0xA000];
    }
    addr = 0xE000;
    skip = g_backupData.options.cabinet - 1;
    for (j = 0; j < 4; j++) {
        if (j == skip) {
            g_channelAddrRanges[j][0] = 0;
            g_channelAddrRanges[j][1] = 0;
        } else {
            g_channelAddrRanges[j][0] = addr;
            g_channelAddrRanges[j][1] = addr + 0xE000;
            addr += 0x1C000;
        }
    }
    g_globalTimer = 1200;
}

void FreeMediaBuffers() {
    int i;

    for (i = 0; i < MEDIA_BUFFERS; i++) {
        delete[] g_mediaBuffers[i].data;
        g_mediaBuffers[i].busy = 0;
        g_mediaBuffers[i].data = 0;
    }
}

void Timer_Decrement() {
    if (g_globalTimer <= 0) {
        return;
    }
    g_globalTimer = g_globalTimer - 1;
}

unsigned int GlobalTimer_IsRunning() {
    return g_globalTimer > 0;
}

/* Take a free buffer: mark it busy, clear it and return it; *out_size gets
 * its size, or 0 when all six are in use. */
extern "C" void *TCPConn_AllocTxBuffer(int *out_size)
{
    MediaBuffer *buf = g_mediaBuffers;
    int i;

    for (i = 0; i < MEDIA_BUFFERS; buf++, i++) {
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

int TCPConn_FreeTxBuffer(void *buffer) {
    int i;
    for (i = 0; i < MEDIA_BUFFERS; ++i) {
        if (g_mediaBuffers[i].data == buffer) {
            g_mediaBuffers[i].busy = 0;
            return 1;
        }
    }
    return 0;
}

extern "C" int TCPConn_GetChannelDest(int channel, int index)
{
    if (channel <= 0 || channel >= 5) {
        return 0;
    }
    return g_channelAddrRanges[channel - 1][index];
}

/* The leaves have no exception table entry in the binary. */
const char *PcbConnStateIdToName(int state) {
    if (state < 0 || state >= 11) {
        return "PROCESS_ERROR";
    }
    return g_pcbConnStateNames[state];
}

extern "C" int TCPConn_LogError(int result, unsigned int socket, const char *context) {
    if (result <= 0 && result == -1) {
        return acGetLastError(socket);
    }
    return result;
}
