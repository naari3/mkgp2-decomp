extern unsigned char g_soundAttractVolume;
extern const char lbl_8037D014[];
extern void ClStream_SetAttractVolume(unsigned char v);
extern void DebugPrintf(const char *fmt, ...);

void clSound_setAttractVolume(unsigned char v) {
    if (v > 0x80) {
        v = 0x80;
    }
    if (g_soundAttractVolume != v) {
        g_soundAttractVolume = v;
        ClStream_SetAttractVolume(v);
    }
    DebugPrintf(lbl_8037D014, g_soundAttractVolume);
}
