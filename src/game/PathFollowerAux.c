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
extern void *lbl_806D18A8;

void PathFollower_ReleaseAuxAlloc(void) {
    if (lbl_806D18A8 != 0) {
        MemoryManager_TimedFree(lbl_806D18A8);
    }
    lbl_806D18A8 = 0;
}

void *PathFollower_EnsureAuxAlloc(void) {
    if (lbl_806D18A8 == 0) {
        lbl_806D18A8 = Alloc(1);
    }
    return lbl_806D18A8;
}
