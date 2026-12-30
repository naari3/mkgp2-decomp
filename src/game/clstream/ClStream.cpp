/* musyx.h first: its MSL C headers have to come before the libc ones of
 * dolphin/os.h. */
#include <musyx/musyx.h>
#include "dolphin/os.h"
#include "game/clstream/ClStream.h"
#include "game/OSAlloc_Game.h"
#include "game/types/mem_fns.h"
#include "dolphin/dvd.h"
#include "game/clsound/ClSound.h"
#include "game/types/StreamInfo.h"
#include "game/Debug.h"

struct StreamInfo;

/* ClStream::state, stepped by the stream tick (ClStream.cpp). */
enum ClStreamState {
    CLSTREAM_IDLE = 0,
    CLSTREAM_OPEN = 1,    /* read the stream header */
    CLSTREAM_PREFILL = 2, /* fill the ring before starting (both halves of a pair) */
    CLSTREAM_START = 3,   /* set the mix and activate the voice */
    CLSTREAM_PLAY = 4,    /* refill played buffers, apply fades and changes */
    CLSTREAM_STOP = 5     /* deactivate and close */
};

/* One streamed-audio slot (g_ClStreams: BGM and race voice tracks read from
 * DVD in blocks into a ring buffer); a stereo track uses a pair of slots. */
typedef struct ClStream ClStream;
/* The streams. The clStream calls check an index with `> CLSTREAM_COUNT`,
 * so they let CLSTREAM_COUNT itself through (docs/notes/original_bugs.md). */
enum { CLSTREAM_COUNT = 5 };

/* ClStream::flags. */
enum {
    CLSTREAM_RESEND_RATE = 0x1,   /* only from the unused setSpeed */
    CLSTREAM_RESEND_VOLUME = 0x2,
    CLSTREAM_RESEND_PAN = 0x4,    /* only from the unused setPan */
    CLSTREAM_RESEND = 0x7,
    CLSTREAM_FADE_MASK = 0x38,    /* fade-out step per frame (clStream::fade) */
    CLSTREAM_FADE_SHIFT = 3,
    CLSTREAM_SILENT_ONE = 0x40,   /* the count of silent buffers after the end of */
    CLSTREAM_SILENT_MASK = 0x1C0, /* a stream without a loop; at CLSTREAM_SILENT_END */
    CLSTREAM_SILENT_END = 0x100   /* the stream callback stops it */
};

struct ClStream {
    /* 0x000 */ unsigned char state; /* ClStreamState */
    /* 0x004 */ ClStream *pair;  /* on a stereo left slot: the right slot */
    /* 0x008 */ ClStream *pair2; /* on a stereo right slot: the left slot */
    /* 0x00C */ unsigned int handle;
    /* 0x010 */ unsigned int flags; /* CLSTREAM_RESEND_*, _FADE_*, _SILENT_* */
    /* 0x014 */ unsigned char rate;
    /* 0x015 */ unsigned char volume;
    /* 0x016 */ unsigned char pan;
    /* 0x017 */ unsigned char bus;
    /* 0x018 */ DVDFileInfo file;
    /* 0x054 */ StreamInfo *info;
    /* 0x058 */ unsigned int size;
    /* 0x05C */ unsigned char *base;
    /* 0x060 */ unsigned char head;
    /* 0x064 */ unsigned int mask;  /* two bits per buffer of the ring: 0 free, 1 read from disc, 3 sent to
                                  * ARAM; the stream callback frees it once played */
    /* 0x068 */ unsigned char unused68; /* cleared on open, never read */
    /* 0x06C */ unsigned int pos;
    /* 0x070 */ unsigned int fill;
    /* 0x074 */ unsigned char pad_074[0x4];
    void FillChunk();
    void Stop();
    unsigned char GetVolume();
    unsigned int GetFrequency();
};
extern "C" {

/* ClStream (0x80194184..0x801954F4): the streamed audio players, five
 * slots read from DVD into a ring buffer (g_ClStreams). */

/* The ring of each slot: four ADPCM buffers of 0x35A0 bytes, 0x5DD8
 * samples each (14 samples to 8 bytes). */
enum {
    CLSTREAM_BUF_BYTES = 0x35A0,
    CLSTREAM_BUF_SAMPLES = 0x5DD8,
    CLSTREAM_BUFS = 4
};

ClStream g_ClStreams[CLSTREAM_COUNT];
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

} /* extern "C" */

static void ResetStream(int i) {
    g_ClStreams[i].state = CLSTREAM_IDLE;
    g_ClStreams[i].info = 0;
    g_ClStreams[i].handle = -1;
    g_ClStreams[i].base = 0;
}

/* The gotos stay: breaking out of the loop and testing i < CLSTREAM_COUNT
 * after it gives different code (tried 12-28). */
void clStream::init(void) {
    int i;
    if (g_ClStream_Initialized) return;
    for (i = 0; i < CLSTREAM_COUNT; i++) {
        ResetStream(i);
    }
    g_clStreamReadBuffer = (unsigned char *)OSAllocFromHeap(__OSCurrHeap, 0x35c0);
    if (g_clStreamReadBuffer == 0) goto fail;
    for (i = 0; i < CLSTREAM_COUNT; i++) {
        g_ClStreams[i].info = (StreamInfo *)OSAllocFromHeap(__OSCurrHeap, 0x60);
        if (g_ClStreams[i].info == 0) goto fail;
        g_ClStreams[i].base = (unsigned char *)OSAllocFromHeap(__OSCurrHeap, CLSTREAM_BUFS * CLSTREAM_BUF_BYTES);
        if (g_ClStreams[i].base == 0) goto fail;
        g_ClStreams[i].handle = sndStreamAllocEx(0xff, g_ClStreams[i].base,
            0x17760, 0xbb80, 0x7f, 0x40, 0x40, 0, 0, 0, 0x30001,
            clStream::fillCallback, (u32)&g_ClStreams[i], 0);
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
    for (i = 0; i < CLSTREAM_COUNT; i++) {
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

/* MusyX calls: see clStream::init. */
void clStream::shutdown(void) {
    if (!g_ClStream_Initialized) {
        return;
    }
    if (g_clStreamReadBuffer != 0) {
        OSFreeToHeap(__OSCurrHeap, g_clStreamReadBuffer);
        g_clStreamReadBuffer = 0;
    }
    for (int i = 0; i < CLSTREAM_COUNT; i++) {
        sndStreamFree(g_ClStreams[i].handle);
        OSFreeToHeap(__OSCurrHeap, g_ClStreams[i].info);
        OSFreeToHeap(__OSCurrHeap, g_ClStreams[i].base);
        ResetStream(i);
    }
    g_ClStream_Initialized = 0;
}

void clStream::setGameVolume(unsigned char volume) {
    if (g_clStreamGameVolume != volume) {
        g_clStreamGameVolume = volume;
    }
}

void clStream::setAttractVolume(unsigned char volume) {
    if (g_clStreamAttractVolume != volume) {
        g_clStreamAttractVolume = volume;
    }
}

void clStream::setBus0Volume(unsigned char volume) {
    if (g_clStreamBus0Volume != volume) {
        g_clStreamBus0Volume = volume;
    }
}

void clStream::setBus1Volume(unsigned char volume) {
    if (g_clStreamBus1Volume != volume) {
        g_clStreamBus1Volume = volume;
    }
}

void clStream::setAttractMode(unsigned char on) {
    if (g_clStreamAttractMode != on) {
        g_clStreamAttractMode = on;
    }
}

/* Interrupts off while the stream table is changed; Lock and Unlock nest. */
static void Lock(void) {
    if (g_ClStream_LockDepth++ == 0) {
        g_ClStream_SavedInterruptLevel = OSDisableInterrupts();
    }
}

static void Unlock(void) {
    if (g_ClStream_LockDepth != 0) {
        if (--g_ClStream_LockDepth == 0) {
            OSRestoreInterrupts(g_ClStream_SavedInterruptLevel);
        }
    }
}

/* Takes the first idle of the five stream slots and clears it. -1 when all
 * are in use. */
static unsigned int AllocStream(void) {
    for (unsigned int i = 0; i < CLSTREAM_COUNT; i++) {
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
 * clStream::updateAll starts it. */
int clStream::playMono(const char *path, unsigned char rate, unsigned char bus) {
    if (!g_ClStream_Initialized) {
        return -1;
    }
    Lock();
    unsigned int i = AllocStream();
    Unlock();
    if (i == -1) {
        return -1;
    }
    ClStream *s = &g_ClStreams[i];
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

static ClStream *GetStream(unsigned int i) {
    return &g_ClStreams[i];
}

/* Opens a stereo stream as two slots, left panned full left and right full
 * right, linked so that they start together (the left's pair is the right
 * slot, the right's pair2 the left). Returns the left slot, or -1. When
 * only one slot is free, the -1 of the other indexes g_ClStreams[-1]. */
int clStream::playStereo(const char *left, const char *right, unsigned char rate) {
    if (!g_ClStream_Initialized) return -1;
    Lock();
    unsigned int i = AllocStream();
    unsigned int j = AllocStream();
    Unlock();
    if (i == -1 || j == -1) {
        g_ClStreams[i].state = CLSTREAM_IDLE;
        g_ClStreams[j].state = CLSTREAM_IDLE;
        return -1;
    }
    ClStream *s = GetStream(i);
    DVDFileInfo *file = &s->file;
    if (!DVDOpen(left, file)) {
        s->state = CLSTREAM_IDLE;
        g_ClStreams[j].state = CLSTREAM_IDLE;
        return -1;
    }
    ClStream *t = GetStream(j);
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

/* Fades stream index (and its stereo partner) out by speed (1..7) steps
 * a frame. Returns 0 for a bad index, 1 otherwise. */
unsigned char clStream::fade(unsigned int index, unsigned char speed) {
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (index > CLSTREAM_COUNT) {
        return 0;
    }
    unsigned int bits = Clamp<unsigned char>(speed, 1, 7) << CLSTREAM_FADE_SHIFT;
    ClStream *p = &g_ClStreams[index];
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
        if (state > CLSTREAM_START) {
            sndStreamMixParameter(handle, 0, pan, 0x40, 0);
            sndStreamDeactivate(handle);
        }
        DVDClose(&file);
        state = CLSTREAM_IDLE;
    }
}

/* Stops stream i and its stereo partner at once: silences and deactivates
 * the voice once it plays, and closes the file. */
unsigned char clStream::stop(unsigned int i) {
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > CLSTREAM_COUNT) {
        return 0;
    }
    ClStream *s = &g_ClStreams[i];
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

/* Sets the volume of stream i (and its partner); a playing stream sends
 * it on the next update. */
unsigned char clStream::setVolume(unsigned int i, unsigned char vol) {
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > CLSTREAM_COUNT) {
        return 0;
    }
    ClStream *s = &g_ClStreams[i];
    ClStream *p = s->pair;
    if (p != 0) {
        if (s->state != CLSTREAM_IDLE) {
            s->volume = vol;
            p->volume = vol;
            if (s->state > CLSTREAM_START) {
                s->flags |= CLSTREAM_RESEND_VOLUME;
                p->flags |= CLSTREAM_RESEND_VOLUME;
            }
        }
    } else if (s->state != CLSTREAM_IDLE) {
        s->volume = vol;
        if (s->state > CLSTREAM_START) {
            s->flags |= CLSTREAM_RESEND_VOLUME;
        }
    }
    return 1;
}

/* ASSUMED: the setters behind clStream::setPan and setSpeed (ClSound.cpp),
 * dropped by the linker with them. The update still handles their
 * CLSTREAM_RESEND_PAN and _RATE, which nothing else sets. */
unsigned char clStream::setPan(unsigned int i, unsigned char pan) {
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > CLSTREAM_COUNT) {
        return 0;
    }
    ClStream *s = &g_ClStreams[i];
    if (s->state != CLSTREAM_IDLE) {
        s->pan = pan;
        if (s->state > CLSTREAM_START) {
            s->flags |= CLSTREAM_RESEND_PAN;
        }
    }
    return 1;
}

unsigned char clStream::setSpeed(unsigned int i, unsigned char speed) {
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > CLSTREAM_COUNT) {
        return 0;
    }
    ClStream *s = &g_ClStreams[i];
    if (s->state != CLSTREAM_IDLE) {
        s->rate = speed;
        if (s->state > CLSTREAM_START) {
            s->flags |= CLSTREAM_RESEND_RATE;
        }
    }
    return 1;
}

unsigned char clStream::isActive(unsigned int i) {
    if (!g_ClStream_Initialized) {
        return 0;
    }
    if (i > CLSTREAM_COUNT) {
        return 0;
    }
    return g_ClStreams[i].state != CLSTREAM_IDLE;
}

/* Reads the rest of the head buffer of the ring (0x35A0 bytes) from disc
 * when that buffer is free, and marks it read once full. At the end of the
 * file it goes back to the loop start, or, without a loop, fills the
 * buffer with silence and counts it. */
void ClStream::FillChunk() {
    if (((mask >> (head * 2)) & 3) != 0) return;
    unsigned int rem = CLSTREAM_BUF_BYTES - fill;
    unsigned int n = rem;
    if (pos + rem > size) n = size - pos;
    if (n != 0) {
        unsigned int aligned = pos & ~3;
        unsigned int len = (pos + n - aligned + 0x1f) & ~0x1f;
        int r = DVDReadPrio(&file, g_clStreamReadBuffer, len, aligned + 0x60, 2);
        if (r < len) {
            if (r < 0) {
                memset(g_clStreamReadBuffer, 0, len);
            } else {
                memset(g_clStreamReadBuffer + r, 0, len - r);
            }
            DebugPrintf(" *** streaning error request:%d response:%d\n", len, r);
        }
        memcpy((void *)((unsigned int)base + head * CLSTREAM_BUF_BYTES + fill), pos - aligned + g_clStreamReadBuffer, n);
        pos += n;
        fill += n;
        if (fill >= CLSTREAM_BUF_BYTES) {
            mask |= 1 << (head * 2);
            fill = 0;
        }
    } else if (info->loop != 0) {
        pos = info->loopStart >> 1;
    } else {
        memset(base + head * CLSTREAM_BUF_BYTES + fill, 0, rem);
        mask |= 1 << (head * 2);
        fill = 0;
        if ((flags & CLSTREAM_SILENT_MASK) != CLSTREAM_SILENT_END) flags += CLSTREAM_SILENT_ONE;
    }
}

/* The stream's volume scaled by its bus's volume and the attract or game
 * volume (each out of 128). */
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

/* The file's rate raised by the stream's step: 5, 10, 15, 25 or 50 %, and
 * step 6 four times. */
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
void clStream::updateAll(void) {
    DVDFileInfo *firstFile;
    ClStream *end;
    if (g_ClStream_Initialized) {
        if (g_ClStream_LockDepth++ == 0) g_ClStream_SavedInterruptLevel = OSDisableInterrupts();
        ClStream *s = g_ClStreams;
        firstFile = &g_ClStreams[0].file;
        end = &g_ClStreams[4];
        for (; s <= end; s++) {
            unsigned int loopEnd;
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
                sndStreamADPCMParameter(s->handle, (SND_ADPCMSTREAM_INFO *)s->info->adpcm);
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
                    sndStreamARAMUpdate(s->handle, s->head * CLSTREAM_BUF_SAMPLES, CLSTREAM_BUF_SAMPLES, 0, 0);
                    s->mask |= 2 << (s->head * 2);
                    if (++s->head >= 4) s->head = 0;
                }
                if (s->flags & CLSTREAM_FADE_MASK) {
                    unsigned char step = (s->flags & CLSTREAM_FADE_MASK) >> CLSTREAM_FADE_SHIFT;
                    if (s->volume > step) {
                        s->volume -= step;
                        s->flags |= CLSTREAM_RESEND_VOLUME;
                    } else {
                        s->volume = 0;
                        s->flags |= CLSTREAM_RESEND_VOLUME;
                        s->state = CLSTREAM_STOP;
                        break;
                    }
                }
                if (s->flags & CLSTREAM_RESEND_RATE) sndStreamFrq(s->handle, s->GetFrequency());
                if ((s->flags & CLSTREAM_RESEND_VOLUME) || (s->flags & CLSTREAM_RESEND_PAN)) {
                    sndStreamMixParameter(s->handle, s->GetVolume(), s->pan, 64, 0);
                    s->flags &= ~CLSTREAM_RESEND;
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
/* MusyX asks for more samples; user is the stream (g_ClStreams entry). */
u32 clStream::fillCallback(void *buffer1, u32 avail, void *buffer2, u32 extra, u32 user) {
    ClStream *s = (ClStream *)user;
    unsigned int total = avail + extra;
    int freed = 0;
    if (total < CLSTREAM_BUF_SAMPLES) {
        return 0;
    }
    for (int i = 0; i < 4 && total >= CLSTREAM_BUF_SAMPLES; i++) {
        int idx = s->head + i;
        if (idx >= 4) {
            idx -= 4;
        }
        if (((s->mask >> (idx * 2)) & 3) != 3) {
            break;
        }
        s->mask &= ~(3 << (idx * 2));
        total -= CLSTREAM_BUF_SAMPLES;
        freed += CLSTREAM_BUF_SAMPLES;
    }
    if (s->flags & CLSTREAM_SILENT_END) {
        s->state = CLSTREAM_STOP;
    }
    return freed;
}
