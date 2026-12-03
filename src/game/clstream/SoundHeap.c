extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *ptr);

void SoundHeap_Free(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

extern void *OSAllocFromHeap(void *heap, unsigned long size);

void *SoundHeap_Alloc(unsigned long size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

unsigned char ClampU8(unsigned char v, unsigned char lo, unsigned char hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}

