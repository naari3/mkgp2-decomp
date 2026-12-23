#include "game/MemoryManager_Alloc.h"

extern "C" void Allocator_Deallocate(void *allocator, void *ptr, int count)
{
    MemoryManager_TimedFree(ptr);
}
