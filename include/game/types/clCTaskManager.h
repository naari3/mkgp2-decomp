#ifndef GAME_TYPES_CLCTASKMANAGER_H
#define GAME_TYPES_CLCTASKMANAGER_H

/* The task list (RTTI names clYTaskManager<clCTaskInterface>, clCTaskManager):
 * an MSL std::list of tasks sorted by id. Needs the MSL C++ headers
 * (docs/notes/msl_cpp.md). Add and KillAll are defined in
 * clTimeupDisp.cpp; the anon_80216568* units still use the hand-written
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

#endif
