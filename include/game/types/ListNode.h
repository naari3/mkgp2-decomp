#ifndef GAME_TYPES_LISTNODE_H
#define GAME_TYPES_LISTNODE_H

/* A node of the std::list that clCSSceneAttract walks (List, ListIter). */
typedef struct ListNode {
    ListNode *prev;
    ListNode *next;
} ListNode;

#endif /* GAME_TYPES_LISTNODE_H */
