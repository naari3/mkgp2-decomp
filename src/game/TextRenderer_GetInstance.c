typedef int s32;
typedef unsigned int u32;
typedef s32 M2C_UNK;

u32 Alloc(M2C_UNK);
extern u32 g_textRenderer;

u32 TextRenderer_GetInstance(void) {
    if ((u32) g_textRenderer == 0U) {
        g_textRenderer = Alloc(1);
    }
    return g_textRenderer;
}
