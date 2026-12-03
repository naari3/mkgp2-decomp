#include "game/types/SndSlot.h"

#include "game/types/ClStreamSlot.h"

extern unsigned char ClSound_Initialized;
extern SndSlot g_soundVoices[32];
extern ClStreamSlot ClSound_ActiveStreams[4];
extern int __OSCurrHeap;
extern void *g_sndPoolData;
extern void *g_sndProjectData;
extern void *g_sndSampleDir;
extern void ClStream_Shutdown(void);
extern void sndQuit(void);
extern void ARReset(void);
extern void AIReset(void);
extern void OSFreeToHeap(int heap, void *ptr);

void ClSound_Shutdown(void) {
    int i;
    if (ClSound_Initialized) {
        ClStream_Shutdown();
        sndQuit();
        ARReset();
        AIReset();
        if (g_sndPoolData) {
            OSFreeToHeap(__OSCurrHeap, g_sndPoolData);
        }
        if (g_sndProjectData) {
            OSFreeToHeap(__OSCurrHeap, g_sndProjectData);
        }
        if (g_sndSampleDir) {
            OSFreeToHeap(__OSCurrHeap, g_sndSampleDir);
        }
        g_sndPoolData = 0;
        g_sndProjectData = 0;
        g_sndSampleDir = 0;
        for (i = 0; i < 32; i++) {
            g_soundVoices[i].id = -1;
            g_soundVoices[i].group = 0xff;
            g_soundVoices[i].x18 = 0xff;
            g_soundVoices[i].flags = 0;
        }
        ClSound_Initialized = 0;
        for (i = 0; i < 4; i++) {
            ClSound_ActiveStreams[i].id = -1;
        }
    }
}
