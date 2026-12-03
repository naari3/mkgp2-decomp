extern unsigned char g_clStreamBus1Volume;

void ClStream_SetBus1Volume(unsigned char v) {
    if (g_clStreamBus1Volume != v) {
        g_clStreamBus1Volume = v;
    }
}
