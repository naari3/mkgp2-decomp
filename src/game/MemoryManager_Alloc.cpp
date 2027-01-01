/*
 * The game's operator new and operator delete. Every one of them times itself
 * with a ScopedTimer (profiler slot 0x13) and hangs after a message when the
 * manager is not ready or the heap is empty.
 *
 * The file is compiled with -inline deferred, so the functions are written
 * here in the reverse of their order in the binary. What that explains:
 *  - ScopedTimer's destructor calls operator delete, which itself holds a
 *    ScopedTimer. With every body known before code generation the
 *    destructor counts as recursive and is called out of line everywhere
 *    except inside operator delete (one level is still expanded there).
 *  - The messages sit in .rodata in the order of code generation.
 *
 * The messages of the two plain operator new are swapped in the original: the
 * one every `new` expression calls says "operator new[]".
 *
 * .rodata goes on behind "operator new[]" with six messages no code refers
 * to (" broken before memory", " broken tail memory", "broken memory",
 * "multi free", "arry block free to delete. or one block free to
 * delete[]", "can't memory allocate\nmessage:%s"): a checking heap whose
 * functions the linker dropped. They stand at the top of this file, in
 * MemoryManager_CheckBlock below.
 */
#include "libc/stddef.h"
#include "game/types/ScopedTimer.h"
#include "game/types/operator_new.h"

#include "game/Debug.h"
#include "libc/stdio.h"
#include "game/BootDispatcher.h"
#include "game/OSAlloc_Game.h"

/* ASSUMED: the checking heap's messages. The linker dropped every function
 * that used them, but not their strings (.rodata 0x802E9E08..0x802E9EB8,
 * behind the live functions' messages, so generated last: written first
 * here). The strings and their order are the original's; which functions
 * held them, their names and their bodies are not known. This stand-in
 * has no caller and is dropped the same way. */
void MemoryManager_CheckBlock(int state, char *tag) {
    char buf[0x200];

    switch (state) {
    case 0:
        DebugPrintf(" broken before memory\n");
        break;
    case 1:
        DebugPrintf(" broken tail memory\n");
        break;
    case 2:
        DebugPrintf("broken memory\n");
        break;
    case 3:
        DebugPrintf("multi free\n");
        break;
    case 4:
        DebugPrintf("arry block free to delete. or one block free to delete[]\n");
        break;
    default:
        snprintf(buf, 0x200, "can't memory allocate\nmessage:%s\n", tag);
        DebugPrintf(buf);
        break;
    }
}
static void MemoryManager_CheckReady(void) {
    if (g_memoryManagerReady == 0) {
        char buf[0x200];
        snprintf(buf, 0x200, "memory manager no init\n");
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }
}

/* The game's operator new: from the current OS heap (at least 1 byte);
 * stops for good, with a debug message, before the memory manager is ready
 * or when the heap is full. Its message says "operator new[]" and
 * operator new[]'s says "operator new": the two are swapped. */
void *operator new(size_t size) {
    ScopedTimer timer(METRIC_ALLOC);

    MemoryManager_CheckReady();

    if (size == 0) {
        size++;
    }

    void *ptr = OSAllocFromHeap(__OSCurrHeap, size);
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

    MemoryManager_CheckReady();

    if (size == 0) {
        size++;
    }

    void *ptr = OSAllocFromHeap(__OSCurrHeap, size);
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

    MemoryManager_CheckReady();

    if (ptr == 0) {
        return;
    }

    OSFreeToHeap(__OSCurrHeap, ptr);
}

/* As operator delete. */
void operator delete[](void *ptr) throw() {
    ScopedTimer timer(METRIC_ALLOC);

    MemoryManager_CheckReady();

    if (ptr == 0) {
        return;
    }

    OSFreeToHeap(__OSCurrHeap, ptr);
}

/* As operator new, with tag in the not-ready message. */
void *operator new(size_t size, const char *tag, int) {
    ScopedTimer timer(METRIC_ALLOC);

    if (g_memoryManagerReady == 0) {
        char buf[0x200];
        snprintf(buf, 0x200, "memory manager no init\nmes:%s\n", tag);
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (size == 0) {
        size++;
    }

    void *ptr = OSAllocFromHeap(__OSCurrHeap, size);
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

    if (g_memoryManagerReady == 0) {
        char buf[0x200];
        snprintf(buf, 0x200, "memory manager no init\nmes:%s\n", tag);
        DebugPrintf(buf);
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    if (size == 0) {
        size++;
    }

    void *ptr = OSAllocFromHeap(__OSCurrHeap, size);
    if (ptr == 0) {
        DebugPrintf("memory empty\n");
        DebugPrintf("stop request\n");
        for (;;) {
        }
    }

    return ptr;
}
