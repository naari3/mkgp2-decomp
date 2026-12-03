extern void *Alloc(int size);
extern void *g_textRenderer;

void *TextRenderer_GetInstance(void) {
    if (g_textRenderer == 0) {
        g_textRenderer = Alloc(1);
    }
    return g_textRenderer;
}
