/* External tables remain owned by their original data units. */
extern const char lbl_803123A0[14];
extern const char* PcbConnStateIdToName_data_803FE400[12];
extern int g_channelAddrRanges[4][2];

#include "game/types/MediaBuffer.h"
extern MediaBuffer g_mediaBuffers[6];

const char* PcbConnStateIdToName(int state)
{
    if (state < 0 || state >= 11) {
        return lbl_803123A0;
    }
    return PcbConnStateIdToName_data_803FE400[state];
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
