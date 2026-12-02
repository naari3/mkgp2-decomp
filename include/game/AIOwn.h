#ifndef GAME_AIOWN_H
#define GAME_AIOWN_H
/* The owning pointer of clEnemyThink's parts. Under -sym on the weak
 * destructors are this header's .text, after the unit's own. */
void operator delete(void *) throw();
template<class T> struct AIOwn {
    T *p;
    AIOwn() {}
    ~AIOwn() throw() { delete p; }
    void reset(T *q) throw() {
        if (p != q) { delete p; p = q; }
    }
};
#endif
