extern unsigned char g_soundAttractMode;
extern void ClStream_SetAttractMode(unsigned char v);

void ClSound_SetAttractMode(unsigned char v) {
    if (g_soundAttractMode != v) {
        g_soundAttractMode = v;
        ClStream_SetAttractMode(v);
    }
}
