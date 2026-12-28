#ifndef GAME_TYPES_CLSTREAM_H
#define GAME_TYPES_CLSTREAM_H

#include "game/types/DVDFileInfo.h"

struct StreamInfo;

/* Merged from 10 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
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
struct ClStream {
    /* 0x000 */ unsigned char state; /* ClStreamState */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ struct ClStream *pair;  /* on a stereo left slot: the right slot */
    /* 0x008 */ struct ClStream *pair2; /* on a stereo right slot: the left slot */
    /* 0x00C */ unsigned int handle;
    /* 0x010 */ unsigned int flags; /* 0x1 resend the rate, 0x2 resend the volume, 0x4 resend
                                     * the pan (0x1 and 0x4 are never set); 0x38 fade-out step
                                     * per frame (ClStream_FadeOut); 0x1C0 counts the silent
                                     * buffers after the end of a stream without a loop, and
                                     * at 0x100 the stream callback stops it */
    /* 0x014 */ unsigned char rate;
    /* 0x015 */ unsigned char volume;
    /* 0x016 */ unsigned char pan;
    /* 0x017 */ unsigned char bus;
    /* 0x018 */ DVDFileInfo file;
    /* 0x054 */ struct StreamInfo *info;
    /* 0x058 */ unsigned int size;
    /* 0x05C */ unsigned char *base;
    /* 0x060 */ unsigned char head;
    /* 0x061 */ unsigned char pad_061[0x3];
    /* 0x064 */ unsigned int mask;  /* two bits per buffer of the ring: 0 free, 1 read from disc, 3 sent to
                                  * ARAM; the stream callback frees it once played */
    /* 0x068 */ unsigned char unused68; /* cleared on open, never read */
    /* 0x069 */ unsigned char pad_069[0x3];
    /* 0x06C */ unsigned int pos;
    /* 0x070 */ unsigned int fill;
    /* 0x074 */ unsigned char pad_074[0x4];
    void FillChunk();
    void Stop();
    unsigned char GetVolume();
    unsigned int GetFrequency();
};

#endif /* GAME_TYPES_CLSTREAM_H */
