#ifndef GAME_STEERPTR_H
#define GAME_STEERPTR_H
/* Owning pointer of the manager (a stand-in for MSL auto_ptr). */
template <class T>
class SteerPtr {
public:
    T *p;

    SteerPtr() throw() : p(0) {}
    ~SteerPtr() throw() { delete p; }
    T *get() const throw() { return p; }
    void reset(T *q) throw() {
        if (p != q) {
            delete p;
            p = q;
        }
    }
};
#endif
