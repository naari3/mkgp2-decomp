extern void MemoryManager_TimedFree(void *p);
extern void *lbl_806D18A8;

void PathFollower_ReleaseAuxAlloc(void) {
    if (lbl_806D18A8 != 0) {
        MemoryManager_TimedFree(lbl_806D18A8);
    }
    lbl_806D18A8 = 0;
}
