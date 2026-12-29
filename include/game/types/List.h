#ifndef GAME_TYPES_LIST_H
#define GAME_TYPES_LIST_H

#include "game/types/ListNode.h"

/* A std::list head: the element count, then the sentinel node (the same
 * shape as ListHead). No code uses it; clCSSceneAttract.cpp only includes
 * it. */
struct List {
    int size;
    ListNode head;
};

#endif /* GAME_TYPES_LIST_H */
