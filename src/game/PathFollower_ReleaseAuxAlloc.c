/* ---- PathFollower_ReleaseAuxAlloc.c ---- */
extern void MemoryManager_TimedFree(void *p);
extern void *lbl_806D18A8;

void PathFollower_ReleaseAuxAlloc(void) {
    if (lbl_806D18A8 != 0) {
        MemoryManager_TimedFree(lbl_806D18A8);
    }
    lbl_806D18A8 = 0;
}

/* ---- PathFollower_EnsureAuxAlloc.c ---- */
extern void *Alloc(int size);
extern void *lbl_806D18A8;

void *PathFollower_EnsureAuxAlloc(void) {
    if (lbl_806D18A8 == 0) {
        lbl_806D18A8 = Alloc(1);
    }
    return lbl_806D18A8;
}
