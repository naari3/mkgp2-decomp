#ifndef GAME_TYPES_VHOLDER_H
#define GAME_TYPES_VHOLDER_H

/* An owning pointer: deletes what it holds (through the virtual
 * destructor) when destroyed or reset.
 *
 * The game's holders are std::auto_ptr (<memory>); this stand-in is left
 * for four members only, each with its reason in docs/thread_tips.md
 * ("VHolder is std::auto_ptr"): the clCamera and LObjList holders of
 * clMnPedalTasks.h, whose destructors are written out of line to place
 * them, clCSResultChallenge::step and clMnSystem01Battle::list. */
extern "C++" { /* includers may wrap this header in extern "C" */
template <class T> struct VHolder {
    T *p;
    VHolder() : p(0) {}
    VHolder(T *q) : p(q) {}
    ~VHolder() throw() { delete p; }
    void Reset(T *q) throw() {
        if (p != q) {
            delete p;
            p = q;
        }
    }
};
}

#endif /* GAME_TYPES_VHOLDER_H */
