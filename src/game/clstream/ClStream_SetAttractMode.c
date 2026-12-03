extern unsigned char g_clStreamAttractMode;

void ClStream_SetAttractMode(unsigned char v) {
    if (g_clStreamAttractMode != v) {
        g_clStreamAttractMode = v;
    }
}
