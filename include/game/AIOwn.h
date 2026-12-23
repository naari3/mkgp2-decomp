#ifndef GAME_AIOWN_H
#define GAME_AIOWN_H
/* The owning pointer of the kart parts (clCarObject in car.cpp,
 * clEnemyThink). Under -sym on the weak destructors are this header's
 * .text, after the unit's own. */
extern "C++" { /* includers may wrap this header in extern "C" */
void operator delete(void *) throw();
template<class T> struct AIOwn {
    T *p;
    AIOwn() {}
    AIOwn(T *q) : p(q) {}
    T *get() const { return p; }
    T *operator->() const { return p; }
    T &operator*() const { return *p; }
    ~AIOwn() throw() { delete p; }
    void reset(T *q) throw() {
        if (p != q) { delete p; p = q; }
    }
};
}

#endif
