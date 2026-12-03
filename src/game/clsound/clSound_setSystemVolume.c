extern unsigned char g_soundSystemVolume;
extern const char lbl_8037D038[];
extern void DebugPrintf(const char *fmt, ...);

void clSound_setSystemVolume(unsigned char v) {
    if (v > 0x80) {
        v = 0x80;
    }
    if (g_soundSystemVolume != v) {
        g_soundSystemVolume = v;
    }
    DebugPrintf(lbl_8037D038, g_soundSystemVolume);
}
