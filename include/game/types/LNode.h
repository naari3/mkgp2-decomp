#ifndef GAME_TYPES_LNODE_H
#define GAME_TYPES_LNODE_H

/* A node of the doubly linked list LList / LListImp keeps (sentinel `end`
 * or `head`); LIter and ListHead point at these. */
typedef struct LNode LNode;
struct LNode {
    LNode *prev;
    LNode *next;
};

#endif /* GAME_TYPES_LNODE_H */
