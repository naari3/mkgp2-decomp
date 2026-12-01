#ifndef GAME_TYPES_CLYTASKMANAGER_H
#define GAME_TYPES_CLYTASKMANAGER_H
#include "game/FlowScene.h"

/*
 * clYTaskManager<T>: an id-ordered list of tasks with an abstract
 * Update/Draw pair (RTTI name "clYTaskManager<clMnTaskInterface>", record
 * 0x806D0040). The clMnTaskInterface instance's table (0x804E533C), its
 * destructor (fn_801F4C7C) and the three list operations below
 * (fn_801F4D3C, fn_801F4DC0, fn_801F4DF0) are generated in
 * game/NamCamFlow.cpp, the first unit that uses them; other units only
 * declare them (the members are defined out of the class, in that unit).
 *
 * The node and list storage are the std::list-like layout of FlowScene.h
 * (count + sentinel {last, first}); the task pointer is stored as FlowTask *.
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
    void KillAll();                /* fn_801F4D3C */
    T *Find(int id);               /* fn_801F4DC0 */
    int Add(T *task, int mode);    /* fn_801F4DF0 */
    clYTaskList entries;
};

#endif /* GAME_TYPES_CLYTASKMANAGER_H */
