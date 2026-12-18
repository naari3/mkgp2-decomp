#ifndef GAME_TYPES_PCMTXBUF_H
#define GAME_TYPES_PCMTXBUF_H

/* The play camera's heap-owned 4x4 view matrix. Defined in a header in the
 * original: with -sym on the destructor (PCMtxBuf_Dtor, 0x80064CD4) goes to
 * this header's .text, after ShadowBillboard.c's own functions and after
 * Mtx34Orthonormalize.h's. */
extern "C" void MemoryManager_TimedFree(void *p);

struct PCMtxBuf {
    float *m;
    PCMtxBuf(float *p) : m(p) {}
    ~PCMtxBuf() { MemoryManager_TimedFree(m); }
};

#endif /* GAME_TYPES_PCMTXBUF_H */
