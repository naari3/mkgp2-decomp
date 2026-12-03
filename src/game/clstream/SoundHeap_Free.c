extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *ptr);

void SoundHeap_Free(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}
