extern unsigned char g_clStreamAttractVolume;

void ClStream_SetAttractVolume(unsigned char v) {
    if (g_clStreamAttractVolume != v) {
        g_clStreamAttractVolume = v;
    }
}
