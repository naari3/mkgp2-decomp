#ifndef GAME_TYPES_TESINGLETON_H
#define GAME_TYPES_TESINGLETON_H

/* The game's singleton base (RTTI name "teSingleton<T>"): the constructor
 * publishes the instance, the destructor is an inline virtual. Units built
 * with -sym on get its destructor in this header's .text.
 *
 * TESINGLETON_DTOR_SPECIALIZED: only declare the destructor; the unit
 * defines teSingleton<T>::~teSingleton itself as an explicit
 * specialization (a strong function in its own place). */
/* extern "C++": units include this inside extern "C" blocks; MWCC takes
 * templates there, other compilers do not. */
extern "C++" {
template <class T> class teSingleton {
public:
    teSingleton() { ms_instance = (T *)this; }
#ifdef TESINGLETON_DTOR_SPECIALIZED
    virtual ~teSingleton();
#else
    virtual ~teSingleton() {}
#endif
    static T *ms_instance;
};
}

#endif
