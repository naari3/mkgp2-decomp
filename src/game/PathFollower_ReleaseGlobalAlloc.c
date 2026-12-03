extern void MemoryManager_TimedFree(void *p);
extern void *g_pathFollowerGlobalAlloc;

void PathFollower_ReleaseGlobalAlloc(void) {
    void *p = g_pathFollowerGlobalAlloc;
    if (p != 0) {
        if (p != 0) {
            MemoryManager_TimedFree(p);
        }
    }
    g_pathFollowerGlobalAlloc = 0;
}
