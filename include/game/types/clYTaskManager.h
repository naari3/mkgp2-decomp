#ifndef GAME_TYPES_CLYTASKMANAGER_H
#define GAME_TYPES_CLYTASKMANAGER_H

/*
 * clYTaskManager<T>: an MSL std::list of tasks kept sorted by id, with an
 * abstract Update/Draw pair. Two instances exist:
 *
 *   clYTaskManager<clMnTaskInterface> (RTTI record 0x806D0040, table
 *     0x804E533C): base of clMnTaskManager. Its destructor (clYTaskManager_Dtor) and
 *     KillAll/Find/Add (MnTaskManager_KillAll/Find/Add, 0x801F4D3C..
 *     0x801F4E78) are generated in game/NamCamFlow.cpp, the first unit that
 *     uses them.
 *   clYTaskManager<clCTaskInterface>: base of clCTaskManager
 *     (types/clCTaskManager.h); Add and KillAll are generated in
 *     game/clTimeupDisp.cpp.
 *
 * Needs the MSL C++ headers (docs/notes/msl_cpp.md). The members are
 * defined at the end, for the unit that defines CLYTASKMANAGER_MEMBERS
 * (under -sym on they are this header's .text, after the destructor).
 */

#include <list>

template <class T> class clYTaskManager {
public:
    virtual ~clYTaskManager() {
        KillAll();
        tasks.clear();
    }
    virtual void Update() = 0;
    virtual void Draw() = 0;
    bool Add(T *task, int delay);
    bool Contains(int id);
    T *Find(int id);
    void KillAll();
    int Count() { return tasks.size(); }

    std::list<T *> tasks;
};

#ifdef CLYTASKMANAGER_MEMBERS
template <class T> bool clYTaskManager<T>::Add(T *task, int delay) {
    if (task == 0) {
        return false;
    }
    typename std::list<T *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        T *t = *it;
        if (t != 0 && task->id < t->id) {
            break;
        }
        ++it;
    }
    task->wait = delay;
    tasks.insert(it, task);
    return true;
}

template <class T> T *clYTaskManager<T>::Find(int id) {
    for (typename std::list<T *>::iterator it = tasks.begin(); it != tasks.end(); ++it) {
        T *task = *it;
        if ((unsigned int)id == task->id) {
            return task;
        }
    }
    return 0;
}

template <class T> bool clYTaskManager<T>::Contains(int id) {
    for (typename std::list<T *>::iterator it = tasks.begin(); it != tasks.end(); ++it) {
        if ((unsigned int)id == (*it)->id) {
            return true;
        }
    }
    return false;
}

template <class T> void clYTaskManager<T>::KillAll() {
    for (typename std::list<T *>::iterator it = tasks.begin(); it != tasks.end(); ++it) {
        (*it)->finishState = 1;
    }
    while (Count() > 0) {
        Update();
        Draw();
    }
}
#endif

#endif /* GAME_TYPES_CLYTASKMANAGER_H */
