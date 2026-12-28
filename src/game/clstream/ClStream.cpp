extern "C" {
#include "game/OSAlloc_Game.h"
#include "game/types/mem_fns.h"

/* ClStream (0x80194184..0x801954F4): the streamed audio players, five
 * slots read from DVD into a ring buffer (g_ClStreams). */
#include "game/types/ClStream.h"

#include "game/clsound/ClSound.h"
#include "game/clsound_s25_private.h"
#include "game/types/StreamInfo.h"
ClStream g_ClStreams[5];
unsigned char g_ClStream_Initialized;
unsigned char g_clStreamAttractMode;
int g_ClStream_SavedInterruptLevel;
unsigned int g_ClStream_LockDepth;
unsigned char *g_clStreamReadBuffer;
/* Stream volumes, 0x80 = full (.sdata). */
unsigned char g_clStreamGameVolume = 0x80;
unsigned char g_clStreamAttractVolume = 0x80;
unsigned char g_clStreamBus0Volume = 0x80;
unsigned char g_clStreamBus1Volume = 0x80;
extern unsigned char g_clStreamAttractMode, g_clStreamBus1Volume, g_clStreamBus0Volume, g_clStreamAttractVolume, g_clStreamGameVolume;
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int);
#include "game/Debug.h"

#include "game/types/DVDFileInfo.h"
} /* extern "C" */

extern "C" int ClStream_FillCallback(int unused0, unsigned int avail, int unused2, unsigned int extra, ClStream *s);

/* MusyX, see the note above sndStreamMixParameter.
 * The gotos stay: breaking out of the loop and testing i < 5 after it gives
 * different code (tried 12-28). */
extern "C" void ClStream_Init(void) {
    int i;
    if (g_ClStream_Initialized) return;
    for (i = 0; i < 5; i++) {
        g_ClStreams[i].state = CLSTREAM_IDLE;
        g_ClStreams[i].info = 0;
        g_ClStreams[i].handle = -1;
        g_ClStreams[i].base = 0;
    }
    g_clStreamReadBuffer = (unsigned char *)OSAllocFromHeap(__OSCurrHeap, 0x35c0);
    if (g_clStreamReadBuffer == 0) goto fail;
    for (i = 0; i < 5; i++) {
        g_ClStreams[i].info = (StreamInfo *)OSAllocFromHeap(__OSCurrHeap, 0x60);
        if (g_ClStreams[i].info == 0) goto fail;
        g_ClStreams[i].base = (unsigned char *)OSAllocFromHeap(__OSCurrHeap, 0xd680);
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
        g_ClStreams[i].state = CLSTREAM_IDLE;
        g_ClStreams[i].info = 0;
        if (g_ClStreams[i].handle != -1) sndStreamFree(g_ClStreams[i].handle);
        g_ClStreams[i].handle = -1;
        g_ClStreams[i].base = 0;
    }
    g_ClStream_Initialized = 0;
}

/* MusyX, see the note above sndStreamMixParameter */
extern "C" void ClStream_Shutdown(void) {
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
        g_ClStreams[i].state = CLSTREAM_IDLE;
        g_ClStreams[i].info = 0;
        g_ClStreams[i].handle = -1;
        g_ClStreams[i].base = 0;
    }
    g_ClStream_Initialized = 0;
}

extern "C" void ClStream_SetGameVolume(unsigned char volume) {
    if (g_clStreamGameVolume != volume) {
        g_clStreamGameVolume = volume;
    }
}

extern "C" void ClStream_SetAttractVolume(unsigned char volume) {
    if (g_clStreamAttractVolume != volume) {
        g_clStreamAttractVolume = volume;
    }
}

extern "C" void ClStream_SetBus0Volume(unsigned char volume) {
    if (g_clStreamBus0Volume != volume) {
        g_clStreamBus0Volume = volume;
    }
}

extern "C" void ClStream_SetBus1Volume(unsigned char volume) {
    if (g_clStreamBus1Volume != volume) {
        g_clStreamBus1Volume = volume;
    }
}

extern "C" void ClStream_SetAttractMode(unsigned char on) {
    if (g_clStreamAttractMode != on) {
        g_clStreamAttractMode = on;
    }
}

/* Interrupts off while the stream table is changed; Lock and Unlock nest. */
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

/* Takes the first idle of the five stream slots and clears it. -1 when all
 * are in use. */
static inline unsigned int AllocStream(void) {
    unsigned int i;
    for (i = 0; i < 5; i++) {
        if (g_ClStreams[i].state == CLSTREAM_IDLE) {
            g_ClStreams[i].state = CLSTREAM_OPEN;
            g_ClStreams[i].pair = 0;
            g_ClStreams[i].pair2 = 0;
            g_ClStreams[i].head = 0;
            g_ClStreams[i].mask = 0;
            g_ClStreams[i].pos = 0;
            g_ClStreams[i].fill = 0;
            g_ClStreams[i].unused68 = 0;
            return i;
        }
    }
    return -1;
}

/* Opens a mono stream, centred, on mix bus 0 or 1; returns its slot or -1.
 * ClStream_UpdateAll starts it. */
extern "C" int ClStream_PlayMono(const char *path, unsigned char rate, unsigned char bus) {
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
        s->state = CLSTREAM_IDLE;
        return -1;
    }
    g_ClStreams[i].flags = 0;
    g_ClStreams[i].rate = rate;
    g_ClStreams[i].volume = 0x7f;
    g_ClStreams[i].pan = 0x40;
    g_ClStreams[i].bus = bus;
    return i;
}

static inline ClStream *GetStream(unsigned int i) {
    return &g_ClStreams[i];
}

/* Opens a stereo stream as two slots, left panned full left and right full
 * right, linked so that they start together (the left's pair is the right
 * slot, the right's pair2 the left). Returns the left slot, or -1. When
 * only one slot is free, the -1 of the other indexes g_ClStreams[-1]. */
extern "C" int ClStream_PlayStereo(const char *left, const char *right, unsigned char rate) {
    unsigned int i, j;
    ClStream *s, *t;
    DVDFileInfo *file;
    if (!g_ClStream_Initialized) return -1;
    Lock();
    i = AllocStream();
    j = AllocStream();
    Unlock();
    if (i == -1 || j == -1) {
        g_ClStreams[i].state = CLSTREAM_IDLE;
        g_ClStreams[j].state = CLSTREAM_IDLE;
        return -1;
    }
    s = GetStream(i);
    file = &s->file;
    if (!DVDOpen(left, file)) {
        s->state = CLSTREAM_IDLE;
        g_ClStreams[j].state = CLSTREAM_IDLE;
        return -1;
    }
    t = GetStream(j);
    if (!DVDOpen(right, &t->file)) {
        DVDClose(file);
        s->state = CLSTREAM_IDLE;
        t->state = CLSTREAM_IDLE;
        return -1;
    }
    g_ClStreams[i].flags = 0;
    g_ClStreams[i].rate = rate;
    g_ClStreams[i].volume = 0x7f;
    g_ClStreams[i].pan = 0;
    g_ClStreams[i].bus = 0;
    g_ClStreams[j].flags = 0;
    g_ClStreams[j].rate = rate;
    g_ClStreams[j].volume = 0x7f;
    g_ClStreams[j].pan = 0x7f;
    g_ClStreams[j].bus = 0;
    g_ClStreams[i].pair = t;
    g_ClStreams[j].pair2 = s;
    return i;
}

extern "C" unsigned char ClStream_FadeOut(unsigned int index, unsigned char speed) {
    unsigned int bits;
    ClStream *p;
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (index > 5) {
        return 0;
    }
    bits = Clamp<unsigned char>(speed, 1, 7) << 3;
    p = &g_ClStreams[index];
    if (p->state != CLSTREAM_IDLE) {
        p->flags |= bits;
    }
    p = g_ClStreams[index].pair;
    if (p != 0 && p->state != CLSTREAM_IDLE) {
        p->flags |= bits;
    }
    p = g_ClStreams[index].pair2;
    if (p != 0 && p->state != CLSTREAM_IDLE) {
        p->flags |= bits;
    }
    return 1;
}

inline void ClStream::Stop() {
    if (state != CLSTREAM_IDLE) {
        if (state > 3) {
            sndStreamMixParameter(handle, 0, pan, 0x40, 0);
            sndStreamDeactivate(handle);
        }
        DVDClose(&file);
        state = CLSTREAM_IDLE;
    }
}

extern "C" unsigned char ClStream_Stop(unsigned int i) {
    ClStream *s;
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > 5) {
        return 0;
    }
    s = &g_ClStreams[i];
    s->Stop();
    s = g_ClStreams[i].pair;
    if (s != 0) {
        s->Stop();
    }
    s = g_ClStreams[i].pair2;
    if (s != 0) {
        s->Stop();
    }
    return 1;
}

extern "C" unsigned char ClStream_SetVolume(unsigned int i, unsigned char vol) {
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
        if (s->state != CLSTREAM_IDLE) {
            s->volume = vol;
            p->volume = vol;
            if (s->state > 3) {
                s->flags |= 2;
                p->flags |= 2;
            }
        }
    } else {
        if (s->state != CLSTREAM_IDLE) {
            s->volume = vol;
            if (s->state > 3) {
                s->flags |= 2;
            }
        }
    }
    return 1;
}

extern "C" unsigned char ClStream_IsActive(unsigned int i) {
    if (!g_ClStream_Initialized) {
        return 0;
    }
    if (i > 5) {
        return 0;
    }
    return g_ClStreams[i].state != CLSTREAM_IDLE;
}

/* MSL string.h is not available to this unit */
/* Reads the rest of the head buffer of the ring (0x35A0 bytes) from disc
 * when that buffer is free, and marks it read once full. At the end of the
 * file it goes back to the loop start, or, without a loop, fills the
 * buffer with silence and counts it. */
void ClStream::FillChunk() {
    unsigned int rem;
    unsigned int n;
    unsigned int aligned;
    unsigned int len;
    int r;
    if (((this->mask >> (this->head * 2)) & 3) != 0) return;
    rem = 0x35a0 - this->fill;
    n = rem;
    if (this->pos + rem > this->size) n = this->size - this->pos;
    if (n != 0) {
        aligned = this->pos & ~3;
        len = (this->pos + n - aligned + 0x1f) & ~0x1f;
        r = DVDReadPrio(&this->file, g_clStreamReadBuffer, len, aligned + 0x60, 2);
        if (r < len) {
            if (r < 0) {
                memset(g_clStreamReadBuffer, 0, len);
            } else {
                memset(g_clStreamReadBuffer + r, 0, len - r);
            }
            DebugPrintf(" *** streaning error request:%d response:%d\n", len, r);
        }
        memcpy((void *)((unsigned int)this->base + this->head * 0x35a0 + this->fill), g_clStreamReadBuffer + (this->pos - aligned), n);
        this->pos += n;
        this->fill += n;
        if (this->fill >= 0x35a0) {
            this->mask |= 1 << (this->head * 2);
            this->fill = 0;
        }
    } else if (this->info->loop != 0) {
        this->pos = this->info->loopStart >> 1;
    } else {
        memset(this->base + this->head * 0x35a0 + this->fill, 0, rem);
        this->mask |= 1 << (this->head * 2);
        this->fill = 0;
        if ((this->flags & 0x1c0) != 0x100) this->flags += 0x40;
    }
}

/* MusyX stream calls: musyx/musyx.h needs the MSL C headers (math.h,
 * stdint.h), which this unit builds without. */
inline unsigned char ClStream::GetVolume() {
    unsigned int volume;
    if (g_clStreamAttractMode) {
        if (bus == 1) volume = ((unsigned int)g_clStreamBus1Volume * g_clStreamAttractVolume) >> 7;
        else volume = ((unsigned int)g_clStreamBus0Volume * g_clStreamAttractVolume) >> 7;
    } else {
        if (bus == 1) volume = ((unsigned int)g_clStreamBus1Volume * g_clStreamGameVolume) >> 7;
        else volume = ((unsigned int)g_clStreamBus0Volume * g_clStreamGameVolume) >> 7;
    }
    return (this->volume * volume) >> 7;
}

inline unsigned int ClStream::GetFrequency() {
    unsigned int frequency = info->frequency;
    switch (rate) {
    case 1: frequency += (unsigned int)(0.05f * frequency); break;
    case 2: frequency += (unsigned int)(0.1f * frequency); break;
    case 3: frequency += (unsigned int)(0.15f * frequency); break;
    case 4: frequency += frequency >> 2; break;
    case 5: frequency += frequency >> 1; break;
    case 6: frequency <<= 2; break;
    }
    return frequency;
}

/* Once a frame, interrupts off, steps each slot: OPEN reads the stream
 * header, PREFILL reads ahead until the ring is full (a pair starts only
 * when both halves are), START sets the mix and activates the stream,
 * PLAY keeps reading ahead, sends full buffers to ARAM and steps a fade
 * out, and STOP shuts the stream and closes its file. */
extern "C" void ClStream_UpdateAll(void) {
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
            case CLSTREAM_OPEN:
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
                s->state = CLSTREAM_PREFILL;
                break;
            case CLSTREAM_PREFILL:
                s->FillChunk();
                if (((s->mask >> (s->head * 2)) & 3) == 1) {
                    s->mask |= 2 << (s->head * 2);
                    if (++s->head >= 4) s->head = 0;
                }
                if (((s->mask >> (s->head * 2)) & 3) == 3) {
                    if (s->pair) {
                        if (s->pair->state == CLSTREAM_PREFILL && ((s->mask >> (s->head * 2)) & 3) == 3) {
                            s->state = CLSTREAM_START;
                            s->pair->state = CLSTREAM_START;
                        }
                    } else if (!s->pair2) s->state = CLSTREAM_START;
                }
                break;
            case CLSTREAM_START:
                sndStreamMixParameter(s->handle, s->GetVolume(), s->pan, 64, 0);
                sndStreamFrq(s->handle, s->GetFrequency());
                sndStreamADPCMParameter(s->handle, s->info->adpcm);
                sndStreamARAMUpdate(s->handle, 0, 0x17760, 0, 0);
                if (!sndStreamActivate(s->handle)) {
                    /* slot 0 is closed, whichever slot failed */
                    DVDClose(firstFile);
                    g_ClStreams[0].state = CLSTREAM_IDLE;
                } else s->state = CLSTREAM_PLAY;
                break;
            case CLSTREAM_PLAY:
                s->FillChunk();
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
                        s->state = CLSTREAM_STOP;
                        break;
                    }
                }
                if (s->flags & 1) sndStreamFrq(s->handle, s->GetFrequency());
                if ((s->flags & 2) || (s->flags & 4)) {
                    sndStreamMixParameter(s->handle, s->GetVolume(), s->pan, 64, 0);
                    s->flags &= ~7;
                }
                break;
            case CLSTREAM_STOP:
                sndStreamMixParameter(s->handle, 0, s->pan, 64, 0);
                sndStreamDeactivate(s->handle);
                DVDClose(&s->file);
                s->state = CLSTREAM_IDLE;
                break;
            }
        }
        if (g_ClStream_LockDepth != 0 && --g_ClStream_LockDepth == 0) OSRestoreInterrupts(g_ClStream_SavedInterruptLevel);
    }
}

/* The MusyX stream callback: frees, from the head of the ring, each buffer
 * that is in ARAM while avail + extra still covers one buffer (0x5DD8
 * samples, the 0x35A0 ADPCM bytes of a buffer), and returns the samples
 * freed. A stream that has played four silent buffers after its end is
 * stopped. */
int ClStream_FillCallback(int unused0, unsigned int avail, int unused2, unsigned int extra, ClStream *s) {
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
        if (((s->mask >> (idx * 2)) & 3) != 3) {
            break;
        }
        s->mask &= ~(3 << (idx * 2));
        total -= 0x5dd8;
        freed += 0x5dd8;
    }
    if (s->flags & 0x100) {
        s->state = CLSTREAM_STOP;
    }
    return freed;
}
