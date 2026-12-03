#ifndef GAME_TYPES_DISPLAYCONTEXT_H
#define GAME_TYPES_DISPLAYCONTEXT_H

struct TextEntry;

/* The debug text console (DisplayContext_Init/_Dtor, 0xD8 bytes): the OS
 * font buffer, the text entry table and the draw state DrawText uses. */
typedef struct DisplayContext DisplayContext;
struct DisplayContext {
    /* 0x000 */ void *fifo;
    /* 0x004 */ int f4;
    /* 0x008 */ int f8;
    /* 0x00C */ unsigned char alpha;
    /* 0x00D */ unsigned char pad_00D[0x3];
    /* 0x010 */ float f10;
    /* 0x014 */ char f14[0x74];
    /* 0x088 */ struct TextEntry *entries;
    /* 0x08C */ int count;
    /* 0x090 */ unsigned char pad_090[0x48];
#ifdef __cplusplus
    DisplayContext();
    ~DisplayContext();
#endif
};

#endif /* GAME_TYPES_DISPLAYCONTEXT_H */
