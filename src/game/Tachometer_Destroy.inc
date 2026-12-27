extern void SpriteHandle_Destroy(unsigned int);
extern int ReleaseResource(int id);

extern unsigned char g_tachometer_isInitialized;
extern unsigned char g_tachUnit;

extern int g_tachGlyphRes[38][2];
extern unsigned int g_tachSprites[];

/* 0x800AB6BC size:0xC0 */
#pragma exceptions on
int Tachometer_Destroy(void) {
    int i;
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        SpriteHandle_Destroy(g_tachSprites[i]);
    }
    ReleaseResource(g_tachGlyphRes[0][g_tachUnit]);
    ReleaseResource(g_tachGlyphRes[2][g_tachUnit]);
    ReleaseResource(g_tachGlyphRes[28][g_tachUnit]);
    g_tachometer_isInitialized = 0;
    return 1;
}
#pragma exceptions reset

