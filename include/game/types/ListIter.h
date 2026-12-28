#ifndef GAME_TYPES_LISTITER_H
#define GAME_TYPES_LISTITER_H

#include "game/types/ListNode.h"

/* An iterator over a List. No code uses it; clCSSceneAttract.cpp only
 * includes it. */
typedef struct ListIter {
    ListNode *n;
} ListIter;

#endif /* GAME_TYPES_LISTITER_H */
