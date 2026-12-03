#include "game/clsound_s25_private.h"
#include "game/clsound_spatial_private.h"

#include "game/types/SoundEvent.h"
#include "game/types/ActiveStream.h"
/* Separate objects let MWCC retain the shared BSS base and subobject addresses. */
SoundEvent g_soundQueue[37];
static SND_AUX_REVERBHI ClSound_ReverbHI;
static SND_AUX_CHORUS ClSound_Chorus;
ClSoundVoice g_soundVoices[32];
ActiveStream ClSound_ActiveStreams[4];
extern const char ClSound_rodata_80379100[];
extern const unsigned int lbl_806D94F0, lbl_806D94F4;
extern const float lbl_806D9524, lbl_806D9528, lbl_806D952C, lbl_806D9530, lbl_806D950C, lbl_806D9534;
extern unsigned char ClSound_Initialized, g_soundGameVolume, g_soundAttractVolume, g_soundAttractMode;
extern void *g_sndPoolData, *g_sndProjectData, *g_sndSampleDir;
extern unsigned int ClSound_InitSoundSystem_bss_806D16C4[2];
extern int __OSCurrHeap;
extern void DebugPrintf(const char *, ...);
extern void *OSAllocFromHeap(int, unsigned long);
extern void OSFreeToHeap(int, void *);
extern unsigned int ARInit(unsigned int *, unsigned int);
extern void ARQInit(void);
extern void AIInit(void *);
extern int DVDLoad_WaitIfSamePage(unsigned int);
extern void DVDLoad_RecordOpStart(unsigned int);
extern void *memset(void *, int, unsigned long);
extern void ClStream_Init(void);
extern void ClStream_SetGameVolume(unsigned char);
extern void ClStream_SetAttractVolume(unsigned char);
extern void ClStream_SetAttractMode(unsigned char);

static inline void LoadSoundFile(const char *strings, unsigned int offset, void **output) {
    DVDFileInfo file;
    unsigned long size; /* u32 */
    int result;
    void *data = 0;
    unsigned int end;
    if (!DVDOpen(strings + offset, &file)) {
        DebugPrintf(strings + 0x3fbc, strings + offset);
    } else if (file.length == 0) {
        DebugPrintf(strings + 0x3fd8, strings + offset);
    } else {
        size = (file.length + 31) & ~31;
        data = OSAllocFromHeap(__OSCurrHeap, size);
        if (!data) {
            DebugPrintf(strings + 0x3ff8);
        } else {
            memset(data, 0xe0, size);
            end = file.startAddr + file.length - 1;
            DVDLoad_WaitIfSamePage(file.startAddr);
            result = DVDReadPrio(&file, data, size, 0, 2);
            DVDLoad_RecordOpStart(end);
            if (result <= 0) {
                DebugPrintf(strings + 0x401c, strings + offset);
                OSFreeToHeap(__OSCurrHeap, data);
                data = 0;
            } else DVDClose(&file);
        }
    }
    *output = data;
}
static inline void PrepareEffects(SND_AUX_REVERBHI *reverb, SND_AUX_CHORUS *chorus) {
        reverb->tempDisableFX = 0;
        reverb->time = lbl_806D9524;
        reverb->preDelay = lbl_806D9528;
        reverb->damping = lbl_806D952C;
        reverb->coloration = lbl_806D9530;
        reverb->crosstalk = lbl_806D950C;
        reverb->mix = lbl_806D9534;
        chorus->baseDelay = 15;
        chorus->variation = 0;
        chorus->period = 500;
        sndAuxCallbackPrepareReverbHI(reverb);
        sndAuxCallbackPrepareChorus(chorus);
}
static inline void ResetEvents(SoundEvent *events) {
    int i;
    for (i = 0; i < 37; i++) events[i].id = -1;
}
static inline void ResetStreams(ActiveStream *streams) {
    int i;
    for (i = 0; i < 4; i++) streams[i].id = -1;
}
void ClSound_InitSoundSystem(void) {
    const char *strings = ClSound_rodata_80379100;
    void *samples;
    unsigned int hooks[2];
    int i;
    unsigned int aramSize;
    if (!ClSound_Initialized) {
        DebugPrintf(strings + 0x3f64);
        ResetEvents(g_soundQueue);
        samples = 0;
        hooks[0] = lbl_806D94F0;
        hooks[1] = lbl_806D94F4;
        aramSize = ARInit(ClSound_InitSoundSystem_bss_806D16C4, 2);
        DebugPrintf(strings + 0x3f90, aramSize);
        ARQInit();
        AIInit(0);
        sndSetHooks((SND_HOOKS *)hooks);
        sndInit(64, 0, 64, 1, 0, 0xc00000);
        LoadSoundFile(strings, 0x3fac, &g_sndPoolData);
        if (!g_sndPoolData) goto fail;
        LoadSoundFile(strings, 0x4044, &g_sndProjectData);
        if (!g_sndProjectData) goto fail;
        LoadSoundFile(strings, 0x4054, &g_sndSampleDir);
        if (!g_sndSampleDir) goto fail;
        LoadSoundFile(strings, 0x4064, &samples);
        if (!samples) goto fail;
        for (i = 0; i < 22; i++) {
            int group = ((const int *)(strings + 0x3fc))[i];
            if (group >= 0) sndPushGroup(g_sndProjectData, (unsigned short)group, samples, g_sndSampleDir, g_sndPoolData);
        }
        OSFreeToHeap(__OSCurrHeap, samples);
        PrepareEffects(&ClSound_ReverbHI, &ClSound_Chorus);
        sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, &ClSound_ReverbHI, 255, 0, sndAuxCallbackChorus, &ClSound_Chorus, 255, 0);
        sndVolume(127, 0, 255);
        for (i = 0; i < 32; i++) {
            g_soundVoices[i].id = -1;
            g_soundVoices[i].group = 255;
            g_soundVoices[i].category = 255;
            g_soundVoices[i].flags = 0;
        }
        ResetStreams(ClSound_ActiveStreams);
        ClStream_Init();
        ClStream_SetGameVolume(g_soundGameVolume);
        ClStream_SetAttractVolume(g_soundAttractVolume);
        ClStream_SetAttractMode(g_soundAttractMode);
        ClSound_Initialized = 1;
        return;
fail:
        if (g_sndPoolData) OSFreeToHeap(__OSCurrHeap, g_sndPoolData);
        if (g_sndProjectData) OSFreeToHeap(__OSCurrHeap, g_sndProjectData);
        if (g_sndSampleDir) OSFreeToHeap(__OSCurrHeap, g_sndSampleDir);
        if (samples) OSFreeToHeap(__OSCurrHeap, samples);
        g_sndPoolData = 0;
        g_sndProjectData = 0;
        g_sndSampleDir = 0;
        ClSound_Initialized = 0;
    }
}
