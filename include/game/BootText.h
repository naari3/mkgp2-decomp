#ifndef GAME_BOOTTEXT_H
#define GAME_BOOTTEXT_H

/* The boot text screen's cell size: width and height are a character cell
 * in pixels (the columns and rows of g_bootTextCols / g_bootTextRows come
 * from them). The first four words are zeroed by the constructor (fieldC
 * not even that) and nothing reads them. */
struct BootTextBuffer {
    unsigned int field0, field4, field8, fieldC, width, height;
    BootTextBuffer() { field4=0; field8=0; width=11; height=14; field0=0; }
};

extern "C" {
extern char *g_bootTextChars;       /* one character per cell */
extern unsigned int g_bootTextCols;
extern unsigned int g_bootTextRows;
extern unsigned int g_bootTextCells;
extern BootTextBuffer *g_bootTextBuffer;
}

#endif /* GAME_BOOTTEXT_H */
