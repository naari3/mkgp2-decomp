#ifndef GAME_TYPES_LISTNODE_H
#define GAME_TYPES_LISTNODE_H

/* A std::list node: clCSSceneAttract's ListPos points at one. */
typedef struct ListNode {
    ListNode *prev;
    ListNode *next;
} ListNode;

#endif /* GAME_TYPES_LISTNODE_H */
