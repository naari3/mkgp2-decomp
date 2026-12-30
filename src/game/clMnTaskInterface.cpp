/* clMnTaskInterface's tables leave Finish/Update/Draw pure (null slots). */
#include "game/FlowScene.h"
#include "game/types/clMnTaskManager.h"

/*
 * clMnTaskManager, the menu's task list, and clMnTaskInterface, the base of
 * its tasks. One file: the class names follow each other in .rodata from an
 * 8-byte boundary, where the names of clMnPopup.cpp end. Built with -inline
 * deferred like clMnPopup.cpp: the functions are written highest address
 * first.
 */

clMnTaskInterface::clMnTaskInterface(int id_) : clYTaskInterface(id_) {}

clMnTaskInterface::~clMnTaskInterface() {}

/* Finishes every task with this id. */
void clMnTaskManager::Kill(unsigned int id) {
    for (std::list<clMnTaskInterface *>::iterator it = tasks.begin(); it != tasks.end(); ++it) {
        clMnTaskInterface *t = *it;
        if (id == t->id) {
            t->finishState = 1;
        }
    }
}

/* Sorts the tasks by id and updates those that can update. */
void clMnTaskManager::Update() {
    Sort();
    std::list<clMnTaskInterface *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        clMnTaskInterface *t = *it;
        if (t->CanUpdate()) {
            t->run();
        }
        ++it;
    }
}

/* Draws the tasks, each once its wait has run out, and removes the finished
 * ones a frame after finishState is set. `it = erase(it)` converts the
 * list<void const *> iterator back, which gives the two stack copies no
 * hand-written list reproduced (docs/notes/msl_cpp.md). */
void clMnTaskManager::Draw() {
    std::list<clMnTaskInterface *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        clMnTaskInterface *t = *it;
        bool visible;
        if (t->wait > 0) {
            visible = 0;
            t->wait--;
        } else {
            if (t->finishState == 1) {
                t->finishState = 2;
            }
            visible = t->finishState <= 0;
        }
        if (visible) {
            t->Draw();
        }
        if (t->finishState >= 2) {
            t->Finish();
            it = tasks.erase(it);
        } else {
            ++it;
        }
    }
}

/* Orders the tasks by id, lowest first (an exchange sort over the list). */
void clMnTaskManager::Sort() {
    std::list<clMnTaskInterface *>::iterator a = tasks.begin();
    std::list<clMnTaskInterface *>::iterator last = tasks.end();
    --last;
    for (; a != last; ++a) {
        std::list<clMnTaskInterface *>::iterator b = a;
        for (b++; b != tasks.end(); b++) {
            clMnTaskInterface *ta;
            clMnTaskInterface *tb = *b;
            ta = *a;
            if (ta->id > tb->id) {
                *a = tb;
                *b = ta;
            }
        }
    }
}
