#include "game/types/ClStream.h"

extern unsigned char g_ClStream_Initialized;
extern ClStream g_ClStreams[];
extern void *g_clStreamReadBuffer;
extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *ptr);
extern void sndStreamFree(unsigned int handle);

extern void *OSAllocFromHeap(void *heap, unsigned int size);
extern void ClStream_FillCallback(void);
extern unsigned int sndStreamAllocEx(unsigned int, void *, unsigned int, unsigned int,
    unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int,
    unsigned int, void (*)(void), ClStream *, unsigned int);
extern void DebugPrintf(const char *, ...);
extern const char lbl_8037D1FC[];

void ClStream_Init(void) {
    int i;
    if (g_ClStream_Initialized) return;
    for (i = 0; i < 5; i++) {
        g_ClStreams[i].state = 0;
        g_ClStreams[i].info = 0;
        g_ClStreams[i].handle = -1;
        g_ClStreams[i].base = 0;
    }
    g_clStreamReadBuffer = OSAllocFromHeap(__OSCurrHeap, 0x35c0);
    if (g_clStreamReadBuffer == 0) goto fail;
    for (i = 0; i < 5; i++) {
        g_ClStreams[i].info = OSAllocFromHeap(__OSCurrHeap, 0x60);
        if (g_ClStreams[i].info == 0) goto fail;
        g_ClStreams[i].base = OSAllocFromHeap(__OSCurrHeap, 0xd680);
        if (g_ClStreams[i].base == 0) goto fail;
        g_ClStreams[i].handle = sndStreamAllocEx(0xff, g_ClStreams[i].base,
            0x17760, 0xbb80, 0x7f, 0x40, 0x40, 0, 0, 0, 0x30001,
            ClStream_FillCallback, &g_ClStreams[i], 0);
        if (g_ClStreams[i].handle == -1) {
            DebugPrintf(lbl_8037D1FC);
            goto fail;
        }
    }
    g_ClStream_Initialized = 1;
    return;
fail:
    if (g_clStreamReadBuffer != 0) {
        OSFreeToHeap(__OSCurrHeap, g_clStreamReadBuffer);
        g_clStreamReadBuffer = 0;
    }
    for (i = 0; i < 5; i++) {
        if (g_ClStreams[i].info != 0) OSFreeToHeap(__OSCurrHeap, g_ClStreams[i].info);
        if (g_ClStreams[i].base != 0) OSFreeToHeap(__OSCurrHeap, g_ClStreams[i].base);
        g_ClStreams[i].state = 0;
        g_ClStreams[i].info = 0;
        if (g_ClStreams[i].handle != -1) sndStreamFree(g_ClStreams[i].handle);
        g_ClStreams[i].handle = -1;
        g_ClStreams[i].base = 0;
    }
    g_ClStream_Initialized = 0;
}
