/* The association tree's node allocator: deallocate(p, n) of an
 * std::allocator instantiation, called by AssocTree_FreeAll with n = 1. */
extern void MemoryManager_TimedFree(int);

void AssocTree_DeallocateNode(int alloc, int node) {
    MemoryManager_TimedFree(node);
}
