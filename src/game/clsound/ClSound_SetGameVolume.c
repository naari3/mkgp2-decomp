extern unsigned char g_soundGameVolume;
extern void ClStream_SetGameVolume(unsigned char v);

void ClSound_SetGameVolume(unsigned char v) {
    if (v > 0x80) {
        v = 0x80;
    }
    if (g_soundGameVolume != v) {
        g_soundGameVolume = v;
        ClStream_SetGameVolume(v);
    }
}
