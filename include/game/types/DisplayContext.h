#ifndef GAME_TYPES_DISPLAYCONTEXT_H
#define GAME_TYPES_DISPLAYCONTEXT_H

struct DebugFontHeader;

/* One queued line of debug text (DrawText). */
typedef struct TextEntry {
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ unsigned char color;
    /* 0x09 */ char pad09[3];
    /* 0x0C */ float scale;
    /* 0x10 */ char text[0x74];
} TextEntry;

/* The size of the entry table; DrawText fills at most DISPLAY_TEXT_ENTRIES - 1. */
enum DisplayTextLimit { DISPLAY_TEXT_ENTRIES = 128 };

/* The debug text console (DisplayContext_Init/_Dtor, 0xD8 bytes): the OS
 * font buffer, the text entry table and the GX state DisplayContext_Flush
 * saves and restores around drawing it. */
typedef struct DisplayContext DisplayContext;
struct DisplayContext {
    /* 0x000 */ struct DebugFontHeader *font;
    /* 0x004 */ TextEntry current;
    /* 0x088 */ TextEntry *entries;
    /* 0x08C */ int count;
    /* 0x090 */ int cull;
    /* 0x094 */ float projection[7];
    /* 0x0B0 */ float viewport[6];
    /* 0x0C8 */ unsigned int scissor[4];
#ifdef __cplusplus
    DisplayContext();
    ~DisplayContext();
#endif
};

#endif /* GAME_TYPES_DISPLAYCONTEXT_H */
