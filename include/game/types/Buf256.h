#ifndef GAME_TYPES_BUF256_H
#define GAME_TYPES_BUF256_H

/* The 256-character format buffers of the Draw2D_Text* helpers, copied as a
 * whole from a zeroed template in .rodata: narrow (Draw2D_Text*) and wide
 * (Draw2D_WText*). */
typedef struct Buf256 {
    char c[0x100];
} Buf256;

typedef struct WBuf256 {
    unsigned short c[0x100];
} WBuf256;

#endif /* GAME_TYPES_BUF256_H */
