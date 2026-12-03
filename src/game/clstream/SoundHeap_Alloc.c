extern void *__OSCurrHeap;
extern void *OSAllocFromHeap(void *heap, unsigned long size);

void *SoundHeap_Alloc(unsigned long size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}
