/*
 * PCMtxBuf::~PCMtxBuf @ 0x80064CD4 (size 0x54): ShadowBillboard's
 * heap-owned view matrix holder. Frees the buffer at offset 0, then
 * `this` when the delete flag is positive. `#pragma exceptions on`
 * emits the matching extab / extabindex entries.
 */

extern void MemoryManager_TimedFree(void *p);

#pragma exceptions on
void *PCMtxBuf_Dtor(void *this, short flag) {
    if (this != 0) {
        MemoryManager_TimedFree(*(void **)this);
        if (flag > 0) {
            MemoryManager_TimedFree(this);
        }
    }
    return this;
}
