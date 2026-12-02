#ifndef GAME_STLCONTAINER_PRIVATE_H
#define GAME_STLCONTAINER_PRIVATE_H
struct STLNode { STLNode *left, *right; unsigned int state; unsigned char value[4]; };
struct STLPolicy { unsigned char tag; STLPolicy() {} };
struct STLCompare { STLCompare() {} };
/* A template (MSL's tree): its members are instantiated at the end of the
 * TU, and only the static initializer of the one global needs them, so they
 * come after it, which is where the original has them. */
template <class T> struct STLTreeT {
    unsigned int count;
    STLNode *root;
    unsigned char policy;
    void *header;
    unsigned int end;
    STLTreeT();
    ~STLTreeT();
    void init(const STLPolicy *, const STLCompare *);
    void dispose(STLNode *);
    void *alloc();
    void *self();
};
typedef STLTreeT<int> STLTree;
#endif
