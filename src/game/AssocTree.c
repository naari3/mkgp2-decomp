typedef struct AssocTree {
    unsigned int count;
    void *header;
    unsigned char compare;
    void **leftmost;
} AssocTree;

void **AssocTree_GetHeaderField4(AssocTree *tree)
{
    return &tree->header;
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

void Allocator_DestroyKey_Noop(void)
{
}

void Allocator_DestroyValue_Noop(void)
{
}
