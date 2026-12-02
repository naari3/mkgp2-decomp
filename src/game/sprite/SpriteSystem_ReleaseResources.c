extern int g_spriteSystemInited;
extern short lbl_80678D2C[];
extern void ReleaseResource(short id);

int SpriteSystem_ReleaseResources(void) {
    int i;
    if (g_spriteSystemInited == -1) {
        return 0;
    }
    for (i = 0; i < g_spriteSystemInited; i++) {
        ReleaseResource(lbl_80678D2C[i]);
    }
    g_spriteSystemInited = -1;
    return 1;
}
