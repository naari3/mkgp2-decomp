#include "game/types/ClStream.h"

extern unsigned char g_ClStream_Initialized;
extern ClStream g_ClStreams[];
extern void *g_clStreamReadBuffer;
extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *ptr);
extern void sndStreamFree(unsigned int handle);

void ClStream_Shutdown(void) {
    int i;
    if (!g_ClStream_Initialized) {
        return;
    }
    if (g_clStreamReadBuffer != 0) {
        OSFreeToHeap(__OSCurrHeap, g_clStreamReadBuffer);
        g_clStreamReadBuffer = 0;
    }
    for (i = 0; i < 5; i++) {
        sndStreamFree(g_ClStreams[i].handle);
        OSFreeToHeap(__OSCurrHeap, g_ClStreams[i].info);
        OSFreeToHeap(__OSCurrHeap, g_ClStreams[i].base);
        g_ClStreams[i].state = 0;
        g_ClStreams[i].info = 0;
        g_ClStreams[i].handle = -1;
        g_ClStreams[i].base = 0;
    }
    g_ClStream_Initialized = 0;
}
