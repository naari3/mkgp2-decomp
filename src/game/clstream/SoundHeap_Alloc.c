extern void *lbl_806CF010;
extern void *OSAllocFromHeap(void *heap, unsigned long size);

void *SoundHeap_Alloc(unsigned long size) {
    return OSAllocFromHeap(lbl_806CF010, size);
}
