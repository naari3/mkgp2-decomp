#ifndef GAME_TYPES_VHOLDER_H
#define GAME_TYPES_VHOLDER_H

/* An owning pointer: deletes what it holds (through the virtual
 * destructor) when destroyed or reset. */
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
