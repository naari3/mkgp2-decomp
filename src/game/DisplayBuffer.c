/* Four display-buffer descriptors, their links, and render state, and the
 * lookup of one descriptor by index.
 * The TU owns the three .bss arrays, so the loop addresses them from one pooled base.
 * Built as C++: C++ lays out the uninitialized arrays in definition order (C uses first-use order). */
typedef struct DisplayBufferState {
    unsigned short width, height;
    int mode;
    void *context;
    int a,b,c,d;
    float scale;
    unsigned char flags[4];
} DisplayBufferState;
typedef struct BufferLink { DisplayBufferState *buffer; int value; } BufferLink;
typedef struct BufferEntry { int a,b; BufferLink *link; } BufferEntry;
extern "C" {
BufferEntry g_displayBufferEntries[4];
BufferLink g_displayBufferLinks[4];
DisplayBufferState g_displayBufferStates[4];
}
extern "C" int GetDisplayBufferIndex(void);

/* Out of range [0, 3]: the current display buffer. */
extern "C" int *DisplayBuffer_GetByIndex(int idx) {
    if (idx < 0 || idx > 3) {
        idx = GetDisplayBufferIndex();
    }
    return &g_displayBufferEntries[idx].a;
}

extern "C" void *GetDisplayContext(int);
extern "C" void DisplayBuffers_Reset(void) {
    DisplayBufferState *state;
    BufferLink *link;
    BufferEntry *entry;
    int i;
    state = g_displayBufferStates;
    link = g_displayBufferLinks;
    entry = g_displayBufferEntries;
    for(i=0;i<=3;i++) {
        state->width = 128;
        state->height = 128;
        state->mode = 4;
        state->context = GetDisplayContext(i);
        state->a = 0;
        state->b = 0;
        state->c = 0;
        state->d = 0;
        state->scale = 0.0f;
        state->flags[0] = 0;
        state->flags[1] = 0;
        entry->a = 0;
        state->flags[2] = 0;
        link->buffer = state;
        entry->b = 1;
        state->flags[3] = 0;
        entry->link = link;
        link->value = 0;
        state++; entry++; link++;
    }
}
