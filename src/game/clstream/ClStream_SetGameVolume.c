extern unsigned char g_clStreamGameVolume;

void ClStream_SetGameVolume(unsigned char v) {
    if (g_clStreamGameVolume != v) {
        g_clStreamGameVolume = v;
    }
}
