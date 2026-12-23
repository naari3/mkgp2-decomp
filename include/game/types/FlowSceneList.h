#ifndef GAME_TYPES_FLOWSCENELIST_H
#define GAME_TYPES_FLOWSCENELIST_H

#include "game/types/clYTaskInterface.h"

/* Scene list owned by clMnCardT0Interface+0x10 (dtor __dt__Q23std25auto_ptr<13FlowSceneList>Fv). */
struct ListNode {
    ListNode *prev;
    ListNode *next;
    clMnTaskInterface *task;
};

struct ListIter {
    ListNode *node;
    ListIter() {}
    ListIter(ListNode *n) : node(n) {}
    ListIter &operator=(const ListIter &o) {
        node = o.node;
        return *this;
    }
};

/* count + sentinel node {prev = last, next = first}. */
struct DoublyLinkedList {
    int count;
    ListNode *last;
    ListNode *first;
    DoublyLinkedList();
    ListIter Erase(ListIter it);
    ListNode *End() { return (ListNode *)&last; }
};

struct FlowSceneList {
    virtual ~FlowSceneList();
    virtual void Update();
    virtual void Draw();
    DoublyLinkedList entries;
    FlowSceneList() {}
};

extern "C" {
clMnTaskInterface *MnTaskManager_Find(FlowSceneList *list, int id);
void MnTaskManager_Add(FlowSceneList *list, clMnTaskInterface *task, int mode);
void MnTaskManager_KillAll(FlowSceneList *list);
}

#endif /* GAME_TYPES_FLOWSCENELIST_H */
