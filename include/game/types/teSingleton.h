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
    /* The instance, or null. The comparison and the two results are in the
     * target's code at every use (docs/notes/singleton-getter.md). When the first use
     * in a unit is in an inline function, MWCC leaves it a call there. */
    static T *GetInstance() { return ms_instance == 0 ? 0 : ms_instance; }
    static void DeleteInstance() {
        delete ms_instance;
        ms_instance = 0;
    }
    static T *ms_instance;
};

/* Every unit that uses the instance has a weak copy and the linker keeps the
 * first. Six instances are defined strong instead, by an explicit
 * specialization in the unit whose .sbss they are in (clMenuInput, clGame,
 * clShadowManager, clItemBoxManager, clPlaneHitManager, clCollPlayer). */
template <class T> T *teSingleton<T>::ms_instance;
}

#endif
