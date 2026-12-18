/*
 * A second, empty singleton next to PathFollower (the global alloc of PathData.c).
 *
 * One unit: the release/get pair is how every singleton unit here ends, and
 * the pointer at 0x806D18A8 sits alone in its own 8-byte .sbss slot, as the
 * single variable of a unit does (the main singleton's slot comes right
 * before it and belongs to the previous unit).
 */
extern void *Alloc(int size);
extern void MemoryManager_TimedFree(void *p);
void *g_pathFollowerAuxAlloc;

void PathFollower_ReleaseAuxAlloc(void) {
    if (g_pathFollowerAuxAlloc != 0) {
        MemoryManager_TimedFree(g_pathFollowerAuxAlloc);
    }
    g_pathFollowerAuxAlloc = 0;
}

void *PathFollower_EnsureAuxAlloc(void) {
    if (g_pathFollowerAuxAlloc == 0) {
        g_pathFollowerAuxAlloc = Alloc(1);
    }
    return g_pathFollowerAuxAlloc;
}
