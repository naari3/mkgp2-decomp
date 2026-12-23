#include "game/types/size_t.h"
#include "game/STLContainerPrivate.h"

/*
 * The MSL <stdexcept> classes this TU emits (vtables 803F56D0..803F5720,
 * records 806CED60..806CED78, names 802E9898..802E98DC). Every member is
 * inline, as in MSL: they are generated here because RefCountedStringUser
 * below constructs a length_error.
 */
struct RefCountedCString {          /* MSL _RefCountedPtr<char, _Array_delete<char> > */
    void *value;
    unsigned int *count;
    RefCountedCString(void *);
    ~RefCountedCString();
};
struct MessageHolder {               /* member wrapper with an inline destructor */
    RefCountedCString ptr;
    MessageHolder(const char *s) : ptr((void *)s) {}
    ~MessageHolder() {}
};
namespace std {
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const { return "exception"; }
};
class logic_error : public exception {
public:
    logic_error(const char *s) : str(s) {}
    virtual const char *what() const { return (const char *)str.ptr.value; }
private:
    MessageHolder str;
};
class length_error : public logic_error {
public:
    length_error(const char *s) : logic_error(s) {}
};
}


void *operator new(size_t);
void operator delete(void *);
extern "C" {
void MemoryManager_TimedFree(void *);
#include "game/MemoryManager_Alloc.h"
void Stub_NoOp_38f54(void *);
void Stub_NoOp_38f58(void *);
void Stub_NoOp_38f80(void *, void *);
void Allocator_Deallocate(void *, void *, int);
}

/*
 * Assumed, not in the target: the original TU's first function built a
 * std::length_error (the dtors of length_error and logic_error come first in
 * .text, the class data in the order such a user gives). The linker
 * dead-stripped it; this stands in for it so the compiler emits the classes.
 */
void RefCountedStringUser(const char *s)
{
    std::length_error *p = new std::length_error(s);
    delete p;
}

RefCountedCString::~RefCountedCString()
{
    if (count && --*count == 0) {
        MemoryManager_Free(value);
        operator delete(count);
    }
}
RefCountedCString::RefCountedCString(void *p) : value(p), count(0)
{
    try {
        if (value) count = new unsigned int(1);
    } catch (...) {
        MemoryManager_Free(value);
        throw;
    }
}

template <class T> inline STLTreeT<T>::STLTreeT()
{
    STLPolicy policy;
    STLCompare compare;
    init(&policy, &compare);
}
/* The unit's one global: an empty tree. Its constructor is inline, so the
 * static initializer builds the header and registers the destructor. */
extern "C" { STLTree STLContainer_GlobalInit_854_bss_80598554; }


template <class T> void STLTreeT<T>::init(const STLPolicy *p, const STLCompare *)
{
    STLTreeT<T> *tree = this;
    tree->count = 0;
    unsigned char tag = p->tag;
    tree->root = 0;
    tree->policy = tag;
    tree->header = &tree->root;
}

template <class T> STLTreeT<T>::~STLTreeT()
{
    if (this) {
        if (root) dispose(root);
    }
}

template <class T> static inline void DisposeLeaf(STLTreeT<T> *tree, STLNode *node)
{
    if (node->left) tree->dispose(node->left);
    if (node->right) tree->dispose(node->right);
    Stub_NoOp_38f80(tree->self(), node->value);
    Allocator_Deallocate(tree->alloc(), node, 1);
}
template <class T> static inline void DisposeMiddle(STLTreeT<T> *tree, STLNode *node)
{
    if (node->left) DisposeLeaf(tree, node->left);
    if (node->right) DisposeLeaf(tree, node->right);
    tree->self();
    tree->alloc();
    MemoryManager_TimedFree(node);
}
template <class T> static inline void DisposeBranch(STLTreeT<T> *tree, STLNode *__restrict node)
{
    if (node->left) DisposeMiddle(tree, node->left);
    if (node->right) DisposeMiddle(tree, node->right);
    Stub_NoOp_38f58(tree);
    Stub_NoOp_38f54(&tree->root);
    MemoryManager_TimedFree(node);
}
template <class T> void STLTreeT<T>::dispose(STLNode *node)
{
    STLTreeT<T> *tree = this;
    if (node->left) DisposeBranch(tree, node->left);
    if (node->right) DisposeBranch(tree, node->right);
    MemoryManager_TimedFree(node);
}
template <class T> void *STLTreeT<T>::alloc() { return &root; }
template <class T> void *STLTreeT<T>::self() { return this; }
