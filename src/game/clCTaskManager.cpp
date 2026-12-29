/*
 * clCTaskManager (0x8020F02C..0x8020F220): the list that runs clCTaskInterface
 * tasks. A real class: the compiler emits its base list, vtable (804ECB44) and
 * RTTI, and the inline destructors (clCTaskManager's and TaskListBase's) as weak copies
 * that the linker drops in favour of the clTimeupDisp unit's. Definitions are
 * in reverse address order (-inline deferred). See docs/notes/rtti_classes.md,
 * "clCTaskManager".
 */

#include "game/types/clCTaskManager.h"

/* Sorts the tasks by id and updates those that can update. */
void clCTaskManager::Update() {
    Sort();
    std::list<clCTaskInterface *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        clCTaskInterface *t = *it;
        if (t->CanUpdate()) {
            t->Update();
        }
        ++it;
    }
}

/* Draws the tasks that can draw, and removes those whose finishState has
 * reached 2. */
void clCTaskManager::Draw() {
    std::list<clCTaskInterface *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        if ((*it)->CanDraw()) {
            (*it)->Draw();
        }
        if ((*it)->finishState >= 2) {
            (*it)->Finish();
            it = tasks.erase(it);
        } else {
            ++it;
        }
    }
}

/* Orders the tasks by id, lowest first (an exchange sort over the list). */
void clCTaskManager::Sort() {
    std::list<clCTaskInterface *>::iterator a = tasks.begin();
    std::list<clCTaskInterface *>::iterator last = tasks.end();
    --last;
    for (; a != last; ++a) {
        std::list<clCTaskInterface *>::iterator b = a;
        for (b++; b != tasks.end(); b++) {
            clCTaskInterface *ta;
            clCTaskInterface *tb = *b;
            ta = *a;
            if (ta->id > tb->id) {
                *a = tb;
                *b = ta;
            }
        }
    }
}
