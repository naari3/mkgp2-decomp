extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *ptr);
extern void *OSAllocFromHeap(void *heap, unsigned long size);
extern unsigned char ClampU8(unsigned char v, unsigned char lo, unsigned char hi);

typedef struct StreamBuf {
    unsigned char state;
    unsigned char pad1[0xf];
    unsigned int flags;
    unsigned char pad14[0x60 - 0x14];
    unsigned char head;
    unsigned char pad61[3];
    unsigned int used;
} StreamBuf;

int ClStream_FillCallback(int unused0, unsigned int avail, int unused2, unsigned int extra, StreamBuf *s) {
    unsigned int total = avail + extra;
    int freed = 0;
    int i;
    int idx;
    if (total < 0x5dd8) {
        return 0;
    }
    for (i = 0; i < 4 && total >= 0x5dd8; i++) {
        idx = s->head + i;
        if (idx >= 4) {
            idx -= 4;
        }
        if (((s->used >> (idx * 2)) & 3) != 3) {
            break;
        }
        s->used &= ~(3 << (idx * 2));
        total -= 0x5dd8;
        freed += 0x5dd8;
    }
    if (s->flags & 0x100) {
        s->state = 5;
    }
    return freed;
}

#pragma push
#pragma use_lmw_stmw on
#pragma readonly_strings on
#include "game/clsound_s25_private.h"
#include "game/types/StreamInfo.h"
#include "game/types/ClStream.h"
unsigned char *g_clStreamReadBuffer;
unsigned int g_ClStream_LockDepth;
int g_ClStream_SavedInterruptLevel;
unsigned char g_clStreamAttractMode;
unsigned char g_ClStream_Initialized;
ClStream g_ClStreams[5];
/* Stream volumes, 0x80 = full (.sdata). */
unsigned char g_clStreamGameVolume = 0x80;
unsigned char g_clStreamAttractVolume = 0x80;
unsigned char g_clStreamBus0Volume = 0x80;
unsigned char g_clStreamBus1Volume = 0x80;
extern unsigned char g_clStreamAttractMode, g_clStreamBus1Volume, g_clStreamBus0Volume, g_clStreamAttractVolume, g_clStreamGameVolume;
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int);
extern void *memcpy(void *, const void *, unsigned long);
extern void DebugPrintf(const char *, ...);
extern void ClStream_FillChunk(ClStream *);
extern void sndStreamMixParameter(unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern void sndStreamFrq(unsigned int, unsigned int);
extern void sndStreamADPCMParameter(unsigned int, void *);
extern void sndStreamARAMUpdate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
extern unsigned char sndStreamActivate(unsigned int);
extern void sndStreamDeactivate(unsigned int);
static inline unsigned char StreamVolume(ClStream *s) {
    unsigned int volume;
    if (g_clStreamAttractMode) {
        if (s->bus == 1) volume = ((unsigned int)g_clStreamBus1Volume * g_clStreamAttractVolume) >> 7;
        else volume = ((unsigned int)g_clStreamBus0Volume * g_clStreamAttractVolume) >> 7;
    } else {
        if (s->bus == 1) volume = ((unsigned int)g_clStreamBus1Volume * g_clStreamGameVolume) >> 7;
        else volume = ((unsigned int)g_clStreamBus0Volume * g_clStreamGameVolume) >> 7;
    }
    return (s->volume * volume) >> 7;
}
static inline unsigned int StreamFrequency(ClStream *s) {
    unsigned int frequency = s->info->frequency;
    switch (s->rate) {
    case 1: frequency += (unsigned int)(0.05f * frequency); break;
    case 2: frequency += (unsigned int)(0.1f * frequency); break;
    case 3: frequency += (unsigned int)(0.15f * frequency); break;
    case 4: frequency += frequency >> 2; break;
    case 5: frequency += frequency >> 1; break;
    case 6: frequency <<= 2; break;
    }
    return frequency;
}
void ClStream_UpdateAll(void) {
    DVDFileInfo *firstFile;
    ClStream *end;
    ClStream *s;
    unsigned int loopEnd;
    if (g_ClStream_Initialized) {
        if (g_ClStream_LockDepth++ == 0) g_ClStream_SavedInterruptLevel = OSDisableInterrupts();
        s = g_ClStreams;
        firstFile = &g_ClStreams[0].file;
        end = &g_ClStreams[4];
        for (; s <= end; s++) {
            if (!s->state) continue;
            switch (s->state) {
            case 1:
                if ((unsigned int)DVDReadPrio(&s->file, g_clStreamReadBuffer, 0x60, 0, 2) != 0x60) break;
                memcpy(s->info, g_clStreamReadBuffer, 0x60);
                s->size = s->info->byteLength >> 1;
                if (s->info->loop) {
                    loopEnd = s->info->loopEnd;
                    loopEnd >>= 1;
                    if (loopEnd > s->size) {
                        DebugPrintf("Stream Length   [%d]\n", s->size);
                        DebugPrintf("       LoopPoint[%d]\n", loopEnd);
                        DebugPrintf("       LoopPoint is over Length...\n");
                    }
                    s->size = loopEnd;
                }
                s->state = 2;
                break;
            case 2:
                ClStream_FillChunk(s);
                if (((s->mask >> (s->head * 2)) & 3) == 1) {
                    s->mask |= 2 << (s->head * 2);
                    if (++s->head >= 4) s->head = 0;
                }
                if (((s->mask >> (s->head * 2)) & 3) == 3) {
                    if (s->pair) {
                        if (s->pair->state == 2 && ((s->mask >> (s->head * 2)) & 3) == 3) {
                            s->state = 3;
                            s->pair->state = 3;
                        }
                    } else if (!s->pair2) s->state = 3;
                }
                break;
            case 3:
                sndStreamMixParameter(s->handle, StreamVolume(s), s->pan, 64, 0);
                sndStreamFrq(s->handle, StreamFrequency(s));
                sndStreamADPCMParameter(s->handle, s->info->adpcm);
                sndStreamARAMUpdate(s->handle, 0, 0x17760, 0, 0);
                if (!sndStreamActivate(s->handle)) {
                    DVDClose(firstFile);
                    g_ClStreams[0].state = 0;
                } else s->state = 4;
                break;
            case 4:
                ClStream_FillChunk(s);
                if (((s->mask >> (s->head * 2)) & 3) == 1) {
                    sndStreamARAMUpdate(s->handle, s->head * 0x5dd8, 0x5dd8, 0, 0);
                    s->mask |= 2 << (s->head * 2);
                    if (++s->head >= 4) s->head = 0;
                }
                if (s->flags & 0x38) {
                    unsigned char step = (s->flags & 0x38) >> 3;
                    if (s->volume > step) {
                        s->volume -= step;
                        s->flags |= 2;
                    } else {
                        s->volume = 0;
                        s->flags |= 2;
                        s->state = 5;
                        break;
                    }
                }
                if (s->flags & 1) sndStreamFrq(s->handle, StreamFrequency(s));
                if ((s->flags & 2) || (s->flags & 4)) {
                    sndStreamMixParameter(s->handle, StreamVolume(s), s->pan, 64, 0);
                    s->flags &= ~7;
                }
                break;
            case 5:
                sndStreamMixParameter(s->handle, 0, s->pan, 64, 0);
                sndStreamDeactivate(s->handle);
                DVDClose(&s->file);
                s->state = 0;
                break;
            }
        }
        if (g_ClStream_LockDepth != 0 && --g_ClStream_LockDepth == 0) OSRestoreInterrupts(g_ClStream_SavedInterruptLevel);
    }
}

#pragma push
#pragma use_lmw_stmw on
#include "game/types/DVDFileInfo.h"

extern int DVDReadPrio(DVDFileInfo *f, void *buf, int len, int off, int prio);
extern void *memset(void *, int, unsigned long);

void ClStream_FillChunk(ClStream *s) {
    unsigned int rem;
    unsigned int n;
    unsigned int aligned;
    unsigned int len;
    int r;
    if (((s->mask >> (s->head * 2)) & 3) != 0) return;
    rem = 0x35a0 - s->fill;
    n = rem;
    if (s->pos + rem > s->size) n = s->size - s->pos;
    if (n != 0) {
        aligned = s->pos & ~3;
        len = (s->pos + n - aligned + 0x1f) & ~0x1f;
        r = DVDReadPrio(&s->file, g_clStreamReadBuffer, len, aligned + 0x60, 2);
        if (r < len) {
            if (r < 0) {
                memset(g_clStreamReadBuffer, 0, len);
            } else {
                memset(g_clStreamReadBuffer + r, 0, len - r);
            }
            DebugPrintf(" *** streaning error request:%d response:%d\n", len, r);
        }
        memcpy((void *)((unsigned int)s->base + s->head * 0x35a0 + s->fill), g_clStreamReadBuffer + (s->pos - aligned), n);
        s->pos += n;
        s->fill += n;
        if (s->fill >= 0x35a0) {
            s->mask |= 1 << (s->head * 2);
            s->fill = 0;
        }
    } else if (s->info->loop != 0) {
        s->pos = s->info->loopStart >> 1;
    } else {
        memset(s->base + s->head * 0x35a0 + s->fill, 0, rem);
        s->mask |= 1 << (s->head * 2);
        s->fill = 0;
        if ((s->flags & 0x1c0) != 0x100) s->flags += 0x40;
    }
}

extern ClStream g_ClStreams[];

int ClStream_IsActive(unsigned int i) {
    if (!g_ClStream_Initialized) {
        return 0;
    }
    if (i > 5) {
        return 0;
    }
    return g_ClStreams[i].state != 0;
}

int ClStream_SetVolume(unsigned int i, unsigned char vol) {
    ClStream *s;
    ClStream *p;
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > 5) {
        return 0;
    }
    s = &g_ClStreams[i];
    p = s->pair;
    if (p != 0) {
        if (s->state != 0) {
            s->volume = vol;
            p->volume = vol;
            if (s->state > 3) {
                s->flags |= 2;
                p->flags |= 2;
            }
        }
    } else {
        if (s->state != 0) {
            s->volume = vol;
            if (s->state > 3) {
                s->flags |= 2;
            }
        }
    }
    return 1;
}

extern void sndStreamMixParameter(unsigned int stid, unsigned char vol, unsigned char pan, unsigned char span, unsigned char fxvol);
extern void sndStreamDeactivate(unsigned int stid);
extern int DVDClose(DVDFileInfo *file);

static inline void StopStream(ClStream *s) {
    if (s->state != 0) {
        if (s->state > 3) {
            sndStreamMixParameter(s->handle, 0, s->pan, 0x40, 0);
            sndStreamDeactivate(s->handle);
        }
        DVDClose(&s->file);
        s->state = 0;
    }
}

int ClStream_Stop(unsigned int i) {
    ClStream *s;
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > 5) {
        return 0;
    }
    s = &g_ClStreams[i];
    StopStream(s);
    s = g_ClStreams[i].pair;
    if (s != 0) {
        StopStream(s);
    }
    s = g_ClStreams[i].pair2;
    if (s != 0) {
        StopStream(s);
    }
    return 1;
}

int ClStream_FadeOut(unsigned int i, unsigned char v) {
    unsigned int bits;
    ClStream *p;
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > 5) {
        return 0;
    }
    bits = ClampU8(v, 1, 7) << 3;
    p = &g_ClStreams[i];
    if (p->state != 0) {
        p->flags |= bits;
    }
    p = g_ClStreams[i].pair;
    if (p != 0 && p->state != 0) {
        p->flags |= bits;
    }
    p = g_ClStreams[i].pair2;
    if (p != 0 && p->state != 0) {
        p->flags |= bits;
    }
    return 1;
}

#pragma push
#pragma use_lmw_stmw on

extern int OSRestoreInterrupts(int level);
extern int DVDOpen(const char *path, DVDFileInfo *file);

static inline void Lock(void) {
    if (g_ClStream_LockDepth++ == 0) {
        g_ClStream_SavedInterruptLevel = OSDisableInterrupts();
    }
}

static inline void Unlock(void) {
    if (g_ClStream_LockDepth != 0) {
        if (--g_ClStream_LockDepth == 0) {
            OSRestoreInterrupts(g_ClStream_SavedInterruptLevel);
        }
    }
}

static inline unsigned int AllocStream(void) {
    unsigned int i;
    for (i = 0; i < 5; i++) {
        if (g_ClStreams[i].state == 0) {
            g_ClStreams[i].state = 1;
            g_ClStreams[i].pair = 0;
            g_ClStreams[i].pair2 = 0;
            g_ClStreams[i].head = 0;
            g_ClStreams[i].mask = 0;
            g_ClStreams[i].pos = 0;
            g_ClStreams[i].fill = 0;
            g_ClStreams[i].x68 = 0;
            return i;
        }
    }
    return -1;
}

static inline ClStream *GetStream(unsigned int i) {
    return &g_ClStreams[i];
}

int ClStream_PlayStereo(const char *left, const char *right, unsigned char a) {
    unsigned int i, j;
    ClStream *s, *t;
    DVDFileInfo *file;
    if (!g_ClStream_Initialized) return -1;
    Lock();
    i = AllocStream();
    j = AllocStream();
    Unlock();
    if (i == -1 || j == -1) {
        g_ClStreams[i].state = 0;
        g_ClStreams[j].state = 0;
        return -1;
    }
    s = GetStream(i);
    file = &s->file;
    if (!DVDOpen(left, file)) {
        s->state = 0;
        g_ClStreams[j].state = 0;
        return -1;
    }
    t = GetStream(j);
    if (!DVDOpen(right, &t->file)) {
        DVDClose(file);
        s->state = 0;
        t->state = 0;
        return -1;
    }
    g_ClStreams[i].flags = 0;
    g_ClStreams[i].rate = a;
    g_ClStreams[i].volume = 0x7f;
    g_ClStreams[i].pan = 0;
    g_ClStreams[i].bus = 0;
    g_ClStreams[j].flags = 0;
    g_ClStreams[j].rate = a;
    g_ClStreams[j].volume = 0x7f;
    g_ClStreams[j].pan = 0x7f;
    g_ClStreams[j].bus = 0;
    g_ClStreams[i].pair = t;
    g_ClStreams[j].pair2 = s;
    return i;
}

#pragma push
#pragma use_lmw_stmw on

int ClStream_PlayMono(const char *path, unsigned char a, unsigned char b) {
    unsigned int i;
    ClStream *s;
    if (!g_ClStream_Initialized) {
        return -1;
    }
    Lock();
    i = AllocStream();
    Unlock();
    if (i == -1) {
        return -1;
    }
    s = &g_ClStreams[i];
    if (!DVDOpen(path, &s->file)) {
        s->state = 0;
        return -1;
    }
    g_ClStreams[i].flags = 0;
    g_ClStreams[i].rate = a;
    g_ClStreams[i].volume = 0x7f;
    g_ClStreams[i].pan = 0x40;
    g_ClStreams[i].bus = b;
    return i;
}


void ClStream_SetAttractMode(unsigned char v) {
    if (g_clStreamAttractMode != v) {
        g_clStreamAttractMode = v;
    }
}

extern unsigned char g_clStreamBus1Volume;

void ClStream_SetBus1Volume(unsigned char v) {
    if (g_clStreamBus1Volume != v) {
        g_clStreamBus1Volume = v;
    }
}

extern unsigned char g_clStreamBus0Volume;

void ClStream_SetBus0Volume(unsigned char v) {
    if (g_clStreamBus0Volume != v) {
        g_clStreamBus0Volume = v;
    }
}

extern unsigned char g_clStreamAttractVolume;

void ClStream_SetAttractVolume(unsigned char v) {
    if (g_clStreamAttractVolume != v) {
        g_clStreamAttractVolume = v;
    }
}

extern unsigned char g_clStreamGameVolume;

void ClStream_SetGameVolume(unsigned char v) {
    if (g_clStreamGameVolume != v) {
        g_clStreamGameVolume = v;
    }
}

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

#pragma push
#pragma use_lmw_stmw on

extern unsigned int sndStreamAllocEx(unsigned int, void *, unsigned int, unsigned int,
    unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int,
    unsigned int, int (*)(int, unsigned int, int, unsigned int, StreamBuf *), ClStream *, unsigned int);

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
            DebugPrintf("sndStreamAllocEx() is failed.\n");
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

