#ifndef GAME_TYPES_CLCTASKMANAGER_H
#define GAME_TYPES_CLCTASKMANAGER_H

/* The task list (RTTI names clYTaskManager<clCTaskInterface>, clCTaskManager):
 * an MSL std::list of tasks sorted by id. Needs the MSL C++ headers
 * (docs/notes/msl_cpp.md). Add and KillAll are defined at the end, for the
 * unit that defines CLCTASKMANAGER_MEMBERS (clTimeupDisp.cpp; under -sym on
 * they are this header's .text); the CoinReward* / clCpop units still use the hand-written
 * TaskListBase/TaskListImpl view of the same object (game/FadeLogo.h). */

#include <list>
#include "game/types/clCpopTasks.h"

template <class T> class clYTaskManager {
public:
    virtual ~clYTaskManager() {
        KillAll();
        tasks.clear();
    }
    virtual void Update() = 0;
    virtual void Draw() = 0;
    bool Add(T *task, int delay);
    void KillAll();
    int Count() { return tasks.size(); }

    std::list<T *> tasks;
};

class clCTaskManager : public clYTaskManager<clCTaskInterface> {
public:
    virtual ~clCTaskManager() { KillAll(); }
    virtual void Update();
    virtual void Draw();
    void Sort();
};

#ifdef CLCTASKMANAGER_MEMBERS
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

#endif
