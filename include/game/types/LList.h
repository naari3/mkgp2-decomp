#ifndef GAME_TYPES_LLIST_H
#define GAME_TYPES_LLIST_H

#include "game/types/LNode.h"

extern "C" void MemoryManager_TimedFree(void *p);

/* A counted doubly linked list with a sentinel node; the destructor unlinks
 * and frees every node. */
class LListImp {
public:
    int count;
    LNode end;

    inline ~LListImp() {
        LNode *first = end.next;
        LNode *last = &end;
        if (first != last) {
            LNode *lp = last->prev;
            first->prev->next = lp->next;
            lp->next->prev = first->prev;
            while (first != last) {
                LNode *n = first;
                first = first->next;
                MemoryManager_TimedFree(n);
                count--;
            }
        }
    }
};

class LList : public LListImp {
public:
    inline ~LList() {}
};

#endif /* GAME_TYPES_LLIST_H */
