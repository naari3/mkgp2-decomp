extern unsigned char g_clStreamBus0Volume;

void ClStream_SetBus0Volume(unsigned char v) {
    if (g_clStreamBus0Volume != v) {
        g_clStreamBus0Volume = v;
    }
}
