#ifndef GAME_TYPES_CLYTASKINTERFACE_H
#define GAME_TYPES_CLYTASKINTERFACE_H

/*
 * The task interfaces (RTTI): clYTaskInterface and its two children
 * clCTaskInterface (race / result tasks) and clMnTaskInterface (menu tasks).
 * Slots: dtor, Finish, Update, Draw.
 *
 * clYTaskInterface and clCTaskInterface have an inline destructor and pure
 * slots; their tables (__vt__16clYTaskInterface, __vt__16clCTaskInterface)
 * and inline destructors are weak; the linker keeps the ones of
 * game/LogoAnim.cpp, the first user in link order.
 */

#include "game/types/operator_new.h"

struct clYTaskInterface {
    virtual ~clYTaskInterface() {}
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    unsigned int id; /* sort key: clCTaskManager compares it unsigned */
    int wait;
    int finishState;
    clYTaskInterface(int id_) : id(id_), wait(0), finishState(0) {}

    /* Counts the start delay down and acknowledges a finish request (1 -> 2);
     * true while the task runs. */
    bool CanDraw() {
        if (wait > 0) {
            wait--;
            return 0;
        }
        if (finishState == 1) {
            finishState = 2;
        }
        return finishState <= 0;
    }
    bool CanUpdate() {
        if (wait > 0) {
            return 0;
        }
        return finishState <= 0;
    }
};

struct clCTaskInterface : clYTaskInterface {
    clCTaskInterface(int id_) : clYTaskInterface(id_) {}
    virtual ~clCTaskInterface() {}
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
};

/* Menu tasks; ctor and the key destructor are in game/clMnTaskInterface.cpp. */
struct clMnTaskInterface : clYTaskInterface {
    clMnTaskInterface(int id);
    virtual ~clMnTaskInterface();
    void SetTaskTimer(int timer);
    void ClosePedalTask();
    void CloseHandleTask();
};

#endif /* GAME_TYPES_CLYTASKINTERFACE_H */
