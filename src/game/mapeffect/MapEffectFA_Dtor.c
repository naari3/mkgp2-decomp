extern int g_mapEffectFARefCount;
extern void *lbl_806D15D0;
extern void *g_mapEffectFAModels[3];
extern void Object_DtorWithGXSync(void *p, int flag);
extern void MemoryManager_TimedFree(void *p);

static inline void Release(void) {
    int i;
    if (lbl_806D15D0 != 0) {
        Object_DtorWithGXSync(lbl_806D15D0, 1);
        lbl_806D15D0 = 0;
    }
    for (i = 0; i < 3; i++) {
        if (g_mapEffectFAModels[i] != 0) {
            Object_DtorWithGXSync(g_mapEffectFAModels[i], 1);
            g_mapEffectFAModels[i] = 0;
        }
    }
}

void *MapEffectFA_Dtor(void *p, short flag) {
    if (p != 0) {
        if (g_mapEffectFARefCount > 0 && --g_mapEffectFARefCount == 0) {
            Release();
        }
        if (flag > 0) MemoryManager_TimedFree(p);
    }
    return p;
}
