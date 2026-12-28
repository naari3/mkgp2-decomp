/*
 * The game's operator new and operator delete, 0x8003ADFC..0x8003B2D8.
 * Every one of them times itself with a ScopedTimer (profiler slot 0x13)
 * and hangs after a message when the manager is not ready or the heap is
 * empty.
 *
 * The file is compiled with -inline deferred, so the functions are written
 * here in the reverse of their order in the binary. What that explains:
 *  - ScopedTimer's destructor calls operator delete, which itself holds a
 *    ScopedTimer. With every body known before code generation the
 *    destructor counts as recursive and is called out of line everywhere
 *    except inside operator delete (one level is still expanded there).
 *  - The messages sit in .rodata in the order of code generation.
 *
 * The messages of the two plain operator new are swapped in the original:
 * the one every `new` expression calls (0x8003B1FC) says "operator new[]".
 *
 * .rodata goes on behind "operator new[]" with six messages no code refers
 * to (" broken before memory", " broken tail memory", "broken memory",
 * "multi free", "arry block free to delete. or one block free to
 * delete[]", "can't memory allocate\nmessage:%s"): a checking heap whose
 * functions the linker dropped. They would stand at the top of this file.
 * They are not reconstructed; their bytes stay in the auto-generated data.
 */
#include "libc/stddef.h"
#include "game/types/ScopedTimer.h"
#include "game/types/operator_new.h"

#include "game/Debug.h"
#include "game/BootDispatcher.h"
#include "game/OSAlloc_Game.h"
extern "C" {
int snprintf(char *, unsigned long, const char *, ...); /* MSL_C/printf.h needs MSL's ansi_files.h, not on the game units' include path */

}

void *MemoryManager_AllocMessage(unsigned long size, char *tag);

/* The game's operator new: from the current OS heap (at least 1 byte);
 * stops for good, with a debug message, before the memory manager is ready
 * or when the heap is full. Its message says "operator new[]" and
 * operator new[]'s says "operator new": the two are swapped. */
void *operator new(size_t size) {
    ScopedTimer timer(METRIC_ALLOC);
    char buf[0x200];
    void *ptr;

    if (g_memoryManagerReady == 0) {
        snprintf(buf, 0x200, "memory manager no init\n");
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (size == 0) {
        size += 1;
    }

    ptr = OSAllocFromHeap(__OSCurrHeap, size);
    if (ptr == 0) {
        DebugPrintf("memory empty\n");
        DebugPrintf("operator new[]\n");
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    return ptr;
}

/* As operator new. */
void *operator new[](size_t size) {
    ScopedTimer timer(METRIC_ALLOC);
    char buf[0x200];
    void *ptr;

    if (g_memoryManagerReady == 0) {
        snprintf(buf, 0x200, "memory manager no init\n");
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (size == 0) {
        size += 1;
    }

    ptr = OSAllocFromHeap(__OSCurrHeap, size);
    if (ptr == 0) {
        DebugPrintf("memory empty\n");
        DebugPrintf("operator new\n");
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    return ptr;
}

/* Back to the current OS heap (nothing for 0); stops before the memory
 * manager is ready. */
void operator delete(void *ptr) throw() {
    ScopedTimer timer(METRIC_ALLOC);
    char buf[0x200];

    if (g_memoryManagerReady == 0) {
        snprintf(buf, 0x200, "memory manager no init\n");
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (ptr == 0) {
        return;
    }

    OSFreeToHeap(__OSCurrHeap, ptr);
}

/* As operator delete. */
void operator delete[](void *ptr) throw() {
    ScopedTimer timer(METRIC_ALLOC);
    char buf[0x200];

    if (g_memoryManagerReady == 0) {
        snprintf(buf, 0x200, "memory manager no init\n");
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (ptr == 0) {
        return;
    }

    OSFreeToHeap(__OSCurrHeap, ptr);
}

/* As operator new, with tag in the not-ready message. */
void *operator new(size_t size, const char *tag, int) {
    ScopedTimer timer(METRIC_ALLOC);
    char buf[0x200];
    void *ptr;

    if (g_memoryManagerReady == 0) {
        snprintf(buf, 0x200, "memory manager no init\nmes:%s\n", tag);
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (size == 0) {
        size += 1;
    }

    ptr = OSAllocFromHeap(__OSCurrHeap, size);
    if (ptr == 0) {
        DebugPrintf("memory empty\n");
        DebugPrintf("operator new\n");
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    return ptr;
}

/* ASSUMED: a function the linker dropped. "memory manager no init\n" stands
 * in .rodata in front of "operator new\n", so something that holds the
 * first three messages and a ScopedTimer was generated before the tagged
 * operator new (the destructor copy that follows it brings operator
 * delete's message). Its name and exact body are not known. */
void *MemoryManager_AllocMessage(unsigned long size, char *tag) {
    ScopedTimer timer(METRIC_ALLOC);
    char buf[0x200];
    void *ptr;

    if (g_memoryManagerReady == 0) {
        snprintf(buf, 0x200, "memory manager no init\nmes:%s\n", tag);
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (size == 0) {
        size += 1;
    }

    ptr = OSAllocFromHeap(__OSCurrHeap, size);
    if (ptr == 0) {
        DebugPrintf("memory empty\n");
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    return ptr;
}
