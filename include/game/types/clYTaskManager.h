#ifndef GAME_TYPES_CLYTASKMANAGER_H
#define GAME_TYPES_CLYTASKMANAGER_H
#include "game/FlowScene.h"

/*
 * clYTaskManager<T>: an id-ordered list of tasks with an abstract
 * Update/Draw pair (RTTI name "clYTaskManager<clMnTaskInterface>", record
 * 0x806D0040). The clMnTaskInterface instance's table (0x804E533C), its
 * destructor (fn_801F4C7C) and the three list operations below
 * (MnTaskManager_KillAll, MnTaskManager_Find, MnTaskManager_Add) are generated in
 * game/NamCamFlow.cpp, the first unit that uses them; other units only
 * declare them (the members are defined at the end of this header, for the
 * unit that defines CLYTASKMANAGER_MEMBERS).
 *
 * The node and list storage are the std::list-like layout of FlowScene.h
 * (count + sentinel {last, first}); the task pointer is stored as clMnTaskInterface *.
 */
extern "C" ListIter DoublyLinkedList_EraseRange(void *, const ListIter &, const ListIter &);

struct clYTaskListStorage {
    int count;
    ListNode *last, *first;
    void EraseAll() {
        ListNode *end = (ListNode *)&last;
        DoublyLinkedList_EraseRange(this, ListIter(end->next), ListIter(end));
    }
    ListNode *End() { return (ListNode *)&last; }
    ~clYTaskListStorage() { EraseAll(); }
};
struct clYTaskListBase : clYTaskListStorage { ~clYTaskListBase() {} };
struct clYTaskList : clYTaskListBase {
    clYTaskList();               /* DoublyLinkedList_Init */
    ~clYTaskList() {}
};

template <class T> class clYTaskManager {
public:
    clYTaskManager() {}
    virtual ~clYTaskManager() {
        KillAll();
        entries.EraseAll();
    }
    virtual void Update() = 0;
    virtual void Draw() = 0;
    void KillAll();                /* MnTaskManager_KillAll */
    T *Find(int id);               /* MnTaskManager_Find */
    int Add(T *task, int mode);    /* MnTaskManager_Add */
    clYTaskList entries;
};

#ifdef CLYTASKMANAGER_MEMBERS
/* The list operations, defined only in the unit that generates them
 * (game/NamCamFlow.cpp, 0x801F4D3C..0x801F4E78); under -sym on they are this
 * header's .text, after the destructor. */
extern "C" ListIter DoublyLinkedList_PushBefore(DoublyLinkedList *, const ListIter &, clMnTaskInterface *const &);

template <class T> int clYTaskManager<T>::Add(T *task, int mode) {
    if (!task) return 0;
    ListIter n;
    ListIter end;
    n = entries.first;
    end = entries.End();
    ListIter result;
    ListIter position;
    for (; n.node != end.node; n.node = n.node->next) {
        T *other = (T *)n.node->task;
        if (other && (unsigned)task->id < (unsigned)other->id) break;
    }
    task->wait = mode;
    position.node = n.node;
    result = DoublyLinkedList_PushBefore((DoublyLinkedList *)&entries, position, (clMnTaskInterface *)task);
    return 1;
}

template <class T> T *clYTaskManager<T>::Find(int id) {
    ListIter n;
    ListIter end;
    n = entries.first;
    end = entries.End();
    for (; n.node != end.node; n.node = n.node->next) {
        T *task = (T *)n.node->task;
        if ((unsigned)id == (unsigned)task->id) return task;
    }
    return 0;
}

template <class T> void clYTaskManager<T>::KillAll() {
    ListIter n;
    ListIter end;
    n = entries.first;
    end = entries.End();
    for (; n.node != end.node; n.node = n.node->next) n.node->task->finishState = 1;
    while (entries.count > 0) { Update(); Draw(); }
}
#endif

#endif /* GAME_TYPES_CLYTASKMANAGER_H */
