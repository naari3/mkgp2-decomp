extern unsigned char g_frameClearColor[4];
extern unsigned char Boot_bss_806D0FA0;
extern unsigned char g_serviceButtonExtra;
extern unsigned char g_serviceEnable;
extern unsigned char vblank_flag;
extern unsigned char g_serviceLatchAux96;
extern unsigned char g_serviceLatchAux97;
extern unsigned char g_serviceValue;
extern unsigned char g_vblankValue;
extern unsigned char g_bootState[0x60];

/* The frame end (Frame.c, ServiceButton_Handler) copies this colour into
 * HSD_VIData before HSD_VICopyXFBAsync: the clear colour of the next frame. */
void Frame_SetClearColor(unsigned char a, unsigned char b, unsigned char c, unsigned char d) {
    g_frameClearColor[0] = a;
    g_frameClearColor[1] = b;
    g_frameClearColor[2] = c;
    g_frameClearColor[3] = d;
}

unsigned char BootConfigFlag_Get(void) {
    return Boot_bss_806D0FA0;
}

int ServiceLatch_CheckTriggered(void) {
    if (g_serviceEnable == 0) {
        return 0;
    }
    return g_serviceValue != 1;
}

void VBlankValue_Set(unsigned char value) {
    if (vblank_flag != 0) {
        g_vblankValue = value;
    }
}

void ServiceLatchAux97_Set(unsigned char value) {
    g_serviceLatchAux97 = value;
}

void VBlankEnable_Set(unsigned char enable) {
    vblank_flag = enable;
    if (enable == 0) {
        g_vblankValue = 1;
    }
}

unsigned char VBlankValue_Get(void) {
    return g_vblankValue;
}

unsigned char GetVBlankFlag(void) {
    return vblank_flag;
}

void ServiceValue_Set(unsigned char value) {
    unsigned char v = 1;
    if (g_serviceEnable != 0) {
        v = value;
    }
    g_serviceValue = v;
}

void ServiceLatchAux96_Set(unsigned char value) {
    g_serviceLatchAux96 = value;
}

void ServiceEnable_Set(unsigned char enable) {
    g_serviceEnable = enable;
    if (enable == 0) {
        g_serviceValue = 1;
    }
}

unsigned char ServiceValue_Get(void) {
    return g_serviceValue;
}

unsigned char ServiceEnable_Get(void) {
    return g_serviceEnable;
}

void *BootStateStruct_Get(void) {
    return g_bootState;
}

unsigned char ServiceButtonExtra_Get(void) {
    return g_serviceButtonExtra;
}

void ServiceButtonExtra_Set(unsigned char value) {
    g_serviceButtonExtra = value;
}
