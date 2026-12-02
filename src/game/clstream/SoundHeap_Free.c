extern void *lbl_806CF010;
extern void OSFreeToHeap(void *heap, void *ptr);

void SoundHeap_Free(void *ptr) {
    OSFreeToHeap(lbl_806CF010, ptr);
}
