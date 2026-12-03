#ifndef GAME_TYPES_CLYTASKINTERFACE_H
#define GAME_TYPES_CLYTASKINTERFACE_H

/*
 * The task interfaces (RTTI): clYTaskInterface and its two children
 * clCTaskInterface (race / result tasks) and clMnTaskInterface (menu tasks,
 * game/FlowScene.h). Slots: dtor, Finish, Update, Draw.
 *
 * clYTaskInterface and clCTaskInterface have an inline destructor and pure
 * slots; their tables (__vt__16clYTaskInterface, __vt__16clCTaskInterface)
 * and inline destructors were emitted weak by game/LogoAnim.c, the first
 * user in link order. A unit placed earlier in the link would emit the weak
 * copies itself and win, so by default the slots are declared non-pure
 * here: Finish() then is the key function (defined nowhere) and the unit
 * emits neither table. A unit that must emit them defines
 * CLYTASK_EMIT_VTABLES before including this header.
 */

extern "C" void MemoryManager_TimedFree(void *p);

#ifdef CLYTASK_EMIT_VTABLES
#define CLYTASK_SLOT = 0
#else
#define CLYTASK_SLOT
#endif

struct clYTaskInterface {
    virtual ~clYTaskInterface() {}
    virtual void Finish() CLYTASK_SLOT;
    virtual void Update() CLYTASK_SLOT;
    virtual void Draw() CLYTASK_SLOT;
    int id;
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
    virtual void Finish() CLYTASK_SLOT;
    virtual void Update() CLYTASK_SLOT;
    virtual void Draw() CLYTASK_SLOT;
    static void operator delete(void *p) { MemoryManager_TimedFree(p); }
};

#undef CLYTASK_SLOT

#endif /* GAME_TYPES_CLYTASKINTERFACE_H */
