extern void *g_frameHooks[2];

void *SetActiveCamera(int idx, void *cam) {
    void *old = g_frameHooks[idx];
    g_frameHooks[idx] = cam;
    return old;
}
