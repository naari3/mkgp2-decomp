// mkgp2's HSD memory.c differs from melee's: allocation goes through a
// table of callbacks (HSD_MemoryCallbacks in initialize.h, the same order)
// that initialize.c or the game installs, instead of OSAllocFromHeap.
#include <Runtime/platform.h>

#include "debug.h"

typedef struct __mem_cb {
    void* (*alloc)(u32 size, u32 align, u32 flags);
    void (*free)(void* ptr);
    void (*reset)(void);
    long (*check)(void);
    s32 (*is_in_heap)(void* ptr);
} __mem_cb;

static __mem_cb mem_cb;

void HSD_MemSetCallbacks(__mem_cb* cb, u32 size)
{
    HSD_ASSERT(20, size == sizeof(__mem_cb));
    mem_cb = *cb;
}

/* Whether ptr is in the HSD heap (pobj.c drops its buffers when it is). */
s32 HSD_MemIsInHeap(void* ptr)
{
    return mem_cb.is_in_heap(ptr);
}

void HSD_Free(void* ptr)
{
    mem_cb.free(ptr);
}

void* HSD_MemAlloc(u32 size)
{
    return mem_cb.alloc(size, 32, 0);
}
