#ifndef GAME_TYPES_CLYTASKMANAGER_H
#define GAME_TYPES_CLYTASKMANAGER_H

/*
 * clYTaskManager<T>: an MSL std::list of tasks kept sorted by id, with an
 * abstract Update/Draw pair. Two instances exist:
 *
 *   clYTaskManager<clMnTaskInterface> (RTTI record 0x806D0040, table
 *     0x804E533C): base of clMnTaskManager, and the menus' task list
 *     (clMnTaskManager, types/clMnTaskManager.h).
 *   clYTaskManager<clCTaskInterface>: base of clCTaskManager
 *     (types/clCTaskManager.h).
 *
 * Every unit that uses a manager generates the destructor, the table and
 * the members it calls; the linker keeps the first copy of each and drops
 * the others. The kept ones: for clMnTaskInterface the destructor and
 * KillAll/Find/Add (0x801F4C7C..0x801F4E78) from game/clEzNamCam2.cpp; for
 * clCTaskInterface the destructor, KillAll and Add from
 * game/clTimeupDisp.cpp, Find and Contains from game/HudManager.cpp (the
 * first unit that calls those two).
 *
 * Needs the MSL C++ headers (docs/notes/msl_cpp.md). Under -sym on the
 * members are this header's .text, after the destructor.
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

#endif /* GAME_TYPES_CLYTASKMANAGER_H */
