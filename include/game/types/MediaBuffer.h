#ifndef GAME_TYPES_MEDIABUFFER_H
#define GAME_TYPES_MEDIABUFFER_H

/* One of TCPConn's six transmit buffers (g_mediaBuffers): whether it is in
 * use, and its memory. */
typedef struct MediaBuffer MediaBuffer;
struct MediaBuffer {
    /* 0x000 */ unsigned char busy;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ void *data;
};

#endif /* GAME_TYPES_MEDIABUFFER_H */
