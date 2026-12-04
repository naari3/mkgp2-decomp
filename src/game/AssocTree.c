/* The association tree (red-black tree of an STL map) that
 * clNodeManager<K, V> keeps (include/game/types/clNodeManager.h), as the
 * functions the binary has for it: 0x80089834..0x80089C58. They follow
 * cLNormal3DWrap.cpp, the file whose manager instantiates the tree, and like
 * that file they match with GC/2.6 (AssocTree_Init only with GC/2.6): they are
 * most likely that file's template instances. Written here as plain C until
 * the template itself is restored (docs/thread_tips.md, "AssocTree"). */
#include "game/AssocTreeFreeAll.h"

typedef struct AssocTree {
    unsigned int count;
    void *header;
    unsigned char compare;
    void **leftmost;
} AssocTree;

/* Binary-tree postorder cleanup (same shape as the matched
 * STLContainer_DisposeRecursive): the allocator operations are expanded to
 * the recursion depth of the original template instantiation. */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
static inline void FreeLeaf(void *tree, AssocNode *node)
{
    if (node->left) AssocTree_FreeAll(tree, node->left);
    if (node->right) AssocTree_FreeAll(tree, node->right);
    Allocator_DestroyEntry_Noop(Allocator_Identity_VoidVoid(tree), node->entry);
    AssocTree_DeallocateNode(AssocTree_GetHeaderField4(tree), node, 1);
}
static inline void FreeBranch(void *tree, AssocNode *node)
{
    if (node->left) FreeLeaf(tree, node->left);
    if (node->right) FreeLeaf(tree, node->right);
    Allocator_Identity_VoidVoid(tree);
    AssocTree_GetHeaderField4(tree);
    MemoryManager_TimedFree(node);
}
static inline void FreeSubtree(void *tree, AssocNode *const node)
{
    if (node->left) FreeBranch(tree, node->left);
    if (node->right) FreeBranch(tree, node->right);
    Allocator_DestroyValue_Noop(tree);
    Allocator_DestroyKey_Noop((char *)tree + 4);
    MemoryManager_TimedFree(node);
}
void AssocTree_FreeAll(void *tree, AssocNode *node)
{
    if (node->left) FreeSubtree(tree, node->left);
    if (node->right) FreeSubtree(tree, node->right);
    MemoryManager_TimedFree(node);
}
#pragma pop

void *AssocTree_GetHeaderField4(void *tree)
{
    return &((AssocTree *)tree)->header;
}

void *Allocator_Identity_VoidVoid(void *self)
{
    return self;
}

void AssocTree_Init(AssocTree *tree, const unsigned char *flags)
{
    tree->count = 0;
    tree->header = 0;
    tree->compare = *flags;
    tree->leftmost = &tree->header;
}

void Allocator_DestroyKey_Noop(void *key)
{
}

void Allocator_DestroyValue_Noop(void *value)
{
}

/* The node allocator: deallocate(p, n) of an std::allocator instantiation,
 * called by AssocTree_FreeAll with n = 1. */
#pragma push
#pragma exceptions on
void AssocTree_DeallocateNode(void *alloc, AssocNode *node, int n)
{
    MemoryManager_TimedFree(node);
}
#pragma pop

void Allocator_DestroyEntry_Noop(void *alloc, void *entry)
{
}
